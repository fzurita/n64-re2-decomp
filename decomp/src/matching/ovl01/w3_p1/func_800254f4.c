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
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S254f4;

extern u8 D_80018a80[];
extern u8 D_80018b50[];
extern s32 D_800c4ea0;
extern s32 D_800c52e0;
extern s32 D_800c56e4;
extern S254f4 *D_800c56f0;
extern s32 D_800c6058;

void func_800254f4(S254f4 *arg0) {
    u8 *p = D_80018a80;
    D_800c56f0 = arg0;
    arg0->f00 = 1;
    arg0->f0c = D_80018b50 - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f20 = &D_800c52e0;
    arg0->f08 = p;
    arg0->f24 = 0x400;
    arg0->f28 = D_800c4ea0;
    arg0->f2c = D_800c56e4;
    arg0->f30 = &D_800c6058;
    arg0->f38 = 0;
    arg0->f3c = 0;
}
