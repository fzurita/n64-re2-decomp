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

extern u8 ovl32_D_80166f54;
void ovl32_8016698c(u8 arg0, s8 arg1, s8 arg2) {
    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + &ovl32_D_80166f54;
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}
