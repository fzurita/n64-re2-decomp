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
    u8 pad[0x19AE6];
    u16 f19ae6;
} S7ed40;

typedef struct {
    u8 pad[4];
    s32 f4;
} S7ed40Arg;

extern void func_80032ef4(S7ed40Arg *, s16, s32);
extern s32 func_80032f64(S7ed40Arg *, s16, s32);
extern S7ed40 D_800c76b0;

void func_8007ed40(S7ed40Arg *arg0) {
    if (func_80032f64(arg0, (s16)(D_800c76b0.f19ae6 + 0x800), 0x50) == 0) {
        arg0->f4 = 0x01000000;
    } else {
        func_80032ef4(arg0, (s16)(D_800c76b0.f19ae6 + 0x800), 0xA0);
    }
}
