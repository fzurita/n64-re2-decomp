#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part33;

typedef struct Work33 Work33;
struct Work33 {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x1C];
    u32 f224;
    u32 f228;
    u8 pad22C[8];
    Part33 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u8 f2B4;
    u8 pad2B5[7];
    u16 f2BC;
    u8 pad2BE[6];
    u8 f2C4;
};

typedef struct {
    u8 pad0[0x19AE6];
    s16 f19AE6;
    u8 pad19AE8[0x1BC];
    u32 f19CA4;
    u32 f19CA8;
    u8 pad19CAC[0x24];
    Work33 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
    u8 pad19CF0[0x50];
    Work33 *f19D40;
} GameState;

extern s32 func_80033144(Work33 *, void *);
extern u32 func_80033604(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work33 *);
extern u32 func_80089d54(Work33 *, s32, s32, s32);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern u32 D_800e1134;
extern u8 ovl33_D_801671b8[][4];
extern s16 ovl33_D_801671c0[];

void ovl33_80162e70(Work33 *arg0, s32 arg1, s32 arg2) {
    Part33 *p = arg0->f234;

    switch (arg0->f06) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0;
        arg0->f25C &= ~2;
        arg0->f06 = 1;
        p->f00 |= 1;
        arg0->f68 = -0x240;
        arg0->f66 = 0;
        arg0->f64 = ovl33_D_801671c0[arg0->f2B4];
        D_800c76b0.f19D40->f2C4 |= 1 << (arg0->f2B4 + 4);
        func_80077d18(0, arg0);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        p->f124 += 0x40;
        if (p->f124 > 0xC00) {
            arg0->f06 = 2;
            arg0->f207 = func_80033604() & 1;
            arg0->f1E8 = ((arg0->f207 + 7) << 24) + 0x1F00;
        }
        if (p->f124 >= 0x7E9) {
            arg0->f68 += 0x20;
            if (arg0->f68 > 0x20) {
                arg0->f68 = 0x20;
            }
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        p->f124 += 0x40;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
            arg0->f06 = 3;
            arg0->f1F4 = (func_80033604() & 0xF) + 10;
        }
        if (ovl33_D_801671b8[arg0->f207][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < ovl33_D_801671b8[arg0->f207][1]) {
            arg0->f68 += 8;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f06 = 4;
            arg0->f1E8 = 0x1F00;
        }
        if (ovl33_D_801671b8[arg0->f207][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < ovl33_D_801671b8[arg0->f207][1]) {
            arg0->f68 += 8;
        }
        if (ovl33_D_801671b8[arg0->f207][2] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < ovl33_D_801671b8[arg0->f207][3]) {
            arg0->f68 += 4;
            if ((arg0->f2BC & 4) && D_800c76b0.f19CEF == 0 && D_800c76b0.f19D40->f1F2 >= 0) {
                if (func_80059e00(15, 0) == 2) {
                    D_800e1134 = 0x03000000;
                } else {
                    s32 t = func_80033144(arg0, &D_800e1130);
                    D_800e1134 = ((~t & 1) << 16) + 0x05000000;
                    if (arg0->f28C > 6000) {
                        D_800e1134 = 0x05020000;
                        D_800c76b0.f19AE6 = 0xD80;
                        if (arg0->f2B4 < 2) {
                            D_800c76b0.f19AE6 = 0x280;
                        }
                    }
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                D_800c76b0.f19CA4 = arg0->f224;
                D_800c76b0.f19CA8 = arg0->f228;
                func_80077d18(3, arg0);
                func_80052bd0(3, 0);
                func_80052c6c(10, 250, 0);
            }
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x80);
        p->f124 -= 0x40;
        if (p->f124 < 0) {
            p->f124 = 0;
            *(u32 *)&arg0->f04 = 0x01000000;
            D_800c76b0.f19D40->f2C4 &= ~(1 << (arg0->f2B4 + 4));
        }
        break;
    }
}
