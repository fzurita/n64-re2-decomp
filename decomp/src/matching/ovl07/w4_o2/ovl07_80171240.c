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

extern void func_80026910(u16);
extern u16 ovl07_D_80171cd8[];
extern u8 ovl07_D_80171dda;
void ovl07_80171240(u8 arg0) {
    s32 s0;
    func_80026910(ovl07_D_80171cd8[arg0]);
    if (s0 == -1) {
        ovl07_D_80171dda |= 1;
    }
}
