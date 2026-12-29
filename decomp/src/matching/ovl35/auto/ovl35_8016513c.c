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

extern s32 func_80035b84();
extern s32 ovl35_D_801667e4[];void ovl35_8016513c(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (ovl35_D_801667e4)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
    func_80035b84(arg0);
}
