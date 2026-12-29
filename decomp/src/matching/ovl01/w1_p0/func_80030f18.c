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

void func_80030f18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_t0;
    s32 var_v1;
    u8 **var_a0;
    u8 **var_a2;
    u8 *var_a1;
    u8 *var_a3;
    u8 temp_v0;

    var_a0 = arg0 + (arg1 * 4);
    var_t0 = arg4;
    var_a2 = arg2 + (arg3 * 4);
    if (var_t0 > 0) {
        do {
            var_a3 = *var_a0++;
            var_a1 = *var_a2++;
            for (var_v1 = arg5; var_v1 != 0; var_v1--) {
                *var_a1++ = *var_a3++;
            }
            var_t0 -= 1;
        } while (var_t0 > 0);
    }
}
