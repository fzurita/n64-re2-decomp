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
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} S6a7ecVec;

extern void func_8008383c(s32, s32, S6a7ecVec *, S6a7ecVec *);
extern S6a7ecVec D_800b9330;

s32 func_8006a7ec(s32 arg0) {
    S6a7ecVec v = D_800b9330;
    s32 res;

    func_8008383c(0, arg0, &v, &v);
    res = 0;
    if (v.y < -0x4000) {
        res = 1;
    }
    if (v.x > 0x4000) {
        res = 2;
    }
    if (v.x < -0x4000) {
        res = 3;
    }
    if (v.z > 0x4000) {
        res = 4;
    }
    if (v.z < -0x4000) {
        res = 5;
    }
    return res;
}
