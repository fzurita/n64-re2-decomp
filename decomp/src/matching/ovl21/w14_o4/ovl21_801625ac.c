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
    s16 vx, vy, vz;
} SVECTOR3;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u16 idx;
    s16 x, y, z;
    SVECTOR3 rot;
} TargetInfo;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x44];
        s8 f1A84;
        s8 f1A85;
        u8 pad1A86[0x22];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xE];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x82];
    u16 f2BA;
    s16 f2BC;
    s16 f2BE;
    s16 f2C0;
    u8 f2C2;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80036b84(Work *, s32, s32, s32);
extern void func_80036e70(Work *);
extern s32 func_80040bb4(s32);
extern void func_80040e58(SVECTOR3 *, MATRIX *);
extern void func_800424ec(void *, MATRIX *, MATRIX *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void ovl21_801634c8(Work *);
extern u32 ovl21_8016358c(void);

extern GameState D_800c76b0;
extern s32 D_800e1134;
extern u16 D_800e1136;
extern TargetInfo ovl21_D_8016393c[];
extern u32 ovl21_D_80163b00;
extern s32 ovl21_D_80163b04;
extern s32 ovl21_D_80163b08;
extern u32 ovl21_D_80163b0c;
extern u32 ovl21_D_80163b10;

void ovl21_801625ac(Work *arg0) {
    MATRIX mat2;
    MATRIX mat1;
    s32 pad[4];
    u8 *parts;

    parts = arg0->f234;
    arg0->f2BA |= 8;
    switch (arg0->f06) {
    case 0:
        func_80077d18(3, arg0);
        *(s32 *)(parts + 0x2F0) = 1;
        *(s32 *)(parts + 0x468) = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f2C2 = ovl21_8016358c();
        arg0->f2BA |= 1;
        arg0->f06++;
    case 1:
        if (func_80036b84(arg0, 2, 0, 0) != 0) {
            func_80036e70(arg0);
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
            arg0->f1F4 = 0;
            arg0->f00 |= 0x2000;
            arg0->f06++;
        }
        break;
    case 2:
        {
            s32 dy, dist, dz;
            TargetInfo *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            func_80036b84(arg0, 3, 0, 0);
            dz = -0x6270 - arg0->f30;
            dy = -0x708 - arg0->f2C;
            dist = func_80040bb4(dz * dz + dy * dy);
            if (++arg0->f206 == 0x10) {
                arg0->f206 = 0;
                func_80077d18(3, arg0);
            }
            if (dist >= 0x709) {
                if ((arg0->f2BA & 2) || arg0->f1F4 >= 0x5A) {
                    arg0->f2BA &= ~2;
                    ovl21_801634c8(arg0);
                    *(s32 *)(parts + 0x2F0) = 0;
                    *(s32 *)(parts + 0x468) = 0;
                    arg0->f2BA &= ~1;
                    ovl21_D_80163b00 &= ~(1 << arg0->f2C2);
                    arg0->f00 &= ~0x2000;
                    *(s32 *)&arg0->f04 = 0x01000000;
                    return;
                }
                arg0->f1E2 = 0;
                arg0->f30 = -0x6270 - (dz * 0x708) / dist;
                arg0->f2C = -0x708 - (dy * 0x708) / dist;
            }
            if (arg0->f1F4 < 0x5A) {
                arg0->f1F4++;
            }
            ti = &ovl21_D_8016393c[arg0->f2C2];
            p = D_800c76b0.s18000.f1CB4;
            func_80040e58(&ti->rot, &mat1);
            mat1.t[0] = ti->x;
            mat1.t[1] = ti->y;
            mat1.t[2] = ti->z;
            func_800424ec(p + ti->idx * 0x178 + 0x38, &mat1, &mat2);
            arg0->f2BC = mat2.t[0];
            arg0->f2BE = mat2.t[1];
            arg0->f2C0 = mat2.t[2];
            dx = arg0->f28 - mat2.t[0];
            dz2 = arg0->f30 - mat2.t[2];
            hit = 0;
            if (func_80040bb4(dx * dx + dz2 * dz2) < 0xC8) {
                s32 ady = arg0->f2C - arg0->f2BE;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < 0xC8) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                arg0->f2BA = (arg0->f2BA | 2) & ~8;
                ovl21_D_80163b04++;
                if (D_800c76b0.s18000.f1CEF == 0) {
                    D_800c76b0.s18000.f1A84 = 5;
                    D_800c76b0.s18000.f1A85 = 0;
                    D_800c76b0.s18000.f1CD0 = arg0;
                    D_800c76b0.s18000.f1CA4 = arg0->f224;
                    D_800e1136 = 0;
                    D_800c76b0.s18000.f1CA8 = arg0->f228;
                    if (ovl21_D_80163b0c >= 0xE2U) {
                        D_800e1134 = 0x03000000;
                        D_800c76b0.s18000.f1C72 = -1;
                        D_800c76b0.s18000.f1CEF = 0x80;
                        ovl21_D_80163b08 = 1;
                        D_800c76b0.s18000.f1A3C |= 0x04000000;
                    }
                }
                *(s32 *)&arg0->f04 = 0x01030000;
                arg0->f00 &= ~0x2000;
                if (ovl21_D_80163b10 < 0xA0U) {
                    func_80052bd0(4, 0);
                    func_80052d10(0xC, 0x8C, 0x32, 1);
                }
            } else {
                if (!(arg0->f2BA & 2) && arg0->f1F4 < 0x5A) {
                    func_80032dbc(arg0, arg0->f2BC, arg0->f2C0, 0x40);
                    dy = arg0->f2BE - (arg0->f2C + arg0->f1E2);
                    if (dy >= 0x65) {
                        dy = 0x64;
                    }
                    if (dy < -0x64) {
                        dy = -0x64;
                    }
                    arg0->f1E2 = dy;
                } else {
                    arg0->f1E2++;
                }
                arg0->f2C += arg0->f1E2;
                if (arg0->f1E0 < 0xC8) {
                    arg0->f1E0 += arg0->f1F6++;
                }
                func_80032b5c(arg0, 0);
            }
        }
        break;
    }
}
