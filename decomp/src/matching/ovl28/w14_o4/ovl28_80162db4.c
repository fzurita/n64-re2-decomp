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
    u16 f00;
    u16 f02;
    u16 f04;
} AtkEntry;

typedef struct {
    AtkEntry e[4];
} AtkTable;

typedef struct {
    u8 pad00[0x908];
    MATRIX f908;
} PartBuf;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f30;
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
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    PartBuf *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7[1];
    u16 f2B8;
} Work;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x178];
        s16 f1C60;
        s16 f1C62;
        s16 f1C64;
        u8 pad1C66[2];
        s8 f1C68;
        s8 f1C69;
        s8 f1C6A;
        u8 pad1C6B[0x39];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        Work *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

extern void func_80032b5c(Work *, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl28_80168cb4(Work *, MATRIX *);

extern GameState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;
extern AtkTable ovl28_D_80168d70;

void ovl28_80162db4(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    u8 lim[2] = { 0x1E, 0x14 };
    AtkTable tbl;

    tbl = ovl28_D_80168d70;
    switch (arg0->f04.b.b2) {
    case 0:
        {
            AtkEntry *e = &tbl.e[arg0->f2B8 & 1];
            s32 hi = e->f02 << 16;
            s32 lo = (e->f00 << 8) + 0x04000000;
            arg0->f1E8.w = hi + lo;
        }
        if (arg0->f2B8 & 1) {
            func_80077d18(3, arg0);
        }
        arg0->f04.b.b2 = 1;
        arg0->f206 = 0;
        if (arg0->f04.b.b1 == 7) {
            s32 idx = (arg0->f2B8 & 1) + 2;
            s32 hi = tbl.e[idx].f02 << 16;
            s32 lo = (tbl.e[idx].f00 << 8) + 0x0B000000;
            arg0->f206 = 1;
            arg0->f2B8 &= 0xFFDF;
            arg0->f1E8.w = hi + lo;
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f207 = 0;
        arg0->f1F6 = 0;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (arg0->f1E8.b.b2 != 0) {
            arg0->f1E0 >>= 1;
            arg0->f1E4 >>= 1;
        }
        if (func_80089d54(arg0, arg1, arg2, tbl.e[arg0->f2B8 & 1].f04) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B6 = (arg0->f1F6 & 0xFF) + 0x1E;
        }
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 >= 6 && arg0->f1E8.b.b1 < lim[arg0->f206] && arg0->f207 == 0) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x20);
            if (arg0->f28C >= 0xED9U || func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x52C) != 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B6 = 0xA;
                if (!(func_80033604() & 3)) {
                    arg0->f04.w = 0x01080000;
                }
            }
        }
        if (arg0->f206 == 0) {
            if (arg0->f1E8.b.b1 == 0x2E) {
                if (arg0->f207 == 0 || !(func_80033604() & 3)) {
                    arg0->f1E8.w = (tbl.e[arg0->f2B8 & 1].f00 << 8) + 0x08000000;
                    arg0->f207 = 1;
                }
            }
        } else {
            if (arg0->f1E8.b.b1 == 0x1E && arg0->f207 == 0) {
                arg0->f1E8.w = (tbl.e[arg0->f2B8 & 1].f00 << 8) + 0x08000000;
                arg0->f207 = 1;
            }
        }
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x20);
            if (arg0->f207 != 0) {
                if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400) != 0) {
                    arg0->f66 += 0x80;
                }
            }
            sv0.vx = 0x1F4;
            sv0.vy = 0x183;
            sv0.vz = 0;
            sv1.vx = 0x44C;
            sv1.vy = 0x183;
            sv1.vz = 0;
            ovl28_80168cb4(arg0, &mat);
            hit = 0;
            if (func_8003307c(&mat, &D_800e1158, 0x384, &sv0) != 0 || func_8003307c(&mat, &D_800e1158, 0x384, &sv1) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                if (D_800c76b0.s18000.f1CEF == 0) {
                    s32 ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
                    s16 dir = ang - 0x400;
                    s32 diff = ((D_800c76b0.s18000.f1AE6 - dir) + 0x400) & 0xFFF;
                    u8 back = (diff < 0x800);
                    if (arg0->f207 != 0) {
                        back = (diff >= 0x800);
                        dir = ang - 0xC00;
                    }
                    func_80059e00(0x1E, 1);
                    if (arg0->f206 == 0) {
                        D_800e1134 = ((back + 4) << 16) + 0x02000000;
                        if (back == 0) {
                            D_800c76b0.s18000.f1AE6 = dir + 0x800;
                        }
                    } else {
                        D_800e1134 = ((back + 4) << 16) + 0x02000000;
                        if (back == 0 && arg0->f207 == 0) {
                            D_800e1134 = 0x02050100;
                            D_800c76b0.s18000.f1C68 = 5;
                            D_800c76b0.s18000.f1C69 = 5;
                            D_800c76b0.s18000.f1C6A = 3;
                            D_800c76b0.s18000.f1C60 = 0x96;
                            D_800c76b0.s18000.f1C62 = 0;
                            D_800c76b0.s18000.f1C64 = 0;
                        } else if (arg0->f207 != 0) {
                            if (back == 0) {
                                D_800c76b0.s18000.f1AE6 = dir + 0x800;
                            }
                        }
                    }
                    D_800c76b0.s18000.f1CD0 = arg0;
                    D_800c76b0.s18000.f1CEF |= 0x80;
                    D_800c76b0.s18000.f1CA4 = arg0->f224;
                    D_800c76b0.s18000.f1CA8 = arg0->f228;
                    arg0->f207 = 1;
                    arg0->f2B8 &= 0xFFFE;
                    func_80077d18(6, arg0);
                    arg0->f1F6 = 0xF;
                    func_80052bd0(2, 0);
                    func_80052c6c(6, 0xFA, 0);
                }
            }
            sv0.vx = 0x320;
            sv0.vy = 0x183;
            sv0.vz = 0;
            func_8004276c(&mat, &sv0, &sv0);
            mat.t[0] += sv0.vx;
            mat.t[1] += 0x96 + sv0.vy;
            mat.t[2] += sv0.vz;
            func_80069f1c(mat.t, 0x190, 0x8000, 1);
            if (D_8011270c != 0) {
                MATRIX *pm = &arg0->f234->f908;
                arg0->f04.w = 0x01060000;
                arg0->f2B6 = 0x1E;
                sv0.vx = 0x320;
                sv0.vy = 0x183;
                sv0.vz = 0;
                *pm = mat;
                func_80037780(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vx -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vy -= (func_80033604() & 0xFF) - 0x80;
                func_80037780(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vz -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, pm, &sv0);
            }
        }
        break;
    }
}
