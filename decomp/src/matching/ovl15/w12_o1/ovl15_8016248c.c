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
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1D8];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 f2B6;
    u8 pad2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 pad2C3[5];
    u8 f2C8;
    u8 pad2C9[0xB];
    u8 f2D4;
} Work;

typedef struct {
    u8 pad00[0x1A5E0];
    s32 f1A5E0;
} GState;

extern s32 func_800837ac(void *, s32);
extern void ovl15_80162d84(Work *);
extern GState D_800c76b0;
extern Work D_800e1c60;
extern s32 D_800e8d00;

void ovl15_8016248c(Work *arg0) {
    Work *other = &D_800e1c60;
    u8 c2;

    ovl15_80162d84(arg0);
    if (arg0->f2B6 == 0 && arg0->f28 < -0x45D5) {
        arg0->f2B6 = 1;
        arg0->f04.w = 0x01030000;
        arg0->f2BA = 0;
        arg0->f2B8 = -0x45D5 - arg0->f28;
        return;
    }
    if (arg0->f2B6 == 1) {
        if (arg0->f30 >= -0x1C9A) {
            arg0->f2B6 = 2;
            arg0->f2B8 = 0;
            arg0->f04.w = 0x01030000;
            arg0->f2BA = arg0->f30 + 0x1C9B;
            return;
        }
        if (arg0->f2C8 != 0) {
            return;
        }
        if (func_800837ac(&D_800e8d00, 1) != 0 && arg0->f2C2 < 2) {
            arg0->f25C |= 4;
            arg0->f20C = arg0->f28;
            arg0->f20E = arg0->f2C - 0x320;
            arg0->f210 = other->f30;
        }
        if ((D_800c76b0.f1A5E0 - arg0->f30) - 0x2328 < -0x78 && arg0->f2C2 == 0) {
            arg0->f25C &= ~4;
        }
        if (func_800837ac(&D_800e8d00, 0) != 0) {
            s32 dz = D_800c76b0.f1A5E0 - arg0->f30;
            if (dz > 0x2198 && dz < 0x2328 && arg0->f2C2 == 0) {
                arg0->f2C2 = 1;
                if (arg0->f04.b.b1 == 2) {
                    arg0->f04.w = 0x01010000;
                }
            }
            return;
        }
    }
    c2 = arg0->f2C2;
    if (c2 == 0 || c2 == 7) {
        if (arg0->f04.b.b1 == 1) {
            if (arg0->f2C8 != 0) {
                arg0->f04.w = 0x01020000;
            }
            if (arg0->f2D4 == 0) {
                if (arg0->f2B4 & 0x20) {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                } else {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                }
            }
        } else if (arg0->f2C8 == 0) {
            if (c2 != 0 && c2 != 7) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f28C < 0x5AU) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f2D4 != 0) {
                arg0->f04.w = 0x01010000;
            }
        }
    }
}
