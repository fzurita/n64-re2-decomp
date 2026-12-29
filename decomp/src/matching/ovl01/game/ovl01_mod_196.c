/* @rodata_f64 0x3ff0000000000000=D_800b99f8 */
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

extern s32 func_80040bb4(s32);
extern f32 func_800aa6b8(void *, void *, void *, void *, void *, s32);
extern f32 D_80119d88;
extern f32 D_80119d94;
extern f32 D_80119da0;
extern s32 D_80119dac;
extern s32 D_8013a170;

f32 func_80075878(s32 *arg0, s32 *arg1) {
    f32 temp_f2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;

    (*(f32 *)(&D_80119d88)) = (f32) arg0[0];
    (*(f32 *)((s8 *)(&D_80119d88) + 4)) = (f32) arg0[1];
    (*(f32 *)((s8 *)(&D_80119d88) + 8)) = (f32) arg0[2];
    (*(f32 *)(&D_80119d94)) = (f32) arg1[0];
    (*(f32 *)((s8 *)(&D_80119d94) + 4)) = (f32) arg1[1];
    (*(f32 *)((s8 *)(&D_80119d94) + 8)) = (f32) arg1[2];
    temp_s0 = arg1[0] - arg0[0];
    temp_s1 = arg1[1] - arg0[1];
    temp_s2 = arg1[2] - arg0[2];
    temp_f2 = (f32)(1.0 / (f64)(f32)func_80040bb4((temp_s0 * temp_s0) + (temp_s1 * temp_s1) + (temp_s2 * temp_s2)));
    (*(f32 *)(&D_80119da0)) = temp_f2 * (f32)temp_s0;
    (*(f32 *)((s8 *)(&D_80119da0) + 4)) = temp_f2 * (f32)temp_s1;
    (*(f32 *)((s8 *)(&D_80119da0) + 8)) = temp_f2 * (f32)temp_s2;
    return func_800aa6b8(&D_8013a170, &D_80119d88, &D_80119d94, &D_80119da0, &D_80119dac, 0x7F);
}
