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

void ovl14_801630bc(void *arg0) {
    s32 *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    do {
        var_a1 += 1;
        *var_v1 |= 0x8000;
        var_v1 += 0x5E;
    } while (var_a1 < 0x16U);
}
