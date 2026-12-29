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
    u32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj59868;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
    u8 f1EA;
} Obj59868_b;

typedef struct {
    u8 pad0[0x19C6A];
    u8 f19C6A;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern s32 func_800331b8(void);
extern void func_800551e0(void);
extern void func_80077adc(u32, void *);
extern u32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void func_80059868(Obj59868 *arg0) {
    switch (((Obj59868_b *)arg0)->f06) {
    case 0:
        arg0->f1E8 = 0x05000300;
        ((Obj59868_b *)arg0)->f06 = 1;
        arg0->f1E0 = 400;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077adc(0x04020001, arg0->f28);
        arg0->f00 &= ~4;
    case 1:
        if (((Obj59868_b *)arg0)->f1E9 == 5 && D_800c76b0.f19C6A == 3) {
            func_80077adc(0x04020001, arg0->f28);
        }
        func_80032b5c(arg0, 0);
        ((Obj59868_b *)arg0)->f06 += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        if (((Obj59868_b *)arg0)->f1EA != 0) {
            arg0->f1E0 -= 20;
        } else {
            arg0->f1E0 -= 50;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        ((Obj59868_b *)arg0)->f06 = 3;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
    case 3:
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = func_800331b8() * 3 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            ((Obj59868_b *)arg0)->f06 = 4;
        }
        break;
    case 4:
        arg0->f1E8 = 0x01000300;
        ((Obj59868_b *)arg0)->f06 = 5;
        arg0->f26F = 0;
    case 5:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            ((Obj59868_b *)arg0)->f06 = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            func_800551e0();
            arg0->f04 = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
}
