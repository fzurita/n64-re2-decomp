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
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x46];
    u8 f1E9;
    u8 pad1EA[0xA2];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
} Work;

typedef struct {
    u8 pad00[0x19A88];
    u8 f19A88;
    u8 pad19A89[0x199];
    u8 f19C22;
    u8 pad19C23[0xCC];
    u8 f19CEF;
} GState;

extern s32 func_80032fac(void *, void *, s16, s32);
extern GState D_800c76b0;
extern s32 D_800e1158;

void ovl11_80165ea8(Work *arg0) {
    u32 d = arg0->f28C;

    if (arg0->f04.b.b2 == 3 &&
        d < 0x514U &&
        !(D_800c76b0.f19CEF & 0x80) &&
        arg0->f1E9 < 0xBU &&
        arg0->f1A2 == D_800c76b0.f19C22 &&
        D_800c76b0.f19A88 != 0xF) {
        if (!(arg0->f2B6 & 0x20) &&
            func_80032fac(arg0->f28, &D_800e1158, (s16)(arg0->f66 + 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            D_800c76b0.f19CEF |= 0x80;
        }
        if (!(arg0->f2B6 & 0x40) &&
            func_80032fac(arg0->f28, &D_800e1158, (s16)(arg0->f66 - 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            D_800c76b0.f19CEF |= 0x80;
        }
    }
}
