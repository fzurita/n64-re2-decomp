/* Merged Pure-C TU: ovl26/ovl26_mod_10 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 pad0[0x19A5C]; s32 f19A5C; u8 pad1[0x2DC]; void *f19D3C; } GlobalC76B0;
typedef struct { u8 pad0[0x28C]; s32 f28C; s32 f290; u8 pad1[0x20]; s8 f2B4; } Obj;
typedef struct {
    u8 pad00[0x4C];
    u8 f4C[0x12C];
} Part;
typedef struct {
    u8 pad00[0x28];
    u8 f28[0x17A];
    u8 f1A2;
    u8 pad1A3[0x4F];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x49];
    u8 f2B9;
    u8 pad2BA[0x13];
    u8 f2CD;
    u8 pad2CE[6];
    u16 f2D4;
} Work;
typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
} GState;
typedef struct { u8 pad0[0x1A5C]; s32 f1A5C; u8 pad1[0x1D3C - 0x1A60]; s32 *f1D3C; } S_df6b0;

extern s32 ovl26_D_801673a8;
extern S_df6b0 D_800df6b0;
extern u16 ovl26_D_801671d0[];

extern s32 func_800341dc();
extern s32 func_80033024(void *, void *, s32);
extern s32 func_80033144(Work *, Work *);
extern s32 func_80059e00(u8, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80080e00(Work *, u8, s32);
extern void ovl26_80166908(Work *, u8);
extern void ovl26_80166960(Work *);

void ovl26_801664ec(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);

    switch (*(u8 *)((u8 *)arg0 + 0x2CF)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 0x2CF) = 1;
        func_800341dc(temp_s0, 0x6F3F3F00);
        *(s8 *)((u8 *)arg0 + 0x207) = 0x5A;
    case 1:
        *(u16 *)((u8 *)temp_s0 + 4) += 8;
        *(u16 *)((u8 *)temp_s0 + 6) += 8;
        if (--(*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            *(u8 *)((u8 *)arg0 + 0x2CF) = 2;
        }
        break;
    case 2:
        break;
    }
}

void ovl26_80166584(void *arg0) {
    ((s32 (*)(void *, void *)) (&ovl26_D_801673a8)[(*(u8 *)((s8 *)(arg0) + (0x2C6)))])(arg0, (unsigned char *)(arg0) + 0x2B4);
}

void ovl26_801665b8(void) {

}

void ovl26_801665c0(s32 arg0, void *arg1) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (0x13))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (4))) = 1;
        temp_v0 = (*(u16 *)((s8 *)(arg1) + (6))) + (*(u8 *)((s8 *)(arg1) + (0x14)));
        (*(u16 *)((s8 *)(arg1) + (6))) = temp_v0;
        if ((s16) temp_v0 >= 0x100) {
            (*(u8 *)((s8 *)(arg1) + (0x13))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (6))) = 0x100U;
        }
    }
}

void ovl26_80166604(s32 arg0, void *arg1) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (0x13))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (4))) = 1;
        temp_v0 = (*(u16 *)((s8 *)(arg1) + (6))) - (*(u8 *)((s8 *)(arg1) + (0x14)));
        (*(u16 *)((s8 *)(arg1) + (6))) = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            (*(u8 *)((s8 *)(arg1) + (0x13))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (6))) = 0U;
            (*(s8 *)((s8 *)(arg1) + (4))) = 0;
        }
    }
}

void *ovl26_80166644(Obj *arg0) {
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;

    void *ret = &D_800e1130;
    s32 masked;
    s32 v28C = arg0->f28C;
    s32 v290 = arg0->f290;
    arg0->f2B4 = 0;
    masked = v290 & 0x3FFFFFFF;
    if ((D_800c76b0.f19A5C & 0x10000000) && (v28C >= 0x1771 || masked >= 0x1771) &&
        ((v290 & 0xC0000000) == 0x40000000) && (masked < v28C)) {
        ret = D_800c76b0.f19D3C;
        arg0->f2B4 = 1;
    }
    return ret;
}

s32 ovl26_801666c8(Work *arg0, Work *arg1, s32 arg2, s32 arg3) {
    extern GState D_800c76b0;
    extern Work D_800e1130;

    s32 var_v1;
    u32 flag;
    u32 flag2;

    flag = arg0->f2D4 >> 15;
    flag2 = flag;
    if (func_80033024(arg1->f28, arg0->f234[arg2].f4C, arg3) != 0 && !(arg1->f26F & 0x80) && arg0->f1A2 == arg1->f1A2) {
    if (arg1->f1F2 >= 0) {
        if (arg1 == &D_800e1130) {
            var_v1 = func_80059e00(arg0->f2B9, flag);
        } else {
            var_v1 = func_80080e00(arg0, arg0->f2B9, flag2);
        }
        switch (var_v1) {
        case 1:
            D_800c76b0.f19A78 |= 0x20;
        case 0:
            ovl26_80166908(arg1, arg0->f2CD ^ func_80033144(arg0, arg1));
            break;
        case 2:
            ovl26_80166960(arg1);
            break;
        default:
            break;
        }
    }
    func_80077d18(1, arg0);
    return 1;
    }
    return 0;
}

s32 ovl26_80166838(s32 arg0) {
    extern s32 D_800e1130;

    u16 *p0;
    u32 i;
    p0 = ovl26_D_801671d0;
    for (i = 0; i < 4; i++) {
        if (ovl26_801666c8(arg0, &D_800e1130, *p0, *(s16 *)(p0 + 1)) != 0) {
            return 1;
        }
        if ((D_800df6b0.f1A5C & 0x10000000) && (ovl26_801666c8(arg0, D_800df6b0.f1D3C, *p0, *(s16 *)(p0 + 1)) != 0)) {
            return 1;
        }
        p0 += 2;
    }
    return 0;
}
