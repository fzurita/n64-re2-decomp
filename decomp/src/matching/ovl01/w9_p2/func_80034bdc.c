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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern s32 func_80040a14(s32);
extern s32 func_80040bb4(s32);

void func_80034bdc(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2) {
    s32 dx = arg1->vx - arg0->vx;
    s32 dz = arg1->vz - arg0->vz;
    s32 dy = arg0->vy - arg1->vy;
    s32 dist = func_80040bb4(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & 0x80000000;
        s32 b = (m == 0);
        arg2->vy = (b << 11) + 0x400;
    }
    if (dx != 0) {
        s32 a = 0x1000 - func_80040a14((dz << 12) / dx);
        arg2->vy = (a - (((u32)dx >> 20) & 0x800)) & 0xFFF;
    }
    if (dy != 0) {
        u32 m = dy & 0x80000000;
        s32 b = (m == 0);
        arg2->vz = (b << 11) + 0xC00;
    }
    if (dist != 0) {
        arg2->vz = (0x1000 - func_80040a14((dy << 12) / dist)) & 0xFFF;
    }
}
