#include "common.h"

typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
} U32Parts;

typedef struct SubWork {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
} SubWork;

typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x1E0];
    /* 0x1E8 */ U32Parts f1E8;
    /* 0x1EC */ u8 pad1EC[0xA0];
    /* 0x28C */ u32 f28C;
    /* 0x290 */ u8 pad290[0x34];
    /* 0x2C4 */ SubWork *f2C4;
    /* 0x2C8 */ u16 f2C8;
    /* 0x2CA */ u8 f2CA;
    /* 0x2CB */ u8 pad2CB[0x3];
    /* 0x2CE */ u8 f2CE;
} Work;

extern void func_80032b5c(Work *, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_8008a994(Work *, s32, s32, s32);

void ovl14_801637c8(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.f2) {
    case 0:
        arg0->f1E8.w = 0x01000F00;
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        arg0->f04.b.f2++;
    case 1:
        if (arg0->f2CA == 0 && arg0->f28C < 0x7D0U) {
            if (func_80032e74(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x300) == 0) {
                arg0->f04.w = 0x01090000;
            } else {
                arg0->f04.w = 0x01020000;
            }
            break;
        }
        if (arg0->f28C >= 0xFA1U) {
            if (arg0->f2C4->f1F2 >= 0x64) {
                if ((u32)(func_80033604() & 7) < 3U) {
                    arg0->f04.w = 0x010A0000;
                } else if (func_80033604() & 2) {
                    arg0->f04.w = 0x01140000;
                } else {
                    arg0->f04.w = 0x01080000;
                }
            }
            if (arg0->f2C4->f1F2 < 0x64) {
                if ((u32)(func_80033604() & 7) < 2U) {
                    arg0->f04.w = 0x010A0000;
                } else {
                    arg0->f04.w = 0x01140000;
                }
            }
        }
        func_800334c8(arg0, arg1, arg2, 1);
        func_80032b5c(arg0, 0);
        func_8008a994(arg0, arg1, arg2, 0x10100);
        if (arg0->f1E8.b.f1 == 0x2E) {
            arg0->f04.w = 0x010F0000;
        }
        break;
    }
}
