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

void ovl02_801803e4(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_t0;
    s32 temp_t1;

    var_t0 = *arg0;
    temp_t1 = 0x10 << arg1;
    if (arg4 != 0) {
        var_t0 >>= 1;
    }
    if (arg2 > 0) {
        s32 next = var_t0 + 1;
        var_t0 = next + (((arg2 - 1) << arg1) + arg3);
        if (var_t0 >= temp_t1) {
            var_t0 -= temp_t1 * 2;
        }
    } else if (arg2 < 0) {
        s32 next = var_t0 - 1;
        var_t0 = next - (((-arg2 - 1) << arg1) + arg3);
        if (var_t0 < -temp_t1) {
            var_t0 += temp_t1 * 2;
        }
    }
    *arg0 = var_t0;
    if (arg4 != 0) {
        *arg0 = var_t0 * 2;
    }
}
