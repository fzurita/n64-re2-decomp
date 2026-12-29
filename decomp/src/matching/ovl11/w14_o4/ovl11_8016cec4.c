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
    u32 w[5];
} ROTMAT;

typedef struct {
    ROTMAT rot;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s32 f04;
    MATRIX f08;
    u8 pad28[8];
} SubWork;

typedef struct {
    u32 f00;
    u8 pad04[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u32 f00;
    u8 pad04[0x10];
    MATRIX f14;
    u8 pad34[0x30];
    SVECTOR f64;
    u8 pad6C[0x138];
    s32 f1A4;
    u8 pad1A8[0x10];
    ROTMAT f1B8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    u8 pad1D8[0x40];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x54];
    u8 f2B4;
    u8 f2B5;
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
    u8 f2BA;
    u8 f2BB;
    s16 f2BC;
    u8 pad2BE[2];
    s32 f2C0;
    u8 pad2C4[0xA];
    s16 f2CE;
} Work;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80033a60(s32, s32, s32, s32);
extern void func_800341dc(s32, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80082200(void *, s32, s32);
extern s32 func_8008a348(SubWork *, s32, s32, s32);

extern s32 D_800c76b0;

void ovl11_8016cec4(Work *arg0, s32 arg1, s32 arg2) {
    SubWork sub;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;

    func_80082200(&sub, 0, sizeof(sub));
    sub.f04 = 0x7E;
    if (!(arg0->f2B6 & 1)) {
        return;
    }

    switch (arg0->f2B5) {
    case 0:
        {
            Part *p;
            arg0->f2B9 = 0;
            arg0->f2BA = 7;
            arg0->f2B8 = arg0->f2B4;
            p = &arg0->f234[1];
            arg0->f1CC = p->f4C;
            arg0->f1D4 = p->f54;
            arg0->f2B5 = 1;
            arg0->f2BC = arg0->f64.vy;
            arg0->f2BB = (func_80033604() & 0x1F) + 0xA;
            func_800339dc(&arg0->f2C0, 0, 0x02BC01F4, 0, &arg0->f1CC);
        }
    case 1:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        func_8008a348(&sub, arg0->f1A4, arg0->f218, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        sv0.vx = 0;
        sv0.vy = arg0->f2BC;
        sv0.vz = 0;
        func_80040e58(&sv0, &mat);
        sv0.vx = (func_80033604() & 7) + 0xA;
        sv0.vy = 0;
        func_8004276c(&mat, &sv0, &sv1);
        arg0->f1CC += sv1.vx;
        arg0->f1D4 += sv1.vz;
        if (--arg0->f2BB == 0xFF) {
            arg0->f2B5 = 2;
        }
        break;
    case 2:
        arg0->f2B8 = 1;
        arg0->f2BA = 7;
        arg0->f2B9 = 0;
        arg0->f2B5 = 3;
    case 3:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        arg0->f2B5 += func_8008a348(&sub, arg1, arg2, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        sv0.vx = 0;
        sv0.vy = arg0->f2BC;
        sv0.vz = 0;
        func_80040e58(&sv0, &mat);
        sv0.vx = 0x1E;
        sv0.vy = 0;
        func_8004276c(&mat, &sv0, &sv1);
        arg0->f1CC += sv1.vx;
        arg0->f1D4 += sv1.vz;
        break;
    case 4:
        arg0->f234[1].f00 |= 0x40;
        arg0->f2B5 = 5;
        arg0->f2B8 = 0x16;
        arg0->f2B9 = 0;
        arg0->f2BA = 7;
        arg0->f2BB = (func_80033604() & 0x1F) + 0xA;
        func_800341dc(arg0->f2C0, D_800c76b0);
        if (func_80033604() & 1) {
            arg0->f2B5 = 8;
            return;
        }
    case 5:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        arg0->f2B5 += func_8008a348(&sub, arg1, arg2, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        break;
    case 6:
        arg0->f2BB = (func_80033604() & 0x1F) + 0x3C;
        arg0->f2B5 = 7;
        if (!(func_80033604() & 0xF)) {
            arg0->f2B5 = 8;
            return;
        }
    case 7:
        sub.f00 = arg0->f2B8;
        sub.f01 = 0;
        sub.f02 = 0;
        func_8008a348(&sub, arg1, arg2, 0x200);
        if (--arg0->f2BB == 0xFF) {
            arg0->f2B5 = 5;
        }
        break;
    case 8:
        sub.f00 = arg0->f2B8;
        sub.f01 = 0;
        sub.f02 = 0;
        func_8008a348(&sub, arg1, arg2, 0x200);
        break;
    }

    if (arg0->f2B5 < 4) {
        s16 old_vy = arg0->f64.vy;
        arg0->f64.vy = arg0->f2BC;
        func_80040e58(&arg0->f64, &arg0->f14);
        arg0->f64.vy = old_vy;
        func_800424ec(&arg0->f14, &sub.f08, &mat);
        arg0->f1B8.w[0] = mat.rot.w[0];
        arg0->f1B8.w[1] = mat.rot.w[1];
        arg0->f1B8.w[2] = mat.rot.w[2];
        arg0->f1B8.w[3] = mat.rot.w[3];
        arg0->f1B8.w[4] = mat.rot.w[4];
        arg0->f1D0 = sub.f08.t[1] + arg0->f2CE;
    }

    func_80033a60(arg0->f2C0, arg0->f25E, arg0->f2BC, (arg0->f00 & 0x400) >> 9);
}
