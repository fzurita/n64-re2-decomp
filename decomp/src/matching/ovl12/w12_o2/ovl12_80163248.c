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
    u8 pad00[1];
    s8 f01;
    u8 pad02[3];
    u8 f05;
    s8 f06;
    s8 f07;
} Sub2B4;

typedef struct {
    u32 f00;
    u8 pad04;
    u8 f05;
    union {
        s16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4 f2B4;
} Work;

extern void func_80032bd8(Work *, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern u8 ovl12_D_80166c80[];

void ovl12_80163248(Work *arg0, s32 arg1, s32 arg2) {
    Sub2B4 *sub = &arg0->f2B4;

    switch (arg0->f06.b.f07) {
    case 0:
        arg0->f06.b.f07 = 1;
        arg0->f1E8.w = 0x16000F00;
        arg0->f1F4 = 0;
        arg0->f1E0 >>= 2;
        sub->f06 = 0;
        sub->f07 = 4;
    case 1:
        func_80032bd8(arg0, 0x800, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f06.b.f07 = 2;
            arg0->f2B4.f01 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f00 = (arg0->f00 & ~0x10000000) | 0x04000000;
            func_80077d18(0xA, arg0);
        }
        if (arg0->f1E8.b.b1 < 0x11) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.h = 0;
            sub->f05 = ovl12_D_80166c80[func_80033604() & 7];
        }
        break;
    }
    if (arg0->f1F4 < 0x800) {
        arg0->f66 += 0x80;
        arg0->f1F4 += 0x80;
    }
}
