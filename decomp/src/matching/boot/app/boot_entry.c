/* Merged Pure-C TU: boot/app/boot_app_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 rom;
    u32 size;
    u32 dst;
} Entry0598;

extern s32 D_800138a0[];
extern s32 D_80018a80[];
extern s32 D_80112a18;
extern s32 D_80132110;
extern s32 D_80136d90[];
extern s32 D_8015b030[];

extern void func_800004f0(s32);
extern void func_800070c0(void);
extern Entry0598 *rom_get_segment_entry(s32);
extern void z104_stream_open_at(void *, u32);
extern void z104_stream_close(void *, s32);
extern void z104_inflate_buffer(void *, u32, u32, u32);
extern u32 func_8000be50(void);
extern void func_8000c870(s32, u32, u32, u32);
extern void rdram_start_init_thread(void);
void boot_load_main_overlay(void);

void boot_main(void) {
    s32 *p = D_800138a0;
    s32 n = ((s32)D_80018a80 - (s32)D_800138a0) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    func_800004f0(0);
    func_800070c0();
    while (*(s32 *)0x80000300 == 0) {}
    boot_load_main_overlay();
}

void boot_load_main_overlay(void) {
    u8 zctx[0x58];
    Entry0598 *e = rom_get_segment_entry(1);
    u32 buf = (u32)D_8015b030;
    u32 dma_len;
    s32 *p;
    s32 n;

    buf = (buf + 7) & ~7;
    D_80132110 = 0;
    D_80112a18 = 0;
    dma_len = e->size + (e->size & 1);
    while (func_8000be50() & 7) {}
    func_8000c870(0, e->rom & 0x0FFFFFFF, buf, dma_len);
    while (func_8000be50() & 7) {}
    z104_stream_open_at(zctx, (buf + dma_len + 7) & ~7);
    z104_inflate_buffer(zctx, buf, e->dst, e->size);
    z104_stream_close(zctx, 2);

    p = D_80136d90;
    n = ((s32)D_8015b030 - (s32)D_80136d90) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    rdram_start_init_thread();
}
