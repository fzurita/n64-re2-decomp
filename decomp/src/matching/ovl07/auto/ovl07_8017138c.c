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

void ovl07_8017138c(s16 **arg0) {
    s16 *var_v1;
    u32 var_a1;

    var_v1 = *arg0;
    var_a1 = 0;
    do {
        *var_v1 = 0;
        var_a1 += 1;
        var_v1 += 1;
    } while (var_a1 < 0x140U);
    *arg0 = var_v1;
}
