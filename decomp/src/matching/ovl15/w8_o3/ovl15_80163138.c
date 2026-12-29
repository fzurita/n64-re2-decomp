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
    u8 pad0[0x19A80];
    s32 f_19A80;
    u8 pad1[0x19AA8 - 0x19A84];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CD0 - 0x19C74];
    void *f_19CD0;
    u8 pad4[0x19CEF - 0x19CD4];
    u8 f_19CEF;
} GlobalC76B0;

typedef struct {
    s32 f_0;
    u8 pad0[0x230];
    u8 *f_234;
    u8 pad1[0x7C];
    u16 f_2B4;
    u8 pad2[0x12];
    s8 f_2C8;
} Work;

extern s32 func_80040bb4();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1134;

void ovl15_80163138(Work *arg0) {
    u8 *p;
    s32 dx;
    s32 dz;

    p = arg0->f_234;
    if (D_800c76b0.f_19CEF == 0) {
        dx = D_800c76b0.f_19AA8 - *(s32 *)(p + 0x4C);
        dz = D_800c76b0.f_19AB0 - *(s32 *)(p + 0x54);
        if (func_80040bb4(dx * dx + dz * dz) < 0x1450) {
            arg0->f_2C8 = 8;
            arg0->f_2B4 |= 2;
            D_800c76b0.f_19CD0 = arg0;
            D_800e1134 = 0x05010000;
            arg0->f_0 |= 0x100A;
            D_800c76b0.f_19C72 = -1;
            D_800c76b0.f_19A80 |= 0x1008;
            D_800c76b0.f_19CEF |= 0x80;
        }
    }
}
