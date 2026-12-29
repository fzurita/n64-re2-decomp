#include "common.h"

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
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0xA];
    s16 f2C0;
    s16 f2C2;
    u8 pad2C4[0x2];
    u16 f2C6;
} Work;

extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165bc4(Work *);

void ovl13_80162340(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->st.b.f06) {
    case 0:
        arg0->f2B5 = (func_80033604() & 0xFF) % 100U;
        arg0->st.b.f06 = 7;
        break;
    case 1:
        arg0->f1E8.w = (((u8)((func_80033604() & 0xFF) % 5U)) << 16) + 0x700;
        arg0->f2B5 = 5;
        arg0->st.b.f06 = 10;
        break;
    case 2:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 8;
        break;
    case 3:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 9;
        break;
    case 4:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 11;
        break;
    case 5:
        arg0->f1E8.w = (((u8)((func_80033604() & 0xFF) % 7U)) << 16) + 0x02000700;
        arg0->st.b.f06 = 8;
        break;
    case 6:
        arg0->f1E8.w = 0x0A000700;
        arg0->f2B5 = ((func_80033604() & 0xFF) % 5U) + 15;
        arg0->st.b.f06 = 13;
        arg0->f2C0 = arg0->f28;
        arg0->f2C2 = arg0->f30;
        break;
    case 7:
        if (arg0->f2B5 == 0) {
            arg0->f2B4 = (func_80033604() & 0xFF) % 7U;
            if (arg0->f2B4 == 6) {
                if (!(func_80033604() & 0xF)) {
                    arg0->st.b.f06 = 6;
                } else {
                    arg0->st.b.f06 = 0;
                }
            } else {
                arg0->st.b.f06 = arg0->f2B4;
            }
        }
        arg0->f2B5--;
        break;
    case 9:
        if (func_80089d54(arg0, arg1, arg2, 0x10200)) {
            arg0->st.b.f06 = 0;
        }
        break;
    case 10:
        if (--arg0->f2B5 == 0xFF && !(arg0->f2C6 & 0x20) && (func_80033604() & 1)) {
            func_80077d18(6, arg0);
        }
    case 8:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 0;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 12;
            arg0->f2B5 = (func_80033604() & 0xFF) % 100U;
        }
        break;
    case 12:
        if (arg0->f2B5 == 0) {
            arg0->st.b.f06 = 3;
        }
        arg0->f2B5--;
        break;
    case 13:
        func_80089d54(arg0, arg1, arg2, 0x10200);
        ovl13_80165bc4(arg0);
        if (arg0->f1E8.b.b1 == arg0->f2B5) {
            arg0->st.b.f06 = 14;
            arg0->f1E8.w = ((0x27 - arg0->f2B5) << 16) + 0x0A000700;
        }
        break;
    case 14:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 0;
            arg0->f28 = arg0->f2C0;
            arg0->f30 = arg0->f2C2;
        } else {
            ovl13_80165bc4(arg0);
        }
        break;
    }
}
