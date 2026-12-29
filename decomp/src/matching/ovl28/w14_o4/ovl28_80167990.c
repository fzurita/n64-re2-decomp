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
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x13];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x42];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x48];
    u16 f2B8;
    u8 pad2BA[2];
    s8 f2BC;
    s8 f2BD;
    u8 pad2BE[5];
    s8 f2C3;
} Work;

extern void func_80032b5c(Work *, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, u32, SVECTOR *);
extern u32 func_80033144(Work *, void *);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80035b84(Work *);
extern void func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl28_8016676c(Work *);
extern void ovl28_8016684c(Work *);
extern void ovl28_801669dc(Work *);
extern void ovl28_80166b14(Work *);
extern void ovl28_80166ca4(Work *);
extern void ovl28_80168cb4(Work *, MATRIX *);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1134;
extern s32 D_800e1158;

void ovl28_80167990(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    arg0->f1F2 = 0;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = ((0xA - (func_80033144(arg0, &D_800e1130) & 0xFF)) << 0x18) + 0x300;
        arg0->f2BC = 2;
        arg0->f06 = 1;
        arg0->f2BD = 0;
        arg0->f26F |= 0x80;
        arg0->f2B8 |= 0x11;
        func_80035b84(arg0);
        if (arg0->f26E < 3) {
            if (arg0->f05 == 9) {
                ovl28_801669dc(arg0);
            }
            if (arg0->f05 == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (arg0->f05 == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (arg0->f05 == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (arg0->f05 == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if ((u32)(arg0->f05 - 5) < 2U) {
            arg0->f2C3 = 1;
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8.w = 0x11000700;
            arg0->f06 = 2;
            arg0->f26F &= 0x7F;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032b5c(arg0, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x04210300;
            arg0->f06 = 3;
            func_800334c8(arg0, arg1, arg2, 0);
            arg0->f207 = 0;
            func_80077d18(3, arg0);
        }
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)&arg0->f04 = 0x01090000;
        }
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 == 0x2E && arg0->f207 == 0) {
            arg0->f1E8.w = 0x08000300;
            arg0->f207 = 1;
        }
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
            if (arg0->f207 != 0) {
                if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400) != 0) {
                    arg0->f66 += 0x80;
                }
            }
            sv1.vx = 0x1F4;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 0x44C;
            sv2.vy = 0x183;
            sv2.vz = 0;
            ovl28_80168cb4(arg0, &mat);
            hit = 0;
            if (func_8003307c(&mat, &D_800e1158, 0x384U, &sv1) != 0 ||
                func_8003307c(&mat, &D_800e1158, 0x384U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.s18000.f1CEF == 0) {
                s32 ang = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
                s16 dir = ang - 0x400;
                s32 diff = ((D_800c76b0.s18000.f1AE6 - dir) + 0x400) & 0xFFF;
                u8 back = diff < 0x800;
                if (arg0->f207 != 0) {
                    back = diff >= 0x800;
                    dir = ang - 0xC00;
                }
                func_80059e00(0x1E, 1);
                D_800e1134 = ((back + 4) << 0x10) + 0x02000000;
                if (back == 0) {
                    D_800c76b0.s18000.f1AE6 = dir + 0x800;
                }
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = arg0->f224;
                D_800c76b0.s18000.f1CA8 = arg0->f228;
                func_80077d18(6, arg0);
            }
        }
        break;
    }
}
