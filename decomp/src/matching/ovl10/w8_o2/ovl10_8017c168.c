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
    u8 pad00;
    u8 f01;
    u8 pad02[2];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 pad0D[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} Light;

typedef struct {
    u8 pad00[0x2C];
    Light *lights;
} LightTbl;

typedef struct {
    u8 pad00[0x12];
    u16 f12;
    u16 pad14;
    u16 f16;
    u16 pad18;
    u16 f1A;
} Ovl10Dat;

typedef struct {
    u8 pad00[0x16];
    u16 f16;
    u16 pad18;
    u16 f1A;
    u16 pad1C;
    u16 f1E;
} Mat;

typedef struct {
    u8 pad00[0x38];
    Mat mat;
} Obj;

typedef struct {
    u8 pad00[0x1827C];
    LightTbl *f1827C;
    u8 pad18280[0x1A34];
    Obj *f19CB4;
    u8 pad19CB8[0x7944];
    s16 f215FC;
} GState;

extern GState D_800c76b0;
extern Ovl10Dat ovl10_D_8017e708;

void ovl10_8017c168(void) {
    Ovl10Dat *d = &ovl10_D_8017e708;
    Light *p;
    Mat *m;

    p = &D_800c76b0.f1827C->lights[D_800c76b0.f215FC];
    m = &D_800c76b0.f19CB4->mat;
    p->f1C = d->f12 + 500;
    p->f1E = d->f16 + 3000;
    p->f20 = d->f1A + 500;
    p->f0A = 132;
    p->f0B = 132;
    p->f0C = 132;
    p->f26 = 8000;
    p->f10 = m->f16;
    p->f12 = m->f1A - 300;
    p->f14 = m->f1E;
    p->f04 = 120;
    p->f05 = 120;
    p->f06 = 120;
    p->f22 = 4000;
    p->f01 = 0;
    p->f07 = 0;
    p->f08 = 0;
    p->f09 = 0;
}
