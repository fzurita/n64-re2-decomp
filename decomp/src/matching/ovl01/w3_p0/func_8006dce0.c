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
    u8 pad0[2];
    s8 f2;
    u8 pad1[5];
    s8 f8[4];
    u8 pad2[0x10];
    u8 *f1C;
    u8 pad3[0x80];
    u16 fA0[4][4];
} Arg0;

s32 func_8006dce0(Arg0 *arg0) {
    u8 *p = arg0->f1C++;
    s32 idx = arg0->f2;
    s8 sub;

    sub = ++arg0->f8[idx];
    arg0->fA0[idx][sub] = *(u16 *)(p + 2);
    return 1;
}
