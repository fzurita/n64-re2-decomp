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

extern s32 func_80032e74();
s32 ovl26_80166d64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    u16 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) (temp_s1 + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
    temp_v0 = func_80032e74(arg0, arg1, arg2, (s16) arg3) << 0x10;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_s1;
    return temp_v0 >> 0x10;
}
