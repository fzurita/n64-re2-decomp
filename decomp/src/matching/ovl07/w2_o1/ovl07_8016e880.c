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

extern s32 func_8004cd88();
extern s32 ovl07_8016e8d0();
extern s32 ovl07_8016fb54();
extern void (*ovl07_D_80171860[])(void);
extern u8 ovl07_D_80171dd9;
void ovl07_8016e880(void) {
    ovl07_8016e8d0();
    do {
        ovl07_D_80171860[ovl07_D_80171dd9]();
        ovl07_8016fb54();
        func_8004cd88(1);
    } while (1);
}
