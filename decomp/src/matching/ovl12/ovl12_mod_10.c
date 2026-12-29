/* Merged Pure-C TU: ovl12/ovl12_mod_10 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
} Sub208;
typedef struct {
    u8 pad0[9];
    u8 f9;
} Sub2B4;
typedef struct {
    u8 pad0[0x207];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0xA8];
    Sub2B4 sub;
} Obj_ovl12_80166370;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2];
    s16 f02;
    u8 pad4[0x2];
    u8 f06;
    u8 pad7[0x8];
    u8 f0F;
} SubWork;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part;
typedef struct Work {
    u32 f00;
    u8 pad04[0x2];
    s16 f06;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    u8 pad1E2[0x10];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x2FC];
    Work *f19D3C;
} GState;

extern u8 ovl12_D_80166f78[];

extern void func_800341dc(Sub208 *, s32);
extern s32 func_8003331c();
extern s32 func_80089d54();
extern s32 func_800347b0();
extern s32 func_80032fac();
extern s32 func_80033024(void *, void *, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_80080e00(Work *, s32, s32);
extern void ovl12_80166ac8(s32, s32);
extern void ovl12_80166b1c(s32);

void ovl12_80166370(Obj_ovl12_80166370 *arg0) {
    extern s32 D_800c76b0;

    Sub2B4 *sub = &arg0->sub;
    Sub208 *s0 = arg0->f208;

    switch (sub->f9) {
    case 0:
        sub->f9 = 1;
        func_800341dc(s0, D_800c76b0);
        arg0->f207 = 0x5A;
    case 1:
        s0->f4 += 8;
        s0->f6 += 8;
        if (--arg0->f207 == 0) {
            sub->f9 = 2;
        }
        break;
    case 2:
        break;
    }
}

void ovl12_80166414(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        return;
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        func_8003331c(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 ovl12_801664d8(s32 arg0) {
    s32 temp_v0;

    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    func_800347b0(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 3;
    temp_v0 = func_800347b0(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    return temp_v0;
}

void ovl12_80166528(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void ovl12_8016655c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void ovl12_80166590(void *arg0, s16 arg1) {
    u8 temp_v1;

    temp_v1 = ovl12_D_80166f78[arg1 != 0 ? (arg1 > 0) * 2 : 1];
    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != temp_v1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = temp_v1;
        if ((u8)(*(u8 *)((s8 *)(arg0) + (0x1EA))) < 7U) {
            (*(u8 *)((s8 *)(arg0) + (0x1EA))) = 0xFU;
        }
    }
}

s32 ovl12_801665e8(void *arg0) {
    extern s32 func_80033144();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;

    u8 *s2;
    void *s0;
    s32 dist;

    s2 = (u8 *)arg0 + 0x2B4;
    if (s2[0xF] != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return -2;
    }
    if (s2[0xF] != 0) {
        dist = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        dist = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (*(u8 *)((s8 *)s0 + 0x1A2) != *(u8 *)((s8 *)arg0 + 0x1A2)) {
        return 0;
    }
    if (func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) != 0) {
        return -1;
    }
    if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
        return -4;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0x15) {
        if ((func_80033144(arg0, s0) & 0xFF) == 0) {
            return 1;
        }
        if (*(s16 *)(s2 + 2) < 0x258) {
            return -2;
        }
    }
    return 1;
}

u8 ovl12_801666f8(Work *arg0, s32 arg1) {
    extern u8 func_80033144(Work *, Work *);
    extern GState D_800c76b0;
    extern Work D_800e1130;

    Part *part;
    SubWork *sub = &arg0->sub;
    Work *target;
    s32 dist;
    s32 res;

    part = arg0->f234;
    part += 4;

    if (arg1 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dist = 0x2BC;
    if (target->f1F2 >= 0x15) {
        dist = 0x3E8;
    }
    if (sub->f06 == 0) {
        if (!(target->f26F & 0x80) &&
            func_80033024(&target->f28, &part->f4C, dist) != 0 &&
            (arg0->f25E - 0x708) < arg0->f2C &&
            target->f1A2 == arg0->f1A2) {
            sub->f02 = 0;
            if (arg1 == 0) {
                res = func_80059e00(0x14, 0);
            } else {
                res = func_80080e00(arg0, 0x14, 0);
            }
            if (res == 2 && !func_80033144(arg0, target) && sub->f0F == 0 && target->f08 != 0xF) {
                sub->f06 = res;
                arg0->f1E0 = 0;
                target->f26F = 0xFF;
                target->f00 |= 0xA;
                target->f66 = arg0->f66 + 0x800;
                D_800c76b0.f19A3C &= ~0x04000000;
                arg0->f26F |= 0x80;
            } else {
                arg0->f06 = 0x300;
                sub->f06 = 1;
                if (target->f1F2 >= 0) {
                    ovl12_80166ac8(arg1, func_80033144(arg0, target));
                } else {
                    ovl12_80166b1c(arg1);
                    arg0->f00 |= 2;
                }
            }
        }
    }
    return sub->f06;
}
