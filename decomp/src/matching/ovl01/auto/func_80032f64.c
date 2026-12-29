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

s32 func_80032f64(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = (arg2 + (arg1 - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    if (temp_a1 < ((s16) arg2 * 2)) {
        return 0;
    }
    if ((u32) temp_a1 < 0x801U) {
        return (s16) arg2;
    }
    return (s32) -(s16) arg2;
}
