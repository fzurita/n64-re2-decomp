/* @rodata_f32 0x41a00000=D_800b89b0 0x3f800000=D_800b89b4 0xbf800000=D_800b89b8 */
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

extern f32 func_80048294(f32);
extern f32 D_800f57ec[];

f32 func_800482e0(f32 arg0) {
    f32 x;
    f32 scaled;
    s32 idx;
    f32 t;
    f32 t2;
    f32 frac;
    f32 v;
    f32 sgn;

    x = (arg0 < 0.0f) ? -arg0 : arg0;
    scaled = x * 20.0f;
    idx = (s32)scaled;
    if (idx >= 400) {
        return func_80048294(arg0);
    }
    t = D_800f57ec[idx];
    t2 = D_800f57ec[idx + 1];
    frac = scaled - (f32)idx;
    v = t + (t2 - t) * frac;
    sgn = 1.0f;
    if (arg0 < 0.0f) {
        sgn = -1.0f;
    }
    return sgn * v;
}
