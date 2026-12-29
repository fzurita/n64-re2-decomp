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

extern s32 func_800013b0();
extern s32 func_800013d4();
void *func_80004550(void *arg0, s32 arg1) {
    (*(s32 *)((s8 *)(arg0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x24))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x28))) = 0;
    func_800013b0(arg1);
    (*(s32 *)((s8 *)(arg0) + (0x4C))) = func_800013d4(0x8000);
    return arg0;
}
