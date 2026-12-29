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

void func_8002e044(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 *arg5) {
    (*(s32 (**)(void *, s32, s32, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x180)))) + (0xC)))(arg0, arg1, *arg2, arg4 + (*arg5 * 4));
    *arg5 += 1;
    *arg2 += 1;
}
