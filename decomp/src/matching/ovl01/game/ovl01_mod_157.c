/* @rodata_f32 0x3fc90ff9=D_800b8f4c 0x45800000=D_800b8f58 0x40c90f28=D_800b8f5c */
/* @rodata_f64 0x3ff92209aaa3ad19=D_800b8f50 */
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
    u8 pad0[0x66];
    u16 f66;
} S_en;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x927C];
    u8 f2148E;
} S_800c76b0;

extern f32 func_80047d70(f32, f32);
extern f32 func_80048060(f32);
extern S_800c76b0 D_800c76b0;
extern s8 D_8010dc02;
extern s8 D_8010dc03;
extern s8 D_8010dc04;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern s8 D_8010dc09;
extern f32 D_8010dc0c;
extern s32 D_8010dd68;
extern u16 D_8010dd6a;
extern f32 D_8010dd6c;
extern s32 D_8010dd70;

void func_80055234(arg0, arg1)
S_en *arg0;
u8 arg1;
{
    if (D_800c76b0.f2148E < 2) {
        s32 x = D_800c76b0.f18210;
        if ((D_800c76b0.f18211 > D_8010dc09 || D_800c76b0.f18211 < D_8010dc08) && (x > D_8010dc07 || x < D_8010dc08)) {
            x *= 3;
        }
        if (x > D_8010dc03) {
            D_8010dd68 = (arg1 >> 3) ? (D_8010dd68 + (arg1 >> 3)) : (D_8010dd68 + 1);
            if (D_8010dd68 > arg1) {
                D_8010dd68 = arg1;
            }
        } else if (x < D_8010dc04) {
            D_8010dd68 = (arg1 >> 3) ? (D_8010dd68 - (arg1 >> 3)) : (D_8010dd68 - 1);
            if (-D_8010dd68 > arg1) {
                D_8010dd68 = -arg1;
            }
        } else if (x > D_8010dc05 || x < D_8010dc06) {
            s32 d;
            if (x < D_8010dc06) {
                x -= D_8010dc06;
                x <<= 8;
                d = (D_8010dc06 + 0x80) / 16;
            } else {
                x -= D_8010dc05;
                x <<= 8;
                d = (0x80 - D_8010dc05) / 16;
            }
            x /= d;
            x *= arg1;
            x /= D_8010dc02;
            x >>= 8;
            D_8010dd68 = x;
        } else {
            D_8010dd68 = 0;
        }
        arg0->f66 += D_8010dd6a;
    } else {
        s32 y = -D_800c76b0.f18211;
        s32 x = D_800c76b0.f18210;
        f32 ang = func_80047d70((f32)y, (f32)x) - 1.5708f;
        f32 d2 = (f32)(x * x + y * y);
        f32 len = d2 * func_80048060(d2);
        D_8010dc0c = ang;
        D_8010dd70 = (s32)len;
        arg0->f66 = (s32)(((f32)((f64)(D_8010dd6c + ang) + 1.57081) * 4096.0f) / 6.2831f);
    }
}
