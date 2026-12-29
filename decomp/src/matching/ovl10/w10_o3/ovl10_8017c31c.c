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
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7[3];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[0x19];
    u16 f26;
} Light;

typedef struct {
    u8 pad0[0x2C];
    Light *f2C;
} Sub1827C;

typedef struct {
    u8 pad0[0x1827C];
    Sub1827C *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} GlobalC76B0;

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    u8 pad30[5];
    u8 f35;
    s16 f36;
} State10;

typedef struct {
    u8 pad0[0x10F56];
    s16 f10F56;
} BigBuf;

extern s32 func_80025b0c(void);
extern void func_80026980(s32);
extern void ovl10_8017c664(void);
extern void ovl10_8017c8a0(void);
extern void ovl10_8017c8f0(void);
extern void ovl10_8017e20c(s32);
extern GlobalC76B0 D_800c76b0;
extern State10 ovl10_D_8017e700;
extern BigBuf *ovl10_D_8017e8e0;
extern s32 ovl10_D_8017e900;

void ovl10_8017c31c(void) {
    Light *s0 = &D_800c76b0.f1827C->f2C[D_800c76b0.f215FC];

    if (D_800c76b0.f19A3C & 0x100) {
        u16 t = ovl10_D_8017e700.f4;
        if ((u32)(t - 6) < 4U) {
            s0->fA = 255;
            s0->fB = 0;
            s0->fC = 0;
            s0->f26 = 20000;
        } else if ((u16)(t - 10) < 11U) {
            s0->fA -= 12;
            s0->fB += 13;
            s0->fC += 13;
            s0->f26 -= 1200;
        }
    }
    if (ovl10_D_8017e700.f4 == 0) {
        if ((D_800c76b0.f19A3C & 0x100) && ovl10_D_8017e700.f35 == 0) {
            ovl10_8017e20c(3176);
            ovl10_D_8017e700.f35 = 1;
        }
        ovl10_8017c8a0();
    }
    ovl10_D_8017e900 = func_80025b0c();
    func_80026980(0);
    ovl10_8017c8f0();
    ovl10_8017c664();
    if (++ovl10_D_8017e700.f4 == 170) {
        ovl10_D_8017e700.f0 = 10;
        ovl10_D_8017e700.f36 = 2;
        ovl10_D_8017e700.f2E = 16;
        ovl10_D_8017e700.f4 = 0;
        ovl10_D_8017e700.f2++;
    }
    ovl10_D_8017e8e0->f10F56 = 1;
    s0->f4 = 60;
    s0->f5 = 60;
    s0->f6 = 60;
}
