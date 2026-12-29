/* Merged Pure-C TU: ovl16/ovl16_mod_05 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} SVECTOR;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } Work;

extern s32 ovl16_D_8016752c;
extern s32 D_800e9028;
extern Work D_800e1130;

extern s32 func_80036be4();
extern f32 func_80077d18();
extern s32 ovl16_801667a8();
extern s32 func_80037780();
extern s32 func_8004276c();
extern s32 func_80032d14(s32, s32, s32, s32);

void ovl16_80166cd4(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        ovl16_801667a8(arg0);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void ovl16_80166d84(void *arg0) {
    ((s32 (*)()) (&ovl16_D_8016752c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl16_80166db8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    void *temp_s0;

    temp_s0 = (s8 *)(*(s32 *)((s8 *)arg0 + 0x234)) + (arg5 * 0x178);
    func_8004276c((s8 *)temp_s0 + 0x38, arg6, &sv);
    sv.vx += *(u16 *)((s8 *)temp_s0 + 0x4E);
    sv.vy += *(u16 *)((s8 *)temp_s0 + 0x52);
    sv.vz += *(u16 *)((s8 *)temp_s0 + 0x56);
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16)arg4, &D_800e9028, &sv);
}

void ovl16_80166e8c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 ovl16_80166ee0(Work *arg0) {
    s16 d;
    s16 r;
    d = (func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z) - arg0->rot_y) & 0xFFF;
    r = d;
    if (d > 0x800) {
        r = d | 0xF000;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return t;
    }
}
