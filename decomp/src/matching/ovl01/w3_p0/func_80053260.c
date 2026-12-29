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
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u8 pad[6];
    s8 fE;
    s8 fF;
} Sub300;

typedef struct {
    u8 pad0[2];
    s8 f2;
    s8 f3;
    u8 pad1[0x2DA];
    s8 f2DE;
    u8 pad2[0x21];
    Sub300 f300;
    u8 pad3[0xF];
    s8 f31F;
} S53260;

typedef struct {
    u16 f0;
    u16 f2;
} S_c280;

extern S_c280 D_8010c280;
extern S53260 *D_8010d940;

void func_80053260(s8 arg0, s16 arg1, s16 arg2, s8 arg3) {
    S53260 *p = D_8010d940;
    Sub300 *q = &p->f300;
    u16 v2;

    q->fE = arg3;
    q->fF = arg0;
    p->f300.f0 = D_8010c280.f0 + 0x30;
    v2 = D_8010c280.f2;
    do {
        q->f4 = arg1;
        q->f6 = arg2;
    } while (0);
    q->f2 = v2 + 0x8E;
    p->f31F = arg0;
    p->f2 = 1;
    p->f3 = 0;
    p->f2DE = 0;
}
