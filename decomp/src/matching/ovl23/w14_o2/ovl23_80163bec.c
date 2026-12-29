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
    u8 pad08[0x1E0];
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
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    u8 f2C6;
    u8 pad2C7;
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[0x4];
    s16 f2D0;
} Work;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x19A60 - 0x19A40];
    u32 f19A60;
    u8 pad2[0x19AA8 - 0x19A64];
    s32 f19AA8;
    s32 pad3;
    s32 f19AB0;
    u8 pad4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
    u8 pad5[0x19C72 - 0x19BB8];
    s16 f19C72;
} S_c76b0;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 ovl23_801622f4(Work *, s32, s32, s32, s32, s32);
extern void ovl23_80162694(s32);
extern void ovl23_80162cf8(Work *);
extern void ovl23_80162d3c(Work *, s32, s32, s32);

extern S_c76b0 D_800c76b0;
extern s32 ovl23_D_80166660;
extern s32 ovl23_D_80166664;
extern s32 ovl23_D_80166668;
extern s32 ovl23_D_8016666c;
extern s32 ovl23_D_80166670;
extern s32 ovl23_D_80166674;

void ovl23_80163bec(Work *arg0) {
    s32 hit;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E8.b.b1 = 0;
        arg0->st.b.f06++;
    case 1:
        arg0->f2C8 = ovl23_D_80166668;
        arg0->f2CA = ovl23_D_8016666c;
        hit = ovl23_801622f4(arg0, 0xA, 0xF, 0x13, 0xAA, D_800c76b0.f19BB6 * 3);
        ovl23_D_80166670 = arg0->f2C8;
        ovl23_D_80166674 = arg0->f2CA;
        arg0->f2C8 = ovl23_D_80166660;
        arg0->f2CA = ovl23_D_80166664;
        hit |= ovl23_801622f4(arg0, 0x10, 0xF, 0x13, 0xAA, D_800c76b0.f19BB6 * 3) << 1;

        if (hit != 0) {
            func_80052bd0(5, 0);
            func_80052d10(0x12, 0xC8, 0x28, 1);
            ovl23_80162694(0x19);
            func_80077d18(5, arg0);
            arg0->f2D0 = 0;
            arg0->f2C6 = 0x30;
            if (D_800c76b0.f19C72 < 0) {
                arg0->f2B8 |= 8;
                D_800c76b0.f19A3C |= 0x04000100;
                arg0->st.w = 0x01070000;
                D_800c76b0.f19A60 |= 0x01000000;
                ovl23_80162cf8(arg0);
            } else if (hit & 1) {
                ovl23_80162d3c(arg0, (s16)ovl23_D_80166668, (s16)ovl23_D_8016666c, 0xA);
            } else {
                ovl23_80162d3c(arg0, (s16)ovl23_D_80166660, (s16)ovl23_D_80166664, 0x10);
            }
        }

        ovl23_D_80166668 = ovl23_D_80166670;
        ovl23_D_8016666c = ovl23_D_80166674;
        ovl23_D_80166660 = arg0->f2C8;
        ovl23_D_80166664 = arg0->f2CA;

        if (D_800c76b0.f19C72 > 0x50 && (u32)(arg0->f1E8.b.b1 - 0xA) < 3U && arg0->f28C >= 0xB55U) {
            arg0->st.w = 0x01010000;
            break;
        }
        if (arg0->f1E8.b.b1 == 0x1E && arg0->f1F4 == 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
            arg0->st.w = 0x01010000;
            break;
        }
        arg0->st.b.f06 += func_80036c68(arg0, 4, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        break;
    }
}
