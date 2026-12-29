/* @rodata_f64 0x4074000000000000=D_800b6a98 0x406e000000000000=D_800b6aa0 */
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

extern f32 D_801127f8;
extern f32 D_801127fc;
void func_8002691c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    D_801127f8 = (f32) ((f64) (f32) ((arg0 - arg2) - arg3) / 320.0);
    D_801127fc = (f32) ((f64) (f32) ((arg1 - arg4) - arg5) / 240.0);
}
