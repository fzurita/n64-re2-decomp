#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX; /* size 0x20 */

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u8 pad00[0x28];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
} Target;

typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target *f19D40;
} GState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, s16 *);
extern void func_80077adc(s32, void *);
extern void func_80077f30(s32, s32, EnemyWork *);
extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_8016624c(EnemyWork *arg0, s32 arg1, s32 arg2) {
    MATRIX sp10;
    SVECTOR sp30;

    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8.word = 0x05000700;
            arg0->state.b.f06 = 1;
            arg0->f26F |= 0x80;
            func_80077adc(0x04020001, &arg0->f28);
            arg0->f25C |= 0x12;
            sp30.vy = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19D40->f28.h.lo, D_800c76b0.f19D40->f30.h.lo);
            sp30.vx = 0;
            sp30.vz = 0;
            func_80040e58(&sp30, &sp10);
            sp30.vx = 600;
            sp30.vy = 0;
            func_8004276c(&sp10, &sp30, &arg0->f1E0);
        case 1:
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                arg0->f1E8.word = 0x03000300;
                arg0->state.b.f06 = 2;
                arg0->f1F4 = 15;
            }
            arg0->f28.w += arg0->f1E0;
            arg0->f30.w += arg0->f1E4;
            arg0->f1E0 >>= 1;
            arg0->f1E4 >>= 1;
            if (arg0->f1E8.bytes.b1 == 3 || arg0->f1E8.bytes.b1 == 11) {
                func_80077f30(2, 0, arg0);
            }
            break;
        case 2:
            func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                arg0->f1E8.word = 0x01000300;
                arg0->state.b.f06 = 3;
            }
            break;
        case 3:
            if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f1E8.word = 0x06000700;
                arg0->state.b.f06 = 4;
                arg0->f25C = 0;
                arg0->f00 &= ~2;
                arg0->f26F &= 0x7F;
                D_800c76b0.f19A5C &= ~0x40;
            }
            break;
        case 4:
            if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
                arg0->state.word = 0x01000000;
            }
            break;
    }
}
