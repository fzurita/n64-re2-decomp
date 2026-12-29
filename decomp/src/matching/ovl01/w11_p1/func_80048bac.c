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

void func_80048bac(f32 *dst, f32 *src) {
    f32 d = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];

    if (d > 1.001 || d < 0.999f) {
        f32 inv = 1.0f / d;
        f32 v0, v1;

        v0 = src[0] * inv;
        v1 = src[1] * inv;
        d = v0 * src[9];
        dst[0] = v0;
        v0 = src[2] * inv;
        d += v1 * src[10];
        dst[3] = v1;
        v1 = src[3] * inv;
        d += v0 * src[11];
        dst[6] = v0;
        dst[9] = -d;

        v0 = src[4] * inv;
        d = v1 * src[9];
        dst[1] = v1;
        v1 = src[5] * inv;
        d += v0 * src[10];
        dst[4] = v0;
        v0 = src[6] * inv;
        d += v1 * src[11];
        dst[7] = v1;
        dst[10] = -d;

        v1 = src[7] * inv;
        d = v0 * src[9];
        dst[2] = v0;
        v0 = src[8] * inv;
        d += v1 * src[10];
        dst[5] = v1;
        d += v0 * src[11];
        dst[11] = -d;
        dst[8] = v0;
    } else {
        f32 tx = src[9];
        f32 ty = src[10];
        f32 tz = src[11];
        f32 t;

        t = src[0];
        d = t * tx;
        dst[0] = t;
        t = src[1];
        d += t * ty;
        dst[3] = t;
        t = src[2];
        d += t * tz;
        dst[6] = t;
        dst[9] = -d;

        t = src[3];
        d = t * tx;
        dst[1] = t;
        t = src[4];
        d += t * ty;
        dst[4] = t;
        t = src[5];
        d += t * tz;
        dst[7] = t;
        dst[10] = -d;

        t = src[6];
        d = t * tx;
        dst[2] = t;
        t = src[7];
        d += t * ty;
        dst[5] = t;
        t = src[8];
        d += t * tz;
        dst[11] = -d;
        dst[8] = t;
    }
}
