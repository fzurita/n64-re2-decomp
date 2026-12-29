#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;

typedef struct {
    u8 pad0[0x38];
    MATRIX mat;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x174];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *f234;
    u8 pad238[0x86];
    u8 f2BE;
} Work;

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 D_800e9028;
extern Entry6 ovl17_D_80167ff4[];

void ovl17_8016703c(Work *arg0, u8 arg1, u8 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    s32 dir;
    s32 tmp;
    Part *p;
    Entry6 *e;
    s32 id;

    e = &ovl17_D_80167ff4[arg2 & 0x7F];
    tmp = func_80032d14(arg0->f2A, arg0->f32, arg0->f2A, arg0->f32);
    p = arg0->f234;
    p += arg1;
    dir = (s16)tmp;
    id = e->f0 & 0x7F;
    if (e->f0 & 0x80) {
        sp10.vx = 0;
        sp10.vy = -100;
        sp10.vz = 0;
        func_80037780((id << 24) | (e->f1 << 16) | e->f4, dir, &p->mat, &sp10);
    } else {
        sp10.vx = 0;
        sp10.vy = dir;
        sp10.vz = 0;
        func_80040e58(&sp10, &sp20);
        sp18.vz = 0;
        sp18.vy = 0;
        sp18.vx = 0;
        switch ((s32)arg0->f2BE) {
        case 1:
            sp18.vy = 0x320;
            break;
        case 2:
        case 3:
            sp18.vx = 0x190;
            break;
        }
        func_8004276c(&sp20, &sp18, &sp10);
        sp10.vx += *((u16 *)((u8 *)p + 0x4E));
        sp10.vy += *((u16 *)((u8 *)p + 0x52));
        sp10.vz += *((u16 *)((u8 *)p + 0x56));
        if (arg2 & 0x80) {
            sp10.vy = arg0->f1A8;
        }
        func_80037780((id << 24) | (e->f1 << 16) | e->f4, dir, &D_800e9028, &sp10);
    }
}
