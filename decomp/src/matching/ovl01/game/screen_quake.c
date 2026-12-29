/* Merged Pure-C TU: ovl01/game/ovl01_mod_199 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    s32 f[10];
} Light74fbc;
typedef struct {
    u8 pad0[3];
    u8 f3;
} S_80115420;

extern S_800c76b0 D_800c76b0;
extern Light74fbc D_800c4f80[];
extern s32 D_800e9250;
extern u8 D_801153e0[];
extern u8 D_80115400[];
extern S_80115420 D_80115420;

extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void screen_quake_apply_vi_offset(s32 arg0);

void screen_quake_update(void) {
    if (D_800c76b0.f19A5C & 8) {
        screen_quake_apply_vi_offset(1);
    } else if (D_800c76b0.f19A5C & 4) {
        screen_quake_apply_vi_offset(2);
    }
}

void screen_quake_apply_vi_offset(s32 arg0) {
    u8 idx;
    s32 off;
    s32 dx;
    s32 dy;
    Light74fbc *base;
    Light74fbc *l;

    idx = (D_80115420.f3 + 1) & 0xF;
    D_80115420.f3 = idx;
    off = idx * 2;
    if (arg0 == 1) {
        dx = D_801153e0[off];
        dy = D_801153e0[off + 1];
    } else {
        s32 o2 = off;
        do { dx = D_80115400[o2]; } while (0);
        dy = D_80115400[o2 + 1];
    }
    base = D_800c4f80;
    l = &base[D_800e9250];
    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
}
