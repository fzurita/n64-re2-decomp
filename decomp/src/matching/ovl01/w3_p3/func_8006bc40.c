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

extern s32 func_8000c9e0();
extern volatile s32 D_801127e0;
extern volatile s32 D_801127e8;
extern s32 D_80139f90;
s32 func_8006bc40(s32 arg0) {
    if (arg0 != 0) {
        return 0;
    }
    if (D_801127e8 != D_801127e0) {
        while (D_801127e8 != D_801127e0) {
            func_8000c9e0(&D_80139f90, &D_801127e8, 1);
        }
    }
    return 1;
}
