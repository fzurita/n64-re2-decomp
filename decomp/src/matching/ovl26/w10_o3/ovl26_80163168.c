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
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x18C];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xBC];
    u8 f2B4;
} Work;

typedef struct {
    u8 pad0[0x19D3C];
    Work *f19D3C;
} GlobalC76B0;

extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl26_80162948(void *);
extern s32 ovl26_80166d64(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Work D_800e1130;

void ovl26_80163168(Work *arg0, s32 arg1, s32 arg2) {
    Work *p;

    if (arg0->f2B4 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1F4 = -ovl26_80166d64(arg0, p->f28, p->f30, 1);
        if (arg0->f1F4 == 0) {
            arg0->f1F4 = (func_80033604() & 1) ? 1 : -1;
        }
        arg0->f1F6 = 0x400;
        arg0->f1F4 *= 6;
    }
    arg0->f66 += arg0->f1F4;
    arg0->f1F6 -= 6;
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x40);
    if (arg0->f1F6 < 0) {
        arg0->f5 = 1;
        *(u16 *)&arg0->f6 = 0;
    }
    ovl26_80162948(arg0);
}
