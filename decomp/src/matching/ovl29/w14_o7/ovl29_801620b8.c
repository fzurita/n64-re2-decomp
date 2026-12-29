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
        u8 pad0[0x298];
        void (*f298[0x40])(void *);
        void (*f398[0x40])(void *);
        u8 pad498[0x19A3C - 0x18498];
        u32 f1A3C;
    } s18000;
} GameState;

typedef struct {
    u8 b[15];
} Chunk15;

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
extern void func_80066288(void *, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl29_801689a0(void *);
extern void ovl29_80168ab0(void *);

extern GameState D_800c76b0;
extern Chunk15 ovl29_D_80169680;
extern s8 ovl29_D_801697e0;
extern s8 ovl29_D_801697e1;
extern s16 ovl29_D_801697e2;
extern s16 ovl29_D_801697e4;
extern u16 ovl29_D_801697e6;
extern u16 ovl29_D_801697e8;
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_801620b8(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Chunk15 sp20 = ovl29_D_80169680;
    Part178 *p;
    s32 i;

    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x1F2) = 0x2BC;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        *(s16 *)(arg0 + 0x1F2) = 0x258;
    }
    *(s8 *)(arg0 + 0x25D) = 3;
    *(s8 *)(arg0 + 0x1ED) = 0;
    *(s8 *)(arg0 + 0x1EE) = 0;
    *(s8 *)(arg0 + 0x1EF) = 0;
    *(s8 *)(arg0 + 0x25C) = 0;

    p = &(*(Part178 **)(arg0 + 0x234))[3];
    p->f134 = 0x20;
    p->f136 = 0x20;
    p->f138 = 0x264;
    p->f13A = 0x138;
    p->f130 = 0;
    p->f132 = 0;

    *(s8 *)(arg0 + 0x2B7) = 5;
    *(s16 *)(arg0 + 0x2C0) = 0x7D0;
    *(s8 *)(arg0 + 0x2B4) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s8 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2BA) = 0;
    *(s8 *)(arg0 + 0x2BC) = 0;
    *(s8 *)(arg0 + 0x2BD) = 0;
    *(s8 *)(arg0 + 0x2C2) = 0;
    *(u8 *)(arg0 + 0x2C3) = 0;
    *(s8 *)(arg0 + 0x2C4) = 0;
    ovl29_D_801697e0 = 0;
    ovl29_D_801697e1 = 0;
    ovl29_D_801697e2 = 0;
    ovl29_D_801697e4 = 0;
    ovl29_D_801697e6 = 0;
    ovl29_D_801697e8 = 0;
    ovl29_D_801697ea = 0;
    ovl29_D_801697eb = 0;
    *(s32 *)(arg0 + 0x284) = 1;
    *(s16 *)(arg0 + 0x2B8) = 0;
    *(s16 *)(arg0 + 0x130) = 0;
    *(s16 *)(arg0 + 0x134) = -0x5DC;
    *(s16 *)(arg0 + 0x136) = 0x384;
    *(s16 *)(arg0 + 0x13A) = 0x5DC;
    *(s16 *)(arg0 + 0x28A) = 0x320;
    *(u32 *)(arg0) |= 0x0C000000;
    *(s16 *)(arg0 + 0x138) = 0x384;
    *(s16 *)(arg0 + 0x12C) = 0x384;
    *(s16 *)(arg0 + 0x12E) = 0x384;
    *(s16 *)(arg0 + 0x132) = 0;
    *(s32 *)(arg0 + 0x1E8) = 0;
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_800339dc(arg0 + 0x208, 0, 0x03200384, 0, (u8 *)(*(Part178 **)(arg0 + 0x234)) + 0x4C);
    i = 18;
    D_800c76b0.s18000.f298[*(u8 *)(arg0 + 8) - 0x10] = ovl29_801689a0;
    D_800c76b0.s18000.f398[*(u8 *)(arg0 + 8) - 0x10] = ovl29_80168ab0;
    p = *(Part178 **)(arg0 + 0x234);
    *(u32 *)(arg0) |= 4;
    do {
        p->f60 = 0x808080;
        p++;
        i--;
    } while (i != 0);

    p = &(*(Part178 **)(arg0 + 0x234))[1];
    *(s16 *)(p->f120 + 0xC) = 0;
    func_80066288(arg0, p);

    p = &(*(Part178 **)(arg0 + 0x234))[2];
    *(s16 *)(p->f120 + 0xC) = 0;
    *(s16 *)(p->f120 + 0x10) = 0;
    func_80066288(arg0, p);

    *(s8 *)(arg0 + 5) = 7;
    *(s32 *)(arg0 + 0x1E8) = 0x13000000;
    func_80089d54(arg0, arg1, arg2, 0x100);

    p = &(*(Part178 **)(arg0 + 0x234))[2];
    *(s16 *)(p->f120 + 0xC) = 0x1000;
    *(s16 *)(p->f120 + 0x10) = 0;
    func_80066288(arg0, p);

    p = &(*(Part178 **)(arg0 + 0x234))[4];
    *(s16 *)(p->f120 + 0xC) = 0x1000;
    func_80066288(arg0, p);

    p = &(*(Part178 **)(arg0 + 0x234))[6];
    p->f00 |= 0x400;
    p->f124 = 0x800;
    p->f126 = 0x200;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[7];
    p->f00 |= 0x400;
    p->f124 = 0x800;
    p->f126 = 0x200;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[8];
    p->f00 |= 0x400;
    p->f124 = 0x800;
    p->f126 = 0x200;
    p->f128 = 0x800;

    p = &(*(Part178 **)(arg0 + 0x234))[3];
    p->f00 |= 0x400;
    p->f124 = 0x1000;
    p->f126 = 0x200;
    p->f128 = 0x1000;

    if ((*(u16 *)(arg0 + 0x1AA) & 0xFFF) == 2) {
        *(s16 *)(arg0 + 0x1F4) = 0x3C;
        *(s16 *)(arg0 + 0x1F2) = 0x1388;
        *(u32 *)(arg0) |= 2;
        *(u8 *)(arg0 + 0x2C3) |= (func_80033604() & 1) * 0x10;
        *(s8 *)(*(u8 **)(arg0 + 0x208) + 0xE) = 0;
        i = 18;
        p = *(Part178 **)(arg0 + 0x234);
        *(s8 *)(arg0 + 5) = 0;
        *(s8 *)(arg0 + 6) = 3;
        do {
            i--;
            p->f00 |= 0x4000;
            p++;
        } while (i != 0);
        (*(Part178 **)(arg0 + 0x234))[6].f00 &= ~0x400;
        (*(Part178 **)(arg0 + 0x234))[7].f00 &= ~0x400;
        (*(Part178 **)(arg0 + 0x234))[8].f00 &= ~0x400;
    }
    if ((*(u16 *)(arg0 + 0x1AA) & 0xFFF) == 3) {
        *(s16 *)(arg0 + 0x1F2) = 0x1388;
        *(u32 *)(arg0) |= 0xA;
        *(s8 *)(*(u8 **)(arg0 + 0x208) + 0xE) = 0;
        i = 18;
        p = *(Part178 **)(arg0 + 0x234);
        *(s8 *)(arg0 + 5) = 9;
        *(s8 *)(arg0 + 6) = 0;
        do {
            i--;
            p->f00 |= 0x4000;
            p++;
        } while (i != 0);
        (*(Part178 **)(arg0 + 0x234))[6].f00 &= ~0x400;
        (*(Part178 **)(arg0 + 0x234))[7].f00 &= ~0x400;
        (*(Part178 **)(arg0 + 0x234))[8].f00 &= ~0x400;
    }
}
