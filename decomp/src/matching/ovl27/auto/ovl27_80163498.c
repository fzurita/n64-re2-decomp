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

extern s32 ovl27_D_80163dd0[];void ovl27_80163498(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
        ((s32 (*)()) (ovl27_D_80163dd0)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
    }
}
