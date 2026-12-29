/* Merged Pure-C TU: ovl20/ovl20_mod_01 (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x1828C];
    u8 **f1828C;
    u8 pad18290[0x17D0];
    s32 f19A60;
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    u8 f08[0x44];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 f58[2];
    s16 f5A;
    u8 pad5C[0xC4];
    u8 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        s32 f284;
        u8 pad288[0x298 - 0x288];
        void (*f298[0x40])(void *);
        void (*f398[0x40])(void *);
        u8 pad498[0x19A3C - 0x18498];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    s32 f60;
    u8 pad64[0x120 - 0x64];
    u8 *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178_u2;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    SVECTOR rot;
    u8 pad6A[0x1F4];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
} Work;
typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad19A77[0x31];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad[0x18290];
    s32 f18290;
} S_800c76b0_u9;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
} PlayerWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 f1A85;
        u8 pad1A86[0x22];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s16 f28;
    s16 f2A;
    s32 f2C;
    s16 f30;
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x28];
    s8 f2B8;
    s8 f2B9;
    u8 pad2BA[2];
    s8 f2BC;
    u8 pad2BD[1];
    s8 f2BE;
} Work_u13;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u19;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    s16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 pad2B6[0x4];
    u16 f2BA;
    s8 f2BC;
    u8 pad2BD;
    s8 f2BE;
} Work_u19;
typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad1[0x19CEF - 0x19A77];
    u8 f19CEF;
    u8 pad2[0x19D44 - 0x19CF0];
    u32 *f19D44;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u23;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[1];
    u8 f2B9;
} Work_u24;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0_u24;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0_u25;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} EnemyWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u31;
typedef struct {
    s32 m[8];
} MATRIX_u31;
typedef struct {
    u8 pad00[0x50];
    s32 f50;
} Part_u31;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x200];
    Part_u31 *f234;
    u8 pad238[0x87];
    u8 f2BF;
    s8 f2C0;
    u8 pad2C1;
    s16 f2C2;
} Work_u31;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
} S_c76b0_u31;

extern u8 D_800e1130[];
extern u8 *D_800e13e8[];
extern void (*ovl20_D_80167f60[])(u8 *, s32, s32);
extern s8 ovl20_D_80167f80[];
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;
extern s8 ovl20_D_80167fc0;
extern s8 ovl20_D_80167fc1;
extern s16 ovl20_D_80167fc2;
extern s16 ovl20_D_80167fc4;
extern u16 ovl20_D_80167fc6;
extern u16 ovl20_D_80167fc8;
extern s32 ovl20_D_80167fd4;
extern s32 ovl20_D_80167ffc;
extern void (*ovl20_D_80168024[])(void *);
extern s32 D_800e1134;
extern s32 D_800e9028;

extern void func_80033648();
extern void func_800349d0();
extern void func_8004d3a0();
extern void func_8004da40();
extern void func_8004dcb8();
extern void func_800653d0();
extern void ovl20_80166220();
extern void ovl20_80167b18();
extern s32 func_80035de8();
extern void func_800339dc(void *, s32, u32, s32, void *);
extern s32 func_80035dbc(void *, s32);
extern void ovl20_8016780c(void *);
extern void ovl20_80167ae4(void *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern s32 func_80083d2c();
extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80033024(void *, void *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern Work_u19 *func_80031ff0(s32);
extern void func_8004276c(MATRIX_u31 *, SVECTOR_u31 *, SVECTOR_u31 *);
void ovl20_80165584(Work_u31 *arg0);

void ovl20_80161cf0(u8 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80040e58();
    extern void func_80066288();
    extern void func_80066554();
    extern GlobalC76B0 D_800c76b0;
    extern u8 D_800e1158[];

    s32 pad[2];
    s16 sp18;
    Part178 *part;
    u8 **p;

    func_800653d0(arg0, D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
        *(u8 *)(arg0 + 0x26F) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2BE) & 0x7F) {
        *(u8 *)(arg0 + 0x2BE) -= 1;
    }
    ovl20_D_80167f60[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
    if (*(u16 *)(arg0 + 0x2B4) != 0) {
        *(u16 *)(arg0 + 0x2B4) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2B9) != 0) {
        *(u8 *)(arg0 + 0x2B9) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2C4) != 0) {
        *(u8 *)(arg0 + 0x2C4) -= 1;
    }
    if (**(s32 **)(arg0 + 0x214) & 0x08000000) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6);
        ovl20_D_80167fcb = 7 - ((func_80033604() & 0xFF) % 14);
    }
    ovl20_80167b18(arg0, *(u8 **)(arg0 + 0x234) + 0x178);
    if (*(u16 *)(arg0 + 0x2BA) & 0x100) {
        s16 saved;
        part = (Part178 *)(*(u8 **)(arg0 + 0x234) + 0x178);
        saved = *(s16 *)(part->f120 + 0xC);
        *(s16 *)(part->f120 + 0xC) = saved - ovl20_D_80167f80[*(u8 *)(arg0 + 0x2BD)] * 5;
        *(u8 *)(arg0 + 0x2BD) = (*(u8 *)(arg0 + 0x2BD) + 1) & 0x3F;
        func_80066288(arg0, part);
        func_80066554(arg0, part);
        *(s16 *)(part->f120 + 0xC) = saved;
    }
    ovl20_80165584(arg0);
    ovl20_80166220(arg0, *(u8 **)(arg0 + 0x234) + 0xD38);
    *(u8 **)(arg0 + 0x250) = D_800e1130;
    if (!(*(u16 *)(arg0 + 0x2BA) & 0x4000)) {
        Part178 *parts;
        func_800349d0(arg0, *(s16 *)(arg0 + 0x66), &sp18);
        sp18 &= 0xFFF;
        if (sp18 > 0x800) {
            sp18 -= 0xFFF;
        }
        parts = *(Part178 **)(arg0 + 0x234);
        part = &parts[2];
        sp18 /= 3;
        part->f5A += sp18;
        func_80040e58(parts[2].f58, parts[2].f08);
        part->f5A -= sp18;
        part = &parts[3];
        part->f5A += sp18;
        func_80040e58(parts[3].f58, parts[3].f08);
        part->f5A -= sp18;
        part = &parts[4];
        part->f5A += sp18;
        func_80040e58(parts[4].f58, parts[4].f08);
        part->f5A -= sp18;
    }
    func_80033648(arg0);
    func_8004da40(arg0, arg0 + 0x28);
    part = &((Part178 *)*(u8 **)(arg0 + 0x234))[3];
    *(s32 *)(arg0 + 0x140) = part->f4C;
    *(s32 *)(arg0 + 0x148) = part->f54;
    part = &((Part178 *)*(u8 **)(arg0 + 0x234))[18];
    *(s32 *)(arg0 + 0x160) = part->f4C;
    *(s32 *)(arg0 + 0x168) = part->f54;
    *(u8 *)(arg0 + 0xD) = 0xFF;
    for (p = D_800e13e8; p != D_800c76b0.f1828C; p++) {
        if (arg0 != *p && (*(s32 *)(*p) & 1)) {
            func_8004d3a0(*p, arg0);
        }
    }
    func_8004dcb8(arg0, 0x400);
}

void ovl20_801620b4(void) {
    func_80035de8();
}

void ovl20_801620d0(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80066288(void *, void *);
    extern void func_80066554(void *, void *);
    extern void func_80089d54(void *, s32, s32, s32);
    extern GameState D_800c76b0;

    s32 pad[2];
    Part178_u2 *p;
    Part178_u2 *base;

    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x1F2) = 0x258;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        *(s16 *)(arg0 + 0x1F2) = 0x1C2;
    }
    *(s8 *)(arg0 + 0x1ED) = -0x7E;
    *(s8 *)(arg0 + 0x1EE) = -0x7E;
    *(s8 *)(arg0 + 0x1EF) = -0x7E;
    *(s8 *)(arg0 + 0x25D) = 4;
    *(u8 *)(arg0 + 0x25C) = 0;
    *(u32 *)(arg0) |= 0x400000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[4];
    p->f134 = 0x20;
    p->f136 = 0x20;
    p->f138 = 0x32C;
    p->f13A = 0x138;
    p->f130 = 0;
    p->f132 = 0;

    *(s16 *)(arg0 + 0x2B4) = 0xA;
    *(s16 *)(arg0 + 0x2B6) = 0;
    *(u8 *)(arg0 + 0x2B8) = ((func_80033604() & 0xFF) >> 1) + 0x78;
    *(s8 *)(arg0 + 0x2BC) = 6;
    *(s8 *)(arg0 + 0x2B9) = 0;
    *(s8 *)(arg0 + 0x2BD) = 0;
    *(s8 *)(arg0 + 0x2BE) = 0;
    *(s8 *)(arg0 + 0x2BF) = 0;
    *(s8 *)(arg0 + 0x2C4) = 0;
    ovl20_D_80167fc0 = 0;
    ovl20_D_80167fc1 = 0;
    ovl20_D_80167fc2 = 0;
    ovl20_D_80167fc4 = 0;
    ovl20_D_80167fc6 = 0;
    ovl20_D_80167fc8 = 0;
    ovl20_D_80167fca = 0;
    ovl20_D_80167fcb = 0;
    *(s32 *)(arg0 + 0x284) = 3;
    *(u16 *)(arg0 + 0x2BA) = 0;
    *(s16 *)(arg0 + 0x130) = 0;
    *(s16 *)(arg0 + 0x134) = -0x5DC;
    *(s16 *)(arg0 + 0x136) = 0x514;
    *(s16 *)(arg0 + 0x138) = 0x514;
    *(s16 *)(arg0 + 0x12C) = 0x514;
    *(s16 *)(arg0 + 0x12E) = 0x514;
    *(s16 *)(arg0 + 0x132) = 0;
    *(s16 *)(arg0 + 0x13A) = 0x5DC;
    *(s16 *)(arg0 + 0x156) = 0x320;
    *(s16 *)(arg0 + 0x15A) = 0x5DC;
    *(s16 *)(arg0 + 0x158) = 0x320;
    *(s16 *)(arg0 + 0x14C) = 0x320;
    *(s16 *)(arg0 + 0x14E) = 0x320;
    *(s16 *)(arg0 + 0x150) = 0;
    *(s16 *)(arg0 + 0x154) = -0x5DC;
    *(s16 *)(arg0 + 0x152) = 0;
    *(s16 *)(arg0 + 0x176) = 0x320;
    *(s16 *)(arg0 + 0x178) = 0x320;
    *(s16 *)(arg0 + 0x16C) = 0x320;
    *(s16 *)(arg0 + 0x16E) = 0x320;
    *(s16 *)(arg0 + 0x28A) = 0x320;
    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    *(s16 *)(arg0 + 0x17A) = 0x5DC;
    *(s16 *)(arg0 + 0x170) = 0;
    *(s16 *)(arg0 + 0x174) = -0x5DC;
    *(s16 *)(arg0 + 0x172) = 0;
    *(u32 *)(arg0) |= 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_800339dc(arg0 + 0x208, 0, 0x05140514, 0, arg0 + 0x28);
    D_800c76b0.s18000.f298[*(u8 *)(arg0 + 8) - 0x10] = ovl20_8016780c;
    D_800c76b0.s18000.f398[*(u8 *)(arg0 + 8) - 0x10] = ovl20_80167ae4;
    *(u32 *)(arg0) |= 4;

    base = *(Part178_u2 **)(arg0 + 0x234);
    p = &base[9];
    p->f00 &= ~0x40;
    p->f00 &= ~0x2000;
    p->f60 = 0x808080;
    p->f124 = 0x1000;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &base[10];
    p->f00 &= ~0x200;
    p->f00 &= ~0x2000;
    p->f60 = 0x808080;
    p->f124 = 0x1000;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &base[11];
    p->f00 &= ~0x200;
    p->f00 &= ~0x2000;
    p->f60 = 0x808080;
    p->f124 = 0x1000;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &base[12];
    p->f00 &= ~0x200;
    p->f00 &= ~0x2000;
    p->f60 = 0x808080;
    p->f124 = 0x1000;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    (*(Part178_u2 **)(arg0 + 0x234))[2].f00 |= 0x4000;
    D_800c76b0.s18000.f284 = func_80035dbc(arg0, D_800c76b0.s18000.f284);
    *(void **)(arg0 + 0x2A4) = (void *)&ovl20_801620b4;
    if ((*(u16 *)(arg0 + 0x1AA) & 0xFFF) == 1) {
        *(s8 *)(arg0 + 5) = 1;
        *(u16 *)(arg0 + 0x1AA) = 0;
        *(u16 *)(arg0 + 0x2BA) |= 0x100;
        return;
    }
    *(u16 *)(arg0 + 0x1AA) |= 0x4000;
    p = &(*(Part178_u2 **)(arg0 + 0x234))[1];
    *(s16 *)(p->f120 + 0xC) = 0x1000;
    *(s16 *)(p->f120 + 0x10) = 0;
    func_80066288(arg0, p);
    func_80066554(arg0, p);
    *(s32 *)(arg0 + 0x1E8) = 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x10100);
    *(s8 *)(arg0 + 5) = 8;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[2];
    p->f00 |= 0x400;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[3];
    p->f00 |= 0xC00;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[4];
    p->f00 |= 0xC00;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[9];
    p->f00 |= 0x400;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[10];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[11];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[12];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[13];
    p->f00 |= 0x400;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[14];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[15];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[16];
    p->f00 |= 0x400;
    p->f124 = 0x400;
    p->f126 = 0xC00;
    p->f128 = 0x400;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[17];
    p->f00 |= 0xC00;
    p->f124 = 0x400;
    p->f126 = 0xC00;
    p->f128 = 0x400;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[18];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[19];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[20];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[21];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178_u2 **)(arg0 + 0x234))[22];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    *(u8 *)(arg0 + 0x25C) |= 2;
}

void ovl20_801626f4(void *arg0) {
    extern s32 ovl20_D_80167fcc;

    ((s32 (*)()) (&ovl20_D_80167fcc)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void ovl20_8016272c(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *)) (&ovl20_D_80167fd4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&ovl20_D_80167ffc)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl20_801627a8(void *arg0, s32 arg1, s32 arg2) {
    extern u8 ovl20_D_80167fcc[];

    ovl20_D_80168024[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    ((void (**)(void *, s32, s32))(ovl20_D_80167fcc + 0x58))[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void ovl20_80162824(void *arg0) {
    extern s32 func_80032e74();
    extern S_800c76b0 D_800c76b0;

    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400);
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x320);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void ovl20_8016288c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((func_80033604() & 0x1F) << 0x10) + 0x3F00);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        return;
    }
}

void ovl20_80162920(Work *arg0) {
    extern s16 func_80032e74(Work *, s32, s32, s32);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern GState D_800c76b0;

    SVECTOR sp10;
    VECTOR sp18;
    MATRIX sp28;
    u32 dist = arg0->f28C;
    s16 d1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x4C8);
    s16 d2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x338);

    if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) != 0) {
        arg0->f2B6++;
    }
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
    }
    if (d1 != 0 && dist < 0x1770U && arg0->f2B6 >= 0x3DU) {
        arg0->f04 = 0x01020000;
    }
    func_80040e58(&arg0->rot, &sp28);
    sp10.vx = 0x7D0;
    sp10.vy = 0;
    sp10.vz = 0;
    func_80042824(&sp28, &sp10, &sp18);
    sp18.vx += arg0->f28;
    sp18.vz += arg0->f30;
    if (D_800c76b0.f19A76 < 5U && arg0->f2B4 == 0 && func_800667d4(&sp18, 0x190, 1 << (s16)(arg0->f25E / -1800), 0x400) == 0) {
        arg0->f04 = 0x01060000;
    }
    if (d2 == 0 && dist < 0xDACU && D_800c76b0.f19CEF == 0 && arg0->f2B9 == 0) {
        arg0->f04 = 0x01030000;
    }
    if (d2 == 0 && dist < 0x7D0U) {
        arg0->f04 = 0x01090000;
    }
}

void ovl20_80162b44(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_800334c8();
    extern s32 func_80089d54();
    extern S_800c76b0_u9 D_800c76b0;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFD;
    case 1:
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0x10) {
            func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0xB) {
            func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (func_80083d2c((u8 *)arg0 + 0x28, D_800c76b0.f18290) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += 0x32;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

void ovl20_80162c5c(void) {

}

void ovl20_80162c64(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_800334c8();
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern S_800c76b0 D_800c76b0;

    u8 temp_v1;

    if ((*(s8 *)((s8 *)(arg0) + (0x2BE))) < 3) {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x2BE))) | 0x82);
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x2BC))) < 2) {
        (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 1;
    }
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2BA))) | 0x2000);

    case 1:
        func_80032dbc(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, -0x20);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
            (*(s8 *)((s8 *)(arg0) + (0x2B8))) = (s8) (((u32) (func_80033604() & 0xFF) >> 1) + 0x78);
            (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x2BE))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 0xDFFF);
            return;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl20_80162db8(void) {

}

void ovl20_80162dc0(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u13 *, s32);
    extern void func_80032dbc(Work_u13 *, s32, s32, s32);
    extern s32 func_80032e74(Work_u13 *, s32, s32, s32);
    extern void func_800334c8(Work_u13 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, s32);
    extern void func_80077d18(s32, Work_u13 *);
    extern s32 func_80089d54(Work_u13 *, s32, s32, s32);
    extern GameState_u13 D_800c76b0;
    extern s32 D_800e1158;

    if (arg0->f2BE < 3) {
        arg0->f2BE = (u8)arg0->f2BE | 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }
    arg0->f2B9 = 0xF;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x04003F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f25C |= 2;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f66 += 0x400;
            arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
            arg0->f2B8 = ((func_80033604() & 0xFF) >> 1) + 0x78;
        }
        func_80032b5c(arg0, 0);
        if ((u32)(arg0->f1E8.b.b1 - 6) < 0x18U) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 8);
            if (arg0->f28C >= 0x1195U || func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x4C8) != 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B9 = 0xF;
                arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            }
        }
        arg0->f66 += 0x200;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 4);
        arg0->f66 -= 0x200;
        if ((u32)(arg0->f1E8.b.b1 - 0x36) < 0x16U) {
            arg0->f66 += 0x200;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x20);
            arg0->f66 -= 0x200;
            if (arg0->f1F4 == 0) {
                s32 hit = 0;
                u8 *parts = arg0->f234;
                if (func_80033024(parts + 0x11EC, &D_800e1158, 0x320) != 0 ||
                    func_80033024(parts + 0xEFC, &D_800e1158, 0x3E8) != 0) {
                    hit = 1;
                }
                if (hit != 0 && D_800c76b0.s18000.f1CEF == 0) {
                    if (func_80059e00(0x1E, 0) == 2) {
                        D_800e1134 = 0x03000000;
                    } else {
                        D_800e1134 = 0x05000000;
                        if (((((s16)(func_80032d14(D_800c76b0.s18000.f1AA8.h.lo,
                                                   D_800c76b0.s18000.f1AB0.h.lo,
                                                   arg0->f2A, arg0->f32) - 0x400) -
                               D_800c76b0.s18000.f1AE6) + 0x400) & 0xFFF) < 0x800) {
                            D_800c76b0.s18000.f1A85++;
                        }
                    }
                    D_800c76b0.s18000.f1CD0 = arg0;
                    D_800c76b0.s18000.f1CEF |= 0x80;
                    D_800c76b0.s18000.f1CA4 = arg0->f224;
                    D_800c76b0.s18000.f1CA8 = arg0->f228;
                    arg0->f1F4 = 1;
                    arg0->f1F6 = 4;
                    func_80052bd0(3, 0);
                    func_80052c6c(0xA, 0xC8, 0);
                    func_80077d18(6, arg0);
                }
            }
        }
        if (arg0->f1F4 != 0) {
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
                func_80037780(((arg0->f1F6 * 0xC8) + 0x818) | 0x10000, 0, arg0->f234 + 0x11D8, 0);
            }
        }
        break;
    case 2:
        arg0->f2B9 = 0x1E;
        break;
    }
}

void ovl20_801631c4(void) {

}

void ovl20_801631cc(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl20_80163280(void) {

}

void ovl20_80163288(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl20_8016333c(void) {

}

void ovl20_80163344(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR_u19 *);
    extern s32 func_80089d54(Work_u19 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    SVECTOR_u19 vec;
    Work_u19 *sp;
    Part *p;

    if (arg0->f2BE < 3) {
        arg0->f2BE |= 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x05003F00;
        arg0->st.b.f06 = 1;
        if (!(arg0->f2BA & 0x400)) {
            *D_800c76b0.f19D44 = 0;
            arg0->f2BA |= 0x400;
            D_800c76b0.f19A76--;
        }
        sp = func_80031ff0(0x27);
        p = &arg0->f234[4];
        sp->f28 = p->f4C;
        sp->f2C = arg0->f2C;
        sp->f30 = p->f54;
        sp->f66 = arg0->f66 - ((func_80033604() & 0xFF) - 0x80);
        sp->f1AA = 2;
        arg0->f1F4 = 0x78;
        arg0->f25C |= 2;
    case 1:
        if (arg0->f1F4 == 0x64 && D_800c76b0.f19A76 < 5) {
            sp = func_80031ff0(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (func_80033604() & 0xFF) + 0x880;
            sp->f1AA = 2;
        }
        if (arg0->f1F4 == 0x5A && D_800c76b0.f19A76 < 5 && (func_80033604() & 1)) {
            sp = func_80031ff0(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (func_80033604() & 0xFF) + 0x480;
            sp->f1AA = 2;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x40)) {
            arg0->f1E8.b.b2 = 0x3F;
            ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
            ovl20_D_80167fcb = 15 - ((func_80033604() & 0xFF) % 30U);
        }
        if (arg0->f1F4 < 0x3C && !(arg0->f1F4 & 0xF)) {
            Part *p2 = arg0->f234;
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0;
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(0x00151000, arg0->f66, p2[4].f38, &vec);
        }
        if (--arg0->f1F4 == -1) {
            u32 t;
            arg0->st.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            t = (func_80033604() & 0xFF) + 0x12C;
            arg0->f2B4 = t;
            if (D_800c76b0.f19A76 < 4) {
                arg0->f2B4 = t >> 1;
            }
            if (arg0->f28C < 0xFA0U && D_800c76b0.f19CEF == 0) {
                arg0->st.w = 0x01030000;
            }
        }
        break;
    case 2:
        break;
    }
}

void ovl20_80163710(void) {

}

void ovl20_80163718(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = (s8) (((u32) (func_80033604() & 0xFF) >> 1) + 0x78);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl20_801637e0(void) {

}

void ovl20_801637e8(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80037780();
    extern s32 func_80066288();
    extern s32 func_80066554();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    SVECTOR_u23 sp10;
    s16 tbl[32] = {
        5, 14, 26, 37, 44, 48, 50, 48,
        45, 40, 33, 26, 19, 14, 7, 0,
        -5, -10, -15, -19, -23, -26, -28, -30,
        -29, -27, -23, -19, -16, -11, -6, -1
    };
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *base;
        *(s32 *)(arg0 + 0x1E8) = 0x0C000700;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x234) + 0x704) = 0x200;
        *(u8 *)(arg0 + 0x207) = (func_80033604() & 7) + 7;
        *(u8 *)(arg0 + 0x206) = 5;
        base = *(u8 **)(arg0 + 0x234);
        *(u32 *)(base + 0x1318) |= 0x4000;
        p = base + 0x1318;
        *(u32 *)(p + 0x178) |= 0x4000;
        *(u32 *)(p + 0x2F0) |= 0x4000;
        *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x5E0) |= 0x4000;
        if (*(u16 *)(arg0 + 0x270) & 1) {
            *(u8 *)(arg0 + 6) = 1;
        }
        *(s32 *)(*(u8 **)(arg0 + 0x234) + 0x350) = 0x608060;
        *(s32 *)(*(u8 **)(arg0 + 0x234) + 0x640) = 0x608060;
        p = *(u8 **)(arg0 + 0x234) + 0xD38;
        *(s32 *)(p + 0x60) = 0x608060;
        *(s32 *)(p + 0x1D8) = 0x608060;
        *(s32 *)(p + 0x350) = 0x608060;
        *(s32 *)(p + 0x4C8) = 0x608060;
        p = *(u8 **)(arg0 + 0x234) + 0x1318;
        *(s32 *)(p + 0x60) = 0x608060;
        *(s32 *)(p + 0x1D8) = 0x608060;
        *(s32 *)(p + 0x350) = 0x608060;
        p = *(u8 **)(arg0 + 0x234) + 0x1780;
        *(s32 *)(p + 0x60) = 0x608060;
        *(s32 *)(p + 0x1D8) = 0x608060;
        break;
    }
    case 1:
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 2;
            func_80077d18(8, arg0);
            ovl20_D_80167fca = 3 - (u32)(func_80033604() & 0xFF) % 6U;
            ovl20_D_80167fcb = 0xF - (u32)(func_80033604() & 0xFF) % 30U;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 1;
            *(u8 *)(arg0 + 0x207) = (func_80033604() & 7) + 7;
            *(s8 *)(arg0 + 0x206) -= 1;
            if (*(s8 *)(arg0 + 0x206) == -1) {
                *(u8 *)(arg0 + 6) = 3;
                *(u8 *)(arg0 + 0x207) = 0x78;
                *(u8 *)(arg0 + 0x206) = 0;
                ovl20_D_80167fca = 0;
                ovl20_D_80167fcb = 0;
                func_80077d18(9, arg0);
            }
        }
        break;
    case 3:
        *(s8 *)(arg0 + 0x1EA) = 0x30;
        *(u16 *)(arg0 + 0x1F4) += 1;
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 4;
            *(s32 *)(arg0 + 0x1E8) = 0x0D003F00;
        }
        break;
    case 4:
        *(u16 *)(arg0 + 0x1F4) += 1;
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x40);
        if (*(u16 *)(arg0 + 0x1F4) & 0x10) {
            ovl20_D_80167fca = 3 - (u32)(func_80033604() & 0xFF) % 6U;
            ovl20_D_80167fcb = 0xF - (u32)(func_80033604() & 0xFF) % 30U;
        }
        break;
    case 5: {
        u8 *base;
        *(s16 *)(*(u8 **)(*(u8 **)(arg0 + 0x234) + 0x298) + 0xC) = 0;
        *(s32 *)(arg0 + 4) = 0x01010000;
        ovl20_D_80167fca = 0;
        ovl20_D_80167fcb = 0;
        *(u16 *)(arg0 + 0x1AA) &= 0xBFFF;
        base = *(u8 **)(arg0 + 0x234);
        *(u32 *)(base + 0x1780) &= ~0xC00;
        p = base + 0x1780;
        *(u32 *)(p + 0x178) &= ~0xC00;
        *(u32 *)(p + 0x2F0) &= ~0xC00;
        *(u32 *)(p + 0x468) &= ~0xC00;
        *(u32 *)(p + 0x5E0) &= ~0xC00;
        *(u32 *)(p + 0x758) &= ~0xC00;
        *(u32 *)(p + 0x8D0) &= ~0xC00;
        break;
    }
    }

    *(s16 *)(arg0 + 0x1F6) *= -1;

    if ((u16)(*(u16 *)(arg0 + 0x1F4) - 2) < 0xDU) {
        u8 *parts = *(u8 **)(arg0 + 0x234);
        sp10.vx = 0x3F4 - ((func_80033604() & 0xFF) * 4);
        sp10.vy = -0xC8;
        sp10.vz = 0x200 - ((func_80033604() & 0xFF) * 4);
        func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x80000, (func_80033604() & 0xFF) * 0x10, parts + 0x1B0, &sp10);
        sp10.vx = 0x3F4 - ((func_80033604() & 0xFF) * 4);
        sp10.vy = -0xC8;
        sp10.vz = 0x200 - ((func_80033604() & 0xFF) * 4);
        func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x100000, (func_80033604() & 0xFF) * 0x10, parts + 0x1B0, &sp10);
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 2 && !(*(u16 *)(arg0 + 0x2BA) & 8)) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        p = base + 0x178;
        *(u16 *)(*(u8 **)(p + 0x120) + 0xC) -= tbl[*(s8 *)(arg0 + 0x206)] * 3;
        *(u8 *)(arg0 + 0x206) = (*(u8 *)(arg0 + 0x206) + 1) & 0x1F;
        if (*(s16 *)(*(u8 **)(p + 0x120) + 0xC) < 0) {
            *(u16 *)(*(u8 **)(p + 0x120) + 0xC) = 0;
            *(u16 *)(arg0 + 0x2BA) |= 0x108;
        }
        func_80066288(arg0, p);
        func_80066554(arg0, p);
        if (!(*(u8 *)(arg0 + 0x206) & 1)) {
            sp10.vx = 0x3F4 - ((func_80033604() & 0xFF) * 4);
            sp10.vy = -0xC8;
            sp10.vz = 0x200 - ((func_80033604() & 0xFF) * 4);
            func_80037780(((((func_80033604() & 1) * 8) + 8) << 16) | (((func_80033604() & 0xFF) * 8) + 0xC18), (func_80033604() & 0xFF) * 0x10, base + 0x1B0, &sp10);
        }
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 0xE7) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        s32 v;
        p = base + 0x5E0;
        v = *(u16 *)(p + 0x124);
        if (*(s16 *)(p + 0x124) < 0x1000) {
            s32 t = v - 0xA;
            *(s16 *)(p + 0x124) = t + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x64);
            if (*(s8 *)(arg0 + 0x206) < 5) {
                sp10.vx = 0x40 - (func_80033604() & 0x7F);
                sp10.vy = 0x40 - (func_80033604() & 0x7F);
                sp10.vz = 0x40 - (func_80033604() & 0x7F);
            }
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x80) {
                *(u32 *)(p + 0x60) += 0x10001;
                p = *(u8 **)(arg0 + 0x234) + 0x5E0;
                *(u32 *)(p + 0x60) += 0x10001;
            }
        } else {
            *(u32 *)(base + 0x5E0) &= ~0xC00;
        }
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 0xA1) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        p = base + 0x2F0;
        *(u32 *)(p + 0x2F0) &= ~0x4000;
        if (*(s16 *)(p + 0x124) < 0x1000) {
            *(s16 *)(p + 0x124) = (u16)*(s16 *)(p + 0x124) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x46);
            *(s16 *)(p + 0x29C) = (u16)*(s16 *)(p + 0x29C) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x46);
            sp10.vx = 0x40 - (func_80033604() & 0x7F);
            sp10.vy = 0x40;
            sp10.vz = 0x40 - (func_80033604() & 0x7F);
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x81000, (func_80033604() & 0xFF) * 0x10, base + 0x328, &sp10);
            sp10.vy = -0x40;
            func_80037780(((((func_80033604() & 1) * 8) + 8) << 16) | (((func_80033604() & 0xFF) * 4) + 0xC18), (func_80033604() & 0xFF) * 0x10, base + 0x328, &sp10);
        } else {
            *(u32 *)(base + 0x2F0) &= ~0xC00;
            *(u32 *)(p + 0x178) &= ~0xC00;
            if (!(*(u16 *)(arg0 + 0x1F4) & 7)) {
                sp10.vx = 0x40 - (func_80033604() & 0x7F);
                sp10.vy = 0x40 - (func_80033604() & 0x7F);
                sp10.vz = 0x40 - (func_80033604() & 0x7F);
                func_80037780(((((func_80033604() & 1) * 8) + 8) << 16) | (((func_80033604() & 0xFF) * 4) + 0xC18), (func_80033604() & 0xFF) * 0x10, base + 0x328, &sp10);
            }
        }
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 0x65) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        p = base + 0xD38;
        if (*(s16 *)(p + 0x126) < 0x1000) {
            *(s16 *)(p + 0x126) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x29E) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x416) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x58E) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
        } else {
            *(u32 *)(base + 0xD38) &= ~0xC00;
            *(u32 *)(p + 0x178) &= ~0xC00;
            *(u32 *)(p + 0x2F0) &= ~0xC00;
            *(u32 *)(p + 0x468) &= ~0xC00;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x80) {
                *(u32 *)(p + 0x60) += 0x10001;
                *(u32 *)(p + 0x1D8) += 0x10001;
                *(u32 *)(p + 0x350) += 0x10001;
                *(u32 *)(p + 0x4C8) += 0x10001;
            }
        }
        if (*(s8 *)(arg0 + 0x206) < 0xF || !(*(u16 *)(arg0 + 0x1F4) & 7)) {
            sp10.vx = 0x40 - (func_80033604() & 0x7F);
            sp10.vy = 0x40 - (func_80033604() & 0x7F);
            sp10.vz = 0x40 - (func_80033604() & 0x7F);
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x830) | 0x80000, (func_80033604() & 0xFF) * 0x10, p + 0x38, &sp10);
        }
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 0x3D) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        p = base + 0x1318;
        *(u32 *)(base + 0x1318) &= ~0x4000;
        *(u32 *)(p + 0x178) &= ~0x4000;
        *(u32 *)(p + 0x2F0) &= ~0x4000;
        if (*(s16 *)(p + 0x126) < 0x1000) {
            *(s16 *)(p + 0x126) = (u16)*(s16 *)(p + 0x126) + 0x14 + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x50);
            *(s16 *)(p + 0x29E) = (u16)*(s16 *)(p + 0x29E) + 0x14 + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x50);
            *(s16 *)(p + 0x416) = (u16)*(s16 *)(p + 0x416) + 0x14 + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x50);
            if (*(u16 *)(arg0 + 0x1F4) & 1) {
                sp10.vx = 0x40 - (func_80033604() & 0x7F);
                sp10.vy = 0x40 - (func_80033604() & 0x7F);
                sp10.vz = 0x40 - (func_80033604() & 0x7F);
            }
        } else {
            *(u32 *)(base + 0x1318) &= ~0xC00;
            *(u32 *)(p + 0x178) &= ~0xC00;
            *(u32 *)(p + 0x2F0) &= ~0xC00;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x80) {
                *(u32 *)(p + 0x60) += 0x10001;
                *(u32 *)(p + 0x1D8) += 0x10001;
                *(u32 *)(p + 0x350) += 0x10001;
            }
        }
        if (*(s8 *)(arg0 + 0x206) < 0xF) {
            sp10.vx = 0x40 - (func_80033604() & 0x7F);
            sp10.vy = 0x40 - (func_80033604() & 0x7F);
            sp10.vz = 0x40 - (func_80033604() & 0x7F);
        }
    }

    if (*(s16 *)(arg0 + 0x1F4) >= 2) {
        u8 *base = *(u8 **)(arg0 + 0x234);
        p = base + 0x1780;
        if (*(s16 *)(p + 0x126) < 0x1000 && !(*(u16 *)(arg0 + 0x2BA) & 0x10)) {
            *(s16 *)(p + 0x126) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x29E) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            sp10.vx = 0x40 - (func_80033604() & 0x7F);
            sp10.vy = 0x40 - (func_80033604() & 0x7F);
            sp10.vz = 0x40 - (func_80033604() & 0x7F);
            func_80037780(((((func_80033604() & 1) * 8) + 8) << 16) | (((func_80033604() & 0xFF) * 8) + 0xC18), (func_80033604() & 0xFF) * 0x10, base + 0x17B8, &sp10);
        } else {
            *(s16 *)(p + 0x126) = 0x1000;
            *(u16 *)(p + 0x29E) = 0x1000;
            *(u16 *)(arg0 + 0x2BA) |= 0x10;
            if (*(s16 *)(arg0 + 0x1F4) >= 0xC9) {
                if ((*(u32 *)(p + 0x60) & 0xFF) != 0x80) {
                    *(u32 *)(p + 0x60) += 0x10001;
                    *(u32 *)(p + 0x1D8) += 0x10001;
                }
            }
        }
        if (*(s8 *)(arg0 + 0x206) < 0xF || !(*(u16 *)(arg0 + 0x1F4) & 7)) {
            sp10.vx = 0x40 - (func_80033604() & 0x7F);
            sp10.vy = 0x40 - (func_80033604() & 0x7F);
            sp10.vz = 0x40 - (func_80033604() & 0x7F);
        }
        if (*(s16 *)(p + 0x124) < 0x1000 && !(*(u16 *)(arg0 + 0x2BA) & 0x20)) {
            *(s16 *)(p + 0x124) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x29C) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x128) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
            *(u16 *)(p + 0x2A0) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
        } else {
            *(s16 *)(p + 0x124) = 0x1000;
            *(u16 *)(p + 0x29C) = 0x1000;
            *(u16 *)(p + 0x128) = 0x1000;
            *(u16 *)(p + 0x2A0) = 0x1000;
            *(u16 *)(arg0 + 0x2BA) |= 0x20;
            *(u32 *)p &= ~0xC00;
            *(u32 *)(p + 0x178) &= ~0xC00;
        }
        if (*(s16 *)(arg0 + 0x1F4) >= 2) {
            p = *(u8 **)(arg0 + 0x234) + 0x1A70;
            if (*(s16 *)(p + 0x126) < 0x1000 && !(*(u16 *)(arg0 + 0x2BA) & 0x40)) {
                *(s16 *)(p + 0x126) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
                *(u16 *)(p + 0x29E) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
                *(u16 *)(p + 0x416) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
                *(u16 *)(p + 0x58E) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
                *(u16 *)(p + 0x706) += tbl[*(s8 *)(arg0 + 0x206)] * 3;
                sp10.vx = 0x40 - (func_80033604() & 0x7F);
                sp10.vy = 0x40 - (func_80033604() & 0x7F);
                sp10.vz = 0x40 - (func_80033604() & 0x7F);
            } else {
                *(s16 *)(p + 0x126) = 0x1000;
                *(u16 *)(p + 0x29E) = 0x1000;
                *(u16 *)(p + 0x416) = 0x1000;
                *(u16 *)(p + 0x58E) = 0x1000;
                *(u16 *)(p + 0x706) = 0x1000;
                *(u32 *)p &= ~0xC00;
                *(u32 *)(p + 0x178) &= ~0xC00;
                *(u32 *)(p + 0x2F0) &= ~0xC00;
                *(u32 *)(p + 0x468) &= ~0xC00;
                *(u32 *)(p + 0x5E0) &= ~0xC00;
                *(u16 *)(arg0 + 0x2BA) |= 0x40;
            }
            if (*(s8 *)(arg0 + 0x206) < 0xF || !(*(u16 *)(arg0 + 0x1F4) & 7)) {
                sp10.vx = 0x40 - (func_80033604() & 0x7F);
                sp10.vy = 0x40 - (func_80033604() & 0x7F);
                sp10.vz = 0x40 - (func_80033604() & 0x7F);
            }
            if (*(s16 *)(p + 0x124) < 0x1000 && !(*(u16 *)(arg0 + 0x2BA) & 0x80)) {
                *(s16 *)(p + 0x124) = (u16)*(s16 *)(p + 0x124) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x14);
                *(s16 *)(p + 0x29C) = (u16)*(s16 *)(p + 0x29C) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x414) = (u16)*(s16 *)(p + 0x414) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x58C) = (u16)*(s16 *)(p + 0x58C) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x704) = (u16)*(s16 *)(p + 0x704) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x128) = (u16)*(s16 *)(p + 0x128) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0x14);
                *(s16 *)(p + 0x2A0) = (u16)*(s16 *)(p + 0x2A0) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x418) = (u16)*(s16 *)(p + 0x418) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x590) = (u16)*(s16 *)(p + 0x590) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
                *(s16 *)(p + 0x708) = (u16)*(s16 *)(p + 0x708) + 0xA + ((*(u16 *)(arg0 + 0x1F4) & 1) * 0xA);
            } else {
                *(s16 *)(p + 0x124) = 0x1000;
                *(u16 *)(p + 0x29C) = 0x1000;
                *(u16 *)(p + 0x414) = 0x1000;
                *(u16 *)(p + 0x58C) = 0x1000;
                *(u16 *)(p + 0x704) = 0x1000;
                *(u16 *)(p + 0x128) = 0x1000;
                *(u16 *)(p + 0x2A0) = 0x1000;
                *(u16 *)(p + 0x418) = 0x1000;
                *(u16 *)(p + 0x590) = 0x1000;
                *(u16 *)(p + 0x708) = 0x1000;
                *(u16 *)(arg0 + 0x2BA) |= 0x80;
                *(u32 *)p &= ~0xC00;
                *(u32 *)(p + 0x178) &= ~0xC00;
                *(u32 *)(p + 0x2F0) &= ~0xC00;
                *(u32 *)(p + 0x468) &= ~0xC00;
                *(u32 *)(p + 0x5E0) &= ~0xC00;
            }
        }
    }
}

void ovl20_80164ac8(Work_u24 *arg0) {
    extern s16 func_80032e74(void *, s32, s32, s32);
    extern GlobalC76B0_u24 D_800c76b0;

    s32 pad[14];
    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1524);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 824);
    if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1024) != 0) {
        arg0->f2B6 += 2;
    }
    if (r1 != 0 && dist < 5000 && arg0->f2B6 >= 91) {
        arg0->f4 = 0x01020000;
    }
    if (r2 == 0 && dist < 3500 && D_800c76b0.f19CEF == 0 && arg0->f2B9 == 0 && arg0->f1F4 < 30) {
        arg0->f4 = 0x01030000;
    }
    if (dist > 3500) {
        arg0->f4 = 0x01010000;
    }
}

void ovl20_80164c00(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern S_c76b0_u25 D_800c76b0;

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(u16 *)((s8 *)arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0x82;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0xA;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
    case 1:
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x10) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        }
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0xB) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        }
        func_80089d54(arg0, arg1, arg2, 0x10040);
        func_80032b5c(arg0, 0x800);
        temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
        if ((s16)temp_v0 == -1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        return;
    }
}

void ovl20_80164d40(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x17B8, 0);
}

void ovl20_80164e20(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x17B8, 0);
}

void ovl20_80164f00(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x13E8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x17B8, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x328, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x38, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xC18) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1350, 0);
}

void ovl20_80165038(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_10;
    s32 temp_s2_11;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s2_9;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3328) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3E58) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3328) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x17B8, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0xEE8, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x4A0, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xD70, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x790, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x328, 0);
    temp_s2_9 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_9 + 0x38, 0);
    temp_s2_10 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_10 + 0x1350, 0);
    temp_s2_11 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_11 + 0xD70, 0);
}

void ovl20_8016524c(EnemyWork *arg0, u8 arg1) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s16, u8 *, SVec *);

    SVec sv;
    u8 *p3;

    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = (s16)(0xFC98 - (func_80033604() & 0xFF));
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    p3 = arg0->f234;
    sv.x = 0x80 - (func_80033604() & 0xFF);
    sv.y = (s16)(0xFC98 - (func_80033604() & 0xFF));
    sv.z = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p3 + 0x1B0, &sv);
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0xD70, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x790, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x4A0, &sv);
    }

    if (arg1) {
        {
            u8 *p = arg0->f234;
            func_80037780((((func_80033604() & 0xFF) << 2) + 0x17D0) | 0x040F0000, arg0->f66, p + 0x328, NULL);
        }
        p3 = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1FA0) | 0x040F0000, arg0->f66, p3 + 0x38, NULL);
    }
}

void ovl20_80165584(Work_u31 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR_u31 *);
    extern void func_80040e58(SVECTOR_u31 *, MATRIX_u31 *);
    extern S_c76b0_u31 D_800c76b0;

    SVECTOR_u31 v1;
    SVECTOR_u31 v2;
    SVECTOR_u31 v3;
    MATRIX_u31 mtx;
    s16 ang;

    switch (arg0->f2BF) {
    case 0:
        break;
    case 1:
        arg0->f2BF = 2;
        arg0->f2C0 = 0;
        arg0->f2C2 = func_80032d14((s16)arg0->f28, (s16)arg0->f30, (s16)D_800c76b0.f19AA8, (s16)D_800c76b0.f19AB0);
    case 2:
        v1.vx = 0;
        ang = arg0->f2C2;
        v1.vy = ang;
        v1.vz = 0;
        func_80040e58(&v1, &mtx);

        v1.vx = -(arg0->f2C0 * 200) - 200;
        v1.vy = 200;
        func_8004276c(&mtx, &v1, &v2);

        v1.vx = -200;
        v1.vy = 0;
        v1.vz = 0;
        func_8004276c(&mtx, &v1, &v3);

        {
            Part_u31 *p = arg0->f234;
            v1.vx = arg0->f28 + v2.vx;
            v1.vy = p->f50;
            v1.vz = arg0->f30 + v2.vz;
        }
        {
            s32 t = 0x1080 - (func_80033604() & 0xFF);
            func_80037780((t - arg0->f2C0 * 160) | 0x90000, ang, &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx - ((func_80033604() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz - ((func_80033604() & 0xFF) - 0x80);
        {
            u32 r0 = func_80033604();
            u32 r1 = func_80033604();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            func_80037780(hi | (t - arg0->f2C0 * 160), ang, &D_800e9028, &v1);
        }

        if (arg0->f2C0 == 1) {
            func_80037780(0x000A1000, (s16)(ang + 0x800), &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + (v3.vx << 1);
        v1.vz = arg0->f30 + v2.vz + (v3.vz << 1);
        {
            s32 t = 0x1080 - (func_80033604() & 0xFF);
            func_80037780((t - arg0->f2C0 * 160) | 0x90000, ang, &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx * 3 - ((func_80033604() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz * 3 - ((func_80033604() & 0xFF) - 0x80);
        {
            u32 r0 = func_80033604();
            u32 r1 = func_80033604();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            func_80037780(hi | (t - arg0->f2C0 * 160), ang, &D_800e9028, &v1);
        }

        if (arg0->f2C0++ >= 13) {
            arg0->f2BF = 0;
        }
        break;
    }
}
