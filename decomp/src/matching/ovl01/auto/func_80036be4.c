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

extern s32 func_8008a994();
s32 func_80036be4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != arg1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = (u8) arg1;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = (s8) arg2;
    }
    return func_8008a994(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), (0x1000U / (u32) (arg2 + 1)) | (arg3 << 0x10)) != 0;
}
