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

extern s32 func_80043988();
extern s32 D_800efd94;
extern s32 D_800efd9c;
extern s32 D_800efda0;
s32 func_80043868(s32 arg0, s32 arg1, s32 arg2) {
    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    while (arg1 != arg2) {
        arg0 = func_80043988(arg0, arg1, 0, 0);
        arg1 += 0x14;
    }
    return arg0;
}
