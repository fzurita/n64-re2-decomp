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
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} PlayerObj;

typedef struct {
    u8 pad0[0x19D3C];
    PlayerObj *f19D3C;
    u8 pad19D40[0x7C20];
    u16 f21960;
} S_800c76b0;

extern s32 func_80033144(s32, PlayerObj *);
extern S_800c76b0 D_800c76b0;

s32 func_80080e00(s32 arg0, s32 arg1, s32 arg2) {
    PlayerObj *p = D_800c76b0.f19D3C;

    if (p->f26F != 0) {
        return 0;
    }
    p->f1F2 -= arg1;
    D_800c76b0.f21960 -= arg1;
    p->f4.w = 0x02000000;
    if (arg2 & 2) {
        p->f4.b[1] = 2;
    }
    p->f4.b[1] += func_80033144(arg0, p);
    if (arg2 & 1) {
        if (p->f1F2 < 0) {
            p->f1F2 = 0;
            D_800c76b0.f21960 = 0;
        }
        return 0;
    }
    if (arg2 == 0) {
        if (p->f1F2 < 0) {
            p->f4.w = 0x03000000;
            return 2;
        }
        return 0;
    }
}
