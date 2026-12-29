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

extern s32 func_800014ac();
extern void func_8008b0a4();
void func_80004594(void *arg0, s32 arg1) {
    func_800014ac((*(s32 *)((s8 *)(arg0) + (0x4C))));
    if (arg1 & 1) {
        func_8008b0a4(arg0);
    }
}
