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
    u8 pad0[6];
    u16 f6;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0xFC];
    u16 f130;
    u8 pad132[0xAE];
    u16 f1E0;
    u8 pad1E2[0x24];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    u8 pad218[0x9C];
    u8 f2B4;
    u8 pad2B5[0x21];
    u8 f2D6;
    u8 f2D7;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    Work *f19D3C;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80032e74(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_80033648(void *);
extern s16 func_80089d54(void *, s32, s32, s32);
extern void ovl26_80163564(void *);
extern s8 ovl26_80166838(void *);
extern s32 ovl26_80166d14(void *, s32, s32);
extern void ovl26_80166d64(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Work D_800e1130;

void ovl26_801633b4(Work *arg0, s32 arg1, s32 arg2) {
    Work *p;
    s16 r;
    u32 flags;

    if (arg0->f2B4 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    func_80032e74(arg0, p->f28, p->f30, 0x40);
    ovl26_80166d64(arg0, p->f28, p->f30, 0x300);
    func_800334c8(arg0, arg1, arg2, 0);
    r = func_80089d54(arg0, arg1, arg2, 0x40);
    func_80032b5c(arg0, 0);
    arg0->f130 -= arg0->f1E0;
    flags = *arg0->f214;
    func_80033648(arg0);
    if ((flags & 0x10000) && arg0->f206 == 0) {
        arg0->f206 = ovl26_80166838(arg0);
    }
    if (flags & 0x20000) {
        s32 hit;
        D_800c76b0.f19A78 &= ~0x40;
        arg0->f2D6++;
        arg0->f2D7++;
        hit = 0;
        if (ovl26_80166d14(arg0, 17, 40) != 0 || ovl26_80166d14(arg0, 23, 40) != 0) {
            hit = 1;
        }
        if (hit != 0) {
            arg0->f6 = 0x200;
        }
    }
    if (r != 0) {
        ovl26_80163564(arg0);
    }
}
