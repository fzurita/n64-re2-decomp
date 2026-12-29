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
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} Rect;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x148];
    Rect *f1B0;
} Obj_ovl22_80162b88;

extern s32 func_80032d14(s32, s32, s32, s32);

s32 ovl22_80162b88(Obj_ovl22_80162b88 *arg0) {
    Rect *r = arg0->f1B0;
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (func_80032d14(arg0->f2A, arg0->f32, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - arg0->f66) & 0xFFF;
    { s16 s = (d >= 0x801) ? (d | 0xF000) : d;
    if (s > 0) return -1;
    return 1; }
}
