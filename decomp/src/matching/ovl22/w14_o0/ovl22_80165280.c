#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVec;

typedef struct {
    s32 x, y, z;
} Vec32;

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
} EnemyWork;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

extern s32 func_80032d14(s16, s16, s16, s16);
extern void func_80032ef4(void *, s16, s32);
extern u32 func_80033144(void *, void *);
extern void func_80036a30(void *, Vec32 *, s32);
extern void func_80036b2c(s32 *, s32, s32);
extern u32 func_80036b84(void *, s32, s32, s32);
extern u32 func_80036c68(void *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVec *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800837d0(s16, SVec *, SVec *);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1158;
extern s32 D_800e9028;

void ovl22_80165280(EnemyWork *arg0) {
    SVec sp10;
    SVec sp18;
    Vec32 sp20;
    u8 *p234;
    s32 ang;

    p234 = arg0->f234;
    ang = func_80032d14(arg0->f28, arg0->f30, D_800c76b0.f19AA8, D_800c76b0.f19AB0);
    if (func_80033144(&D_800e1130, arg0) & 0xFF) {
        sp10.x = 0x640;
        sp10.z = 0x12C;
    } else {
        sp10.x = 0x7D0;
        sp10.z = 0x10E;
        func_80036b2c(&arg0->f2C, D_800c76b0.f19AAC + 0x82, 1);
    }

    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f00 |= 0xA;
        arg0->f06++;
    case 1:
        arg0->f1E8 = 2;
        arg0->f06 += func_80036c68(arg0, 2, 3, 0);
        func_800837d0(arg0->f66, &sp10, &sp10);
        sp20.x = arg0->f28 + sp10.x;
        sp20.z = arg0->f30 + sp10.z;
        func_80036a30(&D_800e1158, &sp20, 0x12C);
        func_80032ef4(arg0, ang + 0x60, 0x30);
        if (++arg0->f1F4 >= 7) {
            arg0->f1E9 = 9;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f1E8 = 0xC;
        arg0->f06 += func_80036b84(arg0, 0xC, 3, 0);
        if (arg0->f1E9 == 0x3F) {
            arg0->f06++;
        }
        func_800837d0(arg0->f66, &sp10, &sp10);
        sp20.x = arg0->f28 + sp10.x;
        sp20.z = arg0->f30 + sp10.z;
        func_80036a30(&D_800e1158, &sp20, 0xFA);
        if (arg0->f1E9 == 0x32) {
            sp18.x = *(u16 *)(p234 + 0x11EE);
            sp18.y = *(u16 *)(p234 + 0x11F2);
            sp18.z = *(u16 *)(p234 + 0x11F6);
            func_80037780(0x2800, 0, &D_800e9028, &sp18);
        }
        if (arg0->f1E9 == 0x2D) {
            func_80052bd0(4, 0);
            func_80052c6c(0xA, 0xFF, 0);
            func_80052d10(8, 0xFF, 0x28, 0xA);
            func_80052bd0(3, 0x2E);
            func_80052d10(0x10, 0xC8, 0x5A, 0x2E);
            func_80052d10(0x28, 0x64, 0x28, 0x3E);
        }
        break;
    case 3:
        func_80032ef4(arg0, ang + 0x60, 0x30);
        arg0->f06 += func_80036b84(arg0, 0xD, 3, 0);
        if (arg0->f1E9 == 0x95) {
            arg0->f1E9 = 0x74;
        }
        break;
    }
}
