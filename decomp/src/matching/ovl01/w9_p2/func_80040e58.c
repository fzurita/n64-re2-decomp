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

extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);

void func_80040e58(SVECTOR *arg0, MATRIX *arg1) {
    s32 cx = func_800408c0(arg0->vx);
    s32 sx = func_80040968(arg0->vx);
    s32 cy = func_800408c0(arg0->vy);
    s32 sy = func_80040968(arg0->vy);
    s32 cz = func_800408c0(arg0->vz);
    s32 sz = func_80040968(arg0->vz);
    s32 m00, m01, m10, m11, m12, m20, m22;
    s32 sycz;
    s32 sxsy;

    m00 = (cy * cz) >> 12;
    m01 = -((cy * sz) >> 12);
    sycz = (sy * cz) >> 12;
    m10 = (cx * sz + sx * sycz) >> 12;
    sxsy = (sx * sy) >> 12;
    m11 = (cx * cz - sxsy * sz) >> 12;
    m12 = -(sx * cy) >> 12;
    m20 = (sx * sz - cx * sycz) >> 12;
    m22 = (cx * cy) >> 12;

    arg1->m[0][2] = sy;
    arg1->m[0][0] = m00;
    arg1->m[0][1] = m01;
    arg1->m[1][2] = m12;
    arg1->m[2][2] = m22;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    arg1->m[2][0] = m20;
    arg1->m[2][1] = (sx * cz + cx * ((sy * sz) >> 12)) >> 12;
}
