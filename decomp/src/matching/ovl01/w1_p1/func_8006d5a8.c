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

extern u8 D_800c76b0[];
extern s32 D_800dfb60[];
void func_8006d5a8(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v0 = D_800dfb60;
    var_v1 = 0x20;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    D_800c76b0[0x20F54] = 0;
}
