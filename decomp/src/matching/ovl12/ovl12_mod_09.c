/* Merged Pure-C TU: ovl12/ovl12_mod_09 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl12_D_80166f68;

extern s32 func_80033604();
extern s32 ovl12_80165dd4();
extern s32 ovl12_80166370();

void ovl12_80166018(void *arg0) {
    extern s32 ovl12_80165b38();
    extern s32 ovl12_80166980();

    s32 idx;
    u32 base;
    u32 off;

    if (*(u8 *)((u8 *)arg0 + 5) == 9 && *(u8 *)((u8 *)arg0 + 0x26E) >= 3) {
        ovl12_80165b38(arg0);
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x2CD) = 1;
    ovl12_80165b38(arg0);
    ovl12_80165dd4(arg0);
    if (*(u8 *)((u8 *)arg0 + 5) == 9) {
        *(s8 *)((u8 *)arg0 + 0x2BB) = 1;
        idx = func_80033604() & 0xF;
        off = idx * 0x178;
        base = *(u32 *)((u8 *)arg0 + 0x234);
        if (!(*(s32 *)(base + off) & 0x4A)) {
            ovl12_80166980(arg0, idx, 7);
        }
    }
    *(s8 *)((u8 *)arg0 + 0x2BB) = 0x12;
}

void ovl12_801660e0(void *arg0) {
    extern s32 ovl12_80165b38();
    extern s32 ovl12_80166980();

    s32 var_v1;
    u32 var_s0;
    s32 col;

    ovl12_80165b38();
    if (((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) || ((*(u8 *)((s8 *)(arg0) + (5))) == 0x10)) {
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 6;
        var_s0 = 0;
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 7);
        } while (var_s0 < 6U);
        var_s0 = 0;
        col = 0x202020;
        var_v1 = 0;
        do {
            var_s0 += 1;
            (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
            var_v1 += 0x178;
        } while (var_s0 < 0x11U);
    }
}

void ovl12_80166180(void *arg0) {
    extern s32 ovl12_80165b38();
    extern s32 ovl12_80166980();

    u32 i;

    ovl12_80165b38(arg0);
    if ((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) {
        for (i = 0; i < 0x11U; i++) {
            u8 *p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F2F;
        }
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 2;
        ovl12_80166980(arg0, func_80033604() & 7, 9);
        ovl12_80166980(arg0, (func_80033604() & 7) | 8, 0xA);
    }
}

void ovl12_80166210(void *arg0) {
    extern s32 ovl12_80166980();

    u8 temp_v0;

    ((s32 (*)()) (&ovl12_D_80166f68)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) + 1;
    (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
    if (temp_v0 & 1) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}

void ovl12_80166298(void *arg0) {
    extern void ovl12_80165b38();
    extern void ovl12_80166980();

    u32 i;
    s32 off;
    s32 val;

    ovl12_80165b38();
    i = 0;
    val = 0x3F203F;
    off = 0;
    do {
        i += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + off)) + (0x60))) = val;
        off += 0x178;
    } while (i < 0x11U);
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x14;
    (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xC);
    ovl12_80166980(arg0, 1, 0xC);
}

void ovl12_80166330(void) {

}

void ovl12_80166338(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    }
    ovl12_80166370();
}
