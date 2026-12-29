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
    u8 pad[0x14];
    s32 x;
    s32 y;
    s32 z;
} S3307cObj;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} S3307cVec;

typedef struct {
    s32 f00;
    s16 f04;
} S3307cOff;

extern u32 func_80040bb4(s32);
extern void func_80042824(S3307cObj *, S3307cOff *, S3307cVec *);

s32 func_8003307c(S3307cObj *arg0, S3307cVec *arg1, u32 arg2, S3307cOff *arg3) {
    S3307cOff off;
    S3307cVec pos;
    s32 dx;
    s32 dz;

    if (arg3 == NULL) {
        off.f00 = 0;
        off.f04 = 0;
    } else {
        s32 t0 = arg3->f00;
        u16 t1 = arg3->f04;
        off.f00 = t0;
        off.f04 = t1;
    }
    func_80042824(arg0, &off, &pos);
    pos.x += arg0->x;
    pos.y += arg0->y;
    pos.z += arg0->z;
    dx = pos.x - arg1->x;
    dz = pos.z - arg1->z;
    return func_80040bb4(dx * dx + dz * dz) < arg2;
}
