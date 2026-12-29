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
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x29];
    s32 f298;
    u8 pad29C[0x1E];
    u16 f2BA;
    s8 f2BC;
    u8 pad2BD[1];
    s8 f2BE;
    u8 f2BF;
    u8 pad2C0[4];
    u8 f2C4;
} Work;

typedef struct {
    u8 b0;
    u8 b1;
} DmgEntry;

extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void ovl20_801626f4(Work *, s32, s32);
extern void ovl20_80164d40(Work *);
extern void ovl20_80164e20(Work *);
extern void ovl20_80164f00(Work *);
extern void ovl20_80165038(Work *);
extern void ovl20_8016524c(Work *, s32);
extern void ovl20_80165e1c(Work *, s32, s32);

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;
extern void (*ovl20_D_80168024[][9])(Work *, s32, s32);
extern DmgEntry ovl20_D_801682ac[];

void ovl20_80165954(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    MATRIX mat;

    if (arg0->f04.b.b2 == 0) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6);
        ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30);
        if (arg0->f04.b.b1 != 0x10) {
            u8 *p = arg0->f234 + 0x178;
            s32 ang = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
            sv.vx = 0;
            sv.vy = ang;
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80040e58(&sv, &mat);
            sv.vx = 0x320;
            sv.vy = 0;
            if (arg0->f26E == 0) {
                sv.vx = 0x1F4;
                sv.vy = 0xC8;
            }
            func_8004276c(&mat, &sv, &sv);
            sv.vx += *(s16 *)(p + 0x4E);
            sv.vy += *(s16 *)(p + 0x52);
            sv.vz += *(s16 *)(p + 0x56);
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x90000, (s16)ang, &D_800e9028, &sv);
            if (ovl20_D_801682ac[arg0->f04.b.b1 - 1].b0 >= 4) {
                sv.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x80000, (s16)ang, &D_800e9028, &sv);
            }
            if (!(func_80033604() & 3)) {
                func_80037780(0x1017D0, (s16)ang, &D_800e9028, &sv);
                func_80037780(0x1F0817D0, (s16)(ang - (((func_80033604() & 0xFF) * 4) - 0x200)), &D_800e9028, &sv);
            }
        }
        if (arg0->f2BC != 0) {
            arg0->f2BC -= ovl20_D_801682ac[arg0->f04.b.b1 - 1].b1;
            if (arg0->f2BC <= 0) {
                arg0->f2BC = 1;
            }
            arg0->f66 -= 0x23E;
            {
                s16 chk = func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x1C2);
                arg0->f66 += 0x23E;
                if (chk == 0 && arg0->f2BC == 1) {
                    arg0->f2BC = 0;
                }
            }
        }
        if (arg0->f04.b.b1 == 9) {
            ovl20_80164f00(arg0);
        }
        if (arg0->f04.b.b1 == 0x11) {
            ovl20_80165038(arg0);
        }
        if (arg0->f04.b.b1 == 0xA) {
            ovl20_80164d40(arg0);
        }
        if (arg0->f04.b.b1 == 0xB) {
            ovl20_80164e20(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            ovl20_8016524c(arg0, 1);
        }
        if (arg0->f04.b.b1 == 0x10 && arg0->f2C4 == 0) {
            ovl20_80164d40(arg0);
            arg0->f2C4 = 0x2D;
        }
        if ((u32)(arg0->f04.b.b1 - 5) < 2U && arg0->f2BF == 0) {
            arg0->f2BF = 1;
        }
        arg0->f2BA &= ~0x2000;
        if (arg0->f2BE != 0) {
            arg0->f04.w = arg0->f298;
            if (arg0->f04.b.b0 != 2) {
                ovl20_801626f4(arg0, arg1, arg2);
                return;
            }
            if ((arg0->f2BA & 0x1000) && arg0->f2BC == 0) {
                arg0->f2BC = 1;
            }
        }
    }
    if (arg0->f2BC == 0) {
        ovl20_80165e1c(arg0, arg1, arg2);
        return;
    }
    ovl20_D_80168024[arg0->f04.b.b1 - 1][arg0->f26E](arg0, arg1, arg2);
}
