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
    u8 pad0[12];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx10;

typedef struct {
    Vtx10 *f00;
    u8 pad04[10];
    s16 f0E;
} SubS0;

typedef struct {
    u8 pad0[4];
    SubS0 *f04;
    SubS0 *f08;
} SubC4_8;

typedef struct {
    u8 pad0[8];
    SubC4_8 *f08;
} SubC4;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    SubC4 *f4C;
    u8 pad50[0xC];
    u16 f5C;
    u16 f5E;
    void *f60;
    s32 f64;
} Arg4f9f0;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x6C - 9];
    u32 f6C;
    u8 pad70[8];
    u8 f78[0x40];
    s32 fB8;
    s32 fBC;
    s32 fC0;
    SubC4 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    void *fD8;
    s32 fDC;
    u8 padE0[0x290 - 0xE0];
    s32 f290;
    s32 f294;
    s32 f298;
    SubC4 *f29C;
    u8 pad2A0[0xC];
    u16 f2AC;
    u16 f2AE;
    void *f2B0;
    s32 f2B4;
    u8 pad2B8[0x364 - 0x2B8];
    s16 *f364;
} Ent368;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04[2];
} Entry8;

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x215F8 - 0x18288];
    u16 f215F8;
    u16 f215FA;
} GlobalC76B0;

extern void func_8000de9c(s32, void *, s32);
extern s32 func_80031b80(void *, s32);
extern GlobalC76B0 D_800c76b0;
extern Ent368 D_800e18f8[];
extern s16 D_8010bb00[];

void func_8004f9f0(s32 arg0, Arg4f9f0 *arg1) {
    Ent368 *e = &D_800e18f8[arg0];
    s16 *p;
    s16 key;
    s32 f44;

    e->fB8 = arg1->f40;
    e->fBC = arg1->f44;
    e->fC0 = arg1->f48;
    e->fC4 = arg1->f4C;
    e->fD4 = arg1->f5C;
    e->fD6 = arg1->f5E;
    e->fDC = arg1->f64;
    e->fD8 = arg1->f60;

    e->f290 = arg1->f40;
    e->f294 = arg1->f44;
    e->f298 = arg1->f48;
    e->f29C = arg1->f4C;
    e->f2AC = arg1->f5C;
    e->f2AE = arg1->f5E;
    e->f2B4 = arg1->f64;
    e->f2B0 = arg1->f60;

    if (e->fC4 != NULL) {
        e->f2B0 = e->fC4->f08;
        D_800c76b0.f18284 = func_80031b80(e->f78, D_800c76b0.f18284);
    } else {
        e->f2B0 = NULL;
    }

    *(s32 *)((u8 *)e + 0x290) = arg1->f40;
    f44 = arg1->f44;
    *(s32 *)((u8 *)e + 4) = 0;
    e->f6C = 0x808080;
    e->fDC = -1;
    e->f294 = f44;
    p = D_8010bb00;
    key = ((D_800c76b0.f215F8 + 1) << 12) + (D_800c76b0.f215FA * 16);
    e->f364 = NULL;
    while (p[0] != -1) {
        if (p[0] == key && arg0 == p[1]) {
            e->f364 = &p[2];
            e->f08 = 1;
            break;
        }
        p += 4;
    }

    if (e->f08 == 1) {
        SubC4_8 *sub = e->fC4->f08;
        SubS0 *s0 = sub->f08;
        s32 i;
        Vtx10 *vp;

        sub->f04 = s0;
        if (e->fC0 != 0) {
            func_8000de9c(e->fC0, s0->f00, s0->f0E * 16);
        }
        i = s0->f0E;
        vp = s0->f00;
        while (--i != -1) {
            vp->r = 0xFF;
            vp->g = 0xFF;
            vp->b = 0xFF;
            vp->a = 0xFF;
            vp++;
        }
    }
}
