/* Merged Pure-C TU: ovl32/ovl32_mod_01 (29 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x8];
    u8 f08[0x50];
    u8 f58[0x2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x41];
    u8 f1E9;
    u8 pad1EA[0x2E];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4D];
    u8 f2BD;
    u8 f2BE;
    u8 pad2BF[0x3];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work;
typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_c76b0;
typedef struct {
    u8 pad[0x2B8];
    void *f2B8;
} S_e1130;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;
typedef struct Part_u2 Part_u2;
struct Part_u2 {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0x64];
    u32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    u8 pad124[8];
    Part_u2 *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
};
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x8C];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part_u2 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    s32 f28C;
    u8 pad290[0x14];
    void (*f2A4)(void);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    s8 f2B7;
    s16 f2B8;
    u8 pad2BA[5];
    s8 f2BF;
    s8 f2C0;
    s8 f2C1;
    u8 pad2C2[2];
    s8 f2C4;
    s8 f2C5;
} Enemy;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x10];
} Ovl32Entry;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
} Unk19D44;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 f19A3C;
    u8 pad19A40[0x19D44 - 0x19A40];
    Unk19D44 *f19D44;
} GState;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f_19A3C;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CEF - 0x19C74];
    u8 f_19CEF;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 f207;
    u8 pad208[0x84];
    u32 f28C;
    u8 pad290[0x34];
    u8 f2C4;
} Work32;
typedef struct {
    u8 pad0[4];
    s32 f04_32;
} Work32Hdr;
typedef struct {
    u8 b[4][4];
} Table4x4;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} Sub120_u10;
typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f20;
    u8 pad24[0xFC];
    Sub120_u10 *f120;
    s16 f124;
    u8 pad126[0x52];
} Part32;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part32 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
} Work32_u10;
typedef struct {
    u8 pad0[0x19D44];
    Work32_u10 *f19D44;
    Work32_u10 *f19D48;
    Work32_u10 *f19D4C;
    Work32_u10 *f19D50;
} GameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
} SubObj;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0xE8];
    SubObj *f120;
    u8 pad124[0x54];
} Part_u14;
typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 pad07[0x5F];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part_u14 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    s8 f2B4;
    s8 f2B5;
} Work_u14;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x1F2];
    s16 f19C76;
    u8 pad19C78[0x2C];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u14 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState_u14;
typedef struct {
    u8 pad0[0x19A4E];
    u16 f19A4E;
    u8 pad19A50[0x2];
    u16 f19A52;
    u8 pad19A54[0x2];
    u16 f19A56;
} GState_u25;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x2];
    u16 f52;
    u8 pad54[0x2];
    u16 f56;
    u8 pad58[0x120];
} Part_u25;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part_u25 *f234;
} Work_u25;
typedef struct { s16 vx, vy, vz; } SVECTOR_u26;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 f4E; u8 pad50[2]; u16 f52; u8 pad54[2]; u16 f56; u8 pad58[0x120]; } Part_u26;
typedef struct { u8 pad0[0x66]; s16 f66; u8 pad68[0x1CC]; Part_u26 *f234; } Work_u26;
typedef struct { u8 pad0[0x19A4E]; u16 f19A4E; u8 pad19A50[2]; u16 f19A52; u8 pad19A54[2]; u16 f19A56; } GState_u26;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u27;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u27;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    Part_u27 *parts;
} Work_u27;
typedef struct {
    u8 pad00[0x19A4E];
    u16 f19A4E;
    u16 pad1;
    u16 f19A52;
    u16 pad2;
    u16 f19A56;
} GState_u27;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work_u28;

extern void (*ovl32_D_80166f10[])(Work *, s32, s32);
extern Ovl32Entry ovl32_D_80166f54[2];
extern s32 ovl32_D_80166f8c;
extern s32 ovl32_D_80166f90;
extern s32 ovl32_D_80166fa4;
extern s32 ovl32_D_80166fb8[][2];
extern const Table4x4 ovl32_D_80166e20;
extern s16 ovl32_D_80167500;
extern s32 D_800e1134;

extern void func_80033648(Work *);
extern void func_800349d0(Work *, s32, s16 *);
extern void func_80040e58(void *, void *);
extern void func_8004d3a0(void *, Work *);
extern void func_8004da40(Work *, void *);
extern void ovl32_80165670(Work *, Part *);
extern void ovl32_8016680c(Work *);
extern void ovl32_8016698c(s32, s32, s32);
extern void ovl32_801669b4(Work *, s32);
extern void ovl32_80166c40(Work *);
extern void ovl32_801655b4();
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80066288(Enemy *, Part_u2 *, Part_u2 *);
extern s32 ovl32_8016534c();
extern s32 ovl32_80165390();
extern s32 ovl32_80165568(Enemy *, s32);
extern s16 func_80032e74();
extern void func_80059e00();
extern void ovl32_801667c0(s32, s32);
extern void ovl32_8016676c(s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(Work_u14 *, s32, s32, s32);

void ovl32_80161cf0(Work *arg0) {
    extern u32 func_80033604(void);
    extern S_c76b0 D_800c76b0;
    extern S_e1130 D_800e1130;

    s32 pad[2];
    s16 sp18;
    Part *p;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f2C2 & 1) {
        if (--arg0->f2BD == 0xFF) {
            if (arg0->f2BE != 0) {
                arg0->f2BE--;
            }
            arg0->f2BD = 0xF;
            if (arg0->f2BE == 0) {
                arg0->f2C2 &= 0xFFFE;
            }
        }
    }

    ovl32_D_80166f10[arg0->f04](arg0, arg0->f1A4, arg0->f218);

    if (arg0->f2C5 != 0) {
        arg0->f2C5--;
    }

    if (!(arg0->f2C2 & 8)) {
        if (!(arg0->f1E9 & 0xF)) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(0, a, b);
        }
        if ((arg0->f1E9 & 0xF) == 7) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(1, a, b);
        }
    }

    ovl32_801669b4(arg0, 0);
    ovl32_801669b4(arg0, 1);
    ovl32_8016680c(arg0);
    ovl32_80166c40(arg0);
    func_80033648(arg0);
    ovl32_80165670(arg0, &arg0->f234[2]);

    sp18 = 0;
    arg0->f250 = &D_800e1130;
    func_800349d0(arg0, arg0->f66, &sp18);
    sp18 &= 0xFFF;
    if (sp18 > 0x800) {
        sp18 -= 0xFFF;
    }

    p = &arg0->f234[1];
    p->f5A += sp18;
    func_80040e58(p->f58, p->f08);
    p->f5A -= sp18;

    func_8004da40(arg0, &arg0->f28);
    arg0->f0D = 0xFF;
    func_8004d3a0(D_800e1130.f2B8, arg0);
}

void ovl32_80161fc0(void) {
    ovl32_801655b4();
}

void ovl32_80161fdc(Enemy *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(Enemy *, s32, s32, s32);
    extern GState D_800c76b0;

    s32 pad[10];
    Part_u2 *p;
    Part_u2 *p2;

    arg0->f04 = 0x01000000;
    arg0->f1F2 = 0x258;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = 0x190;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25C = 1;
    arg0->f25D = 1;
    arg0->f66 = 0;
    p = &arg0->f234[1];
    p->f134 = 8;
    p->f136 = 8;
    p->f138 = 0xD4;
    p->f13A = 0xD4;
    p->f130 = 0;
    p->f132 = 0;
    arg0->f28C = 0x7530;
    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2B8 = 0;
    arg0->f2B7 = 0;
    arg0->f2BF = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    ovl32_D_80166f54[0].f00 = 0;
    ovl32_D_80166f54[0].f01 = 0;
    ovl32_D_80166f54[0].f02 = 0;
    ovl32_D_80166f54[0].f03 = 0;
    ovl32_D_80166f54[0].f04 = 0;
    ovl32_D_80166f54[0].f06 = 0;
    ovl32_D_80166f54[0].f08 = 0;
    ovl32_D_80166f54[0].f0A = 0;
    ovl32_D_80166f54[1].f00 = 0;
    ovl32_D_80166f54[1].f01 = 0;
    ovl32_D_80166f54[1].f02 = 0;
    ovl32_D_80166f54[1].f03 = 0;
    ovl32_D_80166f54[1].f04 = 0;
    ovl32_D_80166f54[1].f06 = 0;
    ovl32_D_80166f54[1].f08 = 0;
    ovl32_D_80166f54[1].f0A = 0;
    arg0->f130 = -0x7D0;
    arg0->f134 = -0x5DC;
    arg0->f284 = 2;
    arg0->f132 = 0;
    arg0->f136 = 0x1770;
    arg0->f138 = 0x1770;
    arg0->f12C = 0x1770;
    arg0->f154 = -0x5DC;
    arg0->f13A = 0x5DC;
    arg0->f12E = 0x1770;
    arg0->f152 = 0;
    arg0->f150 = 0x898;
    arg0->f156 = 0x514;
    arg0->f158 = 0x514;
    arg0->f14C = 0x514;
    arg0->f14E = 0x514;
    arg0->f00 |= 8;
    arg0->f15A = 0x5DC;
    arg0->f00 |= 2;
    arg0->f28A = 0x1644;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f18298[arg0->f08 - 0x10] = &ovl32_8016534c;
    D_800c76b0.f18398[arg0->f08 - 0x10] = &ovl32_80165390;
    arg0->f00 |= 4;
    func_800339dc(arg0->f208, 0, 0x0FA00FA0, 0, (u8 *)arg0->f234 + 0x4C);
    arg0->f234->f00 |= 0x4000;
    if (D_800c76b0.f19D44->f2C == 0) {
        D_800c76b0.f18284 = ovl32_80165568(arg0, D_800c76b0.f18284);
    }
    arg0->f2A4 = &ovl32_80161fc0;
    p = &arg0->f234[0];
    p->fCC = 0x808080FF;
    p = &arg0->f234[1];
    p->fCC = 0x808080FF;

    p = &arg0->f234[2];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x708;
    p->f20 = 0x1194;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[3];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x320;
    p->f20 = 0x1F4;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[4];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[2];
    p->f00 = 1;
    p->f1C = 0x6A2;
    p->f20 = -0x576;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[5];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x598;
    p->f20 = -0xA83;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = 0x3FF;

    p = &arg0->f234[6];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x596;
    p->f20 = -0x8EC;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = -0x81E;

    p = &arg0->f234[2];
    p->f120->f0C = 0;
    p->f120->f10 = 0;
    func_80066288(arg0, p, p2);
    ((u8 *)arg0)[5] = 2;
}

void ovl32_801623b0(void *arg0) {
    ((s32 (*)()) (&ovl32_D_80166f8c)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void ovl32_801623e8(void *arg0, s32 arg1, s32 arg2) {
    if (((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 6) == 4) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
        return;
    }
    ((s32 (*)(void *)) (&ovl32_D_80166f90)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&ovl32_D_80166fa4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl32_80162484(void *arg0) {
    extern GlobalC76B0 D_800c76b0;

    u32 dist;
    s16 hit;

    dist = *(u32 *)((u8 *)arg0 + 0x28C);
    hit = func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x80);
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0x2328 && dist < 0x1770U && hit == 0 &&
        D_800c76b0.f_19CEF == 0 && D_800c76b0.f_19C72 <= 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x2C2) & 4)) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        func_80059e00(0x1F4, 0);
        D_800c76b0.f_19CEF |= 0x80;
        *(s8 *)((u8 *)arg0 + 0x2B4) = 4;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        D_800c76b0.f_19A3C |= 0x100;
    }
}

void ovl32_8016255c(Work32 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x1F00;
        arg0->f06 = 1;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x78;
        arg0->f207 = 0;
        if (arg0->f28 < 0x1F40 || arg0->f28C >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                return;
            }
            arg0->f207 = 1;
            arg0->f1F4 = 0xA;
        }
        arg0->f206 = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
        if (arg0->f28C < 0x1B58U) {
            arg0->f206 = 0;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0 && (func_80033604() & 3)) {
            func_80077d18(9, arg0);
        }
        if (!(arg0->f1F4 & 0xF)) {
            if (!(arg0->f207 & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (arg0->f28C < 0x1B58U) {
                        arg0->f206 = 0;
                    }
                    ovl32_801667c0(
                        buf[(func_80033604() & 0xFF) % (u32)cnt],
                        ovl32_D_80166fb8[arg0->f206][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                    );
                }
            }
        }
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            arg0->f207 |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && ((arg0->f2C4 >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                if ((func_80033604() & 3) && arg0->f28 < 0x2710) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28C >= 0x2711U) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28 >= 0x2329 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                }
                if (arg0->f28 < 0x1B58 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
            }
        }
        break;
    }
}

void ovl32_801628c8(void) {

}

void ovl32_801628d0(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_800334c8();
    extern u32 func_80033604(void);
    extern void func_80077d18();
    extern s32 func_80089d54();

    Table4x4 sp10 = ovl32_D_80166e20;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x05001F00;
        *(u8 *)(arg0 + 6) = 1;
        ovl32_8016676c(0xB01);
        func_80077d18(0xA, arg0);
        {
            u32 r = func_80033604();
            *(s8 *)(arg0 + 0x207) = ((s32)(r & 0xFF) >> (func_80033604() & 3)) & 3;
        }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 7) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xA) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x37) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x70B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3D) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x70B01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x5A) {
            func_80077d18(0xB, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        *(s16 *)(arg0 + 0x1E0) += *(s16 *)(arg0 + 0x1E0) >> 1;
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(s32 *)(arg0 + 0x28) < 0x2EE0) {
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 3;
        func_80077d18(0xA, arg0);
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(u8 *)(arg0 + 0x1E9) == 0x55) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x19) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x90B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x90B01);
        }
        break;
    }
}

void ovl32_80162ca4(void) {

}

void ovl32_80162cac(Work32_u10 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work32_u10 *, s32);
    extern void func_800334c8(Work32_u10 *, s32, s32, s32);
    extern void func_80077d18(s32, Work32_u10 *);
    extern s32 func_80089d54(Work32_u10 *, s32, s32, s32);
    extern GameState D_800c76b0;

    GameState *pG = &D_800c76b0;
    Part32 *p;
    Work32_u10 *w;
    s32 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        p = &arg0->f234[2];
        arg0->f25C &= ~2;
        p->f120->f0C = 0;
        p->f120->f10 = 0;
        p->f120->f14 = 0;
        p->f120->f18 = 0;
        if (arg0->f270 & 1) {
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            arg0->f28 = -9000;
            arg0->f30 = -23400;
            arg0->f1F4 = 0;
            arg0->f00 &= ~2;
            ovl32_D_80167500 = p->f20.h.lo;
            arg0->f2B4 = 3;
            arg0->f2B5 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 1:
        arg0->f1F4++;
        if (arg0->f1F4 == 10) {
            w = pG->f19D44;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 30) {
            w = pG->f19D4C;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D50;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
            func_80077d18(9, arg0);
        }
        if (arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 2;
            w = pG->f19D44; w->f04.b.b2 = 6;
            w = pG->f19D48; w->f04.b.b2 = 6;
            w = pG->f19D4C; w->f04.b.b2 = 6;
            w = pG->f19D50; w->f04.b.b2 = 6;
            func_80077d18(11, arg0);
            func_80077d18(10, arg0);
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        d = (u32)(d * 0x113F) >> 11;
        p[2].f120->f10 = d;
        break;
    case 3:
        arg0->f1F4 = 0;
        arg0->f04.b.b2 = 4;
        arg0->f1E8 = 0x03001F00;
        func_80077d18(9, arg0);
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 30) {
            w = pG->f19D44; w->f04.b.b2 = 8;
            w = pG->f19D48; w->f04.b.b2 = 8;
            w = pG->f19D4C; w->f04.b.b2 = 8;
            w = pG->f19D50; w->f04.b.b2 = 8;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 5;
            arg0->f1F4 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 45) {
            w = pG->f19D4C; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 56) {
            w = pG->f19D50; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 6;
            arg0->f1F4 = 0;
            arg0->f1E8 = 0x04001F00;
            w = pG->f19D44; w->f04.b.b2 = 7;
            w = pG->f19D48; w->f04.b.b2 = 7;
            w = pG->f19D4C; w->f04.b.b2 = 7;
            w = pG->f19D50; w->f04.b.b2 = 7;
            func_80077d18(11, arg0);
        }
        break;
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].f120->f10 = d;
        break;
    case 7:
        arg0->f234[2].f120->f10 = 0;
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 8;
        w = pG->f19D44; w->f04.b.b2 = 9;
        w = pG->f19D48; w->f04.b.b2 = 9;
        w = pG->f19D4C; w->f04.b.b2 = 9;
        w = pG->f19D50; w->f04.b.b2 = 9;
        func_80077d18(10, arg0);
    case 8:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 9:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 10;
        arg0->f1F4 = 0;
        func_80077d18(9, arg0);
    case 10:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 35) {
            w = pG->f19D4C; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 50) {
            w = pG->f19D50; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 11;
        }
        break;
    case 11:
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 12;
        w = pG->f19D44; w->f04.w = 0x010A0400;
        w = pG->f19D4C; w->f04.w = 0x010A0400;
        func_80077d18(10, arg0);
    case 12:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 13:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 14;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        arg0->f1F4 = 60;
        func_80077d18(9, arg0);
        ovl32_8016676c(0x601);
    case 14:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            arg0->f25C = 0;
            func_80077d18(10, arg0);
            func_80077d18(9, arg0);
        }
        break;
    }
}

void ovl32_80163430(void) {

}

void ovl32_80163438(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u8 arr[4];
    s32 i;
    u8 cnt;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        func_80077d18(0xB, arg0);
        *(u16 *)(arg0 + 0x1F6) = 0;
        *(s8 *)(arg0 + 0x207) = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
    case 1:
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x1F4) += 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0x32) {
                *(s8 *)(arg0 + 0x206) |= 1;
                func_80077d18(0xB, arg0);
            }
        }
        if (*(s8 *)(arg0 + 0x206) == 1) {
            *(s16 *)(arg0 + 0x1F4) -= 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0) {
                *(s8 *)(arg0 + 0x206) = 2;
                func_80077d18(0xA, arg0);
            }
        }
        *(u16 *)(arg0 + 0x1E0) = *(u16 *)(arg0 + 0x1F4);
        if (*(s32 *)(arg0 + 0x28) > 0xFA0) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x1F4);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (!(*(u16 *)(arg0 + 0x1F6) & 0x1F)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = *(u8 *)(arg0 + 0x2C4);
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (*(u32 *)(arg0 + 0x28C) < 0x1B58U) {
                    *(s8 *)(arg0 + 0x207) = 0;
                }
                ovl32_801667c0(
                    arr[(u32)(func_80033604() & 0xFF) % cnt],
                    ovl32_D_80166fb8[*(s8 *)(arg0 + 0x207)][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                );
            }
        }
        *(u16 *)(arg0 + 0x1F6) += 1;
        break;
    }
}

void ovl32_80163698(void) {

}

void ovl32_801636a0(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);
    extern void func_80077d18(s32, Work_u14 *);
    extern s32 func_80089d54(Work_u14 *, s32, s32, s32);
    extern GState_u14 D_800c76b0;
    extern s32 D_800e1130;

    SVECTOR sp10;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        D_800c76b0.f19CD0 = arg0;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1134 = 0x06000000;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f26F |= 0x80;
        arg0->f00 |= 0x1000;
        D_800c76b0.f19A80 |= 0x1002;
        D_800c76b0.f19C76 = arg0->f66 + 0x800;
        func_80077d18(6, arg0);
    case 1:
        if (arg0->f1E8.b.b1 == 0xA) {
            func_80077d18(7, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f1E8.b.b1 < 0x1E) {
            Part_u14 *p = arg0->f234;
            u32 r;
            sp10.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vy = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            r = func_80033604();
            func_80037780(((r & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x17D0), arg0->f66, &p[4].f38, &sp10);
        }
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8.w = 0x02000700;
        arg0->f06 = 3;
        func_80077d18(0xA, arg0);
        arg0->f1F6 = 0x96;
    case 3:
        {
            Part_u14 *p;
            func_80089d54(arg0, arg1, arg2, 0x200);
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
            }
            p = &arg0->f234[2];
            if (arg0->f1F6 == 0 && p->f120->f0C < 0x1770) {
                arg0->f2B4 = 0;
                arg0->f2B5 = 0;
            }
        }
        break;
    }
}

void ovl32_80163924(void) {

}

void ovl32_8016392c(void) {

}

void ovl32_80163934(void) {

}

void ovl32_8016393c(void) {

}

void ovl32_80163944(void) {

}

void ovl32_8016394c(void) {

}

void ovl32_80163954(void) {

}

void ovl32_8016395c(void) {

}

void ovl32_80163964(void) {

}

void ovl32_8016396c(void) {

}

void ovl32_80163974(Work_u25 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);
    extern GState_u25 D_800c76b0;

    SVECTOR sp10;
    Part_u25 *p;
    void *m;

    p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    m = &p->f38;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    func_80037780(((func_80033604() & 0xFF) * 4) | 0x040F1000, arg0->f66, m, &sp10);
    sp10.vx += 0x320;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    sp10.vx -= 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x32C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x7F4;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
}

void ovl32_80163bbc(Work_u26 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s16, void *, SVECTOR_u26 *);
    extern GState_u26 D_800c76b0;

    SVECTOR_u26 sp10;
    Part_u26 *p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx += 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2710) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx -= 0x320;
    sp10.vz -= 0x264;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz += 0x4C8;
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz - 0x364) + ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz + 0x100) - ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
}

void ovl32_80163ddc(Work_u27 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u27 *);
    extern GState_u27 D_800c76b0;

    SVECTOR_u27 sv;
    Part_u27 *p;

    p = &arg0->parts[2];
    sv.vx = D_800c76b0.f19A4E - p->f4E;
    sv.vy = D_800c76b0.f19A52 - p->f52;
    sv.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780(0x05042710, arg0->rot_y, p->f38, &sv);
    func_80037780(((func_80033604() & 0xFF) << 2) | 0x040F1000, arg0->rot_y, p->f38, &sv);
}

void ovl32_80163e98(Work_u28 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);

    SVECTOR sp10;
    u8 *p1;
    u8 *p2;

    p1 = arg0->f234;
    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x934 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
    p1 += 0x38;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xEAC - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x510 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    sp10.vx = 0xD71 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xB28 - (func_80033604() & 0xFF) * 2;
    sp10.vz = -0x450 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x6CD - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    p2 = arg0->f234;
    sp10.vx = 0x6B8 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    p2 += 0x1B0;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1A28) | 0x06000000, arg0->f66, p2, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x040F0000, arg0->f66, p2, &sp10);
}
