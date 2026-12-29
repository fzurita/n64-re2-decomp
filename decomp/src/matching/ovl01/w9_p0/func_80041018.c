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
} SVECTOR;

typedef struct {
    s16 m[3][3];
} MATRIX3;

extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);

void func_80041018(SVECTOR *r, MATRIX3 *m) {
    s32 sx = func_800408c0(r->vx);
    s32 cx = func_80040968(r->vx);
    s32 sy = func_800408c0(r->vy);
    s32 cy = func_80040968(r->vy);
    s32 sz = func_800408c0(r->vz);
    s32 cz = func_80040968(r->vz);
    s32 t = (cx * cy) >> 12;

    m->m[0][0] = (sy * sz + t * cz) >> 12;
    m->m[0][1] = (t * sz - sy * cz) >> 12;
    m->m[0][2] = (cy * sx) >> 12;
    m->m[1][0] = (sx * cz) >> 12;
    m->m[1][1] = (sx * sz) >> 12;
    m->m[1][2] = -cx;
    m->m[2][0] = (cx * ((sy * cz) >> 12) - cy * sz) >> 12;
    m->m[2][1] = (cy * cz + cx * ((sy * sz) >> 12)) >> 12;
    m->m[2][2] = (sx * sy) >> 12;
}
