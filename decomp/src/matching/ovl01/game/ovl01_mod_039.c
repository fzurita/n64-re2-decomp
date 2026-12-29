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
    void (*fn0)(void *);
    void (*fn4)(void *, s32);
    u8 pad8[0xC];
    s32 f14;
} Vtable;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
} Sub174;

typedef struct {
    Vtable *vt;
    u8 pad4[0x20];
    s32 f24;
    u8 pad28[0x8C];
    u8 fB4[0x10];
    u8 fC4[0x10];
    u8 fD4[0x10];
    u8 padE4[0x4];
    s32 fE8;
    s32 fEC;
    u8 fF0;
    u8 padF1;
    s16 fF2;
    s16 fF4;
    u8 padF6[0x2];
    s32 fF8;
    u8 fFC;
    u8 padFD[0x3];
    s32 f100;
    u8 pad104[0x70];
    Sub174 *f174;
} Obj2aee0;

void func_8002aee0(Obj2aee0 *arg0) {
    s32 i;

    arg0->vt->f14 = 0x5E;
    arg0->vt->fn4(arg0, 1);
    if (arg0->f174->f50 != 0) {
        arg0->vt->f14 = 0x35;
        arg0->vt->fn0(arg0);
    }
    for (i = 0; i < 0x10; i++) {
        arg0->fB4[i] = 0;
        arg0->fC4[i] = 1;
        arg0->fD4[i] = 5;
    }
    arg0->fF2 = 1;
    arg0->fF4 = 1;
    arg0->fE8 = 0;
    arg0->f24 = 0;
    arg0->f100 = 0;
    arg0->fEC = 0;
    arg0->fF0 = 0;
    arg0->fF8 = 0;
    arg0->fFC = 0;
    arg0->f174->f50 = 1;
}
