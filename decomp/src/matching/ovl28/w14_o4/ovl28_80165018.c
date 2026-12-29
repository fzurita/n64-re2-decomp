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
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} SubMat;

typedef struct {
    u32 f00;
    u8 pad04[4];
    MATRIX f08;
    u8 pad28[0x10];
    MATRIX f38;
    SVECTOR f58;
    u8 pad60[0xB1];
    s8 f111;
    u8 pad112[0xA];
    s16 f11C;
    u8 pad11E[2];
    SubMat *f120;
    u8 pad124[4];
    s16 f128;
    u8 pad12A[0x4E];
} Part;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[1];
    u8 f08;
    u8 pad09[0x1D7];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x38];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
    u8 pad2B6[4];
    s8 f2BA;
} Work;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1D40];
        Work *f1D40;
    } s18000;
} GameState;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80040cf4(MATRIX *, MATRIX *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_80041fe0(MATRIX *, MATRIX *);
extern void func_80066288(Work *, Part *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl28_801658dc(Work *, Part *);

extern GameState D_800c76b0;
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;
extern s8 ovl28_D_80168fe8[];

void ovl28_80165018(Work *arg0, s32 arg1, s32 arg2) {
    s32 i;
    Part *p;
    s32 floor_y;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x14000000;
        arg0->f206 = 0x3C;
        arg0->f06 = 1;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        p = &arg0->f234[18];
        p->f11C = 0;
        p->f111 = 0;
        p = arg0->f234;
        for (i = 16; i != 0; i--) {
            p->f00 |= 0x4000;
            p++;
        }
        arg0->f234[4].f00 &= ~0x4000;
        arg0->f234[5].f00 &= ~0x4000;
        arg0->f234[6].f00 &= ~0x4000;
        arg0->f234[10].f00 &= ~0x4000;
        arg0->f234[11].f00 &= ~0x4000;
        arg0->f234[12].f00 &= ~0x4000;
        arg0->f234[13].f00 &= ~0x4000;
        arg0->f234[14].f00 &= ~0x4000;
        arg0->f234[15].f00 &= ~0x4000;
        p = &arg0->f234[4];
        p->f120->f0C = 0;
        p->f120->f10 = 0x1000;
        func_80066288(arg0, p);
    case 1:
        arg0->f1E4 = 0;
        arg0->f1E0 = arg0->f206 >> 2;
        if (arg0->f270 & 1) {
            arg0->f06 = 2;
            arg0->f207 = 1;
        }
        break;
    case 2:
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        p = &arg0->f234[17];
        p->f128 += 0x199;
        p->f120->f0C = 0x1000 - (arg0->f207 * 0x1000);
        p->f120->f10 = arg0->f207 * 0x1000;
        func_80066288(arg0, p);
        arg0->f207 = (arg0->f207 + 1) & 1;
        break;
    case 3:
        arg0->f1F4 = 0x2D;
        arg0->f06 = 4;
        arg0->f1F6 = 0x80;
        arg0->f206 = 6;
        arg0->f1F4 = 0;
    case 4:
        p = &arg0->f234[17];
        p->f120->f0C -= arg0->f1F6;
        func_80066288(arg0, p);
        if (--arg0->f206 == -1) {
            arg0->f206 = 6;
            arg0->f1F6 *= -1;
        }
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 5;
            arg0->f1F4 = 0;
        }
        break;
    case 5:
        p = &arg0->f234[17];
        if (arg0->f1F4 >= 0x10) {
            p->f128 += 0x14;
            p->f120->f0C -= 0x200;
            func_80066288(arg0, p);
        } else {
            p->f120->f0C += 0x100;
            func_80066288(arg0, p);
            p->f128 -= 0x14;
        }
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 6;
            arg0->f1F4 = 0x1E;
            arg0->f1F6 = 0;
            arg0->f2B4 = 1;
            arg0->f2B5 = 0;
            p = &arg0->f234[18];
            p->f11C = 0;
            p->f111 = 0;
        }
        break;
    case 6:
        {
            Part *base = arg0->f234;
            s16 tmp;
            p = &base[17];
            p->f120->f10 += 0x100;
            func_80066288(arg0, p);
            p->f58.vx += arg0->f1F6;
            tmp = arg0->f1F6;
            arg0->f1F6 = tmp + 3;
            if (arg0->f1F4 < 5) {
                arg0->f1F6 = tmp - 3;
            }
            func_80040e58(&base[17].f58, &base[17].f08);
        }
        if (--arg0->f1F4 == -1) {
            p = &arg0->f234[17];
            p->f00 |= 0x8040;
            p->f58.vx = 0x258;
            p->f58.vy = 0;
            p->f58.vz = 0x400;
            func_80040e58(&p->f58, &p->f08);
            func_80041fe0(&p->f38, &p->f08);
            p->f38.t[0] = -0x3543;
            p->f38.t[2] = -0x4450;
            arg0->f207 = 1;
            if (D_800c76b0.s18000.f1D40->f08 == 0x44) {
                p->f38.t[0] = -0x51BA;
                p->f38.t[2] = -0x61BC;
                arg0->f207 = 0;
            }
            arg0->f06 = 7;
            arg0->f1F4 = 0x1E;
            arg0->f206 = 3;
            arg0->f1E8 = 0x1F00;
            if (arg0->f207 != 0) {
                p->f38.t[1] -= 0x7D0;
            }
        }
        break;
    case 7:
        func_80089d54(arg0, arg1, arg2, 0x80);
        p = &arg0->f234[17];
        p->f58.vx = arg0->f1F6;
        p->f58.vy = 0;
        p->f58.vz = 0;
        arg0->f1F6 -= 2;
        func_80040e58(&p->f58, &p->f08);
        func_80040cf4(&p->f08, &p->f38);
        floor_y = 0;
        p->f38.t[1] += arg0->f1F4;
        arg0->f1F4 += 9;
        if (arg0->f207 != 0) {
            floor_y = 0x96;
        }
        {
            s32 lim = (s32)((u32)floor_y | (((u32)floor_y << 1) & 1U));
            if (lim < p->f38.t[1]) {
                p->f38.t[1] = lim;
            arg0->f1F4 = -(arg0->f1F4 >> 3);
            if (--arg0->f206 == -1) {
                arg0->f06 = 8;
                arg0->f1F4 = 8;
                arg0->f1E8 = 0x01001F00;
                arg0->f207 = 0;
                arg0->f206 = 0;
            }
            p->f120->f10 -= 0x100;
        }
        }
        p->f120->f10 -= 0x100;
        func_80066288(arg0, p);
        arg0->f1E0 = -0x14;
        arg0->f1E4 = 0;
        func_80032b5c(arg0, 0);
        break;
    case 8:
        p = &arg0->f234[17];
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 9;
            arg0->f1F4 = 8;
        }
        p->f120->f10 += 0x40;
        func_80066288(arg0, p);
        if (arg0->f270 & 2) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            if (arg0->f207 < 0x5A) {
                arg0->f207++;
            }
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            func_80066288(arg0, p);
        }
        if (arg0->f270 & 4) {
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
            func_80032b5c(arg0, 0);
        }
        break;
    case 9:
        p = &arg0->f234[17];
        p->f120->f10 -= 0x40;
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 8;
            arg0->f1F4 = 8;
        }
        func_80066288(arg0, p);
        if (arg0->f270 & 2) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            if (arg0->f207 < 0x5A) {
                arg0->f207++;
            }
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            func_80066288(arg0, p);
        }
        if (arg0->f270 & 4) {
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
            func_80032b5c(arg0, 0);
        }
        break;
    }

    if (arg0->f270 & 0x20) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = 0xE;
    }
    if (arg0->f270 & 0x40) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = -0xE;
    }
    if (arg0->f270 & 0x80) {
        ovl28_D_80168f4e = 0;
        ovl28_D_80168f4f = 0;
    }
    if (arg0->f270 & 0x100) {
        p = &arg0->f234[4];
        p->f120->f10 += arg0->f206 * 10;
        if (arg0->f206 < 0x5A) {
            arg0->f206++;
        }
        if (p->f120->f10 >= 0x1001) {
            p->f120->f10 = 0x1000;
        }
        func_80066288(arg0, p);
    }
    ovl28_801658dc(arg0, &arg0->f234[18]);
    p = &arg0->f234[1];
    p->f120->f0C = 0x1000 - (ovl28_D_80168fe8[arg0->f2BA] * 5);
    func_80066288(arg0, p);
    p = &arg0->f234[2];
    p->f120->f0C = 0x1000 - (ovl28_D_80168fe8[arg0->f2BA] * 5);
    func_80066288(arg0, p);
}
