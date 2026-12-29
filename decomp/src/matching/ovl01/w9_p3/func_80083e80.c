/* @rodata_f32 0x3f800000=D_800b9d28 */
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

extern f32 func_80083e60(f32, f32, f32, f32);

f32 func_80083e80(f32 x1, f32 y1, f32 x2, f32 y2, f32 px, f32 py) {
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;
    f32 t = (px - x1) * dx + (py - y1) * dy;

    if (t == 0.0f) {
        if (px == x1) {
            return func_80083e60(px, py, x1, y1);
        } else {
            return func_80083e60(px, py, x2, y2);
        }
    }
    t = t / (dx * dx + dy * dy);
    if (t < 0.0f) {
        return func_80083e60(px, py, x1, y1);
    }
    if (t > 1.0f) {
        return func_80083e60(px, py, x2, y2);
    }
    return func_80083e60(x1, y1, x1 + t * dx, y1 + t * dy);
}
