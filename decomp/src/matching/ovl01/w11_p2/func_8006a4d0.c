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
    s32 x;
    s32 y;
    s32 z;
} Vec32;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Box6a4d0;

extern u16 func_8006a6c8(s32, s32, s32, s32, s32, s32);
extern u32 func_8006a75c(s32);
extern u32 func_8006a7ec(s32);
extern s32 func_8006b220(Box6a4d0 *);
extern s32 func_8006b264(Box6a4d0 *);

s32 func_8006a4d0(Vec32 *arg0, Box6a4d0 *arg1, s32 arg2, s32 arg3) {
    s32 x, z, y, dy;
    u32 w, h;

    x = arg1->x;
    y = func_8006b220(arg1);
    z = arg1->z;
    w = arg1->w;
    dy = func_8006b264(arg1) - y;
    h = arg1->h;

    if (arg3 != 0) {
        switch (func_8006a7ec(arg2)) {
        case 0:
            return func_8006a6c8(arg0->x, arg0->z, x, z, w, h);
        case 1:
            return -func_8006a6c8(arg0->x, arg0->z, x, z, w, h) & 3;
        case 2:
            return func_8006a6c8(arg0->z, arg0->y, z, y, h, dy);
        case 3:
            return -func_8006a6c8(arg0->z, arg0->y, z, y, h, dy) & 3;
        case 4:
            return func_8006a6c8(arg0->y, arg0->x, y, x, dy, w);
        case 5:
            return -func_8006a6c8(arg0->y, arg0->x, y, x, dy, w) & 3;
        }
    } else {
        switch (func_8006a75c(arg2)) {
        case 0:
            return func_8006a6c8(arg0->x, arg0->z, x, z, w, h);
        case 1:
            return func_8006a6c8(arg0->z, arg0->y, z, y, h, dy);
        case 2:
            return func_8006a6c8(arg0->y, arg0->x, y, x, dy, w);
        }
    }
}
