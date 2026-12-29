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
    s16 f00;
    s16 f02;
    u8 pad0[0x28 - 4];
    s8 f28;
    u8 pad1[0x3C - 0x29];
} S79344;

extern void func_80079260(s32);
extern S79344 D_8011a37c[];

void func_80079344(s16 arg0, s16 arg1, s16 arg2) {
    S79344 *base = D_8011a37c;
    S79344 *p = &base[arg0];

    if (p->f28 != 0) {
        s16 avg = (arg1 + arg2) >> 1;
        p->f02 = avg;
        p->f00 = avg;
        func_80079260(arg0);
    }
}
