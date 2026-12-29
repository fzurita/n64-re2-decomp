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
    u8 pad0[0x1827C];
    u8 *f_1827C;
    u8 pad1[0x18538 - 0x18280];
    u8 f_18538;
    u8 pad2[0x215FD - 0x18539];
    u8 f_215FD;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xE];
    s8 f_E;
    u8 pad1[0xCB - 0xF];
    u8 f_CB;
} GlobalE9174;

extern s32 func_80025b0c();
extern void func_80026980();
extern void func_800274e4();
extern void func_800274f8();
extern void func_800275c0();
extern s32 func_800479c8();
extern void func_8004ce90();
extern void func_80052bbc();
extern s32 D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern GlobalE9174 D_800e9174;
extern s32 D_800e924c;
extern s32 D_8010bfa8;
extern s32 ovl05_D_8017e55c;
extern s32 ovl05_D_8017e5b0;
extern s32 ovl05_D_8017e5b4;
extern s32 ovl05_D_8017e5b8;
extern u8 ovl05_D_8017e5bc;
extern u8 ovl05_D_8017e5bd;
extern u8 ovl05_D_8017e5be;
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c0;
extern u8 ovl05_D_8017e5c1;
extern u8 ovl05_D_8017e5c2;
extern u8 ovl05_D_8017e5c4[5];
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cb;
extern u8 ovl05_D_8017e5cc;
extern u8 ovl05_D_8017e5cd;
extern u8 ovl05_D_8017e5ce;
extern s32 ovl05_D_8017e5d0;
extern s32 ovl05_D_8017e5d4;

void ovl05_8017b89c(void) {
    u8 saved;
    s32 pad[4];

    ovl05_D_8017e5be = 0;
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    func_8004ce90(0);
    ovl05_D_8017e5b8 = D_800e924c;
    ovl05_D_8017e5b4 = func_80025b0c();
    func_80026980(0);
    func_800274e4(4, 1);
    saved = D_800c76b0.f_18538;
    D_800c76b0.f_18538 = 0;
    func_800275c0(0, 0x7FFF, 1, 0);
    D_800c76b0.f_18538 = 1;
    func_800275c0(0, 0x7FFF, 1, 0);
    {
        u8 cb = D_800e9174.f_CB;
        D_800e9174.f_CB = 0;
        D_800c76b0.f_18538 = saved;
        ovl05_D_8017e5cb = cb;
    }
    func_80052bbc(0xF00C, 0xC04);
    D_800e9174.f_E = 0;
    ovl05_D_8017e5ce = D_800c76b0.f_215FD;
    if (D_800c76b0.f_1827C != NULL) {
        ovl05_D_8017e5d4 = *(s32 *)(D_800c76b0.f_1827C + 0x2C);
    }
    ovl05_D_8017e5c9 = 0;
    ovl05_D_8017e5ca = 0;
    ovl05_D_8017e5d0 = 0x2C808080;
    ovl05_D_8017e5bf = 0;
    ovl05_D_8017e5bc = 0;
    ovl05_D_8017e5bd = 0;
    ovl05_D_8017e5cd = 0;
    ovl05_D_8017e5cc = 0;
    ovl05_D_8017e5c4[0] = 0;
    ovl05_D_8017e5c4[1] = 0;
    ovl05_D_8017e5c4[2] = 0;
    ovl05_D_8017e5c4[3] = 0;
    ovl05_D_8017e5c4[4] = 0;
    ovl05_D_8017e5c2 = 0;
    ovl05_D_8017e5c0 = 0;
    ovl05_D_8017e5c1 = 0;
    ovl05_D_8017e5b0 = func_800479c8(D_800c52dc + 0x3B800, &ovl05_D_8017e55c, 0x14C8, 1);
    func_800274f8(0x200, -0x1800, 7, 1);
}
