/* Merged Pure-C TU: ovl26/ovl26_mod_11 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 f08[0x50];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0x11A];
} Part;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk_19A78;
    u8 pad1[0x19D3C - 0x19A7A];
    void *unk_19D3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xB];
    u8 unk_B;
    u8 padC;
    u8 unk_D;
    u8 padE;
    u8 unk_F;
    u8 pad10[0x11];
    u8 unk_21[4];
} Sub2B4;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x200];
    u8 *f234;
    u8 pad238[0x7C];
    u8 f2B4;
} Work;
typedef struct {
    u8 pad[0x19D3C];
    Work *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    s16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[0x120];
} Part_u5;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[0x5A];
    u16 f5A;
    u8 pad1[0xD4];
    u16 f130;
    u8 pad2[0x46];
} Sub26;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    s16 f68;
    u8 pad2[0x1CA];
    Sub26 *f234;
    u8 pad3[0x25];
    u8 f25D;
    u8 pad4[0x6F];
    u8 f2CD;
} Work26;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 pad50;
    s32 f54;
    u8 pad58[0xD8];
    u16 f130;
    u8 pad132[0x46];
} Part_u11;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x1CC];
    Part_u11 *f234;
    u8 pad238[0x25];
    u8 f25D;
} Work_u11;
typedef struct {
    s32 f0;
    u8 pad4[9];
    u8 fD;
    u8 padE[0x1A];
    s32 f28;
} Obj_ovl26_801670b8;
typedef struct {
    u8 pad[0x1828C];
    Obj_ovl26_801670b8 **f1828C;
} GlobalC76B0_u12;

extern s32 D_800e9028;
extern Entry6 ovl26_D_801673b4[];
extern Obj_ovl26_801670b8 *D_800e13f0[];

extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80040e58();
extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80037780(u32, s32, void *, SVec *);
extern s32 func_800667d4();
extern s32 func_800424ec();
extern s32 func_8004276c();
extern s32 func_80040bb4(s32);
extern void func_8004d3a0(Obj_ovl26_801670b8 *, Obj_ovl26_801670b8 *);
extern void func_8004da40(Obj_ovl26_801670b8 *, void *);

s32 ovl26_80166908(s32 arg0, s32 arg1) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 2;
    (*(s8 *)((s8 *)(arg0) + (5))) = (s8) (arg1 + 2);
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    func_80052bd0(3, 0);
    return func_80052c6c(8, 0xC8, 0);
}

void ovl26_80166960(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 3;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
}

void ovl26_80166978(void *arg0) {
    s32 temp_s1, temp_s2;
    Part *parts, *p;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B8))) != 0) {
        parts = *(Part **)((s8 *)(arg0) + (0x234));
        temp_s1 = *(u16 *)((s8 *)(arg0) + (0x2BA));
        temp_s2 = -temp_s1;
        parts[11].f5C = temp_s2;
        func_80040e58(&parts[11].f58, parts[11].f08);
        p = &parts[12];
        p->f5A = temp_s1;
        temp_s1 *= 2;
        p->f5C = temp_s1;
        func_80040e58(&p->f58, p->f08);
        p = &parts[13];
        p->f5A = temp_s2;
        p->f5C = temp_s1;
        func_80040e58(&p->f58, p->f08);
    }
}

s32 ovl26_80166a04(void *arg0) {
    s16 temp_v1;

    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1F2)));
    if ((temp_v1 <= (*(s16 *)((s8 *)(arg0) + (0x2C4)))) && (temp_v1 >= 0) && ((*(u8 *)((s8 *)(arg0) + (0x2B8))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 7;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return 1;
    }
    return 0;
}

s32 ovl26_80166a44(void *arg0) {
    extern s16 func_80032e74();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;

    Sub2B4 *s2;
    void *s0;
    s32 s3;
    s16 s1;
    s32 a0;

    s2 = (Sub2B4 *)((s8 *)arg0 + 0x2B4);
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s3 = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        s3 = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    s1 = func_80032e74(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x100);
    func_80032e74(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x700);
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return 0;
    }
    if (s3 >= 0x5DD) {
        s2->unk_B = 0x5A;
        return 0;
    }
    if (s2->unk_B != 0) {
        s2->unk_B -= 1;
        return 0;
    }
    a0 = (s1 < 0) ? 1 : 2;
    if (*(u8 *)((u32)a0 + (u32)s2 + 0x21) == 0 && !(D_800c76b0.unk_19A78 & 0x80)) {
        s2->unk_F = a0;
        s2->unk_D = 4;
        *(u8 *)((u32)s2->unk_F + (u32)s2 + 0x21) = 0xF;
        return 1;
    }
    return 0;
}

void ovl26_80166b98(Work *arg0, u8 arg1, u8 arg2) {
    extern S_800c76b0 D_800c76b0;
    extern Work D_800e1130;

    SVec vec;
    Work *pl;
    Work *w;
    s32 ang;
    Part_u5 *part;
    Entry6 *ent;
    u8 flags;
    u32 type;

    ent = &ovl26_D_801673b4[arg2];
    w = (Work *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (w->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    ang = func_80032d14(arg0->f2A, arg0->f32, pl->f2A, pl->f32);
    part = (Part_u5 *)(w->f234 + arg1 * 0x178);
    flags = ent->f0;
    type = flags & 0x7F;
    if (!(flags & 0x80)) {
        vec.x = part->f4E;
        vec.y = part->f52;
        vec.z = part->f56;
        func_80037780((type << 24) | ((ent->f1 + ent->f2) << 16) | ent->f4, ang, &D_800e9028, &vec);
    } else {
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        func_80037780((type << 24) | ((ent->f1 + ent->f2) << 16) | ent->f4, ang, part->f38, &vec);
    }
}

s32 ovl26_80166ccc(s32 arg0, s32 arg1) {
    void *temp_a2;

    temp_a2 = (void *)(arg0 + 0x2B4);
    if (((*(u8 *)((s8 *)(temp_a2) + (0xE))) >> arg1) & 1) {
        (*(u8 *)((s8 *)(temp_a2) + (0xD))) = 0xC2;
        (*(s8 *)((s8 *)(temp_a2) + (0xF))) = arg1;
        (*(u8 *)((s8 *)(temp_a2) + (0xE))) &= ~(1 << arg1);
        return 0;
    }
    return 1;
}

void ovl26_80166d14(void *arg0, s32 arg1, s32 arg2) {
    func_800667d4((*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178) + 0x4C, arg2, 1 << (*(u8 *)((s8 *)(arg0) + (0x1A2))), 0x400);
}

s32 ovl26_80166d64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80032e74();

    s32 temp_v0;
    u16 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) (temp_s1 + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
    temp_v0 = func_80032e74(arg0, arg1, arg2, (s16) arg3) << 0x10;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_s1;
    return temp_v0 >> 0x10;
}

void ovl26_80166db8(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    func_800424ec(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    temp_s1_3 = temp_s0 + 0xD70;
    func_800424ec(temp_s1_2, temp_s0 + 0xD40, temp_s1_3);
    temp_s2 = temp_s0 + 0xEE8;
    func_800424ec(temp_s1_3, temp_s0 + 0xEB8, temp_s2);
    temp_s1_4 = temp_s0 + 0x14C8;
    func_800424ec(temp_s2, temp_s0 + 0x1498, temp_s1_4);
    func_800424ec(temp_s1_4, temp_s0 + 0x1610, temp_s0 + 0x1640);
    temp_s1_5 = temp_s0 + 0x1D98;
    func_800424ec(temp_s2, temp_s0 + 0x1D68, temp_s1_5);
    func_800424ec(temp_s1_5, temp_s0 + 0x1EE0, temp_s0 + 0x1F10);
}

void ovl26_80166ea0(Work26 *arg0, Work26 *arg1, s16 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    Sub26 *base;
    Sub26 *temp_a2;

    temp_a2 = &arg1->f234[arg1->f25D];
    sv1.vx = arg1->f64;
    sv1.vy = ((arg1->f66 + temp_a2->f5A) + temp_a2->f130 + (arg1->f2CD << 0xB)) & 0xFFF;
    sv1.vz = arg1->f68;
    func_80040e58(&sv1, &mat);
    sv2.vx = arg2;
    sv2.vz = 0;
    sv2.vy = 0;
    func_8004276c(&mat, &sv2, &sv1);
    arg0->f28 = arg1->f28 + sv1.vx;
    arg0->f30 = arg1->f30 + sv1.vz;
}

s16 ovl26_80166f84(Work_u11 *arg0, u32 arg1, s16 arg2, s32 *arg3) {
    extern Work_u11 D_800e1130;

    s32 sav_x;
    s32 sav_z;
    s32 sav_y;
    s32 dx;
    s32 dz;
    s16 ret;
    Part_u11 *p;
    Work_u11 *pl;

    sav_x = arg0->f28;
    sav_z = arg0->f30;
    sav_y = arg0->f66;
    p = &arg0->f234[arg1];
    arg0->f28 = p->f4C;
    arg0->f30 = p->f54;
    pl = &D_800e1130;
    if (arg1 >= 9U) {
        p = &arg0->f234[arg0->f25D];
        arg0->f66 += p->f130;
    }
    dx = arg0->f28 - pl->f28;
    dz = arg0->f30 - pl->f30;
    *arg3 = func_80040bb4(dx * dx + dz * dz);
    ret = ovl26_80166d64(arg0, pl->f28, pl->f30, arg2);
    arg0->f28 = sav_x;
    arg0->f30 = sav_z;
    arg0->f66 = sav_y;
    return ret;
}

void ovl26_801670b8(Obj_ovl26_801670b8 *arg0) {
    extern GlobalC76B0_u12 D_800c76b0;

    Obj_ovl26_801670b8 **p;

    func_8004da40(arg0, &arg0->f28);
    arg0->fD = 0xFF;
    for (p = D_800e13f0; p != D_800c76b0.f1828C; p++) {
        Obj_ovl26_801670b8 *e = *p;
        if (arg0 != e && (e->f0 & 1)) {
            func_8004d3a0(e, arg0);
        }
    }
}
