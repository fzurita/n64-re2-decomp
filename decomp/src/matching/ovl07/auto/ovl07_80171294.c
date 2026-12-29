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

extern s16 D_800e9184;
s32 ovl07_80171294(s32 arg0, s32 arg1) {
    s16 *temp_v0;

    temp_v0 = (s16 *)((unsigned char *)&D_800e9184 + (arg0 * 0x2C));
    *temp_v0 = (s16) arg1;
    return (s32) temp_v0;
}
