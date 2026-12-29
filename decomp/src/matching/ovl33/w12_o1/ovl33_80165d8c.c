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
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[0x40];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_80165d8c(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x02060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        arg0->f00 |= 2;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f206 = 5;
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
    case 2:
        arg0->f28 -= 0x64;
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if ((arg0->f1AC & 1) && arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f1E8 = 0x300;
            arg0->f1E0 = 0;
            func_80077adc(0x04020001, &arg0->f28);
            func_80077adc(0x02290001, &arg0->f28);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x01000300;
            arg0->f04.b.b2 = 4;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->f04.b.b2 = 5;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    }
    func_80032b5c(arg0, 0x800);
}
