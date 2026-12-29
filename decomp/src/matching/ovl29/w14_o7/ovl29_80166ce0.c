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
extern void ovl29_801625b0(void *, s32, s32);
extern void ovl29_8016724c(void *);
extern void ovl29_801673b4(void *);
extern void ovl29_801674ec(void *);
extern void ovl29_8016767c(void *);
extern void ovl29_8016780c(void *);
extern void ovl29_80168298(void *, s32, s32);

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern u8 ovl29_D_801698b4[];

void ovl29_80166ce0(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s32 ang;
    u8 *p;

    if (*(u8 *)(arg0 + 6) == 0) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        if (*(u16 *)(arg0 + 0x1AA) != 2) {
            sv1.vx = 0;
            sv1.vy = ang;
            sv1.vz = 0;
            func_80040e58(&sv1, &mat);

            sv1.vx = 0xC8;
            sv1.vy = -0xC8;
            sv2.vx = (*(u16 *)(arg0 + 0x1E0) * 4) + 0x12C;
            sv2.vy = 0;
            sv2.vz = 0;
            if ((*(u8 *)(arg0 + 0x26E) % 3) == 0) {
                sv1.vx = 0x96;
                sv1.vy = 0x2BC;
                sv2.vx = (*(u16 *)(arg0 + 0x1E0) * 2) + 0x96;
                sv2.vy = 0x2BC;
            }
            func_8004276c(&mat, &sv1, &sv1);
            sv1.vx += *(s16 *)(p + 0x4E);
            sv1.vy += *(s16 *)(p + 0x52);
            sv1.vz += *(s16 *)(p + 0x56);

            func_8004276c(&mat, &sv2, &sv2);
            sv2.vx += *(s16 *)(p + 0x4E);
            sv2.vy += *(s16 *)(p + 0x52);
            sv2.vz += *(s16 *)(p + 0x56);

            if (*(u8 *)(arg0 + 5) != 0x10 && *(u8 *)(arg0 + 5) != 0xC) {
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sv1);
                sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv1);
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv2);
                sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv2);
                if (*(u8 *)(arg0 + 5) != 1) {
                    func_80077d18(2, arg0);
                }
            }
        } else {
            p = *(u8 **)(arg0 + 0x234);
            sv1.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv1.vy = 0;
            sv1.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            p += 0x790;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, p, &sv1);
            sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, p, &sv1);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, p + 0x908, &sv1);
            func_80077d18(4, arg0);
        }
        *(s8 *)(arg0 + 0x2BC) = 1;
        *(s8 *)(arg0 + 0x2BD) = 0;
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C5) = 1;
        }
        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl29_801674ec(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl29_8016767c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl29_8016724c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl29_801673b4(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl29_8016780c(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0x10 && *(u8 *)(arg0 + 0x2CA) == 0) {
            ovl29_8016724c(arg0);
            *(u8 *)(arg0 + 0x2CA) = 0x2D;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 4) && *(s16 *)(arg0 + 0x1F2) < 200) {
            *(u8 *)(arg0 + 0x2B5) = 50;
            *(u16 *)(arg0 + 0x2B8) |= 4;
        }
        if (*(u16 *)(arg0 + 0x2B8) & 0x200) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl29_80168298(arg0, arg1, arg2);
            return;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 1)) {
            *(u8 *)(arg0 + 0x2B5) += ovl29_D_801698b4[*(u8 *)(arg0 + 5) - 1];
            if (!(*(u16 *)(arg0 + 0x2B8) & 2)) {
                *(u16 *)(arg0 + 0x2B8) |= 2;
                *(s8 *)(arg0 + 0x2B4) = 0xF;
            }
        }
        if ((*(u16 *)(arg0 + 0x2B8) & 0x80) || *(u8 *)(arg0 + 0x2B5) < 12) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl29_801625b0(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x2B5) = 0;
        *(s8 *)(arg0 + 0x2B4) = 0;
        *(u16 *)(arg0 + 0x2B8) &= 0xFFFD;
    }
    ovl29_80168298(arg0, arg1, arg2);
}
