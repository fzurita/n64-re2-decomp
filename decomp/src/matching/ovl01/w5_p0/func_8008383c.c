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
    s16 f4;
    s16 f6;
} S8_8383c;

extern void func_80040cf4(s32, void *);
extern void func_80040e58(void *, void *);
extern void func_8004276c(void *, s32, s32);
extern void func_80082200(void *, s32, s32);

void func_8008383c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    S8_8383c sp10;
    s32 sp18[8];

    func_80082200(&sp10, 0, sizeof(sp10));
    sp10.f2 = arg0;
    func_80040e58(&sp10, sp18);
    func_80040cf4(arg1, sp18);
    func_8004276c(sp18, arg2, arg3);
}
