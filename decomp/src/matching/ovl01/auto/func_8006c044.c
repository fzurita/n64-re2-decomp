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

extern s32 D_80112778;
extern u8 D_8011277c;
void func_8006c044(s32 arg0, s32 arg1) {
    D_80112778 = arg0;
    if (arg1 != 0) {
        D_8011277c = 5;
        return;
    }
    D_8011277c = 4;
}
