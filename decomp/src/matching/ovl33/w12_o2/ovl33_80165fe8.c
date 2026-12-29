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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} Target;

typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target *f19D40;
} GState;

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work2;

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, s16 *);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work2 *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_80165fe8(Work2 *arg0, s32 arg1, s32 arg2) {
    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04070700;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
        func_80077adc(0x04020001, &arg0->f28);
        arg0->f25C |= 0x12;
        sv.vy = func_80032d14(((s16 *)&arg0->f28)[1], ((s16 *)&arg0->f30)[1], D_800c76b0.f19D40->f2A, D_800c76b0.f19D40->f32);
        sv.vx = 0;
        sv.vz = 0;
        func_80040e58(&sv, &mtx);
        sv.vx = 0x258;
        sv.vy = 0;
        func_8004276c(&mtx, &sv, &arg0->f1E0);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8 = 0x03000300;
            arg0->f06 = 2;
            arg0->f1F4 = 0xF;
        }
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->f1E8 = 0x01000300;
            arg0->f06 = 3;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->f06 = 4;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            *(s32 *)&arg0->f04 = 0x01000000;
        }
        break;
    }
}
