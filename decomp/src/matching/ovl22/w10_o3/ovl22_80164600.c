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
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    s16 f272;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0;

extern s32 func_80036c68(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl22_80164600(Work *arg0) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 10;
        arg0->f270 = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->f0 |= 0x408;
    case 1:
        if (arg0->f270 != 0) {
            D_800c76b0.f19A5C |= 0x100;
            arg0->f28 = -23867;
            arg0->f2C = -11400;
            arg0->f30 = 504;
            arg0->f66 = 0x800;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case 2:
        if (func_80036c68(arg0, 14, 0, 0) != 0) {
            arg0->f4 = 0x01010000;
            arg0->f0 &= ~0x408;
        }
        if (arg0->f1E9 == 51) {
            if (arg0->f1F4 != 0) {
                arg0->f1F4--;
                arg0->f2C -= 1000;
                if (arg0->f1F4 == 0) {
                    arg0->f272 = 1;
                }
                arg0->f1E9 = 50;
            } else {
                arg0->f28 = -25650;
                arg0->f2C = -14401;
                arg0->f30 = -4200;
                arg0->f66 = 3104;
                arg0->f1AA &= ~0x4000;
            }
        }
        break;
    }
}
