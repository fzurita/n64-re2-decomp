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
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

extern s32 func_80032d14(s16, s16, s16, s16);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);

s32 func_80036a30(VECTOR *arg0, VECTOR *arg1, s16 arg2) {
    SVECTOR sv;
    u32 mask;

    sv.vx = arg2;
    sv.vz = 0;
    sv.vy = 0;
    mask = ((arg0->x - arg1->x) & 0x80000000U) | (((u32)((arg0->z - arg1->z) & 0x80000000U)) >> 1);
    func_800837d0(func_80032d14(arg0->x, arg0->z, arg1->x, arg1->z), &sv, &sv);
    arg0->x += sv.vx;
    arg0->z += sv.vz;
    if ((mask ^ ((arg0->x - arg1->x) & 0x80000000U)) != (((u32)((arg0->z - arg1->z) & 0x80000000U)) >> 1)) {
        arg0->x = arg1->x;
        arg0->z = arg1->z;
        return 1;
    }
    return 0;
}
