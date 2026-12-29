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

extern s32 func_80037780();
void ovl16_80166e8c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}
