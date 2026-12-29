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

void func_800478dc(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (0xC))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0xE))) = (s16) arg4;
    (*(s16 *)((s8 *)(arg0) + (0x14))) = (s16) arg5;
    (*(s16 *)((s8 *)(arg0) + (0x16))) = (s16) arg6;
    (*(s16 *)((s8 *)(arg0) + (0x1C))) = (s16) arg7;
    (*(s16 *)((s8 *)(arg0) + (0x1E))) = (s16) arg8;
}
