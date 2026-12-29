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

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
} S837d0A;

extern void func_80082200(void *, s32, s32);
extern void func_80040e58(void *, void *);
extern void func_8004276c(void *, s32, s32);

void func_800837d0(s16 arg0, s32 arg1, s32 arg2) {
    S837d0A sp10;
    u8 sp18[32];

    func_80082200(&sp10, 0, 8);
    sp10.f2 = arg0;
    func_80040e58(&sp10, sp18);
    func_8004276c(sp18, arg1, arg2);
}
