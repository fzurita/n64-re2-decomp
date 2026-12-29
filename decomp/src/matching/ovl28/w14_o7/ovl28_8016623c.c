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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80077d18(s32, void *);
extern void ovl28_80162624(void *, s32, s32);
extern void ovl28_8016665c(void *, s32, s32);
extern void ovl28_8016676c(void *);
extern void ovl28_8016684c(void *);
extern void ovl28_801669dc(void *);
extern void ovl28_80166b14(void *);
extern void ovl28_80166ca4(void *);

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern u8 ovl28_D_8016904c[];

void ovl28_8016623c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    u8 *p;

    if (*(u8 *)(arg0 + 6) == 0) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        func_80040e58(&sv, &mat);

        sv.vx = 100;
        sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
        sv.vz = 0x80 - (func_80033604() & 0xFF);
        if ((*(u8 *)(arg0 + 0x26E) % 3) == 0) {
            sv.vx = 100;
            sv.vy = 0x3BC - ((func_80033604() & 0xFF) * 2);
        }
        func_8004276c(&mat, &sv, &sv);

        sv.vx += *(s16 *)(p + 0x4E);
        sv.vy += *(s16 *)(p + 0x52);
        sv.vz += *(s16 *)(p + 0x56);

        if (*(u8 *)(arg0 + 5) != 0x10) {
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sv);
            sv.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }

        *(s8 *)(arg0 + 0x2BC) = 1;
        *(s8 *)(arg0 + 0x2BD) = 0;

        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl28_801669dc(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0x10 && *(u8 *)(arg0 + 0x2C8) == 0) {
            ovl28_8016676c(arg0);
            *(u8 *)(arg0 + 0x2C8) = 0x2D;
        }
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C3) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 4) && *(s16 *)(arg0 + 0x1F2) < 200) {
            *(u8 *)(arg0 + 0x2B5) = 50;
            *(u16 *)(arg0 + 0x2B8) |= 4;
        }
        if (*(u16 *)(arg0 + 0x2B8) & 0x80) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl28_8016665c(arg0, arg1, arg2);
            return;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 1)) {
            if (*(u8 *)(arg0 + 5) == 9) {
                *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1] >> 1;
                if (*(u8 *)(arg0 + 0x26E) < 3) {
                    *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1] >> 1;
                }
            } else {
                *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1];
            }
            if (!(*(u16 *)(arg0 + 0x2B8) & 2)) {
                *(u16 *)(arg0 + 0x2B8) |= 2;
                *(s8 *)(arg0 + 0x2B4) = 0xF;
            }
        }
        if (*(u8 *)(arg0 + 0x2B5) < 12) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl28_80162624(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x2B5) = 0;
        *(s8 *)(arg0 + 0x2B4) = 0;
        *(u16 *)(arg0 + 0x2B8) &= 0xFFFD;
    }
    ovl28_8016665c(arg0, arg1, arg2);
}
