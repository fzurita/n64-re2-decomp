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

void func_80047984(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (0x48))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (0x49))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x4A))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x4B))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x4C))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x4D))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x4E))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x4F))) = (s8) arg8;
}
