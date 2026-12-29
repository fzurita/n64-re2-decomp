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
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x33];
    u8 f2C3;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    Work *f19D3C;
} GlobalC76B0;

extern u32 func_80033604(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Work D_800e1130;
extern u8 ovl12_D_80166c90[];

void ovl12_80163428(Work *arg0, s32 arg1, s32 arg2) {
    Work *p;
    u32 dist;

    if (arg0->f2C3 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    dist = 3500;
    if ((p->f4 & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (arg0->f28C <= dist) {
        *((s8 *)arg0 + 6) = 2;
        arg0->f1E8 = 0x08000F00;
    } else if ((D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        if (!(D_800c76b0.f19A78 & 0x80)) {
            *((s8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x08000F00;
            D_800c76b0.f19A78 |= 0x80;
        } else {
            arg0->f1F4 = ovl12_D_80166c90[func_80033604() & 7];
            *((s8 *)arg0 + 6) = 1;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}
