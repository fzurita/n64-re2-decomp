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
} Part178;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, u32, s32, void *);
extern s32 func_80035dbc(void *, s32);
extern void func_80066288(void *, void *);
extern void func_80066554(void *, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl20_801620b4(void);
extern void ovl20_8016780c(void *);
extern void ovl20_80167ae4(void *);

extern GameState D_800c76b0;
extern s8 ovl20_D_80167fc0;
extern s8 ovl20_D_80167fc1;
extern s16 ovl20_D_80167fc2;
extern s16 ovl20_D_80167fc4;
extern u16 ovl20_D_80167fc6;
extern u16 ovl20_D_80167fc8;
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_801620d0(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Part178 *p;
    Part178 *base;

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

    p = &(*(Part178 **)(arg0 + 0x234))[4];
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

    base = *(Part178 **)(arg0 + 0x234);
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

    (*(Part178 **)(arg0 + 0x234))[2].f00 |= 0x4000;
    D_800c76b0.s18000.f284 = func_80035dbc(arg0, D_800c76b0.s18000.f284);
    *(void **)(arg0 + 0x2A4) = (void *)&ovl20_801620b4;
    if ((*(u16 *)(arg0 + 0x1AA) & 0xFFF) == 1) {
        *(s8 *)(arg0 + 5) = 1;
        *(u16 *)(arg0 + 0x1AA) = 0;
        *(u16 *)(arg0 + 0x2BA) |= 0x100;
        return;
    }
    *(u16 *)(arg0 + 0x1AA) |= 0x4000;
    p = &(*(Part178 **)(arg0 + 0x234))[1];
    *(s16 *)(p->f120 + 0xC) = 0x1000;
    *(s16 *)(p->f120 + 0x10) = 0;
    func_80066288(arg0, p);
    func_80066554(arg0, p);
    *(s32 *)(arg0 + 0x1E8) = 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x10100);
    *(s8 *)(arg0 + 5) = 8;

    p = &(*(Part178 **)(arg0 + 0x234))[2];
    p->f00 |= 0x400;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[3];
    p->f00 |= 0xC00;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[4];
    p->f00 |= 0xC00;
    p->f124 = 0;
    p->f126 = 0x1000;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[9];
    p->f00 |= 0x400;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[10];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[11];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[12];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[13];
    p->f00 |= 0x400;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[14];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[15];
    p->f00 |= 0xC00;
    p->f124 = 0x1000;
    p->f126 = 0;
    p->f128 = 0x1000;

    p = &(*(Part178 **)(arg0 + 0x234))[16];
    p->f00 |= 0x400;
    p->f124 = 0x400;
    p->f126 = 0xC00;
    p->f128 = 0x400;

    p = &(*(Part178 **)(arg0 + 0x234))[17];
    p->f00 |= 0xC00;
    p->f124 = 0x400;
    p->f126 = 0xC00;
    p->f128 = 0x400;

    p = &(*(Part178 **)(arg0 + 0x234))[18];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[19];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[20];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[21];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[22];
    p->f00 |= 0xC00;
    p->f124 = 0x800;
    p->f126 = 0xC00;
    p->f128 = 0x800;

    *(u8 *)(arg0 + 0x25C) |= 2;
}
