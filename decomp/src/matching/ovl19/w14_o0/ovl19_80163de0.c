#include "common.h"

typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 f04;
            s8 f05;
            u8 f06;
            u8 f07;
        } b;
    } f04;
    u8 pad08[0xC];
    u8 f14[0x1CC];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x67];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80089d54(void *, s32, s32, s32);
extern GState D_800c76b0;

void ovl19_80163de0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->f28C < 0x190U && (D_800c76b0.f19A7A & 6)) {
        arg0->f04.word = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        func_80037780(0x81FA0, (func_80033604() & 0xFF) << 4, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) << 4, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) << 4, arg0->f14, 0);
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x09000000;
        arg0->f1F4 = 0;
        func_80052bd0(1, 0);
        func_80052c6c(5, 0x50, 0);
        return;
    }

    switch (arg0->f04.b.f06) {
    case 0:
        arg0->f1E8 = 0x01000F00;
        arg0->f04.b.f06 = 1;
        arg0->f1F4 = 0;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 2;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->f04.b.f06 = 2;
            arg0->f1F4 = (func_80033604() & 0x1F) + 0x1E;
            arg0->f206 = 0;
        }
        break;
    case 2:
        arg0->f206 = 0;
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) != 0) {
            arg0->f206 = 1;
        }
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20) == 0) {
            arg0->f206 = 0;
        }
        if (arg0->f206 != 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.f06 = 3;
            if (func_80033604() & 1) {
                arg0->f04.b.f05 = 1;
                arg0->f04.b.f06 = 0;
            }
        }
        break;
    case 3:
        arg0->f1E8 = 0xF00;
        arg0->f04.b.f06 = 4;
        arg0->f1F6 = (func_80033604() & 0xFF) + 0x1E;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, -8);
        arg0->f1E0 += 0xA;
        if (arg0->f1E0 >= 0x65) {
            arg0->f1E0 = 0x64;
            arg0->f04.word = 0x01010000;
        }
        break;
    }
}
