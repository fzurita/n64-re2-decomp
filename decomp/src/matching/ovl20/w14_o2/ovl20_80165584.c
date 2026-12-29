#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 m[8];
} MATRIX;

typedef struct {
    u8 pad00[0x50];
    s32 f50;
} Part;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x200];
    Part *f234;
    u8 pad238[0x87];
    u8 f2BF;
    s8 f2C0;
    u8 pad2C1;
    s16 f2C2;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
} S_c76b0;

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

extern S_c76b0 D_800c76b0;
extern s32 D_800e9028;

void ovl20_80165584(Work *arg0) {
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR v3;
    MATRIX mtx;
    s16 ang;

    switch (arg0->f2BF) {
    case 0:
        break;
    case 1:
        arg0->f2BF = 2;
        arg0->f2C0 = 0;
        arg0->f2C2 = func_80032d14((s16)arg0->f28, (s16)arg0->f30, (s16)D_800c76b0.f19AA8, (s16)D_800c76b0.f19AB0);
    case 2:
        v1.vx = 0;
        ang = arg0->f2C2;
        v1.vy = ang;
        v1.vz = 0;
        func_80040e58(&v1, &mtx);

        v1.vx = -(arg0->f2C0 * 200) - 200;
        v1.vy = 200;
        func_8004276c(&mtx, &v1, &v2);

        v1.vx = -200;
        v1.vy = 0;
        v1.vz = 0;
        func_8004276c(&mtx, &v1, &v3);

        {
            Part *p = arg0->f234;
            v1.vx = arg0->f28 + v2.vx;
            v1.vy = p->f50;
            v1.vz = arg0->f30 + v2.vz;
        }
        {
            s32 t = 0x1080 - (func_80033604() & 0xFF);
            func_80037780((t - arg0->f2C0 * 160) | 0x90000, ang, &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx - ((func_80033604() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz - ((func_80033604() & 0xFF) - 0x80);
        {
            u32 r0 = func_80033604();
            u32 r1 = func_80033604();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            func_80037780(hi | (t - arg0->f2C0 * 160), ang, &D_800e9028, &v1);
        }

        if (arg0->f2C0 == 1) {
            func_80037780(0x000A1000, (s16)(ang + 0x800), &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + (v3.vx << 1);
        v1.vz = arg0->f30 + v2.vz + (v3.vz << 1);
        {
            s32 t = 0x1080 - (func_80033604() & 0xFF);
            func_80037780((t - arg0->f2C0 * 160) | 0x90000, ang, &D_800e9028, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx * 3 - ((func_80033604() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz * 3 - ((func_80033604() & 0xFF) - 0x80);
        {
            u32 r0 = func_80033604();
            u32 r1 = func_80033604();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            func_80037780(hi | (t - arg0->f2C0 * 160), ang, &D_800e9028, &v1);
        }

        if (arg0->f2C0++ >= 13) {
            arg0->f2BF = 0;
        }
        break;
    }
}
