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
    u8 pad[0x34];
    s16 f34;
    s16 f36;
    s16 f38;
} S39b5c_a;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    s8 f04;
    s8 f05;
    u8 pad06[0x2a];
    s32 f30;
    s32 f34;
    s32 f38;
} S39b5c_b;

extern S39b5c_a *D_800ebb94;
extern S39b5c_b D_80131780;

void func_80039b5c(s8 arg0, s8 arg1, s8 arg2) {
    D_80131780.f30 = D_800ebb94->f34;
    D_80131780.f34 = D_800ebb94->f36;
    D_80131780.f38 = D_800ebb94->f38;
    D_80131780.f03 = arg0;
    D_80131780.f04 = arg1;
    D_80131780.f05 = arg2;
    D_80131780.f02 = 0;
    D_80131780.f01 = 0x11;
}
