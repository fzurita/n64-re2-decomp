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
    u8 pad4[0x120];
    s16 f124;
} SubWork;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5C];
    s16 f64;
    s16 f66;
    u16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    SubWork *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
} Work;

typedef struct {
    u8 pad0[6];
    u8 f6;
} Work6;

typedef struct {
    u8 pad0[0x19D40];
    Work *f19D40;
} GlobalC76B0;

extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern u16 ovl33_D_801671c0[];

void ovl33_80164c44(Work *arg0, s32 arg1, s32 arg2) {
    SubWork *s1 = arg0->f234;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        s1 = arg0->f234;
        arg0->f1E8 = 0;
        *((u8 *)arg0 + 6) = 1;
        s1->f0 |= 1;
        arg0->f68 = 0x40;
        arg0->f66 = 0;
        arg0->f64 = ovl33_D_801671c0[arg0->f2B4] - 0x400;
        D_800c76b0.f19D40->f2C4 |= (1 << (arg0->f2B4 + 4));
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        s1->f124 += 0x40;
        if (s1->f124 > 0x1000) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x16001F00;
            s1->f124 = 0x1000;
        }
        break;
    case 2:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        arg0->f68 += 8;
        break;
    case 3:
        *((u8 *)arg0 + 6) = 4;
        arg0->f1E8 = 0x3F00;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x40);
        s1->f124 -= 0x80;
        if (s1->f124 < 0) {
            s1->f124 = 0;
            arg0->f4 = 0x01000000;
            D_800c76b0.f19D40->f2C4 &= ~(1 << (arg0->f2B4 + 4));
        }
        arg0->f68 -= 4;
        break;
    }
}
