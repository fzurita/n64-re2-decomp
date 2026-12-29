/* Merged Pure-C TU: ovl01/game/ovl01_mod_055 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 m[4][3];
} Mtx43;
typedef struct {
    f32 m[3][3];
    f32 t[3];
} S48994Mtx;
typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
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

extern s32 D_800efc40;

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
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

void mtx33_from_axis_angle(f32 dst[3][3], f32 *axis, f32 angle) {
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
            f32 inv = fmath_rsqrtf(dot3(axis));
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

void mtx33_rot_x(f32 *arg0, f32 arg1) {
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

void mtx33_rot_y(f32 *arg0, f32 arg1) {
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

void mtx33_rot_z(f32 (*arg0)[3], f32 arg1) {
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

void mtx33_rot_axis(s32 arg0, f32 *arg1, f32 arg2) {

    f32 sp10[12];
    f32 *p = sp10;
    mtx33_from_axis_angle((f32 (*)[3])p, arg1, arg2);
    mtx33_mul_inplace(arg0, p);
}

void mtx33_make_rot_x(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(f32 *)(arg0)) = 1.0f;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = temp_f0;
    (*(f32 *)((s8 *)(temp_v0) + (8))) = temp_f20;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = 0;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(f32 *)((s8 *)(temp_s0) + (4))) = (f32) -temp_f20;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = temp_f0;
}

void mtx33_make_rot_y(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) -temp_f20;
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(f32 *)(arg0)) = temp_f0;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = 0;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = 1.0f;
    (*(f32 *)((s8 *)(arg0) + (0x18))) = temp_f20;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(s32 *)((s8 *)(temp_s0) + (4))) = 0;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = temp_f0;
}

void mtx33_make_rot_z(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(f32 *)((s8 *)(arg0) + (4))) = temp_f20;
    (*(f32 *)(arg0)) = temp_f0;
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) -temp_f20;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = temp_f0;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = 0;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(s32 *)((s8 *)(temp_s0) + (4))) = 0;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = 1.0f;
}

void mtx43_rot_x(f32 (*m)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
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

void mtx43_rot_y(f32 (*arg0)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = arg0[0][0];
    arg0[0][0] = t * c + arg0[0][2] * s;
    arg0[0][2] = -t * s + arg0[0][2] * c;

    t = arg0[1][0];
    arg0[1][0] = t * c + arg0[1][2] * s;
    arg0[1][2] = -t * s + arg0[1][2] * c;

    t = arg0[2][0];
    arg0[2][0] = t * c + arg0[2][2] * s;
    arg0[2][2] = -t * s + arg0[2][2] * c;

    t = arg0[3][0];
    arg0[3][0] = t * c + arg0[3][2] * s;
    arg0[3][2] = -t * s + arg0[3][2] * c;
}

void mtx43_rot_z(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 a;

    a = arg0[0];
    arg0[0] = a * c - arg0[1] * s;
    arg0[1] = a * s + arg0[1] * c;

    a = arg0[3];
    arg0[3] = a * c - arg0[4] * s;
    arg0[4] = a * s + arg0[4] * c;

    a = arg0[6];
    arg0[6] = a * c - arg0[7] * s;
    arg0[7] = a * s + arg0[7] * c;

    a = arg0[9];
    arg0[9] = a * c - arg0[10] * s;
    arg0[10] = a * s + arg0[10] * c;
}

void mtx43_rot_axis(s32 arg0, f32 *arg1, f32 arg2) {

    S48 sp10;
    S48 *p = &sp10;

    sp10.unk24 = 0;
    sp10.unk28 = 0;
    sp10.unk2C = 0;
    mtx33_from_axis_angle((f32 (*)[3])p, arg1, arg2);
    mtx43_mul_inplace(arg0, p);
}

void mtx33_from_euler_xyz(f32 *m, Vec3f *ang) {
    f32 sx = func_8000d050(ang->x);
    f32 cx = func_80006be0(ang->x);
    f32 sy = func_8000d050(ang->y);
    f32 cy = func_80006be0(ang->y);
    f32 sz = func_8000d050(ang->z);
    f32 cz = func_80006be0(ang->z);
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

void mtx33_transform_vec(f32 *arg0, f32 *arg1) {
    f32 x = arg1[0];
    f32 y = arg1[1];
    f32 z = arg1[2];
    f32 rx = x * arg0[0];
    f32 ry = x * arg0[1];
    f32 rz = x * arg0[2];

    rx += y * arg0[3];
    ry += y * arg0[4];
    rz += y * arg0[5];
    rx += z * arg0[6];
    ry += z * arg0[7];
    rz += z * arg0[8];
    arg1[0] = rx;
    arg1[1] = ry;
    arg1[2] = rz;
}

#define FTOFIX32(x) ((s32)((x) * 65536.0f))
void mtx43_to_n64_scaled(Mtx43 *mf, MtxL *ml, s32 flag) {
    f32 scale;
    s32 e1, e2;

    scale = 1.0f / (f32)(1 << D_800efc40);

    e1 = FTOFIX32(mf->m[0][0] * scale);
    e2 = FTOFIX32(mf->m[0][1] * scale);
    ml->i[0][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[0][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[0][2] * scale);
    ml->i[0][1] = (e1 & 0xFFFF0000);
    ml->f[0][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[1][0] * scale);
    e2 = FTOFIX32(mf->m[1][1] * scale);
    ml->i[1][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[1][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[1][2] * scale);
    ml->i[1][1] = (e1 & 0xFFFF0000);
    ml->f[1][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[2][0] * scale);
    e2 = FTOFIX32(mf->m[2][1] * scale);
    ml->i[2][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[2][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[2][2] * scale);
    ml->i[2][1] = (e1 & 0xFFFF0000);
    ml->f[2][1] = ((e1 << 16) & 0xFFFF0000);

    if (flag != 0) {
        e1 = FTOFIX32(mf->m[3][0] * scale);
        e2 = FTOFIX32(mf->m[3][1] * scale);
        ml->i[3][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
        ml->f[3][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        e1 = FTOFIX32(mf->m[3][2] * scale);
        ml->i[3][1] = (e1 & 0xFFFF0000) | 1;
        ml->f[3][1] = ((e1 << 16) & 0xFFFF0000);
    }
}

void mtx43_to_n64(f32 *arg0, Mtx32 *arg1, s32 arg2) {
    s32 e1, e2;

    e1 = (s32)(arg0[0] * 65536.0f);
    e2 = (s32)(arg0[1] * 65536.0f);
    arg1->i[0] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[2] * 65536.0f);
    arg1->i[1] = (e1 & 0xFFFF0000);
    arg1->f[1] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[3] * 65536.0f);
    e2 = (s32)(arg0[4] * 65536.0f);
    arg1->i[2] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[2] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[5] * 65536.0f);
    arg1->i[3] = (e1 & 0xFFFF0000);
    arg1->f[3] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[6] * 65536.0f);
    e2 = (s32)(arg0[7] * 65536.0f);
    arg1->i[4] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[4] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[8] * 65536.0f);
    arg1->i[5] = (e1 & 0xFFFF0000);
    arg1->f[5] = ((e1 << 16) & 0xFFFF0000);

    if (arg2 != 0) {
        e1 = (s32)(arg0[9] * 65536.0f);
        e2 = (s32)(arg0[10] * 65536.0f);
        arg1->i[6] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        arg1->f[6] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

        e1 = (s32)(arg0[11] * 65536.0f);
        arg1->i[7] = (e1 & 0xFFFF0000) | 1;
        arg1->f[7] = ((e1 << 16) & 0xFFFF0000);
    }
}
