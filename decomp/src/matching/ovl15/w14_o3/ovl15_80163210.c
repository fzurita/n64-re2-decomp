typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0x3C];
    s32 f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x65];
    u8 f2C2;
    u8 pad2C3;
    u16 f2C4;
    u16 f2C6;
} Work15;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    MATRIX f44;
    s32 f64;
    u8 pad68[8];
    s32 f70;
} Player15;

extern void func_80036b2c(s32 *, s32, s32);
extern void func_80049ff8(s32, MATRIX *, MATRIX *);
extern void func_80082200(void *, s32, s32);
extern void func_80083758(void *, s32);
extern void func_800838c0(s32 *, s32 *, MATRIX *, SVECTOR *);
extern s32 ovl15_801635d0(s32, s32, s32);
extern s32 ovl15_80163698(s32, s32, s32);
extern Player15 D_800e1c60;
extern s32 D_800e8d00;

s32 ovl15_80163210(Work15 *arg0) {
    MATRIX mat;
    s32 pad[4];
    SVECTOR sv;
    s32 pad2[2];
    Player15 *p;
    s32 s0;

    s0 = arg0->f234;
    p = &D_800e1c60;
    func_80082200(&sv, 0, sizeof(SVECTOR));
    switch (arg0->f2C2) {
    case 0:
        break;
    case 1:
        arg0->f1F6 = 0;
        func_80083758(&D_800e8d00, 0x1D);
        arg0->f2C2++;
    case 2:
        arg0->f2C6 += ovl15_801635d0(13, arg0->f1F6, 240);
        arg0->f2C4 += ovl15_801635d0(13, arg0->f1F6, -320);
        arg0->f1F6++;
        if (p->f30 - arg0->f30 < 8100) {
            p->f30 = arg0->f30 + 8100;
        }
        if (arg0->f1F6 == 13) {
            s32 a0 = s0 + 0x908;
            arg0->f1F6 = 0;
            p->f70 = a0;
            arg0->f25C &= ~4;
            func_80049ff8(a0, &p->f44, &mat);
            p->f28 = mat.t[0];
            p->f2C = mat.t[1];
            p->f30 = mat.t[2];
            p->f44 = mat;
            func_800838c0(&p->f28, &p->f64, &p->f44, &sv);
            arg0->f2C2++;
        }
        break;
    case 3:
        arg0->f2C6 += ovl15_801635d0(6, arg0->f1F6, -140);
        arg0->f2C4 += ovl15_801635d0(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 70);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 4:
        arg0->f2C6 += ovl15_80163698(6, arg0->f1F6, -140);
        arg0->f2C4 += ovl15_80163698(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 145);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 25);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 5:
        arg0->f2C6 += ovl15_801635d0(7, arg0->f1F6, 75);
        arg0->f2C4 += ovl15_801635d0(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 55);
        }
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 6:
        arg0->f2C6 += ovl15_80163698(7, arg0->f1F6, 75);
        arg0->f2C4 += ovl15_80163698(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 7:
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 30);
        }
        break;
    }
}
