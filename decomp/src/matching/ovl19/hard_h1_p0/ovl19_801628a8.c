typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 raw[8];
} Table8;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    MATRIX f38;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[4];
    s8 f04;
    s8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x10];
    u16 f270;
    s16 f272;
    u8 pad274[0x40];
    s16 f2B4;
} Work;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x28C];
        Work *f1D40;
    } s18000;
} GameState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_80089d54(Work *, s32, s32, s32);

extern GameState D_800c76b0;
extern Table8 ovl19_D_80165390;

void ovl19_801628a8(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    Table8 tbl;
    MATRIX mat;
    s32 i;
    Part *p;

    tbl = ovl19_D_80165390;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x04000700;
        arg0->f06 = 1;
        arg0->f1F4 = 5;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f270 & 1) {
            D_800c76b0.s18000.f1D40->f04 = 8;
            D_800c76b0.s18000.f1D40->f05 = 0;
            D_800c76b0.s18000.f1D40->f06 = 0;
            arg0->f06 = 2;
            arg0->f234[5].f00 &= ~0x4000;
            arg0->f234[6].f00 &= ~0x4000;
            arg0->f234[7].f00 &= ~0x4000;
            arg0->f234[8].f00 &= ~0x4000;
            arg0->f234[9].f00 &= ~0x4000;
        }
        break;
    case 2:
        if (--arg0->f1F4 == -1) {
            u8 b = tbl.raw[func_80033604() & 7];
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b0 = b;
            arg0->f1F4 = (func_80033604() & 7) | 8;
            func_80037780(0x107D0, arg0->f66, &arg0->f234[4].f38, 0);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        sv0.vx = 0;
        sv0.vy = -0x190;
        sv0.vz = -0xC8;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 3:
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        arg0->f234[9].f00 |= 0x4000;
        arg0->f06 = 4;
        arg0->f1E8.w = 0;
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        p = arg0->f234;
        arg0->f06 = 6;
        arg0->f1E8.w = 0x06000700;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        for (i = 10; i != 0; i--) {
            p->f00 &= ~0x4000;
            p++;
        }
        p = arg0->f234; func_80037780(0x20FA0, arg0->f66, &p->f38, 0);
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x0E000700;
            arg0->f06 = 8;
        }
        arg0->f1F4 += arg0->f1E0;
        arg0->f1F6 += arg0->f1E2;
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 7:
        func_80089d54(arg0, arg1, arg2, 0x200);
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 8:
        arg0->f1E2 = 0x64;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 9;
        arg0->f1E8.w = 0x03000700;
        p = arg0->f234;
        func_80037780(0x10FA0, arg0->f66, &p->f38, 0);
        func_80037780(0x1388, arg0->f66, &p->f38, 0);
    case 9:
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += arg0->f1F4 * 0xF;
        arg0->f1F4++;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f06 = 0xA;
        }
        break;
    case 10:
        arg0->f1E8.w = 0xF00;
        arg0->f06 = 0xB;
        arg0->f1E0 = 0x50;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
    case 11:
        func_80032dbc(arg0, (s16)arg0->f270, arg0->f272, 0x10);
        if (arg0->f1E0 < 0x3C) {
            arg0->f1E0 = 0x3C;
        }
        if (arg0->f1E0 >= 0x97) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = 0xA;
            arg0->f207 = 5;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 4;
        } else {
            arg0->f1E0 -= 0x28;
        }
        func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        func_8004276c(&mat, &sv1, &sv2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        break;
    }
}
