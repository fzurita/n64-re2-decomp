/* game/sys/rom_dma_heap.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct MemBlock {
    u16 flags;
    u16 tag;
    u32 size;
    u8 pad_08[8];
} MemBlock;
typedef struct RomHeapFreeBlock {
    u16 flags;
    u16 pad;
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
    u16 pad06;
    RomDmaBatchEntry *entries;
} RomDmaBatchSubmitState;
typedef struct {
    u8 active;
    u8 pad1[0xB];
    void *done_mq;
} RomDmaThreadBatchState;
typedef struct {
    u8 active;
    u8 pad1;
    s16 entry_count;
    s16 entry_idx;
    u16 pad6;
    s32 entries_addr;
    s32 done_mq_addr;
} RomDmaStartBatchState;

extern void *g_romheap_audio_pool_ptr;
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
extern void *g_romheap_head_block;
extern u8 g_romdma_batch_state[];

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void *arena_alloc_top_down(s32);
extern void hwSetHooks(void *);
extern s32 osPiStartDma(void *, s32, s32, s32, s32, s32, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSendMesg(void *, s32, s32);
extern s32 osRecvMesg(void *, s32, s32);
extern void osInvalDCache(s32, s32);
extern void osWritebackDCache(s32, s32);
extern void osYieldThread(void);
extern s32 osCreateThread();
extern s32 osCreatePiManager();
extern s32 osStartThread();

s32 romdma_to_cart_kseg1(s32 rom_addr) {
    return (rom_addr & 0x0FFFFFFF) | 0xB0000000;
}

void *romheap_alloc_tagged(u32 size, u16 tag) {
    void *ret = NULL;
    s32 mask;
    MemBlock *cur;
    MemBlock *best;

    if (size != 0) {
        mask = os_disable_interrupts();
        size = (size + 0xF) & ~0xFU;
        cur = g_romheap_head_block;
        best = (MemBlock *)ret;
        while (!(cur->flags & 8)) {
            if ((cur->flags & 1) && (cur->size >= size)) {
                best = cur;
            }
            cur = (MemBlock *)((u8 *)cur + cur->size) + 1;
        }
        if (best != NULL) {
            ret = best + 1;
            best->flags = 2;
            best->tag = tag;
            if (size != best->size && (best->size - size) >= 0x20) {
                cur = (MemBlock *)((u8 *)ret + size);
                cur->flags = 1;
                cur->size = best->size - size - 0x10;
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

    cur = g_romheap_head_block;
    prev = NULL;
    while (!(cur->flags & 8)) {
        next = (RomHeapFreeBlock *)((u8 *)cur + cur->size) + 1;
        if ((cur->flags & 2) && (block == cur)) {
            cur->flags = 1;
            if (next->flags & 1) {
                cur->size += next->size + 0x10;
            }
            if ((prev != NULL) && (prev->flags & 1)) {
                prev->size += cur->size + 0x10;
            }
            break;
        }
        prev = cur;
        cur = next;
    }
}

void romheap_init_region(MemBlock *region, s32 size) {
    MemBlock *end;

    g_romheap_head_block = region;
    region->flags = 1;
    region->tag = 0;
    region->size = size - 0x20;
    end = (MemBlock *)((u8 *)region + size);
    end[-1].flags = 8;
    end[-1].tag = 0;
    end[-1].size = 0;
}

void romheap_init_audio_pool(void) {
    void **p = &g_romheap_audio_pool_ptr;
    void *t = arena_alloc_top_down(0x50000);
    *p = t;
    romheap_init_region(t, 0x50000);
    hwSetHooks(&k_romheap_musyx_hooks);
}

u8 romdma_submit_next_batch_entry(void) {
    RomDmaBatchSubmitState *g = (RomDmaBatchSubmitState *)g_romdma_batch_state;
    u16 idx;
    RomDmaBatchEntry *e;

    if (g->entry_idx < g->entry_count) {
        idx = ++g->entry_idx;
        e = (RomDmaBatchEntry *)(idx * sizeof(RomDmaBatchEntry) + (u32)g->entries) - 1;
        osPiStartDma(&g_romdma_batch_io_mesg, 0, 0, e->rom_addr, e->ram_addr, ((RomDmaBatchEntry *)(g->entry_idx * sizeof(RomDmaBatchEntry) + (u32)g->entries) - 1)->size, &g_romdma_pi_done_mq);
        return 1;
    }
    return 0;
}

void romdma_thread_main(void) {
    osCreateMesgQueue(&g_romdma_sync_done_mq, &g_romdma_sync_done_mq_buf, 8);
    osCreateMesgQueue(&g_romdma_pi_done_mq, &g_romdma_pi_done_mq_buf, 0xA);
    ((RomDmaThreadBatchState *)g_romdma_batch_state)->active = 0;
    while (1) {
        osRecvMesg(&g_romdma_pi_done_mq, 0, 1);
        if (((RomDmaThreadBatchState *)g_romdma_batch_state)->active != 0) {
            if (!romdma_submit_next_batch_entry()) {
                ((RomDmaThreadBatchState *)g_romdma_batch_state)->active = 0;
                osSendMesg(((RomDmaThreadBatchState *)g_romdma_batch_state)->done_mq, 0, 1);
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

void romdma_read_sync(s32 ram_addr, s32 rom_addr, s32 size) {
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
            osPiStartDma(io_mesg, 0, 0, rom_addr + bytes_done, ram_addr + bytes_done, (s32) chunk_size, &g_romdma_pi_done_mq);
            osRecvMesg(&g_romdma_sync_done_mq, 0, 1);
            bytes_done += chunk_size;
        } while (bytes_done != size);
    } else {
        osPiStartDma(io_mesg, 0, 0, rom_addr, ram_addr, size, &g_romdma_pi_done_mq);
        osRecvMesg(&g_romdma_sync_done_mq, 0, 1);
    }
    osInvalDCache(ram_addr, size);
    osYieldThread();
    end_int_mask = os_disable_interrupts();
    g_romdma_active_depth -= 1;
    os_enable_interrupts(end_int_mask);
}

void romdma_read_sync_swapped_args(s32 rom_addr, s32 ram_addr, s32 size) {
    romdma_read_sync(ram_addr, rom_addr, size);
}

void romdma_start_manager_thread(void) {
    osCreatePiManager(0x96, &g_romdma_pi_cmd_mq, &g_romdma_pi_cmd_mq_buf, 8);
    osCreateThread(&g_romdma_mgr_thread, 9, &romdma_thread_main, 0, &g_gfx_rsp_fifo_base, 0x3C);
    osStartThread(&g_romdma_mgr_thread);
}
