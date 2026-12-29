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
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

extern u32 func_80033604(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl35_80166270(void *, u32, s32);
extern u8 ovl35_D_80166848[];

void ovl35_8016598c(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f4.b.b1) {
    case 0:
        arg0->f4.b.b1 = 1;
        arg0->f1E8 = 0x01000F00;
        arg0->f25C |= 1;
        func_80052bd0(10, 0);
        func_80052c6c(30, 150, 0);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.b.b1 = 2;
            arg0->f1E8 = 0x02000F00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if ((func_80033604() & 7) == 0) {
            ovl35_80166270(arg0, ovl35_D_80166848[func_80033604() & 3], 2);
            func_80052bd0((func_80033604() & 3) + 3, func_80033604() & 3);
            func_80052c6c((func_80033604() & 3) + 2, 250, func_80033604() & 3);
            func_80052bd0((func_80033604() & 3) + 3, (func_80033604() & 3) + 3);
            func_80052c6c((func_80033604() & 3) + 2, 250, (func_80033604() & 3) + 3);
        }
        break;
    case 3:
        arg0->f4.b.b1 = 4;
        arg0->f1E8 = 0x03000F00;
        func_80052c6c(3, 120, 0);
        func_80052c6c(10, 120, 0);
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.w = 0x01000000;
            arg0->f25C &= 0xFE;
            arg0->f26F &= 0x7F;
            arg0->f0 &= ~0x42;
        }
        break;
    }
    if (arg0->f4.b.b2 != 0) {
        arg0->f4.b.b2 = 0;
        func_80077adc(0x04020001, &arg0->f28);
    }
}
