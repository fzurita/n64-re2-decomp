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
        u8 pad00[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0x2C];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0xC];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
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
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xA];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
} Work;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80089d54(Work *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl19_801622b8(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s16 dir;

    if (arg0->f28C < 0x190U && (D_800c76b0.s18000.f1A7A & 6)) {
        *(s32 *)&arg0->f04 = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        func_80037780(0x81FA0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        arg0->f1E8 = ((func_80033604() & 7) << 0x10) + 0x09000000;
        arg0->f1F4 = 0;
        func_80052bd0(1, 0);
        func_80052c6c(5, 0x50, 0);
        return;
    }

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0xF00;
        arg0->f06 = 1;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
    case 1:
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0x1E) {
            arg0->f1E0 = 0x1E;
        }
        if (arg0->f1E0 >= 0x79) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = (func_80033604() & 0xF) + 0xA;
            arg0->f207 = (u8)arg0->f206 >> 1;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 3;
        } else {
            arg0->f1E0 -= 0x14;
        }
        dir = func_80032e74(arg0, arg0->f260, arg0->f262, 0x10);
        if (!(func_80033604() & 3)) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, (s16)((func_80033604() & 1) * -0x20));
        }
        if (dir > 0) {
            arg0->f1F6 += 4;
            if (arg0->f1F6 < -0x40) {
                arg0->f1F6 += 8;
            }
            if (arg0->f1F6 < -0x80) {
                arg0->f1F6 += 0x10;
            }
            if (arg0->f1F6 < -0x100) {
                arg0->f1F6 += 0x10;
            }
        }
        if (dir < 0) {
            arg0->f1F6 -= 4;
            if (arg0->f1F6 >= -0x3F) {
                arg0->f1F6 -= 8;
            }
            if (arg0->f1F6 >= 0x81) {
                arg0->f1F6 -= 0x10;
            }
            if (arg0->f1F6 >= 0x101) {
                arg0->f1F6 -= 0x10;
            }
        }
        arg0->f66 += arg0->f1F6;
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        func_8004276c(&mat, &sv1, &sv2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            if (func_80033604() & 1) {
                *(s32 *)&arg0->f04 = 0x01050000;
                if (func_80033604() & 1) {
                    *(s32 *)&arg0->f04 = 0x01070000;
                }
            }
            arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
        }
        break;
    }
}
