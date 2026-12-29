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

extern void func_8000cdf0(void *, s32);
extern void func_8000db90(void *);
extern void func_8000dcb0(void *);
extern s32 D_801127c8;
extern s32 D_801127cc;
extern s32 D_80112bf0;
extern s32 D_80112da0;
extern s32 D_80112f50;
extern s32 D_80113100;
extern s32 D_80139e60;

void func_8006b8a0(void) {
    if (D_801127c8 == 0) {
        func_8000dcb0(&D_80112da0);
    } else {
        func_8000db90(&D_80112da0);
    }
    if (D_801127cc != 0) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else if (D_80139e60 & 8) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else {
        func_8000cdf0(&D_80112bf0, 0x1E);
        func_8000cdf0(&D_80112f50, 0x1F);
        func_8000cdf0(&D_80113100, 0x1F);
        func_8000cdf0(&D_80112da0, 0x14);
    }
}
