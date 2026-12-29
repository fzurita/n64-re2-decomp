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

extern s32 func_8004cf30();
extern s32 func_8008b048();
extern s32 D_8010b6c0;
s32 func_8004cfcc(s32 arg0) {
    s32 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &D_8010b6c0;
    do {
        *var_s0 = func_8004cf30(func_8008b048(4));
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 4);
    return arg0;
}
