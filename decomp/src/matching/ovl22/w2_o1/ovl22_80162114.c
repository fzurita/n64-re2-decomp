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

extern s32 func_80059e00();
extern s32 D_800e1134;
void ovl22_80162114(void *arg0) {
    if (func_80059e00(arg0, 0) & 2) {
        D_800e1134 = 0x03000000;
    }
}
