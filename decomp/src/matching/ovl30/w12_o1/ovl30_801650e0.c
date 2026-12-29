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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 f00;
    u8 pad01[5];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[4];
    s16 f0E;
    s8 f10;
    s8 f11;
    u8 pad12[0xA];
    u8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
} Sub2B4;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xC];
    s16 f1F2;
    u8 pad1F4[0x7A];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4 f2B4;
} Work;

typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19C72 - 0x19A40];
    s16 f19C72;
} GState;

extern void func_80077d18(s32, Work *);
extern void ovl30_80162114(Work *, s32, s32);
extern void ovl30_8016747c(Work *, s32, s32, SVECTOR *);
extern GState D_800c76b0;
extern u8 ovl30_D_80167d98[];
extern u8 ovl30_D_80167dac[];
extern void (*ovl30_D_80167f4c[])(Work *, s32, s32);
extern u8 ovl30_D_80167f98[];
extern u8 ovl30_D_80167fac[];

void ovl30_801650e0(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    Sub2B4 *sub = &arg0->f2B4;

    ovl30_D_80167f4c[arg0->f04.b.b1 - 1](arg0, arg1, arg2);
    sub->f10 = 2;
    sub->f11 = 0;
    if (arg0->f04.b.b1 != 0x10) {
        func_80077d18(2, arg0);
    }
    if (arg0->f04.b.b1 != 1) {
        u8 a = ovl30_D_80167dac[(u8)(arg0->f26E % 3)];
        u8 b = ovl30_D_80167d98[arg0->f04.b.b1 - 1];
        sv.vx = 0x12C;
        sv.vy = 0;
        sv.vz = 0;
        ovl30_8016747c(arg0, a, b, &sv);
        sv.vx = -0x64;
        ovl30_8016747c(arg0, a, b, &sv);
    }
    if (D_800c76b0.f19C72 < 0x14) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    if (sub->f09 != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    if (sub->f1C != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    {
        s32 thresh = (D_800c76b0.f19A3C & 0x20) ? 0x1F4 : 0x258;
        if (arg0->f1F2 >= thresh) {
            sub->f0E -= ovl30_D_80167f98[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                sub->f1C = 1;
                arg0->f04.w = 0x01080000;
                arg0->f1E0 = sub->f1E;
                arg0->f1E2 = sub->f20;
                arg0->f1E4 = sub->f22;
                sub->f06 = arg0->f04.b.b1;
                sub->f07 = arg0->f04.b.b2;
                sub->f08 = arg0->f04.b.b3;
                return;
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            ovl30_80162114(arg0, arg1, arg2);
            return;
        } else {
            sub->f0E -= ovl30_D_80167fac[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                if (arg0->f2B4.f00 == 0) {
                    sub->f1C = 1;
                    arg0->f04.w = 0x01090000;
                    arg0->f1E0 = sub->f1E;
                    arg0->f1E2 = sub->f20;
                    arg0->f1E4 = sub->f22;
                    sub->f06 = arg0->f04.b.b1;
                    sub->f07 = arg0->f04.b.b2;
                    sub->f08 = arg0->f04.b.b3;
                    return;
                }
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            ovl30_80162114(arg0, arg1, arg2);
            return;
        }
    }
}
