/* Merged Pure-C TU: ovl01/game/ovl01_mod_101 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct MemBlock {
    u16 flags;
    u16 tag;
    u32 size;
} MemBlock;
typedef struct RomHeapFreeBlock {
    u16 flags;
    u16 pad;
    s32 size;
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

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void *arena_alloc_top_down(s32);
extern void hwSetHooks(void *);
extern s32 osPiStartDma(void *, s32, s32, s32, s32, s32, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSendMesg(void *, s32, s32);
extern void osInvalDCache(s32, s32);
extern void osWritebackDCache(s32, s32);
extern void osYieldThread(void);
extern s32 osCreateThread();
extern s32 osCreatePiManager();
extern s32 osStartThread();

s32 romdma_to_cart_kseg1(s32 arg0) {
    return (arg0 & 0x0FFFFFFF) | 0xB0000000;
}

void *romheap_alloc_tagged(u32 size, u16 tag) {
    extern MemBlock *g_romheap_head_block;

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
            cur = (MemBlock *)((u8 *)cur + cur->size + 0x10);
        }
        if (best != NULL) {
            ret = (u8 *)best + 0x10;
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

void romheap_free_block(RomHeapFreeBlock *arg0) {
    extern RomHeapFreeBlock *g_romheap_head_block;

    RomHeapFreeBlock *cur;
    RomHeapFreeBlock *prev;
    RomHeapFreeBlock *next;

    cur = g_romheap_head_block;
    prev = NULL;
    while (!(cur->flags & 8)) {
        next = (RomHeapFreeBlock *)((u8 *)cur + cur->size + 0x10);
        if ((cur->flags & 2) && (arg0 == cur)) {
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

void romheap_init_region(s32 arg0, s32 arg1) {
    extern s32 g_romheap_head_block;

    void *temp_a0;

    g_romheap_head_block = arg0;
    (*(s16 *)(arg0)) = 1;
    (*(s16 *)((s8 *)(arg0) + (2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (arg1 - 0x20);
    temp_a0 = arg0 + arg1;
    (*(s16 *)((s8 *)(temp_a0) + (-0x10))) = 8;
    (*(s16 *)((s8 *)(temp_a0) + (-0xE))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (-0xC))) = 0;
}

void romheap_init_audio_pool(void) {
    void **p = &g_romheap_audio_pool_ptr;
    void *t = arena_alloc_top_down(0x50000);
    *p = t;
    romheap_init_region(t, 0x50000);
    hwSetHooks(&k_romheap_musyx_hooks);
}

u8 romdma_submit_next_batch_entry(void) {
    extern RomDmaBatchSubmitState g_romdma_batch_state;

    RomDmaBatchSubmitState *g = &g_romdma_batch_state;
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
    extern void osRecvMesg(void *, s32, s32);
    extern RomDmaThreadBatchState g_romdma_batch_state;

    osCreateMesgQueue(&g_romdma_sync_done_mq, &g_romdma_sync_done_mq_buf, 8);
    osCreateMesgQueue(&g_romdma_pi_done_mq, &g_romdma_pi_done_mq_buf, 0xA);
    g_romdma_batch_state.active = 0;
    while (1) {
        osRecvMesg(&g_romdma_pi_done_mq, 0, 1);
        if (g_romdma_batch_state.active != 0) {
            if (!romdma_submit_next_batch_entry()) {
                g_romdma_batch_state.active = 0;
                osSendMesg(g_romdma_batch_state.done_mq, 0, 1);
            }
        } else {
            osSendMesg(&g_romdma_sync_done_mq, 0, 1);
        }
    }
}

s32 romdma_start_batch_async(s32 arg0, s32 arg1, s32 arg2) {
    extern RomDmaStartBatchState g_romdma_batch_state;

    if (arg1 != 0) {
        g_romdma_batch_state.entries_addr = arg0;
        g_romdma_batch_state.entry_count = arg1;
        g_romdma_batch_state.done_mq_addr = arg2;
        g_romdma_batch_state.entry_idx = 0;
        g_romdma_batch_state.active = 1;
        romdma_submit_next_batch_entry();
    }
    return 1;
}

void romdma_read_sync(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 osRecvMesg(void *, s32, s32);

    s32 sp20[6];
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s1;
    u32 var_s0;

    temp_v0 = os_disable_interrupts();
    temp_a1 = g_romdma_active_depth + 1;
    g_romdma_active_depth = temp_a1;
    if (g_romdma_max_depth < temp_a1) {
        g_romdma_max_depth = temp_a1;
    }
    os_enable_interrupts(temp_v0);
    osWritebackDCache(arg0, arg2);
    var_s1 = 0;
    if (k_romdma_chunked_mode_enabled != 0) {
        do {
            var_s0 = arg2 - var_s1;
            if ((u32) k_romdma_chunk_max_bytes < var_s0) {
                var_s0 = (u32) k_romdma_chunk_max_bytes;
            }
            osPiStartDma(sp20, 0, 0, arg1 + var_s1, arg0 + var_s1, (s32) var_s0, &g_romdma_pi_done_mq);
            osRecvMesg(&g_romdma_sync_done_mq, 0, 1);
            var_s1 += var_s0;
        } while (var_s1 != arg2);
    } else {
        osPiStartDma(sp20, 0, 0, arg1, arg0, arg2, &g_romdma_pi_done_mq);
        osRecvMesg(&g_romdma_sync_done_mq, 0, 1);
    }
    osInvalDCache(arg0, arg2);
    osYieldThread();
    temp_a0 = os_disable_interrupts();
    g_romdma_active_depth -= 1;
    os_enable_interrupts(temp_a0);
}

void romdma_read_sync_swapped_args(s32 arg0, s32 arg1, s32 arg2) {
    romdma_read_sync(arg1, arg0, arg2);
}

void romdma_start_manager_thread(void) {
    osCreatePiManager(0x96, &g_romdma_pi_cmd_mq, &g_romdma_pi_cmd_mq_buf, 8);
    osCreateThread(&g_romdma_mgr_thread, 9, &romdma_thread_main, 0, &g_gfx_rsp_fifo_base, 0x3C);
    osStartThread(&g_romdma_mgr_thread);
}
