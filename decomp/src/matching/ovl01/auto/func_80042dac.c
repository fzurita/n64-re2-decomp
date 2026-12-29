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

extern s32 D_80139a64;
void func_80042dac(s32 arg0) {
    s32 *var_a0;
    s32 *var_a1;
    s32 temp_v0;
    s32 var_v1;

    var_a1 = &D_80139a64;
    var_v1 = 2;
    var_a0 = arg0 + 0x14;
    do {
        temp_v0 = *var_a0;
        var_a0 += 1;
        var_v1 -= 1;
        *var_a1 = temp_v0;
        var_a1 += 1;
    } while (var_v1 != -1);
}
