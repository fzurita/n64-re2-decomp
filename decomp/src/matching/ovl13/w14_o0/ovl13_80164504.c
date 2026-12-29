#include "common.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[2];
    s8 f05;
    u8 pad06[6];
    s16 f0C;
    s16 f0E;
    s16 f10;
} SubWork;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 f1E8;
            u8 f1E9;
            u8 f1EA;
            u8 f1EB;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    SubWork sub;
} EnemyWork;

typedef struct {
    u8 pad0[0x18288];
    EnemyWork *f18288;
    u8 pad1828C[0x181C];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

typedef struct {
    s16 x, y, z;
} SVec;

extern void func_80032b5c(void *, s16);
extern s32 func_80032d14(s16, s16, s16, s16);
extern s32 func_80032e74(void *, s16, s16, s32);
extern u32 func_80033604(void);
extern void func_80035b84(void *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl13_80165c58(void *, s32, s32);
extern void ovl13_80166100(void *);
extern void ovl13_801661d8(void *, s32);
extern GState D_800c76b0;

void ovl13_80164504(EnemyWork *arg0, s32 arg1, s32 arg2) {
    SVec sv;
    s32 tmp;

    switch (arg0->f06) {
    case 0:
        func_80077d18(3, arg0);
        arg0->f1E8.word = 0x09000700;
        arg0->f1E2 = 0;
        arg0->f1E0 = 0;
        arg0->sub.f05 = 0;
        arg0->sub.f0C = 0;
        tmp = (s16)func_80032d14(D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f28, arg0->f30);
        arg0->sub.f0E = tmp - arg0->f66;
        D_800c76b0.f18288->f1E0 = 0x64;
        if (func_80033604() & 1) {
            arg0->sub.f10 = 0xC8;
        } else {
            arg0->sub.f10 = -0xC8;
        }
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 1) | 2);
        arg0->sub.f01 = 3;
        arg0->sub.f02 = 3;
        arg0->f06 = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        {
            u8 *p = (u8 *)arg0 + 0x2B4;
            s8 t;
            t = arg0->sub.f01 - 1;
            p[1] = t;
            if ((t & 0xFF) == 0xFF) {
                ovl13_801661d8(arg0, 1);
            }
            t = arg0->sub.f02 - 1;
            p[2] = t;
            if ((t & 0xFF) == 0xFF) {
                ovl13_801661d8(arg0, 1);
            }
        }
        arg0->sub.f0C += 0x14;
        arg0->f2C += arg0->sub.f0C;
        func_80032b5c(D_800c76b0.f18288, arg0->sub.f0E);
        if (arg0->sub.f10 < 0) {
            if (arg0->f68 >= -0x7FF) {
                arg0->f68 += arg0->sub.f10;
            }
        } else {
            if (arg0->f68 < 0x800) {
                arg0->f68 += arg0->sub.f10;
            }
        }
        sv.x = arg0->f28;
        sv.y = arg0->f2C;
        sv.z = arg0->f30;
        tmp = arg0->f25E - 0xFA;
        if (tmp < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2C = tmp;
            arg0->f1E8.word = 0x0B000700;
            arg0->sub.f01 = func_80033604() & 0xF;
            arg0->f68 = 0;
            if (arg0->f1F2 < 0) {
                arg0->sub.f01 = 0xB;
                func_80035b84(arg0);
                arg0->f06 = 5;
            } else {
                arg0->f06 = 3;
            }
        }
        break;
    case 3:
        if (--arg0->sub.f01 == 0xFF) {
            arg0->f06 = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f1E8.b.f1E9--;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x400) != 0) {
                ovl13_80165c58(arg0, 1, 9);
            } else {
                arg0->f1F4 = func_80033604() & 0xF;
                ovl13_80165c58(arg0, 1, 0);
            }
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->sub.f01 == 0xFF) {
            ovl13_80165c58(arg0, 7, 0);
        }
        break;
    }
}
