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
    u8 pad[0x19A40];
    u8 f19a40;
} S74bac;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S74bacArg;

extern S74bac D_800c76b0;
extern u8 D_80131780;

s32 func_80074bac(S74bacArg *arg0) {
    u8 b3 = arg0->f3;
    u8 b1 = arg0->f1;
    D_80131780 = 7;
    D_800c76b0.f19a40 = b1 + (b3 << 4);
    return 0;
}
