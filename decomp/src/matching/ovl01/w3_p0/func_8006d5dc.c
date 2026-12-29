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
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad0[3];
    s8 f8;
    u8 pad1[0x13];
    u8 *f1C;
    u8 pad2[0xA0];
    u8 fC0[4][0x20];
    u8 *f140;
} Arg0;

extern u8 *D_80114f2c;

void func_8006d5dc(Arg0 *arg0, s32 arg1) {
    u8 *base = D_80114f2c;
    u32 off = ((u16 *)base)[arg1];

    arg0->f1C = base + off;
    arg0->f1 = 1;
    arg0->f140 = arg0->fC0[arg0->f2];
    arg0->f0 = 0;
    arg0->f4 = -1;
    arg0->f8 = -1;
}
