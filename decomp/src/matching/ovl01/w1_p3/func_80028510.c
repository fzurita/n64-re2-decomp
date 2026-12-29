typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { s32 f0, f4, f8, fc; s32 arr[16]; } Sub174;
typedef struct { void (*fn)(void); u8 pad[0x10]; s32 f14; s32 f18; } Err;
typedef struct { Err *err; u8 pad[0x170]; Sub174 *f174; } Ctx;
void func_80028510(Ctx *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xFE) {
        arg0->f174->fc = arg2;
        return;
    }
    if ((u32)(arg1 - 0xE0) < 0x10U) {
        arg0->f174->arr[arg1 - 0xE0] = arg2;
        return;
    }
    arg0->err->f14 = 0x3C;
    arg0->err->f18 = arg1;
    arg0->err->fn();
}