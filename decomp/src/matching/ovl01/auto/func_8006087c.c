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

s32 func_8006087c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_a1;
    s16 var_v1;
    s32 temp_t0;

    temp_t0 = (arg2 + (arg0 - arg1)) & 0xFFF;
    temp_a1 = arg1 - arg2;
    if (temp_t0 < ((s32) (arg2 << 0x10) >> 0xF)) {
        (*(s16 *)(arg3)) = (s16) arg0;
        return 0;
    }
    var_v1 = temp_a1;
    if ((u32) temp_t0 < 0x801U) {
        var_v1 = temp_a1 + (arg2 * 2);
    }
    (*(s16 *)(arg3)) = var_v1;
    return 1;
}
