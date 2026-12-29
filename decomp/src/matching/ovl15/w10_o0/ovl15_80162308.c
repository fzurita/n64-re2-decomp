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
    u8 pad08[0x28];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x86];
    s16 f270;
    u8 pad272[0x42];
    u16 f2B4;
    u8 pad2B6[0x1E];
    s8 f2D4;
} Work;

typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;

extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80083c14(s32);
extern GState D_800c76b0;
extern s32 D_800e90f8;

void ovl15_80162308(Work *arg0) {
    switch (arg0->f04.b.b2) {
    case 0:
        if (arg0->f270 != 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 1:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f2B4 |= 2;
        if (arg0->f1E9 == 0x46) {
            func_80083c14(0);
        }
        if (func_80036c68(arg0, 6, 0, 0) != 0) {
            func_80083c14(1);
            arg0->f30 = -0x52DC;
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        if (func_80036c68(arg0, 3, 0, 0) != 0) {
            D_800c76b0.f19A5C &= ~0x10;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            arg0->f2D4 = 0x6E;
            arg0->f04.w = 0x01010000;
            arg0->f2B4 &= ~2;
            arg0->f66 += 0x400;
            arg0->f2B4 |= 4;
        }
        break;
    }
}
