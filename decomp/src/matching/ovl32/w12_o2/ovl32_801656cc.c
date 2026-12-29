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
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState;

typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} Sub120;

typedef struct {
    u8 pad00[0x120];
    Sub120 *f120;
} Arg1;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    u8 pad2B6;
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80059e00(s32, s32);
extern GState D_800c76b0;

void ovl32_801656cc(Work *arg0, Arg1 *arg1) {
    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = (func_80033604() & 0x1F) + 0xB4;
        arg0->f2BA = 6;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->f0C += arg0->f2BA;
        if (arg0->f2BA < 0xA2 && arg0->f2B7 == 0) {
            arg0->f2BA += 6;
            if (arg0->f2BA >= 0xA2) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xA2;
            }
        }
        if (arg1->f120->f0C > 8000) {
            arg0->f2BA -= 6;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 2;
                arg0->f2BA = 8;
                arg0->f2B7 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->f0C -= arg0->f2BA;
        if (arg0->f2BA < 0xC0 && arg0->f2B7 == 0) {
            arg0->f2BA += 8;
            if (arg0->f2BA >= 0xC0) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xC0;
            }
        }
        if (arg1->f120->f0C < -0x224) {
            arg0->f2BA -= 8;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 1;
                arg0->f2BA = 6;
                arg0->f2B7 = 0;
            }
        }
        break;
    default:
        return;
    }

    if (arg0->f28C < 0x1770U && arg0->f2C5 == 0 &&
        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80) == 0 &&
        D_800c76b0.f19CEF == 0 && !(arg0->f2C2 & 4)) {
        arg0->f2B4 = 1;
        arg0->f2B5 = 0;
        if (D_800c76b0.f19C72 <= 0 && arg0->f1F2 >= 0) {
            arg0->f04 = 0x01040000;
            func_80059e00(0x1F4, 0);
            D_800c76b0.f19CEF |= 0x80;
            arg0->f2B4 = 4;
            arg0->f2B5 = 0;
            D_800c76b0.f19A3C |= 0x100;
        }
    }
}
