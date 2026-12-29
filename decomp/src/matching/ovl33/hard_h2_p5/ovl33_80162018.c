typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct Work Work;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
} ParentWork;

typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void (*f18298[0x40])(void);
    void (*f18398[0x40])(void);
    u8 pad18498[0x18A0];
    Work *f19D38[2];
    ParentWork *f19D40;
} GameState;

struct Work {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xF8];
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
    u8 pad15C[0x10];
    s16 f16C;
    s16 f16E;
    s16 f170;
    s16 f172;
    s16 f174;
    s16 f176;
    s16 f178;
    s16 f17A;
    u8 pad17C[0x10];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0xE];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    u8 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[1];
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x18];
    void (*f2A4)(void);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    u8 pad2B6[6];
    s16 f2BC;
    s8 f2BE;
    s8 f2BF;
    s16 f2C0;
};

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80040e58(s16 *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl33_80161fe8(void);
extern void ovl33_80165bc4(void);
extern void ovl33_801664dc(void);
extern s32 ovl33_801665e8(Work *, s32);
extern Work *ovl33_80166a34(s32, Work *);

extern GameState D_800c76b0;
extern SVECTOR ovl33_D_801670d8[];

void ovl33_80162018(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    MATRIX mat;
    s32 i;
    u8 *parts;
    Work *child;
    GameState *gs = &D_800c76b0;

    *(s32 *)&arg0->f04 = 0x01000000;
    arg0->f1F2 = -1;
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f25C = 0;
    arg0->f25D = 3;
    arg0->f2B5 = 0;
    arg0->f2BC = 0;
    arg0->f2BE = 0;
    arg0->f2C0 = 0;
    arg0->f2BF = 0;
    arg0->f284 = 0;

    arg0->f130 = 0;
    arg0->f134 = -0x1F4;
    arg0->f132 = 0;
    arg0->f136 = 0x1F4;
    arg0->f13A = 0x1F4;
    arg0->f138 = 0x1F4;
    arg0->f12C = 0x1F4;
    arg0->f12E = 0x1F4;

    arg0->f150 = 0;
    arg0->f154 = -0x1F4;
    arg0->f152 = 0;
    arg0->f156 = 0x4B0;
    arg0->f15A = 0x1F4;
    arg0->f158 = 0x4B0;
    arg0->f00 |= 8;
    arg0->f14C = 0x4B0;
    arg0->f14E = 0x4B0;

    arg0->f176 = 0x258;
    arg0->f178 = 0x258;
    arg0->f16C = 0x258;
    arg0->f16E = 0x258;
    arg0->f196 = 0x2BC;
    arg0->f198 = 0x2BC;
    arg0->f18C = 0x2BC;
    arg0->f18E = 0x2BC;

    arg0->f170 = 0;
    arg0->f174 = -0x1F4;
    arg0->f172 = 0;
    arg0->f17A = 0x1F4;
    arg0->f190 = 0;
    arg0->f194 = -0x1F4;
    arg0->f192 = 0;
    arg0->f19A = 0x1F4;

    func_800339dc(arg0->f208, 0, 0, 0, arg0->f234 + 0x4C);

    for (i = 3; arg0 != gs->f19D38[i]; i++) {
    }
    arg0->f2B4 = i - 3;

    if (arg0->f1AA == 8) {
        arg0->f284 = 4;
        arg0->f136 = 0x320;
        arg0->f138 = 0x320;
        arg0->f12C = 0x320;
        arg0->f12E = 0x320;
        arg0->f156 = 0x258;
        arg0->f158 = 0x258;
        arg0->f14C = 0x258;
        arg0->f14E = 0x258;
        arg0->f176 = 0x258;
        arg0->f178 = 0x258;
        arg0->f16C = 0x258;
        arg0->f16E = 0x258;
        arg0->f196 = 0x258;
        arg0->f198 = 0x258;
        arg0->f18C = 0x258;
        arg0->f18E = 0x258;
        return;
    }

    arg0->f28A = 0x320;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x100);

    D_800c76b0.f18298[arg0->f08 - 0x10] = ovl33_80165bc4;
    D_800c76b0.f18398[arg0->f08 - 0x10] = ovl33_801664dc;
    arg0->f00 |= 0xC;
    parts = arg0->f234;
    *(u32 *)(parts + 0xCC) = 0x808080FF;
    *(u32 *)(parts + 0x000) |= 0x4400;
    *(s16 *)(parts + 0x124) = 0;
    *(s16 *)(parts + 0x126) = 0x1000;
    *(s16 *)(parts + 0x128) = 0x1000;
    *(u32 *)(parts + 0x178) |= 0x4800;
    *(s16 *)(parts + 0x29C) = 0;
    *(s16 *)(parts + 0x29E) = 0x1000;
    *(s16 *)(parts + 0x2A0) = 0x1000;
    *(u32 *)(parts + 0x2F0) |= 0x4800;
    *(s16 *)(parts + 0x414) = 0;
    *(s16 *)(parts + 0x416) = 0x1000;
    *(s16 *)(parts + 0x418) = 0x1000;
    *(u32 *)(parts + 0x468) |= 0x4800;
    *(s16 *)(parts + 0x58C) = 0;
    *(s16 *)(parts + 0x58E) = 0x1000;
    *(s16 *)(parts + 0x590) = 0x1000;
    if (arg0->f2C == 0) {
        D_800c76b0.f18284 = ovl33_801665e8(arg0, D_800c76b0.f18284);
    }

    arg0->f2A4 = ovl33_80161fe8;
    if ((arg0->f1AA & 0xFFF) == 0) {
        sv = ovl33_D_801670d8[i];
        func_80040e58(&gs->f19D40->f64, &mat);
        func_8004276c(&mat, &sv, &sv);
        arg0->f28 = gs->f19D40->f28 + sv.vx;
        arg0->f2C = gs->f19D40->f2C + sv.vy;
        arg0->f30 = gs->f19D40->f30 + sv.vz;
    }

    arg0->f05 = 8;
    child = ovl33_80166a34(0x34, arg0);
    child->f00 = 0;
    child->f1AA = 8;
    ovl33_80162018(child, arg1, arg2);
    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->f05 = 0xF;
        arg0->f2B5 = 1;
    }
}
