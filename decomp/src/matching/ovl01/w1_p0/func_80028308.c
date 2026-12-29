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

s32 func_80028308(s32 arg0) {
    s32 var_v1;

    var_v1 = 0x1F;
    do {
        var_v1 -= 1;
    } while (var_v1 != -1);
    return arg0;
}
