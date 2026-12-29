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

extern void func_80043620(void);
extern void (*ovl03_D_80160b4c[])(void);
extern u8 ovl03_D_80160c1d;

void ovl03_8015b488(void) {
    func_80043620();
    ovl03_D_80160b4c[ovl03_D_80160c1d]();
}
