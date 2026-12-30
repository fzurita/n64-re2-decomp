/* engine/rdram_init.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define RDRAM_BASE_SIZE_4MB_U      0x400000U
#define RDRAM_ALIGN_64_MASK        BIT_MASK_6
#define FB_HIRES_WIDTH             640
#define FB_HIRES_HEIGHT            480
#define FB_HIRES_BYTES             0x96000
#define FB_HIRES_ADDR_0            0x8076A000
#define FB_HIRES_BG_ZBUF_SCRATCH   0x806D4000
#define FB_HIRES_ADDR_1            0x8063E000
#define FB_LORES_BYTES             0x25800
#define FB_LORES_ADDR_0            0x803DA800
#define FB_LORES_BG_ZBUF_SCRATCH   0x803B5000
#define FB_LORES_ADDR_1            0x8038F800
#define RDRAM_INIT_THREAD_ID       7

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
extern RdramInitThreadSlot g_rdram_init_thread;

extern void boot_init_fpu_asm(void);
extern void n64_sched_init_and_start(void);
extern void romdma_start_manager_thread(void);
extern void arena_reset_cursor(void);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);

void rdram_init_thread_entry(void) {
    u32 sz;

    if (g_os_mem_size > RDRAM_BASE_SIZE_4MB_U) {
        g_gfx_fb_width = FB_HIRES_WIDTH;
        g_gfx_fb_height = FB_HIRES_HEIGHT;
        g_gfx_fb_addr_0 = FB_HIRES_ADDR_0;
        g_gfx_bg_zbuf_scratch_addr = FB_HIRES_BG_ZBUF_SCRATCH;
        g_gfx_fb_addr_1 = FB_HIRES_ADDR_1;
        g_rdram_arena_top_addr = FB_HIRES_ADDR_1;
        g_gfx_zbuf_addr = RE2_PTR_ADDR(g_rdram_post_ovl_base);
        if (g_gfx_zbuf_addr & RDRAM_ALIGN_64_MASK) {
            g_gfx_zbuf_addr = (g_gfx_zbuf_addr + RDRAM_ALIGN_64_MASK) & ~RDRAM_ALIGN_64_MASK;
        }
        g_gfx_bg_color_buf_0 = g_gfx_zbuf_addr + FB_HIRES_BYTES;
        g_gfx_bg_color_buf_1 = g_gfx_bg_color_buf_0 + FB_HIRES_BYTES;
        g_rdram_arena_bot_addr = g_gfx_bg_color_buf_1 + FB_HIRES_BYTES;
    } else {
        sz = FB_LORES_BYTES;
        g_gfx_fb_width = RE2_SCREEN_WIDTH;
        g_gfx_fb_height = RE2_SCREEN_HEIGHT;
        g_gfx_fb_addr_0 = FB_LORES_ADDR_0;
        g_gfx_bg_zbuf_scratch_addr = FB_LORES_BG_ZBUF_SCRATCH;
        g_gfx_fb_addr_1 = FB_LORES_ADDR_1;
        g_rdram_arena_top_addr = FB_LORES_ADDR_1;
        g_gfx_zbuf_addr = RE2_PTR_ADDR(g_rdram_post_ovl_base);
        if (g_gfx_zbuf_addr & RDRAM_ALIGN_64_MASK) {
            g_gfx_zbuf_addr = (g_gfx_zbuf_addr + RDRAM_ALIGN_64_MASK) & ~RDRAM_ALIGN_64_MASK;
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
    s32 ret = g_rdram_init_thread.u.s.lo;
    g_rdram_init_thread.u.all = 0;
    return ret;
}

void rdram_start_init_thread(void) {
    osCreateThread(&g_rdram_init_thread, RDRAM_INIT_THREAD_ID, (void (*)(void *))&rdram_init_thread_entry, NULL, &g_rdram_init_thread_stack, 0);
    osStartThread(&g_rdram_init_thread);
}
