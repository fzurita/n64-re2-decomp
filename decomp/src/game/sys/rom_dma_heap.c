/* game/sys/rom_dma_heap.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "n64_hw.h"
#include "re2_debug.h"

#define ROMDMA_CART_OFFSET_MASK  0x0FFFFFFF
#define ROMDMA_CART_KSEG1_BASE   (KSEG1 | CART_ROM_BASE)
#define ROMHEAP_ALIGN_MASK_U     0xFU
#define ROMHEAP_FLAG_FREE        1
#define ROMHEAP_FLAG_USED        2
#define ROMHEAP_FLAG_END         8
#define ROMHEAP_HDR_SIZE         0x10
#define ROMHEAP_MIN_SPLIT_SIZE   0x20
#define ROMHEAP_SENTINEL_BYTES   0x20
#define ROMHEAP_AUDIO_POOL_SIZE  0x50000
#define ROMDMA_SYNC_MQ_LEN       8
#define ROMDMA_PI_DONE_MQ_LEN    10
#define ROMDMA_PI_CMD_MQ_LEN     8
#define ROMDMA_PI_MGR_PRI        150
#define ROMDMA_MGR_THREAD_ID     9
#define ROMDMA_MGR_THREAD_PRI    60

typedef struct MemBlock {
    u16 flags;
    u16 tag;
    u32 size;
    u8 pad_08[8];
} MemBlock;
typedef struct RomHeapFreeBlock {
    u16 flags;
    s32 size;
    u8 pad_08[8];
} RomHeapFreeBlock;
typedef struct {
    s32 size;
    s32 rom_addr;
    s32 ram_addr;
} RomDmaBatchEntry;
typedef struct {
    u16 active;
    u16 entry_count;
    u16 entry_idx;
    F5_PTR_CELL(RomDmaBatchEntry) entries;
} RomDmaBatchSubmitState;
typedef struct {
    u8 active;
    u8 pad1[0xB];
    F5_PTR_CELL(void) done_mq;
} RomDmaThreadBatchState;
typedef struct {
    u8 active;
    s16 entry_count;
    s16 entry_idx;
    s32 entries_addr;
    s32 done_mq_addr;
} RomDmaStartBatchState;

extern F5_PTR_CELL(void) g_romheap_audio_pool_ptr;
extern s32 k_romheap_musyx_hooks;
extern s32 g_romdma_pi_done_mq;
extern s32 g_romdma_batch_io_mesg;
extern s32 g_romdma_sync_done_mq;
extern s32 g_romdma_sync_done_mq_buf;
extern s32 g_romdma_pi_done_mq_buf;
extern s32 k_romdma_chunked_mode_enabled;
extern s32 k_romdma_chunk_max_bytes;
extern s32 g_romdma_active_depth;
extern s32 g_romdma_max_depth;
extern s32 g_gfx_rsp_fifo_base;
extern s32 g_romdma_mgr_thread;
extern s32 g_romdma_pi_cmd_mq;
extern s32 g_romdma_pi_cmd_mq_buf;
extern F5_PTR_CELL(void) g_romheap_head_block;
extern u8 g_romdma_batch_state[];

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void *arena_alloc_top_down(s32);
extern void hwSetHooks(void *);
extern s32 osPiStartDma(void *, s32, s32, s32, void *, s32, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osSendMesg(void *, s32, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern void osInvalDCache(void *, s32);
extern void osWritebackDCache(void *, s32);
extern void osYieldThread(void);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osCreatePiManager(s32, void *, void *, s32);
extern void osStartThread(void *);

s32 romdma_to_cart_kseg1(s32 rom_addr) {
    return (rom_addr & ROMDMA_CART_OFFSET_MASK) | ROMDMA_CART_KSEG1_BASE;
}

void *romheap_alloc_tagged(u32 size, u16 tag) {
    void *ret = NULL;
    s32 mask;
    MemBlock *cur;
    MemBlock *best;

    if (size != 0) {
        mask = os_disable_interrupts();
        size = (size + BIT_MASK_4) & ~ROMHEAP_ALIGN_MASK_U;
        cur = F5_PTR_GET(g_romheap_head_block, void);
        best = (MemBlock *)ret;
        while (!(cur->flags & ROMHEAP_FLAG_END)) {
            if ((cur->flags & ROMHEAP_FLAG_FREE) && (cur->size >= size)) {
                best = cur;
            }
            cur = (MemBlock *)((u8 *)cur + cur->size) + 1;
        }
        if (best != NULL) {
            ret = best + 1;
            best->flags = ROMHEAP_FLAG_USED;
            best->tag = tag;
            if (size != best->size && (best->size - size) >= ROMHEAP_MIN_SPLIT_SIZE) {
                cur = (MemBlock *)((u8 *)ret + size);
                cur->flags = ROMHEAP_FLAG_FREE;
                cur->size = best->size - size - ROMHEAP_HDR_SIZE;
                best->size = size;
            }
        } else {
            os_enable_interrupts(mask);
            RE2_BREAK(1, 7);
        }
        os_enable_interrupts(mask);
    }
    return ret;
}

void romheap_free_block(RomHeapFreeBlock *block) {
    RomHeapFreeBlock *cur;
    RomHeapFreeBlock *prev;
    RomHeapFreeBlock *next;

    cur = F5_PTR_GET(g_romheap_head_block, void);
    prev = NULL;
    while (!(cur->flags & ROMHEAP_FLAG_END)) {
        next = (RomHeapFreeBlock *)((u8 *)cur + cur->size) + 1;
        if ((cur->flags & ROMHEAP_FLAG_USED) && (block == cur)) {
            cur->flags = ROMHEAP_FLAG_FREE;
            if (next->flags & ROMHEAP_FLAG_FREE) {
                cur->size += next->size + ROMHEAP_HDR_SIZE;
            }
            if ((prev != NULL) && (prev->flags & ROMHEAP_FLAG_FREE)) {
                prev->size += cur->size + ROMHEAP_HDR_SIZE;
            }
            break;
        }
        prev = cur;
        cur = next;
    }
}

void romheap_init_region(MemBlock *region, s32 size) {
    MemBlock *end;

    F5_PTR_SET(g_romheap_head_block, void, region);
    region->flags = ROMHEAP_FLAG_FREE;
    region->tag = 0;
    region->size = size - ROMHEAP_SENTINEL_BYTES;
    end = (MemBlock *)((u8 *)region + size);
    end[-1].flags = ROMHEAP_FLAG_END;
    end[-1].tag = 0;
    end[-1].size = 0;
}

void romheap_init_audio_pool(void) {
    F5_PTR_CELL(void) *p = &g_romheap_audio_pool_ptr;
    void *t = arena_alloc_top_down(ROMHEAP_AUDIO_POOL_SIZE);
    F5_PTR_SET(*p, void, t);
    romheap_init_region(t, ROMHEAP_AUDIO_POOL_SIZE);
    hwSetHooks(&k_romheap_musyx_hooks);
}

u8 romdma_submit_next_batch_entry(void) {
    RomDmaBatchSubmitState *g = (RomDmaBatchSubmitState *)g_romdma_batch_state;
    u16 idx;
    RomDmaBatchEntry *e;

    if (g->entry_idx < g->entry_count) {
        idx = ++g->entry_idx;
        e = F5_PTR(RomDmaBatchEntry, idx * sizeof(RomDmaBatchEntry) + F5_PTR_ADDR(F5_PTR_GET(g->entries, RomDmaBatchEntry))) - 1;
        osPiStartDma(&g_romdma_batch_io_mesg, 0, 0, e->rom_addr, F5_PTR(void, e->ram_addr), (F5_PTR(RomDmaBatchEntry, g->entry_idx * sizeof(RomDmaBatchEntry) + F5_PTR_ADDR(F5_PTR_GET(g->entries, RomDmaBatchEntry))) - 1)->size, &g_romdma_pi_done_mq);
        return 1;
    }
    return 0;
}

void romdma_thread_main(void) {
    osCreateMesgQueue(&g_romdma_sync_done_mq, &g_romdma_sync_done_mq_buf, ROMDMA_SYNC_MQ_LEN);
    osCreateMesgQueue(&g_romdma_pi_done_mq, &g_romdma_pi_done_mq_buf, ROMDMA_PI_DONE_MQ_LEN);
    ((RomDmaThreadBatchState *)g_romdma_batch_state)->active = 0;
    while (1) {
        osRecvMesg(&g_romdma_pi_done_mq, NULL, 1);
        if (((RomDmaThreadBatchState *)g_romdma_batch_state)->active != 0) {
            if (!romdma_submit_next_batch_entry()) {
                ((RomDmaThreadBatchState *)g_romdma_batch_state)->active = 0;
                osSendMesg(F5_PTR_GET(((RomDmaThreadBatchState *)g_romdma_batch_state)->done_mq, void), 0, 1);
            }
        } else {
            osSendMesg(&g_romdma_sync_done_mq, 0, 1);
        }
    }
}

s32 romdma_start_batch_async(s32 entries_addr, s32 entry_count, s32 done_mq_addr) {
    if (entry_count != 0) {
        ((RomDmaStartBatchState *)g_romdma_batch_state)->entries_addr = entries_addr;
        ((RomDmaStartBatchState *)g_romdma_batch_state)->entry_count = entry_count;
        ((RomDmaStartBatchState *)g_romdma_batch_state)->done_mq_addr = done_mq_addr;
        ((RomDmaStartBatchState *)g_romdma_batch_state)->entry_idx = 0;
        ((RomDmaStartBatchState *)g_romdma_batch_state)->active = 1;
        romdma_submit_next_batch_entry();
    }
    return 1;
}

void romdma_read_sync(void *ram_addr, s32 rom_addr, s32 size) {
    s32 io_mesg[6];
    s32 end_int_mask;
    s32 depth;
    s32 start_int_mask;
    s32 bytes_done;
    u32 chunk_size;

    start_int_mask = os_disable_interrupts();
    depth = g_romdma_active_depth + 1;
    g_romdma_active_depth = depth;
    if (g_romdma_max_depth < depth) {
        g_romdma_max_depth = depth;
    }
    os_enable_interrupts(start_int_mask);
    osWritebackDCache(ram_addr, size);
    bytes_done = 0;
    if (k_romdma_chunked_mode_enabled != 0) {
        do {
            chunk_size = size - bytes_done;
            if ((u32) k_romdma_chunk_max_bytes < chunk_size) {
                chunk_size = (u32) k_romdma_chunk_max_bytes;
            }
            osPiStartDma(io_mesg, 0, 0, rom_addr + bytes_done, (u8 *)ram_addr + bytes_done, (s32) chunk_size, &g_romdma_pi_done_mq);
            osRecvMesg(&g_romdma_sync_done_mq, NULL, 1);
            bytes_done += chunk_size;
        } while (bytes_done != size);
    } else {
        osPiStartDma(io_mesg, 0, 0, rom_addr, ram_addr, size, &g_romdma_pi_done_mq);
        osRecvMesg(&g_romdma_sync_done_mq, NULL, 1);
    }
    osInvalDCache(ram_addr, size);
    osYieldThread();
    end_int_mask = os_disable_interrupts();
    g_romdma_active_depth -= 1;
    os_enable_interrupts(end_int_mask);
}

void romdma_read_sync_swapped_args(s32 rom_addr, void *ram_addr, s32 size) {
    romdma_read_sync(ram_addr, rom_addr, size);
}

void romdma_start_manager_thread(void) {
    osCreatePiManager(ROMDMA_PI_MGR_PRI, &g_romdma_pi_cmd_mq, &g_romdma_pi_cmd_mq_buf, ROMDMA_PI_CMD_MQ_LEN);
    osCreateThread(&g_romdma_mgr_thread, ROMDMA_MGR_THREAD_ID, (void (*)(void *))&romdma_thread_main, NULL, &g_gfx_rsp_fifo_base, ROMDMA_MGR_THREAD_PRI);
    osStartThread(&g_romdma_mgr_thread);
}
