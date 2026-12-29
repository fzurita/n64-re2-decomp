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
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} SubMat;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x20];
    u8 pad58[0x50];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    s16 fC4;
    s16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    SubMat *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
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
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[8];
    s16 f27A;
    u8 pad27C[0x3C];
    u16 f2B8;
    s8 f2BA;
    u8 pad2BB[5];
    s8 f2C0;
    s8 f2C1;
    s8 f2C2;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80066288(Work *, Part *);
extern void func_80066554(Work *, Part *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl28_80168720(Work *, Part *, void *);

extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;
extern s8 ovl28_D_80168fe8[];
extern s32 ovl28_D_80169028;
extern s32 ovl28_D_80169034;

void ovl28_80164730(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    s32 i;
    Part *p;

    if (arg0->f04.b.b2 < 4) {
        p = &arg0->f234[1];
        p->f120->f0C = 0x1000 - (ovl28_D_80168fe8[arg0->f2BA] * 5);
        func_80066288(arg0, p);
        p = &arg0->f234[2];
        p->f120->f0C = 0x1000 - (ovl28_D_80168fe8[arg0->f2BA] * 5);
        func_80066288(arg0, p);
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x0E001F00;
        arg0->f1F4 = 0x78;
        arg0->f25C |= 2;
        if (arg0->f270 & 1) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 2;
            arg0->f1F4 = 0x50;
            arg0->f1F6 = 5;
            arg0->f1E8.w = 0x12001F00;
            arg0->f207 = 0;
            arg0->f206 = 1;
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.b.b2 = 3;
            arg0->f1F4 = 0x5A;
            arg0->f1F6 = 5;
            arg0->f1E8.w = 0x0F001F00;
            arg0->f206 = 1;
        }
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 == 0x76) {
            Part *p2;
            s32 t;
            p = &arg0->f234[16];
            p2 = &arg0->f234[6];
            t = p->fA8; p->fA8 = p2->fA8; p2->fA8 = t;
            t = p->fAC; p->fAC = p2->fAC; p2->fAC = t;
            t = p->fB0; p->fB0 = p2->fB0; p2->fB0 = t;
            t = p->fB4; p->fB4 = p2->fB4; p2->fB4 = t;
            t = p->fC4; p->fC4 = p2->fC4; p2->fC4 = t;
            t = p->fC6; p->fC6 = p2->fC6; p2->fC6 = t;
            t = p->fCC; p->fCC = p2->fCC; p2->fCC = t;
            t = p->fC8; p->fC8 = p2->fC8; p2->fC8 = t;
        }
        break;
    case 3:
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
            arg0->f2C2 = 0;
        }
        if (arg0->f1F4 < 0x28) {
            p = &arg0->f234[2];
            p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
            arg0->f1F6 += 5;
            arg0->f206 *= -1;
            func_80066288(arg0, p);
        }
        break;
    case 4:
        arg0->f27A = 0x1000;
        p = arg0->f234;
        for (i = 16; i != 0; i--) {
            p->f124 += 0x1E;
            p->f126 += 0xA;
            p->f128 += 0x1E;
            if (p->f128 >= 0x1001) {
                p->f00 &= ~0x400;
            }
            p++;
        }
        if (arg0->f1E8.b.b1 == 0xF) {
            void *m = arg0->f234[2].f38;
            sv.vx = 0x64;
            sv.vy = 0;
            sv.vz = -0xC8;
            func_80037780(0x1000, arg0->f66, m, &sv);
            sv.vy = -0xC8;
            func_80037780(0x11000, arg0->f66, m, &sv);
            sv.vy = -0x190;
            func_80037780(0xC18, arg0->f66, m, &sv);
            sv.vy = -0x258;
            func_80037780(0x830, arg0->f66, m, &sv);
            sv.vy = 0xC8;
            func_80037780(0x10830, arg0->f66, m, &sv);
        }
        if (arg0->f1E8.b.b1 >= 0x15) {
            p = &arg0->f234[1];
            p->f120->f0C -= 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
            }
            func_80066288(arg0, p);
            p = &arg0->f234[2];
            p->f120->f0C -= 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
            }
            func_80066288(arg0, p);
            p = &arg0->f234[4];
            p->f120->f0C -= 0xC8;
            p->f120->f10 += 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
                p->f120->f10 = 0x1000;
            }
            func_80066288(arg0, p);
        }
        p = &arg0->f234[2];
        p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
        arg0->f206 *= -1;
        func_80066288(arg0, p);
        p = &arg0->f234[5];
        p->f120->f0C -= 0x64;
        if (p->f120->f0C < 0) {
            p->f120->f0C = 0;
        }
        func_80066288(arg0, p);
        func_80066554(arg0, p);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.b.b2 = 5;
            arg0->f1E8.w = 0x13001F00;
            arg0->f1F4 = 0x5A;
            arg0->f207 = 0xA;
            arg0->f2BA = 0;
            arg0->f25C &= 0xFD;
        }
        func_80032b5c(arg0, 0);
        ovl28_80168720(arg0, &arg0->f234[3], &ovl28_D_80169034);
        break;
    case 5:
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 6;
            ovl28_D_80168f4e = 0;
            ovl28_D_80168f4f = 0;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
            arg0->f2C2 = 0;
            arg0->f2B8 |= 0x40;
        }
        p = &arg0->f234[1];
        p->f120->f0C = -(s32)ovl28_D_80168fe8[arg0->f2BA] * 5;
        func_80066288(arg0, p);
        p = &arg0->f234[2];
        p->f120->f0C = -(s32)ovl28_D_80168fe8[arg0->f2BA] * 5;
        func_80066288(arg0, p);
        if (arg0->f1F6 > 0) {
            p = &arg0->f234[2];
            p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
            arg0->f1F6 -= 0xA;
            arg0->f206 *= -1;
            func_80066288(arg0, p);
        }
        if (arg0->f1F4 < 0x46) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            arg0->f207++;
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            func_80066288(arg0, p);
        }
        if (arg0->f1F4 == 0x28) {
            ovl28_D_80168f4e = -0xA;
            ovl28_D_80168f4f = 0xE;
        }
        if (arg0->f1F4 == 0xA) {
            ovl28_D_80168f4e = -0xA;
            ovl28_D_80168f4f = -0xE;
        }
        break;
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f1E8.b.b2 = 0x1C;
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1E8.b.b1 == 0x32) {
            arg0->f04.b.b2 = 7;
            arg0->f1E8.w = 0x13001F00;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
        }
        func_80032b5c(arg0, 0);
        func_80066554(arg0, &arg0->f234[5]);
        ovl28_80168720(arg0, &arg0->f234[3], &ovl28_D_80169028);
        break;
    case 7:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f1AA &= 0xBFFF;
            arg0->f2B8 &= 0xFFBF;
        }
        func_80032b5c(arg0, 0);
        func_80066554(arg0, &arg0->f234[5]);
        ovl28_80168720(arg0, &arg0->f234[3], &ovl28_D_80169028);
        break;
    }
}
