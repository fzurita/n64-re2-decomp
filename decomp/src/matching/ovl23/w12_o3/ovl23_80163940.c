#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x44];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x102];
    u16 f19BB6;
    u8 pad19BB8[0xBA];
    s16 f19C72;
} GState;

typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
    u8 pad2C7[0x9];
    s16 f2D0;
} Work;

extern void func_80032dbc(void *, s32, s32, s32);
extern void func_80036a30(void *, VECTOR *, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern s32 ovl23_801622f4(Work *, s32, s32, s32, s32, s32);
extern s32 ovl23_80162544(Work *);
extern void ovl23_80162694(s32);
extern void ovl23_80162cf8(Work *);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1158;
extern SVECTOR ovl23_D_80166004;

void ovl23_80163940(Work *arg0) {
    SVECTOR sv = ovl23_D_80166004;
    VECTOR pos;
    s32 ang;

    ang = ovl23_80162544(arg0);
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->state.b.b2++;
    case 1:
        if (ovl23_801622f4(arg0, 0xA, 0xE, 0x13, 0xC8, D_800c76b0.f19BB6) != 0) {
            func_80052bd0(8, 0);
            func_80052d10(0xD, 0xC8, 0x28, 2);
            ovl23_80162cf8(arg0);
            func_80077d18(5, arg0);
            arg0->f2C6 = 0x1E;
            if (!(arg0->f2B8 & 8)) {
                arg0->f2D0 = 0;
                ovl23_80162694(0xF);
            }
        }
        arg0->state.b.b2 += func_80036c68(arg0, 2, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        if (arg0->f2B8 & 8) {
            D_800c76b0.f19A60 |= 0x01000000;
            if (arg0->f1F4 != 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                func_80032dbc(&D_800e1130, arg0->f28, arg0->f30, 0x80);
                func_800837d0(arg0->f66, &sv, &sv);
                pos.vx = arg0->f28 + sv.vx;
                pos.vz = arg0->f30 + sv.vz;
                func_80036a30(&D_800e1158, &pos, 0x96);
            }
        }
        if (arg0->f1E9 == 0x14) {
            if (arg0->f1F4 != 0 && D_800c76b0.f19C72 >= 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                arg0->state.w = 0x01050000;
            }
            if (arg0->f1E9 == 0x14 && (arg0->f2B8 & 8)) {
                arg0->state.w = 0x01050000;
            }
        }
        break;
    case 2:
        arg0->state.w = 0x01010000;
        break;
    }
}
