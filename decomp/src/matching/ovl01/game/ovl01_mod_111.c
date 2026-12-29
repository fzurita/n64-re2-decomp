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

extern s32 func_80040bb4();
s32 func_80040aa8(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;

    temp_v0_2 = (*(s32 *)(arg0));
    temp_v0_3 = (*(s32 *)((s8 *)(arg0) + (4)));
    temp_v0_4 = (*(s32 *)((s8 *)(arg0) + (8)));
    temp_v0 = func_80040bb4((temp_v0_2 * temp_v0_2) + (temp_v0_3 * temp_v0_3) + (temp_v0_4 * temp_v0_4));
    (*(s32 *)(arg1)) = (s32) ((s32) ((*(s32 *)(arg0)) << 0xC) / temp_v0);
    (*(s32 *)((s8 *)(arg1) + (4))) = (s32) ((s32) ((*(s32 *)((s8 *)(arg0) + (4))) << 0xC) / temp_v0);
    (*(s32 *)((s8 *)(arg1) + (8))) = (s32) ((s32) ((*(s32 *)((s8 *)(arg0) + (8))) << 0xC) / temp_v0);
    return temp_v0;
}
