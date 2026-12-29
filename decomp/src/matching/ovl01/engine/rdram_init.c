/* Merged Pure-C TU: ovl01/game/ovl01_mod_147 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x38];
    union {
        u64 all;
        struct { s32 hi; s32 lo; } s;
    } u;
} RdramInitThreadSlot;

extern u32 g_os_mem_size;
extern u32 g_gfx_fb_addr_0;
extern u32 g_gfx_fb_addr_1;
extern u32 g_gfx_bg_color_buf_0;
extern u32 g_gfx_bg_color_buf_1;
extern u32 g_rdram_arena_top_addr;
extern u32 g_rdram_arena_bot_addr;
extern u32 g_gfx_bg_zbuf_scratch_addr;
extern u32 g_gfx_zbuf_addr;
extern s32 g_gfx_fb_width;
extern s32 g_gfx_fb_height;
extern u8 g_rdram_post_ovl_base[];
extern s32 g_rdram_init_thread_stack;

extern void boot_init_fpu_asm(void);
extern void n64_sched_init_and_start(void);
extern void romdma_start_manager_thread(void);
extern void arena_reset_cursor(void);
extern s32 osCreateThread();
extern s32 osStartThread();

void rdram_init_thread_entry(void) {
    u32 sz;

    if (g_os_mem_size > 0x400000U) {
        g_gfx_fb_width = 640;
        g_gfx_fb_height = 480;
        g_gfx_fb_addr_0 = 0x8076A000;
        g_gfx_bg_zbuf_scratch_addr = 0x806D4000;
        g_gfx_fb_addr_1 = 0x8063E000;
        g_rdram_arena_top_addr = 0x8063E000;
        g_gfx_zbuf_addr = (u32)g_rdram_post_ovl_base;
        if (g_gfx_zbuf_addr & 0x3F) {
            g_gfx_zbuf_addr = (g_gfx_zbuf_addr + 0x3F) & ~0x3F;
        }
        g_gfx_bg_color_buf_0 = g_gfx_zbuf_addr + 0x96000;
        g_gfx_bg_color_buf_1 = g_gfx_bg_color_buf_0 + 0x96000;
        g_rdram_arena_bot_addr = g_gfx_bg_color_buf_1 + 0x96000;
    } else {
        sz = 0x25800;
        g_gfx_fb_width = 320;
        g_gfx_fb_height = 240;
        g_gfx_fb_addr_0 = 0x803DA800;
        g_gfx_bg_zbuf_scratch_addr = 0x803B5000;
        g_gfx_fb_addr_1 = 0x8038F800;
        g_rdram_arena_top_addr = 0x8038F800;
        g_gfx_zbuf_addr = (u32)g_rdram_post_ovl_base;
        if (g_gfx_zbuf_addr & 0x3F) {
            g_gfx_zbuf_addr = (g_gfx_zbuf_addr + 0x3F) & ~0x3F;
        }
        g_gfx_bg_color_buf_1 = 0;
        g_gfx_bg_color_buf_0 = g_gfx_zbuf_addr + sz;
        g_rdram_arena_bot_addr = g_gfx_bg_color_buf_0 + sz;
    }
    arena_reset_cursor();
    romdma_start_manager_thread();
    n64_sched_init_and_start();
    boot_init_fpu_asm();
}

s32 rdram_consume_thread_token(void) {
    extern RdramInitThreadSlot g_rdram_init_thread;

    s32 ret = g_rdram_init_thread.u.s.lo;
    g_rdram_init_thread.u.all = 0;
    return ret;
}

void rdram_start_init_thread(void) {
    extern s32 g_rdram_init_thread;

    osCreateThread(&g_rdram_init_thread, 7, &rdram_init_thread_entry, 0, &g_rdram_init_thread_stack, 0);
    osStartThread(&g_rdram_init_thread);
}
