#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part;

typedef struct Work {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x28];
    s32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part *f234;
    u8 pad238[0x7E];
    s8 f2B6;
    u8 pad2B7[0x1];
    u16 f2B8;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1AC];
    s16 f19C60;
    s16 f19C62;
    s16 f19C64;
    u8 pad19C66[0x2];
    s8 f19C68;
    s8 f19C69;
    s8 f19C6A;
    u8 pad19C6B[0x39];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work *f19CD0;
    u8 pad19CD4[0x8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_8003307c(void *, void *, s32, SVECTOR *);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;

void ovl28_80163544(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1E8 = 0x02000F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8 = 0x020A0F00;
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->state.b.b2 = 1;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.w = 0x01010000;
            arg0->f2B6 = 0xF;
        }
        func_80032b5c(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            void *m;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
            hit = 0;
            sp10.vx = 0x1F4;
            sp10.vy = 0x183;
            sp10.vz = 0;
            sp18.vx = 0x3E8;
            sp18.vy = 0x183;
            sp18.vz = 0;
            m = &arg0->f234[6].f38;
            if (func_8003307c(m, &D_800e1158, 0x320, &sp10) != 0 ||
                func_8003307c(m, &D_800e1158, 0x320, &sp18) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.f19CEF == 0) {
                func_80059e00(0x14, 1);
                D_800c76b0.f19C68 = 5;
                D_800c76b0.f19C69 = 5;
                D_800c76b0.f19C6A = 3;
                D_800c76b0.f19C60 = 0x96;
                D_800c76b0.f19C62 = 0;
                D_800c76b0.f19C64 = 0;
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CDC |= 0x12;
                D_800c76b0.f19CEF |= 0x80;
                D_800c76b0.f19CA4 = arg0->f224;
                D_800c76b0.f19CA8 = arg0->f228;
                D_800e1134 = 0x02050100;
                arg0->f2B8 &= ~1;
                func_80077d18(6, arg0);
                func_80052bd0(2, 0);
                func_80052c6c(6, 0xFA, 0);
            }
        }
        break;
    }
}
