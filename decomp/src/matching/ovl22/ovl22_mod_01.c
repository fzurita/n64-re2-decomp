/* Merged Pure-C TU: ovl22/ovl22_mod_01 (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x178 - 0x58];
} Part178;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B5];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part178 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x28];
    s16 f2B8;
    s16 f2BA;
} Work;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } Work_u6;
typedef struct { u8 pad[4]; u32 f4; u8 pad2[0x248]; s32 f250; } D_Struct;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
} Work_u8;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[0x4E];
    s16 f4E;
    u8 pad50[6];
    s16 f56;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[6];
    u16 unk_6;
    s32 unk_8;
} Entry12;
typedef struct {
    u8 pad[0x18264];
    s32 f18264;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x26E];
    u8 f26E;
    u8 pad26F[0x4D];
    void (*f2BC)(void *);
    u8 pad2C0[4];
    u8 f2C4;
} Obj_ovl22_801626f0;
typedef struct {
    u8 pad[8];
    u16 f8;
    u16 fA;
} Item29;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} Rect;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x148];
    Rect *f1B0;
} Obj_ovl22_80162b88;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x23];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    s16 f34;
    u8 pad36[2];
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4C];
    void (*f2BC)(void *);
    u16 f2C0;
    s16 f2C2;
    u8 pad2C4[2];
    u8 f2C6;
    u8 f2C7;
    u8 f2C8;
    u8 f2C9;
} Work_u17;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
} GlobalC76B0_u17;

extern s32 ovl22_D_80166458;
extern s32 ovl22_D_80166528;
extern s32 ovl22_D_801665f8;
extern s32 ovl22_D_80166638;
extern s32 ovl22_D_80166678;
extern s32 D_800e1158;
extern s32 D_800e1134;
extern Entry12 ovl22_D_80166220[];
extern s32 ovl22_D_80166900;
extern u8 ovl22_D_80166903;
extern s32 ovl22_D_80166904;
extern s32 ovl22_D_801666b0;
extern Item29 ovl22_D_80166704[];
extern Item29 *ovl22_D_80166908;
extern void (*ovl22_D_8016682c[])(void *, s32, s32);

extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036734();
extern s32 func_80059e00();
extern s32 func_80033604(void);
extern s32 func_80033144();
extern void func_80032ef4(void *, s16, s32);
extern s32 func_80037780();
extern void func_80033648(void *);
extern void func_8004db5c(void *);
extern void func_8004dcb8(void *, s32);
extern void func_800653d0(void *, void *, s32, s32);
void ovl22_80162568(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void ovl22_801626f0(Obj_ovl22_801626f0 *arg0);
void ovl22_80162910(void *arg0);
void ovl22_801629bc(void *arg0);

s32 ovl22_80161cf0(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166678, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166638, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_801665f8, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166528, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166458, arg1)))));
}

void ovl22_80161d84(s32 arg0) {
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166458);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166528);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_801665f8);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166638);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166678);
    func_80036734(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))));
}

s32 ovl22_80161e10(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    extern s32 func_80040bb4();

    s32 *p58 = &D_800e1158;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = (void *)((arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))));
    temp_v0 = p58[0] - (*(s32 *)((s8 *)(temp_s0) + (0x4C)));
    temp_v0_2 = p58[2] - (*(s32 *)((s8 *)(temp_s0) + (0x54)));
    temp_v0_3 = func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
    (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x4E)));
    (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x56)));
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
    if (temp_v1 >= (u32) (arg2 & 0xFFFF)) {
        if (((u32) (arg3 & 0xFFFF) >= temp_v1) && ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0)) {
            if (arg4 >= (u32) temp_v0_3) {
                (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 1;
                return 1;
            }
            goto block_5;
        }
        return 0;
    }
block_5:
    return 0;
}

s32 ovl22_80161f0c(Work *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern s32 func_80040bb4(s32);
    extern Work D_800e1130;

    Part178 *part = (Part178 *)((u32)(arg1 * 0x178) + (u32)(arg0->f234));
    Work *pl = &D_800e1130;
    s16 ox = arg0->f2B8;
    s16 oz = arg0->f2BA;
    s32 dx1, dz1, dx2, dz2;
    u32 d, d1;
    s32 a1, a2, tmp;
    s32 ang;

    arg0->f2B8 = part->f4C;
    arg0->f2BA = part->f54;
    if (arg0->f1E9 >= arg2 && arg0->f1E9 <= arg3) {
        dx1 = arg0->f28 - part->f4C;
        dz1 = arg0->f30 - part->f54;
        d1 = func_80040bb4(dx1 * dx1 + dz1 * dz1);
        dx2 = arg0->f28 - ox;
        dz2 = arg0->f30 - oz;
        { s32 d2 = func_80040bb4(dx2 * dx2 + dz2 * dz2); s32 a5 = arg5 + 0x1F4; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (arg0->f1F4 == 0 && arg0->f28C < d) {
            a1 = func_80032d14(arg0->f28, arg0->f30, ox, oz);
            a2 = func_80032d14(arg0->f28, arg0->f30, part->f4C, part->f54);
            if (a2 < a1) {
                tmp = a1;
                a1 = a2;
                a2 = tmp;
            }
            a2 = (a2 - a1) & 0xFFF;
            if (a2 >= 0x800) {
                a1 = (a2 + a1) - 0x1000;
                a2 = 0x1000 - a2;
            }
            a1 -= arg4;
            a2 += arg4 * 2;
            ang = (func_80032d14(arg0->f28, arg0->f30, pl->f28, pl->f30) - a1) & 0xFFF;
            if (ang > 0 && ang < a2) {
                arg0->f1F4 = 1;
                return 1;
            }
        }
    }
    return 0;
}

void ovl22_80162114(void *arg0) {
    if (func_80059e00(arg0, 0) & 2) {
        D_800e1134 = 0x03000000;
    }
}

u32 ovl22_80162144(s32 arg0, u32 *arg1, u32 *arg2) {
    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (func_80033604() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

s16 ovl22_801621c4(Work_u6 *arg0) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern Work_u6 D_800e1130;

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

void ovl22_80162228(s32 arg0) {
    extern D_Struct D_800e1130;

    s32 temp_v0;
    D_Struct *p = &D_800e1130;
    p->f4 = 0x02000000;
    temp_v0 = func_80033144(p, arg0);
    p->f250 = arg0;
    (*(u8 *)((s8 *)(p) + (5))) += temp_v0;
}

void ovl22_8016227c(Work_u8 *arg0, SVec *arg1, s32 arg2) {
    extern s16 func_80032d14(s32, s32, s32, s32);
    extern Work_u8 D_800e1130;

    Work_u8 *pl = &D_800e1130;
    s32 x = arg1->x;
    s32 z = arg1->z;
    Part *part;

    pl->f4 = 0x05000000;
    part = (Part *)(arg0->f234 + arg2 * 0x178);
    if (((func_80032d14(x, z, pl->f34, pl->f38) - pl->f66 + 0x400) & 0xFFF) < 0x800) {
        func_80032ef4(pl, arg0->f66, 0x200);
        arg1->x = pl->f2A + (part->f4E - arg1->x);
        arg1->z = pl->f32 + (part->f56 - arg1->z);
        *((u8 *)pl + 5) += 1;
    } else {
        func_80032ef4(pl, arg0->f66 - 0x800, 0x200);
        arg1->x = pl->f2A - (part->f4E - arg1->x);
        arg1->z = pl->f32 - (part->f56 - arg1->z);
    }
    pl->f250 = arg0;
    pl->f224 = arg0->f224;
    pl->f228 = arg0->f228;
}

void ovl22_801623c8(void *arg0) {
    s32 v0;

    v0 = *(u8 *)((s8 *)arg0 + 0x2C5);
    *(s8 *)((s8 *)arg0 + 0x2C4) = 0;
    switch (v0) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 5:
    case 6:
        ovl22_80162568(arg0, 1, 0, 6, 0x1600, 3);
        break;
    case 7:
        ovl22_80162568(arg0, 4, 0, 6, 0x1500, 3);
        ovl22_80162568(arg0, 2, 0, 6, 0x1400, 2);
        break;
    case 8:
        ovl22_80162568(arg0, 4, 0, 6, 0x1500, 3);
        ovl22_80162568(arg0, 4, 0, 6, 0x1400, 2);
        break;
    case 9:
        ovl22_80162568(arg0, 5, 5, 4, 0x1000, 3);
        break;
    case 10:
        ovl22_80162910(arg0);
        break;
    case 11:
        ovl22_80162568(arg0, 5, 4, 9, 0x1500, 3);
        break;
    case 12:
        break;
    case 13:
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 14:
        ovl22_801629bc(arg0);
        break;
    case 16:
        ovl22_80162568(arg0, 5, 5, 4, 0x1600, 3);
        break;
    case 15:
    case 18:
        ovl22_801626f0(arg0);
        break;
    case 17:
    case 19:
        break;
    }
}

void ovl22_80162568(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 D_800e1130;

    s32 pad[2];
    u8 *s5;
    s32 s2;
    u32 s1;
    Entry12 *a3;

    s2 = 0;
    s5 = *(u8 **)((s8 *)arg0 + 0x234);
    s1 = 0x24;
    if (arg5 & 2) {
        if (func_80033144(arg0, &D_800e1130) & 0xFF) {
            s2 = 0x12;
        }
        s1 = 0x12;
    }
    if (arg5 & 1) {
        s1 = 6;
        s2 += ((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) * 6;
    }
    while (arg1-- != 0) {
        a3 = &ovl22_D_80166220[s2 + ((u32)(func_80033604() & 0xFF) % s1)];
        func_80037780(
            (arg2 << 0x18) | (arg3 << 0x10) | arg4,
            (s16)(*(u16 *)((s8 *)arg0 + 0x66) + a3->unk_6),
            s5 + a3->unk_8 * 0x178 + 0x38,
            a3);
    }
}

void ovl22_801626f0(Obj_ovl22_801626f0 *arg0) {
    extern GlobalC76B0 D_800c76b0;

    switch (arg0->f2C4) {
    case 0:
        ovl22_D_80166900 = arg0->f26E;
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        arg0->f2BC = (void (*)(void *))ovl22_801626f0;
        arg0->f2C4++;
        return;
    case 4:
    case 7:
    case 10:
        ovl22_D_80166904 = arg0->f26E;
        arg0->f26E = ovl22_D_80166903;
        if (D_800c76b0.f18264 & 0x40) {
            ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        }
        arg0->f26E = ((u8 *)&ovl22_D_80166904)[3];
        if (arg0->f2C4 == 10) {
            arg0->f2BC = NULL;
        }
    default:
        arg0->f2C4++;
        return;
    }
}

void ovl22_80162824(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 *arg5) {
    s32 temp_s6;

    temp_s6 = *(s32 *)((s8 *)arg0 + 0x234);
    while (arg1-- != 0) {
        s32 temp_s0 = temp_s6 + (*(s32 *)(arg5 + 8) * 0x178) + 0x38;
        s32 v = (arg2 << 0x18) | (arg3 << 0x10) | (arg4 + ((func_80033604() & 0xFF) * 2));
        func_80037780(v, (s16)(*(u16 *)((s8 *)arg0 + 0x66) + *(u16 *)(arg5 + 6)), temp_s0, arg5);
        arg5 += 0xC;
    }
}

void ovl22_80162910(void *arg0) {
    s32 temp_a0;
    s32 *temp_a3;
    s32 *var_s1;
    s32 temp_s4;
    s32 temp_v0;
    u32 var_s2;
    s32 mask;
    void *var_s0;

    var_s1 = &ovl22_D_801666b0;
    var_s2 = 0;
    mask = 0x05040000;
    var_s0 = (s32 *)((unsigned char *)&ovl22_D_801666b0 + 6);
    temp_s4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    do {
        temp_v0 = (*(s32 *)((s8 *)(var_s0) + (2)));
        temp_a0 = (*(s16 *)(var_s0));
        var_s0 += 0xC;
        temp_a3 = var_s1;
        var_s1 += 3;
        var_s2 += 1;
        func_80037780(temp_a0 | mask, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s4 + (temp_v0 * 0x178) + 0x38, temp_a3);
    } while (var_s2 < 7U);
}

void ovl22_801629bc(void *arg0) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        ovl22_D_80166908 = ovl22_D_80166704;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = ovl22_801629bc;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(ovl22_D_80166908->fA & 2)) {
            temp_s0 = temp_s3 + (ovl22_D_80166908->f8 * 0x178) + 0x38;
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, ovl22_D_80166908);
        }
    } while ((ovl22_D_80166908++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void ovl22_80162ac8(void *arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern s32 func_80032d14();

    s16 var_s1;
    s32 temp_a0_2;
    u16 temp_a0;
    u16 temp_a1;
    u16 var_v1;
    s32 s;

    var_s1 = arg3;
    temp_a0 = (func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), arg1, arg2) + 0x800) & 0xFFF;
    s = arg3;
    var_v1 = temp_a0;
    if (s & 0x8000) {
        var_s1 = -s;
        var_v1 = (temp_a0 + 0x800) & 0xFFF;
    }
    temp_a1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a0_2 = (u16)(var_s1 + (var_v1 - temp_a1)) & 0xFFF;
    if (temp_a0_2 < (var_s1 * 2)) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) = var_v1;
    } else {
        u16 v = temp_a1 - var_s1;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = v;
        if ((u32) temp_a0_2 <= 0x800U) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = v + (var_s1 << 1);
        }
    }
}

s32 ovl22_80162b88(Obj_ovl22_80162b88 *arg0) {
    extern s32 func_80032d14(s32, s32, s32, s32);

    Rect *r = arg0->f1B0;
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (func_80032d14(arg0->f2A, arg0->f32, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - arg0->f66) & 0xFFF;
    { s16 s = (d >= 0x801) ? (d | 0xF000) : d;
    if (s > 0) return -1;
    return 1; }
}

void ovl22_80162c1c(Work_u17 *arg0) {
    extern s32 func_80040bb4(s32);
    extern GlobalC76B0_u17 D_800c76b0;

    s32 dx;
    s32 dz;

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl22_D_8016682c[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        if (arg0->f2C6 != 0) {
            arg0->f2C6--;
        }
        if (arg0->f2C7 != 0) {
            arg0->f2C7--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2C9 != 0) {
            arg0->f2C9--;
        }
        if (arg0->f2BC != NULL) {
            arg0->f2BC(arg0);
        }
        if (!(arg0->f2C0 & 0x80)) {
            func_80033648(arg0);
        }
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
        dx = arg0->f28 - arg0->f34;
        dz = arg0->f30 - arg0->f38;
        arg0->f2C2 = func_80040bb4(dx * dx + dz * dz);
    }
}
