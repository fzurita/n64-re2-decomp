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
    u8 pad0[0x2148A];
    u8 unk_2148A;
    u8 unk_2148B;
    u8 pad1[0x21494 - 0x2148C];
    s32 unk_21494;
    u8 pad2[0x214A0 - 0x21498];
    u16 unk_214A0;
} GlobalC76B0;

extern s32 func_80082474();
extern GlobalC76B0 D_800c76b0;
extern u8 ovl04_D_801802b4[];
extern u8 ovl04_D_801802dc[];
extern u8 ovl04_D_80180304[];
extern u8 ovl04_D_8018032c[];
extern u8 ovl04_D_80180354[];
extern u8 ovl04_D_8018037c[];
extern u8 ovl04_D_801803a4[];
extern u8 ovl04_D_801803a8[];
extern u8 ovl04_D_80180774[];

void ovl04_8017f430(u8 *arg0, s32 arg1, u8 arg2) {
    GlobalC76B0 *g = &D_800c76b0;
    u8 s2;
    u8 a0;

    s2 = arg2 + 1;
    a0 = g->unk_2148A;
    if (a0 != 0xC && a0 != 0xD) {
        if (g->unk_21494 & 0x40000000) {
            if (a0 & 1) {
                func_80082474(arg0, ovl04_D_801802b4, 0x2E);
            } else {
                func_80082474(arg0, ovl04_D_801802dc, 0x2E);
            }
        } else {
            if (a0 & 1) {
                func_80082474(arg0, ovl04_D_80180304, 0x2E);
            } else {
                func_80082474(arg0, ovl04_D_8018032c, 0x2E);
            }
        }
    } else {
        if (a0 == 0xC) {
            func_80082474(arg0, ovl04_D_80180354, 0x2E);
        } else {
            func_80082474(arg0, ovl04_D_8018037c, 0x2E);
        }
    }
    if (s2 >= 0xAU) {
        arg0[0x13] += (u32)s2 / 10U;
    } else {
        func_80082474(arg0 + 0x12, ovl04_D_801803a4, 2);
    }
    if (g->unk_21494 & 0x04000000) {
        func_80082474(arg0 + 0x10, ovl04_D_801803a8, 2);
    }
    arg0[0x15] += (u32)s2 % 10U;
    arg0[0x29] += (u32)g->unk_214A0 / 10U;
    arg0[0x2B] += (u32)g->unk_214A0 % 10U;
    func_80082474(arg0 + 0x2E, &ovl04_D_80180774[g->unk_2148B * 0x1D], 0x1B);
}
