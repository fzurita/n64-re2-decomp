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
    u8 pad0[0x18290];
    s32 f18290;
    u8 pad1[0x19A5C - 0x18294];
    s32 f19a5c;
    u8 pad2[0x215FC - 0x19A60];
    s16 f215fc;
    u8 pad3[2];
    s16 f21600;
} S27148G;

extern s32 func_80083cec(s16);
extern S27148G D_800c76b0;
extern u8 D_800e9183;

void func_80027148(s32 arg0) {
    D_800c76b0.f21600 = D_800c76b0.f215fc;
    if (D_800c76b0.f215fc != arg0) {
        D_800c76b0.f215fc = arg0;
        D_800e9183 = 1;
        D_800c76b0.f19a5c |= 0x100000;
    }
    D_800c76b0.f18290 = func_80083cec(D_800c76b0.f215fc);
}
