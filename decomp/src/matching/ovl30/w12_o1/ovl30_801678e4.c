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
    s8 b[3];
} Arr3;

typedef struct {
    s8 b[15];
} Arr15;

extern void func_800341f4(s32, s16, s16, s32);
extern s32 D_800eb290;
extern Arr3 ovl30_D_80167d10;
extern Arr15 ovl30_D_80167d14;
extern s8 ovl30_D_80167d60;
extern s8 ovl30_D_80167d61;
extern s16 ovl30_D_80167d62;
extern s16 ovl30_D_80167d64;
extern s16 ovl30_D_80167d66;
extern s16 ovl30_D_80167d68;
extern s8 ovl30_D_80167d6a;
extern s8 ovl30_D_80167d6b;

void ovl30_801678e4(s32 arg0, s32 arg1) {
    s16 tmp1 = ovl30_D_80167d66;
    s16 tmp2 = ovl30_D_80167d68;
    Arr3 a3 = ovl30_D_80167d10;
    Arr15 a15 = ovl30_D_80167d14;
    s32 v;

    if (ovl30_D_80167d60 > ovl30_D_80167d6a) {
        ovl30_D_80167d66 = -1;
    }
    if (ovl30_D_80167d60 < ovl30_D_80167d6a) {
        ovl30_D_80167d66 = 1;
    }
    if (ovl30_D_80167d61 > ovl30_D_80167d6b) {
        ovl30_D_80167d68 = -1;
    }
    if (ovl30_D_80167d61 < ovl30_D_80167d6b) {
        ovl30_D_80167d68 = 1;
    }
    if (-ovl30_D_80167d66 == tmp1) {
        ovl30_D_80167d62 = (ovl30_D_80167d62 * 2) / 3;
    }
    if (-ovl30_D_80167d68 == tmp2) {
        ovl30_D_80167d64 = (ovl30_D_80167d64 * 2) / 3;
    }
    if (ovl30_D_80167d60 == ovl30_D_80167d6a) {
        v = ovl30_D_80167d62;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl30_D_80167d60 = ovl30_D_80167d6a;
            ovl30_D_80167d66 = 0;
            ovl30_D_80167d62 = 0;
        }
    }
    if (ovl30_D_80167d61 == ovl30_D_80167d6b) {
        v = ovl30_D_80167d64;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl30_D_80167d61 = ovl30_D_80167d6b;
            ovl30_D_80167d68 = 0;
            ovl30_D_80167d64 = 0;
        }
    }
    tmp1 = ovl30_D_80167d60;
    tmp2 = ovl30_D_80167d61;
    ovl30_D_80167d62 += ovl30_D_80167d66;
    ovl30_D_80167d64 += ovl30_D_80167d68;
    ovl30_D_80167d60 += (s8)ovl30_D_80167d62;
    ovl30_D_80167d61 += (s8)ovl30_D_80167d64;
    if (ovl30_D_80167d60 >= 9) {
        ovl30_D_80167d60 = 8;
    }
    if (ovl30_D_80167d60 < -8) {
        ovl30_D_80167d60 = -8;
    }
    if (ovl30_D_80167d61 >= 9) {
        ovl30_D_80167d61 = 8;
    }
    if (ovl30_D_80167d61 < -8) {
        ovl30_D_80167d61 = -8;
    }
    {
        s16 dx = ovl30_D_80167d60 - tmp1;
        s16 dy = ovl30_D_80167d61 - tmp2;
        func_800341f4(arg1, dy, dx, D_800eb290);
    }
}
