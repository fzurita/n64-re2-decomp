/* engine/mtx43_math.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MTX_UNIT_SCALE_MAX    1.001
#define MTX_UNIT_SCALE_MIN    0.999f
#define MTX_AXIS_LEN2_EPS     1e-11f
#define MTX_AXIS_NORM_MAX     1.000001f
#define MTX_AXIS_NORM_MIN     0.99999f
#define N64_FIX32_SCALE       65536.0f
#define HIGH_HALFWORD_MASK    0xFFFF0000

typedef struct {
    f32 m[4][3];
} Mtx43;
typedef struct {
    f32 m[3][3];
    f32 t[3];
} S48994Mtx;
typedef struct {
    u8 pad[0x24];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
} S48;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u32 i[4][2];
    u32 f[4][2];
} MtxL;
typedef struct {
    u32 i[8];
    u32 f[8];
} Mtx32;

extern s32 k_mtx43_n64_scale_shift;

extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern f32 fmath_rsqrtf(f32);

void mtx43_mul_inplace(Mtx43 *a, Mtx43 *b) {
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

void mtx43_mul(Mtx43 *a, Mtx43 *b, Mtx43 *c) {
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

void mtx43_invert_rigid(S48994Mtx *dst, S48994Mtx *src) {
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

void mtx33_mul_inplace(S48994Mtx *a, S48994Mtx *b) {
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

void mtx43_invert_uniform_scale(f32 *dst, f32 *src) {
    f32 d = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];

    if (d > MTX_UNIT_SCALE_MAX || d < MTX_UNIT_SCALE_MIN) {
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

void mtx33_from_axis_angle(f32 dst[3][3], f32 *axis, f32 angle) {
    f32 len2 = dot3(axis);
    if (len2 < MTX_AXIS_LEN2_EPS) {
        set_row(dst[0], 1.0f, 0.0f, 0.0f);
        set_row(dst[1], 0.0f, 1.0f, 0.0f);
        set_row(dst[2], 0.0f, 0.0f, 1.0f);
    } else {
        f32 x = axis[0];
        f32 y = axis[1];
        f32 z = axis[2];
        f32 c, t;
        if (len2 > MTX_AXIS_NORM_MAX || len2 < MTX_AXIS_NORM_MIN) {
            f32 inv = fmath_rsqrtf(dot3(axis));
            x *= inv;
            y *= inv;
            z *= inv;
        }
        c = __cosf(angle);
        t = 1.0f - c;
        if (x == 0.0f) {
            f32 ty = t * y, tz = t * z, s;
            dst[0][0] = c; dst[1][1] = ty * y + c; dst[2][2] = tz * z + c;
            s = __sinf(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = ty * z; dst[2][1] = ty * z;
        } else if (y == 0.0f) {
            f32 tx = t * x, tz = t * z, s;
            dst[1][1] = c; dst[0][0] = tx * x + c; dst[2][2] = tz * z + c;
            s = __sinf(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = tx * z; dst[2][0] = tx * z; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else if (z == 0.0f) {
            f32 tx = t * x, ty = t * y, s;
            dst[2][2] = c; dst[0][0] = tx * x + c; dst[1][1] = ty * y + c;
            s = __sinf(angle);
            dst[0][1] = tx * y; dst[1][0] = tx * y; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else {
            f32 tx, ty, tz, s;
            tx = t * x;
            dst[0][0] = tx * x + c;
            ty = t * y;
            dst[1][1] = ty * y + c;
            tz = t * z;
            dst[2][2] = tz * z + c;
            s = __sinf(angle);
            dst[0][1] = tx * y + s * z; dst[1][0] = tx * y - s * z;
            dst[0][2] = tx * z - s * y; dst[2][0] = tx * z + s * y;
            dst[1][2] = ty * z + s * x; dst[2][1] = ty * z - s * x;
        }
    }
}

void mtx33_rot_x(f32 *mtx, f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 a;

    a = mtx[1];
    mtx[1] = a * c - mtx[2] * s;
    mtx[2] = a * s + mtx[2] * c;

    a = mtx[4];
    mtx[4] = a * c - mtx[5] * s;
    mtx[5] = a * s + mtx[5] * c;

    a = mtx[7];
    mtx[7] = a * c - mtx[8] * s;
    mtx[8] = a * s + mtx[8] * c;
}

void mtx33_rot_y(f32 *mtx, f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 t;

    t = mtx[0];
    mtx[0] = t * c + mtx[2] * s;
    mtx[2] = -t * s + mtx[2] * c;
    t = mtx[3];
    mtx[3] = t * c + mtx[5] * s;
    mtx[5] = -t * s + mtx[5] * c;
    t = mtx[6];
    mtx[6] = t * c + mtx[8] * s;
    mtx[8] = -t * s + mtx[8] * c;
}

void mtx33_rot_z(f32 (*mtx)[3], f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 t;

    t = mtx[0][0];
    mtx[0][0] = t * c - mtx[0][1] * s;
    mtx[0][1] = t * s + mtx[0][1] * c;

    t = mtx[1][0];
    mtx[1][0] = t * c - mtx[1][1] * s;
    mtx[1][1] = t * s + mtx[1][1] * c;

    t = mtx[2][0];
    mtx[2][0] = t * c - mtx[2][1] * s;
    mtx[2][1] = t * s + mtx[2][1] * c;
}

void mtx33_rot_axis(S48994Mtx *mtx, f32 *axis, f32 angle) {

    f32 rot_mtx[12];
    f32 *p = rot_mtx;
    mtx33_from_axis_angle((f32 (*)[3])p, axis, angle);
    mtx33_mul_inplace(mtx, (S48994Mtx *)p);
}

void mtx33_make_rot_x(f32 *m, f32 angle) {
    f32 c;
    f32 s;
    f32 *r2;
    f32 *r1;

    s = __sinf(angle);
    c = __cosf(angle);
    r1 = m + 3;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[0] = 1.0f;
    r1[1] = c;
    r1[2] = s;
    m[6] = 0.0f;
    r2 = m + 6;
    r2[1] = -s;
    r2[2] = c;
}

void mtx33_make_rot_y(f32 *m, f32 angle) {
    f32 c;
    f32 s;
    f32 *r2;
    f32 *r1;

    s = __sinf(angle);
    c = __cosf(angle);
    m[2] = -s;
    r1 = m + 3;
    m[0] = c;
    m[1] = 0.0f;
    m[3] = 0.0f;
    r1[2] = 0.0f;
    r1[1] = 1.0f;
    m[6] = s;
    r2 = m + 6;
    r2[1] = 0.0f;
    r2[2] = c;
}

void mtx33_make_rot_z(f32 *m, f32 angle) {
    f32 c;
    f32 s;
    f32 *r2;
    f32 *r1;

    s = __sinf(angle);
    c = __cosf(angle);
    r1 = m + 3;
    m[1] = s;
    m[0] = c;
    m[2] = 0.0f;
    m[3] = -s;
    r1[1] = c;
    r1[2] = 0.0f;
    m[6] = 0.0f;
    r2 = m + 6;
    r2[1] = 0.0f;
    r2[2] = 1.0f;
}

void mtx43_rot_x(f32 (*m)[3], f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 t;

    t = m[0][1];
    m[0][1] = t * c - m[0][2] * s;
    m[0][2] = t * s + m[0][2] * c;

    t = m[1][1];
    m[1][1] = t * c - m[1][2] * s;
    m[1][2] = t * s + m[1][2] * c;

    t = m[2][1];
    m[2][1] = t * c - m[2][2] * s;
    m[2][2] = t * s + m[2][2] * c;

    t = m[3][1];
    m[3][1] = t * c - m[3][2] * s;
    m[3][2] = t * s + m[3][2] * c;
}

void mtx43_rot_y(f32 (*mtx)[3], f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 t;

    t = mtx[0][0];
    mtx[0][0] = t * c + mtx[0][2] * s;
    mtx[0][2] = -t * s + mtx[0][2] * c;

    t = mtx[1][0];
    mtx[1][0] = t * c + mtx[1][2] * s;
    mtx[1][2] = -t * s + mtx[1][2] * c;

    t = mtx[2][0];
    mtx[2][0] = t * c + mtx[2][2] * s;
    mtx[2][2] = -t * s + mtx[2][2] * c;

    t = mtx[3][0];
    mtx[3][0] = t * c + mtx[3][2] * s;
    mtx[3][2] = -t * s + mtx[3][2] * c;
}

void mtx43_rot_z(f32 *mtx, f32 angle) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 a;

    a = mtx[0];
    mtx[0] = a * c - mtx[1] * s;
    mtx[1] = a * s + mtx[1] * c;

    a = mtx[3];
    mtx[3] = a * c - mtx[4] * s;
    mtx[4] = a * s + mtx[4] * c;

    a = mtx[6];
    mtx[6] = a * c - mtx[7] * s;
    mtx[7] = a * s + mtx[7] * c;

    a = mtx[9];
    mtx[9] = a * c - mtx[10] * s;
    mtx[10] = a * s + mtx[10] * c;
}

void mtx43_rot_axis(Mtx43 *mtx, f32 *axis, f32 angle) {

    S48 rot_mtx;
    S48 *p = &rot_mtx;

    rot_mtx.trans_x = 0;
    rot_mtx.trans_y = 0;
    rot_mtx.trans_z = 0;
    mtx33_from_axis_angle((f32 (*)[3])p, axis, angle);
    mtx43_mul_inplace(mtx, (Mtx43 *)p);
}

void mtx33_from_euler_xyz(f32 *m, Vec3f *ang) {
    f32 sx = __sinf(ang->x);
    f32 cx = __cosf(ang->x);
    f32 sy = __sinf(ang->y);
    f32 cy = __cosf(ang->y);
    f32 sz = __sinf(ang->z);
    f32 cz = __cosf(ang->z);
    f32 *r1 = m + 3;
    f32 *r2;

    m[2] = -sy;
    m[0] = cy * cz;
    m[1] = cy * sz;
    m[3] = sx * sy * cz - cx * sz;
    r1[1] = sx * sy * sz + cx * cz;
    r1[2] = sx * cy;
    m[6] = cx * sy * cz + sx * sz;
    r2 = m + 6;
    r2[1] = cx * sy * sz - sx * cz;
    r2[2] = cx * cy;
}

void mtx43_transform_point(f32 *m, f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 rx, ry, rz;

    rx = x * m[0];
    ry = x * m[1];
    rz = x * m[2];
    rx += y * m[3];
    ry += y * m[4];
    rz += y * m[5];
    rx += z * m[6];
    ry += z * m[7];
    rz += z * m[8];
    rx += m[9];
    ry += m[10];
    rz += m[11];
    v[0] = rx;
    v[1] = ry;
    v[2] = rz;
}

void mtx33_transform_vec(f32 *mtx, f32 *vec) {
    f32 x = vec[0];
    f32 y = vec[1];
    f32 z = vec[2];
    f32 rx = x * mtx[0];
    f32 ry = x * mtx[1];
    f32 rz = x * mtx[2];

    rx += y * mtx[3];
    ry += y * mtx[4];
    rz += y * mtx[5];
    rx += z * mtx[6];
    ry += z * mtx[7];
    rz += z * mtx[8];
    vec[0] = rx;
    vec[1] = ry;
    vec[2] = rz;
}

#define FTOFIX32(x) ((s32)((x) * N64_FIX32_SCALE))
void mtx43_to_n64_scaled(Mtx43 *mf, MtxL *ml, s32 flag) {
    f32 scale;
    s32 e1, e2;

    scale = 1.0f / (f32)(1 << k_mtx43_n64_scale_shift);

    e1 = FTOFIX32(mf->m[0][0] * scale);
    e2 = FTOFIX32(mf->m[0][1] * scale);
    ml->i[0][0] = (e1 & HIGH_HALFWORD_MASK) | (((u32)e2 >> 16) & HALFWORD_MASK);
    ml->f[0][0] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);
    e1 = FTOFIX32(mf->m[0][2] * scale);
    ml->i[0][1] = (e1 & HIGH_HALFWORD_MASK);
    ml->f[0][1] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    e1 = FTOFIX32(mf->m[1][0] * scale);
    e2 = FTOFIX32(mf->m[1][1] * scale);
    ml->i[1][0] = (e1 & HIGH_HALFWORD_MASK) | (((u32)e2 >> 16) & HALFWORD_MASK);
    ml->f[1][0] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);
    e1 = FTOFIX32(mf->m[1][2] * scale);
    ml->i[1][1] = (e1 & HIGH_HALFWORD_MASK);
    ml->f[1][1] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    e1 = FTOFIX32(mf->m[2][0] * scale);
    e2 = FTOFIX32(mf->m[2][1] * scale);
    ml->i[2][0] = (e1 & HIGH_HALFWORD_MASK) | (((u32)e2 >> 16) & HALFWORD_MASK);
    ml->f[2][0] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);
    e1 = FTOFIX32(mf->m[2][2] * scale);
    ml->i[2][1] = (e1 & HIGH_HALFWORD_MASK);
    ml->f[2][1] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    if (flag != 0) {
        e1 = FTOFIX32(mf->m[3][0] * scale);
        e2 = FTOFIX32(mf->m[3][1] * scale);
        ml->i[3][0] = (e1 & HIGH_HALFWORD_MASK) | (((u32)e2 >> 16) & HALFWORD_MASK);
        ml->f[3][0] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);
        e1 = FTOFIX32(mf->m[3][2] * scale);
        ml->i[3][1] = (e1 & HIGH_HALFWORD_MASK) | 1;
        ml->f[3][1] = ((e1 << 16) & HIGH_HALFWORD_MASK);
    }
}

void mtx43_to_n64(f32 *src, Mtx32 *dst, s32 include_trans) {
    s32 e1, e2;

    e1 = FTOFIX32(src[0]);
    e2 = FTOFIX32(src[1]);
    dst->i[0] = (e1 & HIGH_HALFWORD_MASK) | ((u32)e2 >> 16);
    dst->f[0] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);

    e1 = FTOFIX32(src[2]);
    dst->i[1] = (e1 & HIGH_HALFWORD_MASK);
    dst->f[1] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    e1 = FTOFIX32(src[3]);
    e2 = FTOFIX32(src[4]);
    dst->i[2] = (e1 & HIGH_HALFWORD_MASK) | ((u32)e2 >> 16);
    dst->f[2] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);

    e1 = FTOFIX32(src[5]);
    dst->i[3] = (e1 & HIGH_HALFWORD_MASK);
    dst->f[3] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    e1 = FTOFIX32(src[6]);
    e2 = FTOFIX32(src[7]);
    dst->i[4] = (e1 & HIGH_HALFWORD_MASK) | ((u32)e2 >> 16);
    dst->f[4] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);

    e1 = FTOFIX32(src[8]);
    dst->i[5] = (e1 & HIGH_HALFWORD_MASK);
    dst->f[5] = ((e1 << 16) & HIGH_HALFWORD_MASK);

    if (include_trans != 0) {
        e1 = FTOFIX32(src[9]);
        e2 = FTOFIX32(src[10]);
        dst->i[6] = (e1 & HIGH_HALFWORD_MASK) | ((u32)e2 >> 16);
        dst->f[6] = ((e1 << 16) & HIGH_HALFWORD_MASK) | (e2 & HALFWORD_MASK);

        e1 = FTOFIX32(src[11]);
        dst->i[7] = (e1 & HIGH_HALFWORD_MASK) | 1;
        dst->f[7] = ((e1 << 16) & HIGH_HALFWORD_MASK);
    }
}
