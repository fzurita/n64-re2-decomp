#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVec;

typedef struct {
    s32 x, y, z;
} Vec32;

typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0xB0];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x2E];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    EnemyWork *f250;
    u8 pad254[0x64];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
};

extern void func_80032dbc(void *, s32, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_80036a30(void *, Vec32 *, s32);
extern s32 func_80036b84(void *, s32, s32, s32);
extern void func_80036c68(void *, s32, s32, s32);
extern s32 func_80040bb4(s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern void func_800837d0(s16, SVec *, SVec *);
extern s32 ovl23_801622f4(void *, s32, s32, s32, s32, s32);
extern void ovl23_801625b0(void *, s32);
extern void ovl23_80162694(s32);
extern void ovl23_80162cf8(void *);
extern void ovl23_80163068(void *, s32, s32, s32, s32);
extern EnemyWork D_800e1130;
extern SVec ovl23_D_8016600c;
extern Vec32 ovl23_D_80166680;

void ovl23_801641a4(EnemyWork *arg0, s32 arg1, s32 arg2) {
    SVec sp18 = ovl23_D_8016600c;
    EnemyWork *pl = &D_800e1130;
    s32 dx, dz;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        func_800837d0(arg0->f66, &sp18, &sp18);
        ovl23_D_80166680.x = arg0->f28 + sp18.x;
        ovl23_D_80166680.z = arg0->f30 + sp18.z;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (ovl23_801622f4(arg0, 0xA, 6, 0xA, 0xC8, pl->f136) != 0) {
            ovl23_80162cf8(arg0);
            func_80052bd0(3, 0);
            func_80052d10(0xC, 0xB4, 0x28, 0);
            func_80077d18(5, arg0);
            if (!(arg0->f2B8 & 8)) {
                ovl23_80162694(0xA);
            }
        }
        if (arg0->f1E9 == 0xF && !(arg0->f2B8 & 8)) {
            arg0->f04 = 0x01010000;
            arg0->f2C6 = 0x1E;
        }
        func_80036c68(arg0, 9, 3, 0);
        func_80032dbc(arg0, pl->f28, pl->f30, 0x20);
        if (arg0->f2B8 & 8) {
            func_80036a30(&pl->f28, &ovl23_D_80166680, 0xC8);
        }
        dx = arg0->f28 - ovl23_D_80166680.x;
        dz = arg0->f30 - ovl23_D_80166680.z;
        func_80040bb4(dx * dx + dz * dz);
        if (arg0->f1E9 == 0x29 && (arg0->f2B8 & 8)) {
            arg0->f1E9 = 0xA;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 2:
        if (arg0->f1E9 == 0xB) {
            func_80052bd0(6, 2);
            func_80052d10(0x1E, 0xF0, 0x78, 1);
            func_80052c6c(0x32, 0x78, 0x1E);
            func_80052d10(0x14, 0xFF, 0x64, 0x60);
            func_80052d10(0x11, 0xB4, 0x32, 0x74);
            pl->f250 = arg0;
            pl->f66 = arg0->f66 + 0x800;
            pl->f224 = arg0->f224;
            pl->f228 = arg0->f228;
            pl->f04 = 0x05000000;
            func_800331fc(pl, arg1, arg2, 0);
            ovl23_80163068(arg0, 8, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 9, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 0xA, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 0xB, 0xD0, 0x50, 0x50);
        }
        arg0->f1E8 = 3;
        if (func_80036b84(arg0, 3, 3, 0) != 0) {
            if (arg0->f2B8 & 8) {
                arg0->f04 = 0x01060000;
            } else {
                arg0->f04 = 0x01010000;
            }
        }
        if (arg0->f1E9 >= 0xCU) {
            func_8003331c(arg0, arg1, arg2, 0);
        } else {
            ovl23_801625b0(arg0, 0);
        }
        break;
    }
}
