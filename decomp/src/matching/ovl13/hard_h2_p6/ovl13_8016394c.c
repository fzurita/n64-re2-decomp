#include "common.h"

typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x6];
    u8 f0D;
    u8 padE[0x1E];
    s32 f2C;
    u8 pad30[0x1B0];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    s8 f2B6;
    u8 pad2B7[4];
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[3];
    s16 f2C0;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x22A];
    u16 f19CDE;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern s32 func_80065628(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern GState D_800c76b0;

void ovl13_8016394c(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04000700;
        {
            s16 t = D_800c76b0.f19CDE - 0xA8C;
            s32 d = t - arg0->f2C;
            do { arg0->f2C0 = t; } while (0);
            if (d < 0) {
                arg0->f2B4 = 0;
            } else {
                arg0->f2B4 = 1;
            }
        }
        arg0->f1E2 = 0;
        arg0->f2B5 = 0;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            func_80077d18(1, arg0);
            arg0->f2B6 = 0xE;
        }
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x60);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0 += 5;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f2B4 == 0) {
            if (arg0->f2C > arg0->f2C0) {
                arg0->f2C -= 0x28;
            }
        } else {
            if (arg0->f2C < arg0->f2C0) {
                arg0->f2C += 0x28;
            }
        }
        if (arg0->f0D == 0) {
            s32 c0 = arg0->f2C0;
            if (c0 - arg0->f2C > -0x168 && c0 - arg0->f2C < 0x168) {
                if (arg0->f1E0 >= 0xE7) {
                    ovl13_80165c68(arg0, 0xC);
                    return;
                }
                arg0->f2BC = func_80033604() & 0x7F;
                arg0->f2BB = func_80065628();
                ovl13_80165c68(arg0, 8);
                return;
            }
            if ((((u32)arg0) << 1) & 1U) {
                c0 = arg0->f2C0;
                arg0->f2C0 = c0;
            }
        } else {
            func_80032bd8(arg0, 0, 0);
        }
        break;
    }
}
