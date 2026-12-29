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

void func_80082474(u8 *arg0, u8 *arg1, s32 arg2) {
    u32 temp_v1;
    u8 *var_a0;
    u8 *var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_v1 = var_a0 + arg2;
    do {
        *var_a0 = *var_a1;
        var_a0 += 1;
        var_a1 += 1;
    } while ((u32) var_a0 < temp_v1);
}
