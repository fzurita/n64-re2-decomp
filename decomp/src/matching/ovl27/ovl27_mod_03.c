/* Merged Pure-C TU: ovl27/ovl27_mod_03 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 f0;
    u8 f1;
    u16 pad2;
    u16 f4;
} Entry6;
typedef struct {
    u8 pad[0x38];
    u8 f38;
    u8 pad2[0x13F];
} Elem178;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Elem178 *f234;
} Obj_ovl27_80163bb8;

extern Entry6 ovl27_D_80163e1c[];
extern s32 ovl27_D_80163e68;
extern s32 ovl27_D_80163ed4;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036694();

void ovl27_80163b24(void *arg0, s8 arg1) {
    if (!(arg1 & 0x40)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((arg1 & 0xF) << 0x10) + 0x02000000);
}

void ovl27_80163b50(void *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_t0;
    s32 var_v1;
    u32 var_t1;
    void *temp_a3;

    for (var_t1 = 0; var_t1 < 3U; var_t1++) {
        temp_a3 = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_t1 * 0x178;
        temp_v0 = (*(s32 *)((s8 *)(temp_a3) + (0x60)));
        var_a2 = temp_v0 & 0xFF;
        if (var_a2 != 0) {
            var_a2 -= 1;
        }
        var_a1 = temp_v0 & 0xFF00;
        if (var_a1 != 0) {
            var_a1 -= 0x100;
        }
        var_v1 = temp_v0 & 0xFF0000;
        if (var_v1 & 0xFF0000) {
            var_v1 += 0xFFFF0000;
        }
        (*(s32 *)((s8 *)(temp_a3) + (0x60))) = (s32) (var_v1 | var_a1 | var_a2);
    }
}

void ovl27_80163bb8(Obj_ovl27_80163bb8 *arg0, u8 arg1, u8 arg2) {
    SVECTOR vec;
    Entry6 *e = &ovl27_D_80163e1c[arg2];
    s32 rot = arg0->f66;
    void *ptr = &arg0->f234[arg1].f38;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    func_80037780((e->f0 << 24) | (e->f1 << 16) | e->f4, rot, ptr, &vec);
}

s32 ovl27_80163c44(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl27_D_80163ed4, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl27_D_80163e68, arg1));
}

void ovl27_80163c90(s32 *arg0) {
    s32 *temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        func_80036290(arg0, temp_s0, &ovl27_D_80163e68);
        func_80036290(arg0, temp_s0, &ovl27_D_80163ed4);
        func_80036694(arg0);
    }
}
