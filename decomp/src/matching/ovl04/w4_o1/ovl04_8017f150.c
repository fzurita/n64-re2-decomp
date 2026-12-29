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

extern s32 func_8004a7c8();
extern s32 ovl04_D_8018025c;
extern u8 *ovl04_D_80180770;

void ovl04_8017f150(s32 arg0, s32 arg1) {
    if (ovl04_D_80180770[1] == 0) {
        func_8004a7c8(arg0, arg1, 0, 0, &ovl04_D_8018025c, 0);
    }
}
