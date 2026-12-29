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

u8 *func_80082224(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 var_v1;
    u8 *var_a1;
    u8 *var_a3;

    var_a1 = arg1;
    var_a3 = arg0;
    var_v1 = 0;
    if (arg2 != 0) {
        do {
            *var_a3 = *var_a1;
            if (*var_a1 != 0) {
                var_a1 += 1;
            }
            var_v1 += 1;
            var_a3 += 1;
        } while (var_v1 < arg2);
    }
    return arg0;
}
