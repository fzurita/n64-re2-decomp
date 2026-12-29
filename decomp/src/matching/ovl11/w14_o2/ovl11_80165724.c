#include "common.h"

typedef struct {
    u8 b[6];
} Arr6;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x2];
    s16 f1E4;
    u8 pad1E6[0x2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x6];
    u8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work;

extern void func_80032b5c(Work *, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern Arr6 ovl11_D_8016dd40;

void ovl11_80165724(Work *arg0, s32 arg1, s32 arg2) {
    u8 tbl1[2][2] = { { 3, 3 }, { 4, 13 } };
    Arr6 tbl2 = ovl11_D_8016dd40;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f206 = func_80033604() & 1;
        arg0->f1E8.w = (tbl1[arg0->f207][arg0->f206] << 24) + ((func_80033604() & 3) << 16);
        if (arg0->f207 != 0 && arg0->f206 != 0) {
            arg0->f1E8.b.b1 = (func_80033604() & 3) + 0x14;
        }
        arg0->st.b.f06 = 1;
        arg0->f1E0 = 0x190;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f1F4 = arg0->f207 * 0x800;
        arg0->f2B6 &= ~0x10;
        arg0->f2B6 |= 8;
        if (arg0->f2D5 == 0 && (func_80033604() & 1)) {
            func_80077d18(0xC, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        func_80032b5c(arg0, arg0->f1F4);
        arg0->f1E0 -= 0x1E;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
            arg0->f1F6++;
        }
        if (arg0->f1F6 == 1) {
            if (((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7) {
                arg0->st.w = 0x01050000;
                arg0->f2BF = (func_80033604() & 0xF) + 0x10;
                arg0->f2B6 &= ~8;
                arg0->f206 = arg0->f207;
                arg0->f2B6 &= ~4;
                if (arg0->f206 != 0) {
                    arg0->f2B6 |= 4;
                }
                arg0->f1E8.w = (tbl2.b[arg0->f206] << 24) + ((arg0->f206 * 5 + 10) << 16) + 0xF00;
                arg0->st.b.f06 = 1;
                arg0->f2BE = 0;
                arg0->f207 = 0;
                arg0->f2B6 |= 0x202;
                arg0->f00 = (arg0->f00 & ~0x0C000000) | 0x04000000;
                arg0->f26F |= 0x80;
                arg0->f1AA |= 0x2000;
                if (arg0->f2D5 == 0) {
                    func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
                    arg0->f2D5 = 0x96;
                }
                arg0->f1F4 = 0;
                break;
            }
        }
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        arg0->f2B6 &= ~8;
        break;
    }
}
