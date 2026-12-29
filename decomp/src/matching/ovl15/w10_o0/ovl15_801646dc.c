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
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x17C];
    s32 f1A4;
    u8 pad1A8[0x40];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
} Work;

typedef struct {
    u8 pad00[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x28B];
    u8 f19CEF;
} GState;

extern void func_8003331c(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl15_801646dc(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f06) {
    case 0:
        func_80052d10(0xA, 0x28, 0x96, 0xB);
        func_80052bd0(3, 0x16);
        func_80052bd0(3, 0x1A);
        func_80052d10(0x41, 0xF0, 0x78, 0x15);
        func_80052d10(0xA, 0xF5, 0x46, 0x56);
        func_80052d10(5, 0x46, 0x8C, 0x6A);
        func_80052bd0(3, 0x6E);
        func_80052d10(0x14, 0xFF, 0x78, 0x6C);
        func_80052d10(0x14, 0xBE, 0x64, 0x80);
        func_80052d10(0x91, 0xA0, 0x1E, 0x94);
        arg0->f1F4 = 0;
        D_800c76b0.f19A60 |= 0x01000000;
        arg0->f06++;
    case 1:
        arg0->f1E8.b.b1 = 0;
        arg0->f1E8.w = 0x02000300;
        func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x400);
        if (arg0->f1F4 != 0) {
            arg0->f1E8.w = 0x01000000;
            arg0->f06++;
        }
        break;
    case 2:
        func_8003331c(arg0, arg1, arg2, 0);
        if (arg0->f1E8.b.b1 == 3) {
            func_80077adc(0x04020001, arg0->f28);
        }
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x1000);
        break;
    case 3:
        D_800c76b0.f19CEF = 0x80;
        break;
    }
}
