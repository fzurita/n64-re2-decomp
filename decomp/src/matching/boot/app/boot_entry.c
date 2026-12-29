/* Merged Pure-C TU: boot/app/boot_app_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
extern void z104_stream_open_at(void *, u32);
extern void z104_stream_close(void *, s32);
extern void z104_inflate_buffer(void *, u32, u32, u32);
extern u32 osPiGetStatus(void);
extern void osPiRawStartDma(s32, u32, u32, u32);
extern void rdram_start_init_thread(void);
void boot_load_main_overlay(void);

void boot_main(void) {
    s32 *p = g_boot_bss_start;
    s32 n = ((s32)k_rsp_boot_ucode_start - (s32)g_boot_bss_start) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    boot_set_cp0_sr_asm(0);
    osInitialize();
    while (*(s32 *)0x80000300 == 0) {}
    boot_load_main_overlay();
}

void boot_load_main_overlay(void) {
    u8 zctx[0x58];
    RomSegmentEntry *e = rom_get_segment_entry(1);
    u32 buf = (u32)g_title_ovl_base;
    u32 dma_len;
    s32 *p;
    s32 n;

    buf = (buf + 7) & ~7;
    g_doortrans_active_flag = 0;
    g_n64_sched_si_poll_pending = 0;
    dma_len = e->size + (e->size & 1);
    while (osPiGetStatus() & 7) {}
    osPiRawStartDma(0, e->rom & 0x0FFFFFFF, buf, dma_len);
    while (osPiGetStatus() & 7) {}
    z104_stream_open_at(zctx, (buf + dma_len + 7) & ~7);
    z104_inflate_buffer(zctx, buf, e->dst, e->size);
    z104_stream_close(zctx, 2);

    p = g_shadow_mtx_pool;
    n = ((s32)g_title_ovl_base - (s32)g_shadow_mtx_pool) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    rdram_start_init_thread();
}
