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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);

void func_80041454(s32 arg0, MATRIX *arg1) {
    s32 c = func_800408c0(arg0);
    s32 s = func_80040968(arg0);
    s32 t;

    t = arg1->m[0][0];
    arg1->m[0][0] = (t * c + arg1->m[2][0] * s) >> 12;
    arg1->m[2][0] = (arg1->m[2][0] * c - t * s) >> 12;

    t = arg1->m[0][1];
    arg1->m[0][1] = (t * c + arg1->m[2][1] * s) >> 12;
    arg1->m[2][1] = (arg1->m[2][1] * c - t * s) >> 12;

    t = arg1->m[0][2];
    arg1->m[0][2] = (t * c + arg1->m[2][2] * s) >> 12;
    arg1->m[2][2] = (arg1->m[2][2] * c - t * s) >> 12;
}
