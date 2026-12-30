/* boot/app/boot_entry.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "n64_hw.h"

#define N64_OS_TV_TYPE_ADDR     (KSEG0 + 0x300)
#define BOOT_ZLIB_CTX_SIZE      0x58
#define BOOT_MAIN_OVL_SEG_IDX   1
#define BOOT_DMA_ALIGN_MASK     7
#define BOOT_PI_BUSY_MASK       7
#define BOOT_CART_ROM_ADDR_MASK 0x0FFFFFFF
#define BOOT_ZLIB_CLOSE_MODE    2

typedef struct {
    u32 rom;
    u32 size;
    u32 dst;
} RomSegmentEntry;

extern s32 g_boot_bss_start[];
extern s32 k_rsp_boot_ucode_start[];
extern s32 g_n64_sched_si_poll_pending;
extern s32 g_doortrans_active_flag;
extern s32 g_shadow_mtx_pool[];
extern s32 g_title_ovl_base[];

extern void boot_set_cp0_sr_asm(s32);
extern void osInitialize(void);
extern RomSegmentEntry *rom_get_segment_entry(s32);
extern void *zlib_stream_open_at(void *, s32);
extern void zlib_stream_close(void *, s32);
extern s32 zlib_inflate_buffer(void *, u32, u8 *, s32);
extern u32 osPiGetStatus(void);
extern void osPiRawStartDma(s32, u32, u32, u32);
extern void rdram_start_init_thread(void);
void boot_load_main_overlay(void);

void boot_main(void) {
    s32 *p = g_boot_bss_start;
    s32 n = ((s32)RE2_PTR_ADDR(k_rsp_boot_ucode_start) - (s32)RE2_PTR_ADDR(g_boot_bss_start)) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    boot_set_cp0_sr_asm(0);
    osInitialize();
    while (*(s32 *)N64_OS_TV_TYPE_ADDR == 0) {}
    boot_load_main_overlay();
}

void boot_load_main_overlay(void) {
    u8 zctx[BOOT_ZLIB_CTX_SIZE];
    RomSegmentEntry *e = rom_get_segment_entry(BOOT_MAIN_OVL_SEG_IDX);
    u32 buf = RE2_PTR_ADDR(g_title_ovl_base);
    u32 dma_len;
    s32 *p;
    s32 n;

    buf = (buf + BOOT_DMA_ALIGN_MASK) & ~BOOT_DMA_ALIGN_MASK;
    g_doortrans_active_flag = 0;
    g_n64_sched_si_poll_pending = 0;
    dma_len = e->size + (e->size & 1);
    while (osPiGetStatus() & BOOT_PI_BUSY_MASK) {}
    osPiRawStartDma(0, e->rom & BOOT_CART_ROM_ADDR_MASK, buf, dma_len);
    while (osPiGetStatus() & BOOT_PI_BUSY_MASK) {}
    zlib_stream_open_at(zctx, (buf + dma_len + BOOT_DMA_ALIGN_MASK) & ~BOOT_DMA_ALIGN_MASK);
    zlib_inflate_buffer(zctx, buf, RE2_PTR(u8, e->dst), e->size);
    zlib_stream_close(zctx, BOOT_ZLIB_CLOSE_MODE);

    p = g_shadow_mtx_pool;
    n = ((s32)RE2_PTR_ADDR(g_title_ovl_base) - (s32)RE2_PTR_ADDR(g_shadow_mtx_pool)) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    rdram_start_init_thread();
}
