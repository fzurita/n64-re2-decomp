#include "common.h"

typedef struct {
    u8 pad0[0x1827C];
    void *f1827C;
    u8 pad18280[4];
    s32 f18284;
    u8 pad18288[0x17D4];
    s32 f19A5C;
    u8 pad19A60[0x14];
    s8 f19A74;
    s8 f19A75;
} GState;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} ImgInfo;

typedef struct {
    u8 pad0[6];
    s8 f06;
    u8 pad7;
    s32 f08;
} ObjDF8;

typedef struct {
    s32 w[0x13B];
} Copy4EC;

extern s32 func_80004cfc(s32, s32, s32, void *);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern s32 func_800479c8(s32, ImgInfo *, s32, s32);
extern void func_80052bbc(s32, s32);
extern void func_80076314(s32);
extern void func_80077430(s32, s32);
extern void ovl07_80170104(void);

extern s32 D_800c52d8;
extern GState D_800c76b0;
extern Copy4EC D_800e8b30;
extern s32 D_800e90f8;
extern u8 D_800e9174[];
extern u8 ovl07_D_80171770[];
extern ImgInfo ovl07_D_80171d68;
extern ImgInfo ovl07_D_80171d84;
extern ImgInfo ovl07_D_80171da0;
extern ImgInfo ovl07_D_80171dbc;
extern u8 ovl07_D_80171dd9;
extern s8 ovl07_D_80171dda;
extern s8 ovl07_D_80171ddb;
extern s16 ovl07_D_80171ddc;
extern s8 ovl07_D_80171dde;
extern s8 ovl07_D_80171ddf;
extern s8 ovl07_D_80171de0;
extern s32 ovl07_D_80171de8;
extern s32 ovl07_D_80171dec;
extern u16 ovl07_D_80171df4;
extern ObjDF8 ovl07_D_80171df8;
extern Copy4EC ovl07_D_80171e80;

void ovl07_8016e8d0(void) {
    s32 pad[4];
    s32 sz;

    func_80026980(0);
    func_80077430(0xB4, 0x18);
    D_800e90f8 = 1;
    D_800c76b0.f19A5C &= ~0x10;
    func_800274e4(2, 1);
    D_800e9174[0xF] = 0;
    func_80052bbc(0xF01C, 0x803);
    func_800428e0(0xC8);
    D_800e9174[0xE] = 0;
    ovl07_D_80171dda = 0;
    D_800c76b0.f18284 = (D_800c52d8 + 0x10007) & ~7;
    D_800c76b0.f18284 = (func_800479c8(D_800c76b0.f18284, &ovl07_D_80171d68, 0x15BE, 1) + 7) & ~7;
    D_800c76b0.f18284 = (func_800479c8(D_800c76b0.f18284, &ovl07_D_80171d84, 0x15BF, 1) + 7) & ~7;
    D_800c76b0.f18284 = (func_800479c8(D_800c76b0.f18284, &ovl07_D_80171da0, 0x15C0, 1) + 7) & ~7;
    D_800c76b0.f18284 = (func_800479c8(D_800c76b0.f18284, &ovl07_D_80171dbc, 0x15C1, 1) + 7) & ~7;
    {
        s32 p = ovl07_D_80171d68.f18;
        D_800c76b0.f18284 = (D_800c76b0.f18284 + 7) & ~7;
        D_800c76b0.f19A75 = 0x10;
        D_800c76b0.f19A74 = 8;
        ovl07_D_80171dbc.f18 = p;
        ovl07_D_80171da0.f18 = p;
        ovl07_D_80171d84.f18 = p;
    }
    sz = func_80004cfc(0x758, D_800c76b0.f18284, 1, ovl07_D_80171770);
    ovl07_D_80171df8.f06 = 0;
    D_800c76b0.f1827C = &ovl07_D_80171df8;
    {
        s32 cur = D_800c76b0.f18284;
        ovl07_D_80171df8.f08 = cur;
        cur += sz;
        D_800c76b0.f18284 = cur;
        func_80076314(cur);
    }
    ovl07_D_80171dd9 = 1;
    if (D_800c76b0.f19A5C & 0x02000000) {
        ovl07_D_80171ddb = 0x11;
    } else {
        ovl07_D_80171ddb = 0;
    }
    ovl07_D_80171de8 = 0;
    ovl07_D_80171df4 = 0x2000;
    ovl07_D_80171dec = 0;
    ovl07_D_80171e80 = D_800e8b30;
    ovl07_D_80171ddc = 0;
    ovl07_D_80171dde = 0;
    ovl07_D_80171ddf = 0;
    ovl07_D_80171de0 = 0;
    ovl07_80170104();
}
