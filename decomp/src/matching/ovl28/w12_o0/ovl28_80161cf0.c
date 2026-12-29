#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 x;
    s16 z;
} Pos2;

typedef struct {
    u8 pad00[8];
    u8 f08[0x50];
    u8 f58[2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part; /* size 0x178 */

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x61];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 f2B7;
    u16 f2B8;
    u8 f2BA;
    u8 pad2BB[0xD];
    u8 f2C8;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x7B96];
    s16 f215FA;
} GState;

extern void func_80033648(EnemyWork *);
extern void func_800349d0(EnemyWork *, s32, s16 *);
extern void func_80040e58(void *, void *);
extern void func_8004db5c(EnemyWork *);
extern void func_8004dcb8(EnemyWork *, s32);
extern void func_800653d0(EnemyWork *, VECTOR *, s32, s32);
extern void ovl28_80166fec(EnemyWork *);
extern void ovl28_8016841c(EnemyWork *, Part *);
extern void ovl28_801687f0(EnemyWork *, Part *);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern VECTOR D_800e1158;
extern void (*ovl28_D_80168ed0[])(EnemyWork *, s32, s32);
extern Pos2 ovl28_D_80168ef0[];
extern Pos2 ovl28_D_80168ef8[];

void ovl28_80161cf0(EnemyWork *arg0) {
    s32 pad[2];
    VECTOR sp18;
    s16 sp28;
    Part *p;

    sp18 = D_800e1158;
    if (arg0->f2B8 & 8) {
        if (D_800c76b0.f215FA != 3) {
            sp18.vx = ovl28_D_80168ef0[arg0->f2B7 & 0xF].x;
            sp18.vz = ovl28_D_80168ef0[arg0->f2B7 & 0xF].z;
        } else {
            sp18.vx = ovl28_D_80168ef8[arg0->f2B7 & 0xF].x;
            sp18.vz = ovl28_D_80168ef8[arg0->f2B7 & 0xF].z;
        }
    }
    func_800653d0(arg0, &sp18, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2B8 & 2) {
            arg0->f2B4--;
            if (arg0->f2B4 == 0xFF) {
                if (arg0->f2B5 != 0) {
                    arg0->f2B5--;
                }
                arg0->f2B4 = 15;
                if (arg0->f2B5 == 0) {
                    arg0->f2B8 &= ~2;
                }
            }
        }
        if (arg0->f2B8 & 4) {
            arg0->f2B8 |= 1;
        }
        if (arg0->f2B6 != 0) {
            arg0->f2B6--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        arg0->f2BA = (arg0->f2BA + 1) & 0x3F;
        ovl28_D_80168ed0[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        ovl28_80166fec(arg0);
        arg0->f250 = &D_800e1130;
        func_800349d0(arg0, arg0->f66, &sp28);
        sp28 &= 0xFFF;
        if (sp28 > 0x800) {
            sp28 -= 0xFFF;
        }
        p = &arg0->f234[3];
        p->f5A += sp28;
        func_80040e58(p->f58, p->f08);
        p->f5A -= sp28;
        ovl28_8016841c(arg0, &arg0->f234[4]);
        ovl28_801687f0(arg0, &arg0->f234[4]);
        if (!(arg0->f2B8 & 0x40)) {
            func_80033648(arg0);
        }
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}
