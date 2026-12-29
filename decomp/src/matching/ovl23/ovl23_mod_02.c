/* Merged Pure-C TU: ovl23/ovl23_mod_02 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x206];
    u8 f26E;
} Work;
typedef struct {
    u8 pad00[6];
    s16 f06;
    s32 f08;
} Entry12;
typedef struct {
    u8 pad[0x18264];
    u32 f18264;
} S_800c76b0;
typedef struct {
    u8 pad[4];
    s32 unk4;
    u8 pad2[0x248];
    s32 unk250;
} Global1130;
typedef struct { u8 pad[8]; u16 f8; u16 fA; } Unk12;
typedef struct {
    u8 pad[6];
    s16 f6;
    s32 f8;
} Entry;
typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    s16 pad13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Elem178;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Elem178 *f234;
} Obj_ovl23_80162f84;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u11;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1AC];
    u8 f1E0;
} Obj_ovl23_80163154;
typedef struct {
    u8 pad0[0x1827C];
    u8 *f1827C;
    u8 pad1[0x18538 - 0x18280];
    u8 f18538;
    u8 pad2[0x215FC - 0x18539];
    s16 f215FC;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0x18264];
    u32 f18264;
    u8 pad18268[0x17F4];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x46];
    s16 f19AAA;
    u8 pad19AAC[0x6];
    s16 f19AB2;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x142];
    u16 f19C2A;
} GState;
typedef struct Work_u13 {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x2];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4];
    s16 f274;
    s16 f276;
    u8 pad278[0x40];
    u16 f2B8;
    u8 pad2BA[0x2];
    void (*f2BC)(struct Work_u13 *);
    void (*f2C0)(struct Work_u13 *);
    u8 pad2C4[0x2];
    s8 f2C6;
    u8 pad2C7[0x9];
    u16 f2D0;
    u8 f2D2;
} Work_u13;
typedef struct {
    u8 pad0[0x18304];
    void *f18304;
    u8 pad18308[0x1734];
    u32 f19A3C;
} S_800c76b0_u14;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    u8 f28[0x104];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0xAC];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x55];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[2];
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    u8 pad278[0xC];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x2C];
    s16 f2B8;
    s8 f2BA;
    u8 pad2BB[1];
    s32 f2BC;
    s32 f2C0;
    s8 f2C4;
    s8 f2C5;
    s8 f2C6;
    u8 pad2C7[9];
    s16 f2D0;
    s8 f2D2;
} Work_u14;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x258];
    s16 f260;
    s16 f262;
    u8 pad264[0x12];
    s16 f276;
    u8 pad278[0x14];
    u32 f28C;
    u8 pad290[0x36];
    s8 f2C6;
    s8 f2C7;
    u8 pad2C8[8];
    u16 f2D0;
} Work_u19;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
} GState_u19;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u21;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x44];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x102];
    u16 f19BB6;
    u8 pad19BB8[0xBA];
    s16 f19C72;
} GState_u21;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
    u8 pad2C7[0x9];
    s16 f2D0;
} Work_u21;

extern Entry12 ovl23_D_80166130[];
extern s32 ovl23_D_80166654;
extern u8 ovl23_D_80166657;
extern s32 ovl23_D_80166658;
extern Unk12 ovl23_D_8016640c[];
extern Unk12 *ovl23_D_8016665c;
extern Entry ovl23_D_8016652c[];
extern s32 D_800e1158;
extern void (*ovl23_D_801665d4[])(Work_u13 *, s32, s32);
extern u16 ovl23_D_8016612c;
extern u16 ovl23_D_8016612e;
extern s32 ovl23_D_801665e4;
extern s32 ovl23_D_80166608;
extern SVECTOR_u21 ovl23_D_80166004;

extern s32 func_80033604(void);
extern void ovl23_801628f0(Work *, s32, s32, s32, s32, s32, Entry12 *);
extern void ovl23_801629c4(Work *, s32, s32, s32, s32, s32, Entry12 *);
extern void func_80032ef4();
extern s32 func_80037780();
extern s32 func_800385a4();
extern void func_80040e58(SVECTOR_u11 *, MATRIX *);
extern void func_8004276c(MATRIX *, void *, SVECTOR_u11 *);
extern void func_80033648(Work_u13 *);
extern void func_8004db5c(Work_u13 *);
extern void func_8004dcb8(Work_u13 *, s32);
extern void func_800653d0(Work_u13 *, void *, s32, s32);
extern s32 func_8008cce4(s32);
extern void ovl23_801626c4(Work_u13 *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void ovl23_80165758(void);
extern s32 func_80036c44();
extern void func_80036a30(void *, VECTOR *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work_u21 *);
extern s32 ovl23_801622f4(Work_u21 *, s32, s32, s32, s32, s32);
extern void ovl23_80162694(s32);

void ovl23_80162a18(Work *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern u8 func_80033144(Work *, void *);
    extern s32 D_800e1130;

    s32 base;
    u32 n;
    Entry12 *e;

    base = 0;
    n = 36;
    if (arg5 & 2) {
        if (func_80033144(arg0, &D_800e1130)) {
            base = 18;
        }
        n = 18;
    }
    if (arg5 & 1) {
        n = 6;
        base += (u8)(arg0->f26E % 3) * 6;
    }
    while (arg1--) {
        e = &ovl23_D_80166130[base + (u32)(func_80033604() & 0xFF) % n];
        if (arg5 & 4) {
            ovl23_801629c4(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        } else {
            ovl23_801628f0(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        }
    }
}

void ovl23_80162bc4(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C4)));
    switch (temp_v1) {
    case 0:
        ovl23_D_80166654 = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        ovl23_80162a18(arg0, 1, 0, 6, 0x2000, 3);
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = ovl23_80162bc4;
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    case 4:
    case 7:
    case 10:
        ovl23_D_80166658 = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = ovl23_D_80166657;
        if (D_800c76b0.f18264 & 0x40) {
            ovl23_80162a18(arg0, 1, 0, 6, 0x1800, 3);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = (*(u8 *)((s8 *)(&ovl23_D_80166658) + (3)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0xA) {
            (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
        }
    default:
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    }
}

void ovl23_80162cf8(s32 arg0) {
    extern s32 func_80033144();
    extern Global1130 D_800e1130;

    Global1130 *p = &D_800e1130;
    p->unk250 = arg0;
    p->unk4 = 0x02000000;
    ((u8 *)p)[5] += func_80033144(arg0, p);
}

void ovl23_80162d3c(void *arg0) {
    extern s32 func_80033144();
    extern u8 D_800e1130[];

    u8 *pl;

    pl = D_800e1130;
    (*(s32 *)(pl + 4)) = 0x05010000;
    if (func_80033144(arg0, pl) & 0xFF) {
        func_80032ef4(pl, (*(s16 *)((s8 *)(arg0) + (0x66))), 0x200);
        (*(u8 *)(pl + 5))++;
    } else {
        func_80032ef4(pl, (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x66))) - 0x800), 0x200);
    }
    (*(void **)(pl + 0x250)) = arg0;
    (*(s32 *)(pl + 0x224)) = (*(s32 *)((s8 *)(arg0) + (0x224)));
    (*(s32 *)(pl + 0x228)) = (*(s32 *)((s8 *)(arg0) + (0x228)));
}

void ovl23_80162dd0(void *arg0) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        ovl23_D_8016665c = ovl23_D_8016640c;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = ovl23_80162dd0;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(ovl23_D_8016665c->fA & 2)) {
            temp_s0 = temp_s3 + (ovl23_D_8016665c->f8 * 0x178) + 0x38;
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x1400) | 0x06000000, 0, temp_s0, ovl23_D_8016665c);
        }
    } while ((ovl23_D_8016665c++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x15) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void ovl23_80162edc(void *arg0) {
    u32 i;
    s32 base = (*(s32 *)((s8 *)(arg0) + (0x234)));

    for (i = 0; i < 14; i++) {
        func_800385a4(
            ovl23_D_8016652c[i].f6 | 0x05030000,
            ((*(s16 *)((s8 *)(arg0) + (0x66))) << 0x10) | (i + 0x90),
            base + (ovl23_D_8016652c[i].f8 * 0x178) + 0x38,
            &ovl23_D_8016652c[i]
        );
    }
}

void ovl23_80162f84(Obj_ovl23_80162f84 *arg0, s32 arg1) {
    Elem178 *p = &arg0->f234[arg1];
    u16 rot;

    p->f0 |= 0x4A;
    rot = arg0->f66;
    p->f138 = 0x8000;
    p->f134 = 0;
    p->f132 = -10;
    p->f136 = 0;
    p->f13C = 0;
    p->f60 = 0x202038;
    p->f130 = rot + 0x800;
}

void ovl23_80162fe4(void) {
    extern s16 D_800f9e40[];

    u32 i;
    for (i = 0; i < 30; i++) {
        D_800f9e40[i] *= 6;
    }
}

void ovl23_8016301c(void) {
    extern u16 D_800f9e40[];

    u32 i;
    for (i = 0; i < 30; i++) {
        D_800f9e40[i] = (s16)D_800f9e40[i] / 6;
    }
}

void ovl23_80163068(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *temp_v1;

    temp_v1 = (arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234)));
    (*(s32 *)((s8 *)(temp_v1) + (0x60))) = (s32) (((*(s32 *)((s8 *)(temp_v1) + (0x60))) & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2));
}

void ovl23_801630b0(void *arg0, s32 arg1) {
    extern s32 func_80032d14();
    extern void func_800837d0();
    extern u8 D_800e1130[];

    SVECTOR sv;
    u8 *pl;
    s16 z;
    s16 az;

    pl = D_800e1130;
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    func_800837d0((*(s16 *)((s8 *)(arg0) + (0x66))), &sv, &sv);
    sv.vx += (*(s16 *)((s8 *)(arg0) + (0x2A)));
    az = (*(s16 *)((s8 *)(arg0) + (0x32)));
    (*(s32 *)(pl + 0x28)) = sv.vx;
    z = sv.vz + az;
    (*(s32 *)(pl + 0x30)) = z;
    sv.vz = z;
    (*(s16 *)(pl + 0x66)) = func_80032d14((*(s16 *)(pl + 0x2A)), (*(s16 *)(pl + 0x32)), (*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) - 0x32;
}

void ovl23_80163154(Obj_ovl23_80163154 *arg0, s16 arg1) {
    SVECTOR_u11 vec;
    MATRIX mat;

    vec.y = arg1;
    vec.x = 0;
    vec.z = 0;
    func_80040e58(&vec, &mat);
    func_8004276c(&mat, &arg0->f1E0, &vec);
    arg0->f28 += vec.x;
    arg0->f30 += vec.z;
}

void ovl23_801631c8(void *arg0) {
    extern S_800c76b0_u12 D_800c76b0;

    u8 *p;

    p = (*(u8 **)(D_800c76b0.f1827C + 0x2C)) + D_800c76b0.f215FC * 0x28;
    if (D_800c76b0.f18538 != 0) {
        p[0xA] = 0xC8;
        p[0xB] = 0x5F;
        p[0xC] = 0;
        (*(s16 *)(p + 0x26)) = 0x2710;
    } else {
        p[0xA] = 0xAA;
        p[0xB] = 0x46;
        p[0xC] = 0;
        (*(s16 *)(p + 0x26)) = 0x1B58;
    }
    p[3] = 0;
    (*(u16 *)(p + 0x1C)) = (*(u16 *)((s8 *)(arg0) + (0x2A)));
    (*(s16 *)(p + 0x1E)) = (*(u16 *)((s8 *)(arg0) + (0x2E))) - 0x1194;
    (*(u16 *)(p + 0x20)) = (*(u16 *)((s8 *)(arg0) + (0x32)));
}

void ovl23_80163264(Work_u13 *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern GState D_800c76b0;

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (D_800c76b0.f19C2A == 0x11) {
        arg0->f26F |= 0x80;
    } else {
        arg0->f26F &= ~0x80;
    }
    if ((arg0->f2B8 & 2) && (D_800c76b0.f19A5C & 0x40000) && func_8008cce4(D_800c76b0.f19C2A & 0xFFF) != 0) {
        D_800c76b0.f19A5C &= ~0x40000;
        if (!(arg0->f1AA & 0x4000)) {
            s16 ang = (func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, arg0->x.s.lo, arg0->z.s.lo) - D_800c76b0.f19AE6) & 0xFFF;
            if (ang > 0x800) {
                ang |= 0xF000;
            }
            if (D_800c76b0.f18264 & 0x40) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < 0x12C) {
                    arg0->state.w = 0x03000000;
                    D_800c76b0.f18264 &= ~0x40;
                }
            }
        }
    }
    arg0->f276 = 0;
    ovl23_D_801665d4[arg0->state.b.b0](arg0, arg0->f1A4, arg0->f218);
    if (!(arg0->f2B8 & 4)) {
        ovl23_801626c4(arg0);
    }
    if (arg0->f2D2 != 0) {
        ovl23_801631c8(arg0);
    }
    func_80033648(arg0);
    if (arg0->f2BC != NULL) {
        arg0->f2BC(arg0);
    }
    if (arg0->f2C0 != NULL) {
        arg0->f2C0(arg0);
    }
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    if (arg0->f1F2 < 0x4E20) {
        arg0->f274 = 1;
    }
    if (arg0->f1F2 < 0x2710) {
        arg0->f1F2 = 0x2710;
    }
    if (arg0->f2C6 > 0) {
        arg0->f2C6--;
    }
    arg0->f2D0++;
}

void ovl23_801634c0(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(void *, s32, s32, s32);
    extern S_800c76b0_u14 D_800c76b0;

    D_800c76b0.f18304 = (void *)ovl23_80165758;
    arg0->f4 = 0x01080000;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x1000);
    arg0->f25D = 5;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f0 |= 0x1C000000;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = ovl23_D_8016612c + 20000;
    } else {
        arg0->f1F2 = ovl23_D_8016612e + 20000;
    }
    arg0->f2B8 = 2;
    arg0->f284 = 1;
    arg0->f2BA = 0;
    arg0->f134 = -1800;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
    arg0->f2C6 = 0;
    arg0->f2D0 = 0;
    arg0->f2D2 = 0;
    arg0->f270 = 0;
    arg0->f272 = 0;
    arg0->f274 = 0;
    arg0->f276 = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1000;
    arg0->f13A = 1800;
    arg0->f136 = 1000;
    arg0->f12E = 1000;
    arg0->f138 = 1000;
    arg0->f28A = 800;
    ovl23_80162edc(arg0);
    func_800339dc(arg0->f208, 0, 0x02EE0226, 0, arg0->f28);
}

void ovl23_80163608(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl23_D_801665e4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ((s32 (*)(void *, s32, s32)) (&ovl23_D_80166608)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    func_80036c44(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}

void ovl23_80163698(void) {

}

void ovl23_801636a0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x050A0000;
        func_80089d54(arg0, arg1, arg2, 0x1000);
    }
}

void ovl23_801636cc(void) {

}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void ovl23_801636d4(Work_u19 *arg0) {
    extern void func_80032dbc(Work_u19 *, s32, s32, s32);
    extern void func_80036c68(Work_u19 *, s32, s32, s32);
    extern s32 ovl23_80162544(Work_u19 *);
    extern GState_u19 D_800c76b0;

    s16 ang = ovl23_80162544(arg0);

    if (arg0->f28C >= 0xAF1U) {
        arg0->f276 = 1;
    }
    if (D_800c76b0.f19C72 < 0) {
        arg0->f04.w = 0x01060000;
        return;
    }
    if (arg0->f2D0 >= 0xDDU && iabs(ang) < 0x12C && arg0->f28C >= 0xDADU) {
        arg0->f04.w = 0x01040000;
        arg0->f2D0 = 0;
    } else if (D_800c76b0.f19C72 >= 0 && arg0->f2C6 == 0) {
        u32 dist = 0x8FC;
        if ((func_80033604() & 0x3F) == 1) {
            dist = 0xA28;
        }
        if (D_800c76b0.f19C72 < 0x51) {
            dist = 0x76C;
        }
        if (arg0->f28C < dist) {
            if (D_800c76b0.f19C72 >= 0x29) {
                if (iabs(ang) < 0x190) {
                    if (arg0->f2C7 < ang && (u32)(func_80033604() & 3) < 3U) {
                        arg0->f04.w = 0x01030000;
                    } else if (ang < 0x8C && (u32)(func_80033604() & 3) < 3U) {
                        arg0->f04.w = 0x01020000;
                    } else {
                        arg0->f04.w = 0x01030000;
                    }
                } else {
                    goto far_check;
                }
            } else {
                arg0->f04.w = 0x01030000;
            }
        } else {
        far_check:
            dist = 0x1964;
            if ((func_80033604() & 0x3F) == 0x17) {
                dist = 0x157C;
            }
            if (arg0->f28C > dist && arg0->f28C < 0x1D4CU && iabs(ang) < 0x12C && arg0->f2C6 == 0) {
                arg0->f04.w = 0x01040000;
            } else {
                func_80032dbc(arg0, arg0->f260, arg0->f262, 0x20);
            }
        }
    }
    if (arg0->f04.b.b2 == 0) {
        func_80036c68(arg0, 1, 0xF, 0);
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x20);
    }
    arg0->f2C7 = ang;
}

void ovl23_80163938(void) {

}

void ovl23_80163940(Work_u21 *arg0) {
    extern void func_80032dbc(void *, s32, s32, s32);
    extern s32 func_80036c68(Work_u21 *, s32, s32, s32);
    extern void func_800837d0(s16, SVECTOR_u21 *, SVECTOR_u21 *);
    extern s32 ovl23_80162544(Work_u21 *);
    extern GState_u21 D_800c76b0;
    extern s32 D_800e1130;

    SVECTOR_u21 sv = ovl23_D_80166004;
    VECTOR pos;
    s32 ang;

    ang = ovl23_80162544(arg0);
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->state.b.b2++;
    case 1:
        if (ovl23_801622f4(arg0, 0xA, 0xE, 0x13, 0xC8, D_800c76b0.f19BB6) != 0) {
            func_80052bd0(8, 0);
            func_80052d10(0xD, 0xC8, 0x28, 2);
            ovl23_80162cf8(arg0);
            func_80077d18(5, arg0);
            arg0->f2C6 = 0x1E;
            if (!(arg0->f2B8 & 8)) {
                arg0->f2D0 = 0;
                ovl23_80162694(0xF);
            }
        }
        arg0->state.b.b2 += func_80036c68(arg0, 2, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        if (arg0->f2B8 & 8) {
            D_800c76b0.f19A60 |= 0x01000000;
            if (arg0->f1F4 != 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                func_80032dbc(&D_800e1130, arg0->f28, arg0->f30, 0x80);
                func_800837d0(arg0->f66, &sv, &sv);
                pos.vx = arg0->f28 + sv.vx;
                pos.vz = arg0->f30 + sv.vz;
                func_80036a30(&D_800e1158, &pos, 0x96);
            }
        }
        if (arg0->f1E9 == 0x14) {
            if (arg0->f1F4 != 0 && D_800c76b0.f19C72 >= 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                arg0->state.w = 0x01050000;
            }
            if (arg0->f1E9 == 0x14 && (arg0->f2B8 & 8)) {
                arg0->state.w = 0x01050000;
            }
        }
        break;
    case 2:
        arg0->state.w = 0x01010000;
        break;
    }
}

void ovl23_80163be4(void) {

}
