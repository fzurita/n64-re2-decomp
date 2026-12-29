/* Merged Pure-C TU: ovl01/game/ovl01_mod_135 (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 m[4][3];
} Mtx43;
typedef struct {
    f32 m[3][3];
    f32 t[3];
} S48994Mtx;

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
extern f32 func_80048060(f32);

void func_80048590(Mtx43 *a, Mtx43 *b) {
    f32 r1, r2, r0;

    r0 = a->m[0][0] * b->m[0][0]; r1 = a->m[0][0] * b->m[0][1]; r2 = a->m[0][0] * b->m[0][2];
    r0 += a->m[0][1] * b->m[1][0]; r1 += a->m[0][1] * b->m[1][1]; r2 += a->m[0][1] * b->m[1][2];
    r0 += a->m[0][2] * b->m[2][0]; r1 += a->m[0][2] * b->m[2][1]; r2 += a->m[0][2] * b->m[2][2];
    a->m[0][0] = r0;
    a->m[0][1] = r1;
    r0 = a->m[1][0] * b->m[0][0];
    a->m[0][2] = r2;

    r1 = a->m[1][0] * b->m[0][1]; r2 = a->m[1][0] * b->m[0][2];
    r0 += a->m[1][1] * b->m[1][0]; r1 += a->m[1][1] * b->m[1][1]; r2 += a->m[1][1] * b->m[1][2];
    r0 += a->m[1][2] * b->m[2][0]; r1 += a->m[1][2] * b->m[2][1]; r2 += a->m[1][2] * b->m[2][2];
    a->m[1][0] = r0;
    a->m[1][1] = r1;
    r0 = a->m[2][0] * b->m[0][0];
    a->m[1][2] = r2;

    r1 = a->m[2][0] * b->m[0][1]; r2 = a->m[2][0] * b->m[0][2];
    r0 += a->m[2][1] * b->m[1][0]; r1 += a->m[2][1] * b->m[1][1]; r2 += a->m[2][1] * b->m[1][2];
    r0 += a->m[2][2] * b->m[2][0]; r1 += a->m[2][2] * b->m[2][1]; r2 += a->m[2][2] * b->m[2][2];
    a->m[2][0] = r0;
    a->m[2][1] = r1;
    r0 = a->m[3][0] * b->m[0][0];
    a->m[2][2] = r2;

    r1 = a->m[3][0] * b->m[0][1]; r2 = a->m[3][0] * b->m[0][2];
    r0 += a->m[3][1] * b->m[1][0]; r1 += a->m[3][1] * b->m[1][1]; r2 += a->m[3][1] * b->m[1][2];
    r0 += a->m[3][2] * b->m[2][0]; r1 += a->m[3][2] * b->m[2][1]; r2 += a->m[3][2] * b->m[2][2];
    r0 += b->m[3][0];
    r1 += b->m[3][1];
    a->m[3][0] = r0;
    r2 += b->m[3][2];
    a->m[3][1] = r1;
    a->m[3][2] = r2;
}

void func_8004878c(Mtx43 *a, Mtx43 *b, Mtx43 *c) {
    f32 r1, r2, r0;

    r0 = a->m[0][0] * b->m[0][0]; r1 = a->m[0][0] * b->m[0][1]; r2 = a->m[0][0] * b->m[0][2];
    r0 += a->m[0][1] * b->m[1][0]; r1 += a->m[0][1] * b->m[1][1]; r2 += a->m[0][1] * b->m[1][2];
    r0 += a->m[0][2] * b->m[2][0]; r1 += a->m[0][2] * b->m[2][1]; r2 += a->m[0][2] * b->m[2][2];
    c->m[0][0] = r0;
    c->m[0][1] = r1;
    r0 = a->m[1][0] * b->m[0][0];
    c->m[0][2] = r2;

    r1 = a->m[1][0] * b->m[0][1]; r2 = a->m[1][0] * b->m[0][2];
    r0 += a->m[1][1] * b->m[1][0]; r1 += a->m[1][1] * b->m[1][1]; r2 += a->m[1][1] * b->m[1][2];
    r0 += a->m[1][2] * b->m[2][0]; r1 += a->m[1][2] * b->m[2][1]; r2 += a->m[1][2] * b->m[2][2];
    c->m[1][0] = r0;
    c->m[1][1] = r1;
    r0 = a->m[2][0] * b->m[0][0];
    c->m[1][2] = r2;

    r1 = a->m[2][0] * b->m[0][1]; r2 = a->m[2][0] * b->m[0][2];
    r0 += a->m[2][1] * b->m[1][0]; r1 += a->m[2][1] * b->m[1][1]; r2 += a->m[2][1] * b->m[1][2];
    r0 += a->m[2][2] * b->m[2][0]; r1 += a->m[2][2] * b->m[2][1]; r2 += a->m[2][2] * b->m[2][2];
    c->m[2][0] = r0;
    c->m[2][1] = r1;
    r0 = a->m[3][0] * b->m[0][0];
    c->m[2][2] = r2;

    r1 = a->m[3][0] * b->m[0][1]; r2 = a->m[3][0] * b->m[0][2];
    r0 += a->m[3][1] * b->m[1][0]; r1 += a->m[3][1] * b->m[1][1]; r2 += a->m[3][1] * b->m[1][2];
    r0 += a->m[3][2] * b->m[2][0]; r1 += a->m[3][2] * b->m[2][1]; r2 += a->m[3][2] * b->m[2][2];
    r0 += b->m[3][0];
    r1 += b->m[3][1];
    c->m[3][0] = r0;
    r2 += b->m[3][2];
    c->m[3][1] = r1;
    c->m[3][2] = r2;
}

void func_80048994(S48994Mtx *dst, S48994Mtx *src) {
    f32 tx = src->t[0];
    f32 ty = src->t[1];
    f32 tz = src->t[2];
    f32 v;
    f32 acc;

    v = src->m[0][0];
    dst->m[0][0] = v;
    acc = v * tx;
    v = src->m[0][1];
    dst->m[1][0] = v;
    acc += v * ty;
    v = src->m[0][2];
    dst->m[2][0] = v;
    acc += v * tz;
    dst->t[0] = -acc;

    v = src->m[1][0];
    dst->m[0][1] = v;
    acc = v * tx;
    v = src->m[1][1];
    dst->m[1][1] = v;
    acc += v * ty;
    v = src->m[1][2];
    dst->m[2][1] = v;
    acc += v * tz;
    dst->t[1] = -acc;

    v = src->m[2][0];
    dst->m[0][2] = v;
    acc = v * tx;
    v = src->m[2][1];
    dst->m[1][2] = v;
    acc += v * ty;
    v = src->m[2][2];
    dst->m[2][2] = v;
    acc += v * tz;
    dst->t[2] = -acc;
}

void func_80048a40(S48994Mtx *a, S48994Mtx *b) {
    f32 r0, r1, r2;

    r0 = a->m[0][0] * b->m[0][0];
    r1 = a->m[0][0] * b->m[0][1];
    r2 = a->m[0][0] * b->m[0][2];
    r0 += a->m[0][1] * b->m[1][0];
    r1 += a->m[0][1] * b->m[1][1];
    r2 += a->m[0][1] * b->m[1][2];
    r0 += a->m[0][2] * b->m[2][0];
    r1 += a->m[0][2] * b->m[2][1];
    r2 += a->m[0][2] * b->m[2][2];
    a->m[0][0] = r0;
    a->m[0][1] = r1;
    r0 = a->m[1][0] * b->m[0][0];
    a->m[0][2] = r2;

    r1 = a->m[1][0] * b->m[0][1];
    r2 = a->m[1][0] * b->m[0][2];
    r0 += a->m[1][1] * b->m[1][0];
    r1 += a->m[1][1] * b->m[1][1];
    r2 += a->m[1][1] * b->m[1][2];
    r0 += a->m[1][2] * b->m[2][0];
    r1 += a->m[1][2] * b->m[2][1];
    r2 += a->m[1][2] * b->m[2][2];
    a->m[1][0] = r0;
    a->m[1][1] = r1;
    r0 = a->m[2][0] * b->m[0][0];
    a->m[1][2] = r2;

    r1 = a->m[2][0] * b->m[0][1];
    r2 = a->m[2][0] * b->m[0][2];
    r0 += a->m[2][1] * b->m[1][0];
    r1 += a->m[2][1] * b->m[1][1];
    r2 += a->m[2][1] * b->m[1][2];
    r0 += a->m[2][2] * b->m[2][0];
    r1 += a->m[2][2] * b->m[2][1];
    r2 += a->m[2][2] * b->m[2][2];
    a->m[2][0] = r0;
    a->m[2][1] = r1;
    a->m[2][2] = r2;
}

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

static __inline__ void set_row(f32 *r, f32 a, f32 b, f32 c) { r[0] = a; r[1] = b; r[2] = c; }

static __inline__ f32 dot3(f32 *a) { return a[0] * a[0] + a[1] * a[1] + a[2] * a[2]; }

void func_80048d90(f32 dst[3][3], f32 *axis, f32 angle) {
    f32 len2 = dot3(axis);
    if (len2 < 1e-11f) {
        set_row(dst[0], 1.0f, 0.0f, 0.0f);
        set_row(dst[1], 0.0f, 1.0f, 0.0f);
        set_row(dst[2], 0.0f, 0.0f, 1.0f);
    } else {
        f32 x = axis[0];
        f32 y = axis[1];
        f32 z = axis[2];
        f32 c, t;
        if (len2 > 1.000001f || len2 < 0.99999f) {
            f32 inv = func_80048060(dot3(axis));
            x *= inv;
            y *= inv;
            z *= inv;
        }
        c = func_80006be0(angle);
        t = 1.0f - c;
        if (x == 0.0f) {
            f32 ty = t * y, tz = t * z, s;
            dst[0][0] = c; dst[1][1] = ty * y + c; dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = ty * z; dst[2][1] = ty * z;
        } else if (y == 0.0f) {
            f32 tx = t * x, tz = t * z, s;
            dst[1][1] = c; dst[0][0] = tx * x + c; dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = tx * z; dst[2][0] = tx * z; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else if (z == 0.0f) {
            f32 tx = t * x, ty = t * y, s;
            dst[2][2] = c; dst[0][0] = tx * x + c; dst[1][1] = ty * y + c;
            s = func_8000d050(angle);
            dst[0][1] = tx * y; dst[1][0] = tx * y; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else {
            f32 tx, ty, tz, s;
            tx = t * x;
            dst[0][0] = tx * x + c;
            ty = t * y;
            dst[1][1] = ty * y + c;
            tz = t * z;
            dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = tx * y + s * z; dst[1][0] = tx * y - s * z;
            dst[0][2] = tx * z - s * y; dst[2][0] = tx * z + s * y;
            dst[1][2] = ty * z + s * x; dst[2][1] = ty * z - s * x;
        }
    }
}

void func_800490ec(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 a;

    a = arg0[1];
    arg0[1] = a * c - arg0[2] * s;
    arg0[2] = a * s + arg0[2] * c;

    a = arg0[4];
    arg0[4] = a * c - arg0[5] * s;
    arg0[5] = a * s + arg0[5] * c;

    a = arg0[7];
    arg0[7] = a * c - arg0[8] * s;
    arg0[8] = a * s + arg0[8] * c;
}

void func_800491cc(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = arg0[0];
    arg0[0] = t * c + arg0[2] * s;
    arg0[2] = -t * s + arg0[2] * c;
    t = arg0[3];
    arg0[3] = t * c + arg0[5] * s;
    arg0[5] = -t * s + arg0[5] * c;
    t = arg0[6];
    arg0[6] = t * c + arg0[8] * s;
    arg0[8] = -t * s + arg0[8] * c;
}

void func_800492b4(f32 (*arg0)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = arg0[0][0];
    arg0[0][0] = t * c - arg0[0][1] * s;
    arg0[0][1] = t * s + arg0[0][1] * c;

    t = arg0[1][0];
    arg0[1][0] = t * c - arg0[1][1] * s;
    arg0[1][1] = t * s + arg0[1][1] * c;

    t = arg0[2][0];
    arg0[2][0] = t * c - arg0[2][1] * s;
    arg0[2][1] = t * s + arg0[2][1] * c;
}
