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

extern void func_8004226c(s32, s32, void *);
extern void func_800424bc(void *, s32);

s32 func_80040cf4(s32 arg0, s32 arg1) {
    u8 sp10[32];

    func_8004226c(arg0, arg1, sp10);
    func_800424bc(sp10, arg1);
    return arg1;
}
