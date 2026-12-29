#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    s8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    s8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
} EnemyWork;

typedef struct {
    u8 pad00[4];
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    s8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    s8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
} EnemyWork2;

typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    s32 f19AAC;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x1CC];
    u8 *f19CB4;
    u8 pad19CB8[0x18];
    EnemyWork2 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState;

extern void func_80032b5c(EnemyWork2 *, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80032dbc(EnemyWork2 *, s32, s32, s32);
extern s32 func_8003307c(void *, void *, s32, SVECTOR *);
extern void func_800334c8(EnemyWork2 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, EnemyWork2 *);
extern s32 func_80089d54(EnemyWork2 *, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;

void ovl31_801664e0(EnemyWork2 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    u8 side;
    u8 *pos0;
    u8 *pos1;
    u8 *pos2;

    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8 = 0x1A000F00;
            arg0->state.b.f06 = 1;
            arg0->f207 = 0;
            arg0->f206 = 0;
            arg0->f1F4 = 0;
        case 1:
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                arg0->state.word = 0x01030000;
                arg0->f2BA = 15;
                if (arg0->f2B6 & 2) {
                    arg0->f2BA = (func_80033604() & 0xF) + 15;
                    arg0->f2CE = 90;
                    if ((func_80033604() & 1) && arg0->f28C < 0xE10 && arg0->f2D6 >= 2) {
                        arg0->state.word = 0x010B0000;
                        arg0->f2C2 = (func_80033604() & 1) + 3;
                    }
                }
            }
            if (*arg0->f214 & 0x10000) {
                func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 16);
                pos0 = arg0->f234 + 0xEE8;
                sp10.vx = 1400;
                sp10.vy = 0;
                sp10.vz = 0;
                if (func_8003307c(pos0, &D_800e1158, 1500, &sp10) != 0 &&
                    D_800c76b0.f19CEF == 0) {
                    s32 ang = ((D_800c76b0.f19AE6 - (s16)(func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo) - 0x400)) + 0x400) & 0xFFF;
                    side = (ang < 0x800);
                    if (arg0->f206 != 0) {
                        side ^= 1;
                    }
                    if (func_80059e00(20, 0) != 2) {
                        D_800e1134 = ((side | 2) << 16) + 0x02000000;
                    } else {
                        D_800e1134 = 0x03000000;
                        arg0->f26F |= 0x80;
                    }
                    D_800c76b0.f19CD0 = arg0;
                    D_800c76b0.f19CEF |= 0x80;
                    arg0->f207 = 6;
                    arg0->f1F4 = arg0->f206;
                    func_80077d18(6, arg0);
                    func_80052bd0(8, 0);
                    func_80052c6c(5, 150, 4);
                }
            }
            if (arg0->f207 != 0) {
                arg0->f207--;
                sp10.vx = 1900;
                sp10.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
                sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
                pos1 = arg0->f234;
                pos1 += 0xEE8;
                func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, arg0->f66, pos1, &sp10);
                sp10.vx = 2000;
                func_80037780(((func_80033604() & 0xFF) * 4) | 0x11000, arg0->f66, pos1, &sp10);
                pos2 = D_800c76b0.f19CB4;
                sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
                sp10.vy = -200;
                sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, pos2 + 0x38, &sp10);
            }
            func_80032b5c(arg0, 0);
            break;
    }
}
