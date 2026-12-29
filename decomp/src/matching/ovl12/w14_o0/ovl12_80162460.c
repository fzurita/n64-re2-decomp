#include "common.h"

typedef struct {
    u8 pad0[2];
    u16 f02;
} ElemD78;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Target;

typedef struct {
    s32 f00;
    u8 pad04[1];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[0x20];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[3];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[5];
    u8 f2BB;
    u8 pad2BC[8];
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
} GState;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s16, s16, s32);
extern s32 func_80032fac(void *, void *, s16, s16);
extern u32 func_80033604(void);
extern void func_800653d0(void *, s32 *, s32, s32);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl12_801664d8(void *);
extern void ovl12_80166980(void *, s32, s32);
extern void ovl12_80166b60(void *);
extern void ovl12_80166ba0(void *);
extern Target *ovl12_80166bd4(void *);
extern GState D_800c76b0;
extern u8 ovl12_D_80166c80[];
extern ElemD78 ovl12_D_80166d78[];

void ovl12_80162460(EnemyWork *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    Target *tgt;

    if (arg0->state.b.f06 == 0) {
        arg0->state.b.f06 = 1;
        arg0->f1E0 = 0x1E;
        arg0->f1E4 = 0;
        arg0->f206 = 0;
        arg0->f2B5 = 0;
        arg0->f2C9 = 0;
        arg0->f25C &= 0xFD;
        arg0->f26F &= 0x7F;
        arg0->f00 = (arg0->f00 & 0xEFFFFFFF) | 0x04000000;
        arg0->f2C4 = ovl12_D_80166d78[func_80033604() & 7].f02;
        arg0->f2C6 = ovl12_D_80166d78[func_80033604() & 7].f02;
    }
    tgt = ovl12_80166bd4(arg0);
    sp10[0] = tgt->f28 + arg0->f2C4;
    sp10[1] = tgt->f2C;
    sp10[2] = tgt->f30 + arg0->f2C6;
    func_800653d0(arg0, sp10, 0, 0);
    arg0->f66 += func_80032e74(arg0, arg0->f260, arg0->f262, 0x10);
    func_80032b5c(arg0, 0);
    if (arg0->f28C < 0xBB8U) {
        arg0->f206++;
        if (D_800c76b0.f19A7A & 4) {
            arg0->f206 += 0x14;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && arg0->f28C >= 0x259U) {
            arg0->f05 = 3;
            arg0->state.half = 0;
        }
    } else {
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && (D_800c76b0.f19A7A & 4)) {
            arg0->f206 += 0x14;
        }
    }
    if (arg0->f206 >= 0x41 || (D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        arg0->f05 = 2;
        arg0->state.half = 0;
        arg0->f206 = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (arg0->f2BB == 0) {
        if (!(func_80033604() & 0x3F)) {
            arg0->f2BB = ovl12_D_80166c80[func_80033604() & 7];
        }
    }
    ovl12_80166980(arg0, 4, 6);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}
