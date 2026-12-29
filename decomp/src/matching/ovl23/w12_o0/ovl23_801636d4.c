#include "common.h"

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x258];
    s16 f260;
    s16 f262;
    u8 pad264[0x12];
    s16 f276;
    u8 pad278[0x14];
    u32 f28C;
    u8 pad290[0x36];
    s8 f2C6;
    s8 f2C7;
    u8 pad2C8[8];
    u16 f2D0;
} Work;

typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
} GState;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80036c68(Work *, s32, s32, s32);
extern s32 ovl23_80162544(Work *);
extern GState D_800c76b0;

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void ovl23_801636d4(Work *arg0) {
    s16 ang = ovl23_80162544(arg0);

    if (arg0->f28C >= 0xAF1U) {
        arg0->f276 = 1;
    }
    if (D_800c76b0.f19C72 < 0) {
        arg0->f04.w = 0x01060000;
        return;
    }
    if (arg0->f2D0 >= 0xDDU && iabs(ang) < 0x12C && arg0->f28C >= 0xDADU) {
        arg0->f04.w = 0x01040000;
        arg0->f2D0 = 0;
    } else if (D_800c76b0.f19C72 >= 0 && arg0->f2C6 == 0) {
        u32 dist = 0x8FC;
        if ((func_80033604() & 0x3F) == 1) {
            dist = 0xA28;
        }
        if (D_800c76b0.f19C72 < 0x51) {
            dist = 0x76C;
        }
        if (arg0->f28C < dist) {
            if (D_800c76b0.f19C72 >= 0x29) {
                if (iabs(ang) < 0x190) {
                    if (arg0->f2C7 < ang && (u32)(func_80033604() & 3) < 3U) {
                        arg0->f04.w = 0x01030000;
                    } else if (ang < 0x8C && (u32)(func_80033604() & 3) < 3U) {
                        arg0->f04.w = 0x01020000;
                    } else {
                        arg0->f04.w = 0x01030000;
                    }
                } else {
                    goto far_check;
                }
            } else {
                arg0->f04.w = 0x01030000;
            }
        } else {
        far_check:
            dist = 0x1964;
            if ((func_80033604() & 0x3F) == 0x17) {
                dist = 0x157C;
            }
            if (arg0->f28C > dist && arg0->f28C < 0x1D4CU && iabs(ang) < 0x12C && arg0->f2C6 == 0) {
                arg0->f04.w = 0x01040000;
            } else {
                func_80032dbc(arg0, arg0->f260, arg0->f262, 0x20);
            }
        }
    }
    if (arg0->f04.b.b2 == 0) {
        func_80036c68(arg0, 1, 0xF, 0);
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x20);
    }
    arg0->f2C7 = ang;
}
