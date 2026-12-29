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

extern s32 func_80066288();
s32 ovl30_80167bd8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178);
    (*(s16 *)((s8 *)(((arg2 * 4) + (*(s32 *)((s8 *)(temp_a1) + (0x120))))) + (0xC))) = (s16) arg3;
    return func_80066288(arg0, (s32) temp_a1);
}
