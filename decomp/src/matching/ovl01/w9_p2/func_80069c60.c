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
    u16 w;
    u16 h;
    u16 pad8;
    u16 flags;
} Rect_69c60;

s32 func_80069c60(s32 arg0, s32 arg1, s32 arg2, Rect_69c60 *arg3) {
    switch ((arg3->flags & 0x30) >> 4) {
    case 0:
        arg2 = -((arg0 - (arg3->x + arg3->w)) * 1800) / arg3->w;
        break;
    case 1:
        arg2 = -((arg3->x - arg0) * 1800) / arg3->w;
        break;
    case 2:
        arg2 = -((arg1 - (arg3->y + arg3->h)) * 1800) / arg3->h;
        break;
    case 3:
        arg2 = -((arg3->y - arg1) * 1800) / arg3->h;
        break;
    }
    if (arg2 > 1800) {
        arg2 = 1800;
    }
    if (arg2 < 0) {
        arg2 = 0;
    }
    return arg2;
}
