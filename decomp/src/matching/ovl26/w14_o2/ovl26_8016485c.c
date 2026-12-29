#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    union {
        u16 w;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xCE];
    s16 f136;
    s16 f138;
    u8 pad13A[0xAE];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    u8 *f234;
    u8 pad238[0x89];
    u8 f2C1;
    u8 pad2C2;
    u8 f2C3;
    u8 pad2C4[0x9];
    u8 f2CD;
    u8 pad2CE[0xE];
    u8 f2DC;
} Work;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x19A78 - 0x19A40];
    u16 f19A78;
} S_c76b0;

extern s32 func_800331b8(void);
extern void func_800331fc(Work *, s32, s32, s32);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl26_80163dd8(Work *, s32, s32);
extern void ovl26_80166960(Work *);
extern S_c76b0 D_800c76b0;
extern Work D_800e1130;

void ovl26_8016485c(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Work *pl = &D_800e1130;
    s32 r;

    switch (arg0->st.b.f07) {
    case 0:
        arg0->st.b.f07 = 1;
        arg0->f2C1 = 3;
        arg0->f2C3 = 3;
        arg0->f1E8.w = ((arg0->f2CD * 13 + 9) << 24) + 0x3F00;
    case 1:
        if (--arg0->f1F6 == 0) {
            arg0->st.b.f07 = 2;
            arg0->f2DC--;
        }
        break;
    case 2:
        if ((D_800c76b0.f19A78 & 0x20) && arg0->f2CD == 0) {
            arg0->f05 = 6;
            arg0->st.w = 0x200;
            func_800331fc(pl, arg1, arg2, 0);
            ovl26_80163dd8(arg0, arg1, arg2);
            pl->f04 = 6;
            pl->f05 = 2;
            pl->st.b.f06 = 0;
            pl->st.b.f07 = 0;
            D_800c76b0.f19A3C |= 0x04000100;
            return;
        }
        arg0->st.b.f07 = 3;
        arg0->f206 = 3;
        arg0->f207 = 1;
        func_80077d18(3, arg0);
    case 3:
        if (--arg0->f207 == 0) {
            u8 *p = arg0->f234;
            vec.vx = arg0->f2CD ? -0xC8 : 0xC8;
            vec.vy = -0x1C2;
            vec.vz = 0;
            func_80037780(0x1D030C00, (s16)(arg0->f66 + (arg0->f2CD << 11)), p + 0x1060, &vec);
            arg0->f207 = 4;
            if (--arg0->f206 == 0) {
                arg0->st.b.f07 = 1;
                arg0->f1F6 = 0x19;
                r = func_80059e00(0x14, 0);
                if (r != 2) {
                    pl->st.b.f06 = 2;
                    pl->st.b.f07 = 0;
                    if (r != 0) {
                        D_800c76b0.f19A78 |= 0x20;
                    }
                } else {
                    pl->f00 &= ~0x42;
                    ovl26_80166960(pl);
                    arg0->f136 = 0x12C;
                    arg0->f138 = 0x12C;
                    arg0->st.w = 0x200;
                    arg0->f00 |= 4;
                    arg0->f00 &= ~2;
                }
            }
        }
        break;
    }

    if (func_80089d54(arg0, arg1, arg2, 0x40)) {
        arg0->f1E8.b.b2 = 0x3F;
    }
    arg0->f1F4 -= func_800331b8();
    if ((arg0->f1F4 < 0 && pl->f1F2 >= 0) || !(arg0->f2DC & 0x7F)) {
        arg0->st.w = 0x200;
        pl->f05 = 2;
        pl->st.b.f06 = 0;
        pl->st.b.f07 = 0;
        arg0->f2DC = 0;
    }
}
