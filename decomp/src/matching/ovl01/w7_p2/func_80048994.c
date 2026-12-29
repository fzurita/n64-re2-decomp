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
    f32 m[3][3];
    f32 t[3];
} S48994Mtx;

void func_80048994(S48994Mtx *dst, S48994Mtx *src) {
    f32 tx = src->t[0];
    f32 ty = src->t[1];
    f32 tz = src->t[2];
    f32 v;
    f32 acc;

    v = src->m[0][0];
    dst->m[0][0] = v;
    acc = v * tx;
    v = src->m[0][1];
    dst->m[1][0] = v;
    acc += v * ty;
    v = src->m[0][2];
    dst->m[2][0] = v;
    acc += v * tz;
    dst->t[0] = -acc;

    v = src->m[1][0];
    dst->m[0][1] = v;
    acc = v * tx;
    v = src->m[1][1];
    dst->m[1][1] = v;
    acc += v * ty;
    v = src->m[1][2];
    dst->m[2][1] = v;
    acc += v * tz;
    dst->t[1] = -acc;

    v = src->m[2][0];
    dst->m[0][2] = v;
    acc = v * tx;
    v = src->m[2][1];
    dst->m[1][2] = v;
    acc += v * ty;
    v = src->m[2][2];
    dst->m[2][2] = v;
    acc += v * tz;
    dst->t[2] = -acc;
}
