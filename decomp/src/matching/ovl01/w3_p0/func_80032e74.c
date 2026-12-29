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

extern s32 func_80032d14();

s32 func_80032e74(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_v1;
    s32 a3;

    temp_v1 = (arg3 + (func_80032d14((s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))), (s32) arg1, (s32) arg2) - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    a3 = (s16) arg3;
    if (temp_v1 < (a3 * 2)) {
        return 0;
    }
    if ((u32) temp_v1 < 0x801U) {
        return a3;
    }
    return -a3;
}
