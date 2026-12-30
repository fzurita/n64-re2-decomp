/* engine/gte_math.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ANGLE_QUADRANT_MASK     0x3FF
#define GTE_RAD_TO_ANGLE_F      651.8986f
#define GTE_U32_WRAP_F64        4294967296.0
#define GTE_FX_ONE_F            4096.0f
#define GTE_N64_Q12_TO_Q16_MUL  0x10
#define HIGH_HALFWORD_MASK      0xFFFF0000
#define HALFWORD_SHIFT          16
#define GTE_N64_INT_RSHIFT      28
#define GTE_N64_FRAC_LSHIFT     20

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
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 r0[3];
    u16 r1[3];
    s16 r2[3];
    s32 tx;
    RE2_BE_PAIR(s16 ty_hi, u16 ty_lo);
    s32 tz;
} GteMatrixN64Src;
typedef struct {
    s32 int_part[8];
    s32 frac_part[8];
} N64FixedMtx;
typedef struct {
    u16 m[3][3];
} GteMatrixU16;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} RotAngleVec;
typedef struct {
    s16 m[3][3];
} MATRIX3;
typedef struct {
    s16 m[3][3];
} Mat3;
typedef struct {
    s16 m00;
    s16 m01;
    s16 m02;
    s16 m10;
    s16 m11;
    s16 m12;
    s16 m20;
    s16 m21;
    s16 m22;
} GteRotMatrix3x3;

extern s32 k_gte_rcos_q12_table[];
extern f32 k_gte_sin_f32_table[];

extern f32 fmath_atanf(f32);
extern f32 fmath_atan2f(f32, f32);
extern f32 fmath_rsqrtf(f32);
extern void gte_mul_matrix0_asm(void *, void *, void *);
extern void gte_transpose_matrix_asm(void *, void *);
extern f32 sqrtf(f32);
s32 gte_sqrt_u32(s32 val);

s32 gte_rcos(s32 angle) {
    angle &= ANGLE_MASK;
    if (angle < ANGLE_90) {
        return k_gte_rcos_q12_table[angle & ANGLE_QUADRANT_MASK];
    } else if (angle < ANGLE_180) {
        return -k_gte_rcos_q12_table[ANGLE_90 - (angle & ANGLE_QUADRANT_MASK)];
    } else if (angle < ANGLE_270) {
        return -k_gte_rcos_q12_table[angle & ANGLE_QUADRANT_MASK];
    } else {
        return k_gte_rcos_q12_table[ANGLE_90 - (angle & ANGLE_QUADRANT_MASK)];
    }
}

s32 gte_rsin(s32 angle) {
    angle &= ANGLE_MASK;
    if (angle < ANGLE_90) {
        return k_gte_rcos_q12_table[ANGLE_90 - (angle & ANGLE_QUADRANT_MASK)];
    } else if (angle < ANGLE_180) {
        return k_gte_rcos_q12_table[angle & ANGLE_QUADRANT_MASK];
    } else if (angle < ANGLE_270) {
        return -k_gte_rcos_q12_table[ANGLE_90 - (angle & ANGLE_QUADRANT_MASK)];
    } else {
        return -k_gte_rcos_q12_table[angle & ANGLE_QUADRANT_MASK];
    }
}

s32 gte_ratan(s32 slope) {
    return (s32) (fmath_atanf((f32) slope * FX_INV_4096) * GTE_RAD_TO_ANGLE_F);
}

s32 gte_ratan2(s32 dy, s32 dx) {
    return (s32) (fmath_atan2f((f32) dy * FX_INV_4096, (f32) dx * FX_INV_4096) * GTE_RAD_TO_ANGLE_F);
}

s32 gte_vec_normalize(VECTOR *in_vec, VECTOR *out_vec) {
    s32 len;
    s32 vx;
    s32 vy;
    s32 vz;

    vx = in_vec->vx;
    vy = in_vec->vy;
    vz = in_vec->vz;
    len = gte_sqrt_u32((vx * vx) + (vy * vy) + (vz * vz));
    out_vec->vx = (s32) ((s32) (in_vec->vx << FX_SHIFT) / len);
    out_vec->vy = (s32) ((s32) (in_vec->vy << FX_SHIFT) / len);
    out_vec->vz = (s32) ((s32) (in_vec->vz << FX_SHIFT) / len);
    return len;
}

s32 gte_sqrt_u32(s32 val) {
    f32 val_f32;
    f64 val_f64;

    val_f64 = (f64) val;
    if (val < 0) {
        val_f64 += GTE_U32_WRAP_F64;
    }
    val_f32 = (f32) val_f64;
    return (s32) (val_f32 * fmath_rsqrtf(val_f32));
}

s32 gte_sqrt_q12(s32 val) {
    f32 scaled_f32;
    f64 val_f64;

    val_f64 = (f64) val;
    if (val < 0) {
        val_f64 += GTE_U32_WRAP_F64;
    }
    scaled_f32 = (f32) val_f64 * FX_INV_4096;
    return (s32) (scaled_f32 * fmath_rsqrtf(scaled_f32) * GTE_FX_ONE_F);
}

void gte_vec_cross(VECTOR *a, VECTOR *b, VECTOR *out) {
    out->vx = (s32) ((a->vy * b->vz) - (a->vz * b->vy));
    out->vy = (s32) ((a->vz * b->vx) - (a->vx * b->vz));
    out->vz = (s32) ((a->vx * b->vy) - (a->vy * b->vx));
}

MATRIX *gte_mtx_mul_inplace(MATRIX *lhs_mtx, MATRIX *dst_mtx) {
    u8 tmp_mtx[32];

    gte_mul_matrix0_asm(lhs_mtx, dst_mtx, tmp_mtx);
    gte_transpose_matrix_asm(tmp_mtx, dst_mtx);
    return dst_mtx;
}

void gte_mtx_scale(MATRIX *mtx, VECTOR *scale) {
    mtx->m[0][0] = (s16) ((s32) (mtx->m[0][0] * scale->vx) >> FX_SHIFT);
    mtx->m[1][0] = (s16) ((s32) (mtx->m[1][0] * scale->vx) >> FX_SHIFT);
    mtx->m[2][0] = (s16) ((s32) (mtx->m[2][0] * scale->vx) >> FX_SHIFT);
    mtx->m[0][1] = (s16) ((s32) (mtx->m[0][1] * scale->vy) >> FX_SHIFT);
    mtx->m[1][1] = (s16) ((s32) (mtx->m[1][1] * scale->vy) >> FX_SHIFT);
    mtx->m[2][1] = (s16) ((s32) (mtx->m[2][1] * scale->vy) >> FX_SHIFT);
    mtx->m[0][2] = (s16) ((s32) (mtx->m[0][2] * scale->vz) >> FX_SHIFT);
    mtx->m[1][2] = (s16) ((s32) (mtx->m[1][2] * scale->vz) >> FX_SHIFT);
    mtx->m[2][2] = (s16) ((s32) (mtx->m[2][2] * scale->vz) >> FX_SHIFT);
}

s32 *gte_mtx_get_trans_ptr(MATRIX *mtx) {
    return mtx->t;
}

f32 gte_sin_f32(s32 angle) {
    return k_gte_sin_f32_table[angle & ANGLE_MASK];
}

f32 gte_cos_f32(u16 angle) {
    return k_gte_sin_f32_table[(angle + ANGLE_90) & ANGLE_MASK];
}

void gte_rot_matrix_yxz(SVECTOR *rot, MATRIX *out_mtx) {
    s32 cx = gte_rcos(rot->vx);
    s32 sx = gte_rsin(rot->vx);
    s32 cy = gte_rcos(rot->vy);
    s32 sy = gte_rsin(rot->vy);
    s32 cz = gte_rcos(rot->vz);
    s32 sz = gte_rsin(rot->vz);
    s32 m00, m01, m10, m11, m12, m20, m22;
    s32 sycz;
    s32 sxsy;

    m00 = (cy * cz) >> 12;
    m01 = -((cy * sz) >> 12);
    sycz = (sy * cz) >> 12;
    m10 = (cx * sz + sx * sycz) >> 12;
    sxsy = (sx * sy) >> 12;
    m11 = (cx * cz - sxsy * sz) >> 12;
    m12 = -(sx * cy) >> 12;
    m20 = (sx * sz - cx * sycz) >> 12;
    m22 = (cx * cy) >> 12;

    out_mtx->m[0][2] = sy;
    out_mtx->m[0][0] = m00;
    out_mtx->m[0][1] = m01;
    out_mtx->m[1][2] = m12;
    out_mtx->m[2][2] = m22;
    out_mtx->m[1][0] = m10;
    out_mtx->m[1][1] = m11;
    out_mtx->m[2][0] = m20;
    out_mtx->m[2][1] = (sx * cz + cx * ((sy * sz) >> 12)) >> 12;
}

void gte_rot_matrix_zyx(RotAngleVec *r, MATRIX3 *m) {
    s32 sx = gte_rcos(r->vx);
    s32 cx = gte_rsin(r->vx);
    s32 sy = gte_rcos(r->vy);
    s32 cy = gte_rsin(r->vy);
    s32 sz = gte_rcos(r->vz);
    s32 cz = gte_rsin(r->vz);
    s32 t = (cx * cy) >> 12;

    m->m[0][0] = (sy * sz + t * cz) >> 12;
    m->m[0][1] = (t * sz - sy * cz) >> 12;
    m->m[0][2] = (cy * sx) >> 12;
    m->m[1][0] = (sx * cz) >> 12;
    m->m[1][1] = (sx * sz) >> 12;
    m->m[1][2] = -cx;
    m->m[2][0] = (cx * ((sy * cz) >> 12) - cy * sz) >> 12;
    m->m[2][1] = (cy * cz + cx * ((sy * sz) >> 12)) >> 12;
    m->m[2][2] = (sx * sy) >> 12;
}

void gte_mtx_to_n64_mtx(GteMatrixN64Src *src, N64FixedMtx *dst) {
    s32 t;
    dst->int_part[0] = (s32) (((src->r0[0] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK) | (((s32) (src->r1[0] << HALFWORD_SHIFT) >> GTE_N64_INT_RSHIFT) & HALFWORD_MASK));
    dst->frac_part[0] = (s32) (((src->r0[0] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK) | (((s16) src->r1[0] * GTE_N64_Q12_TO_Q16_MUL) & HALFWORD_MASK));
    dst->int_part[1] = (s32) ((src->r2[0] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK);
    dst->frac_part[1] = (s32) ((src->r2[0] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK);
    dst->int_part[2] = (s32) (((src->r0[1] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK) | (((s32) (src->r1[1] << HALFWORD_SHIFT) >> GTE_N64_INT_RSHIFT) & HALFWORD_MASK));
    dst->frac_part[2] = (s32) (((src->r0[1] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK) | (((s16) src->r1[1] * GTE_N64_Q12_TO_Q16_MUL) & HALFWORD_MASK));
    dst->int_part[3] = (s32) ((src->r2[1] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK);
    dst->frac_part[3] = (s32) ((src->r2[1] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK);
    dst->int_part[4] = (s32) (((src->r0[2] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK) | (((s32) (src->r1[2] << HALFWORD_SHIFT) >> GTE_N64_INT_RSHIFT) & HALFWORD_MASK));
    dst->frac_part[4] = (s32) (((src->r0[2] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK) | (((s16) src->r1[2] * GTE_N64_Q12_TO_Q16_MUL) & HALFWORD_MASK));
    dst->int_part[5] = (s32) ((src->r2[2] * GTE_N64_Q12_TO_Q16_MUL) & HIGH_HALFWORD_MASK);
    dst->frac_part[5] = (s32) ((src->r2[2] << GTE_N64_FRAC_LSHIFT) & HIGH_HALFWORD_MASK);
    dst->int_part[6] = (s32) (((src->tx << HALFWORD_SHIFT) & HIGH_HALFWORD_MASK) | src->ty_lo);
    dst->frac_part[6] = 0;
    t = src->tz;
    dst->frac_part[7] = 0;
    dst->int_part[7] = (s32) (((t << HALFWORD_SHIFT) & HIGH_HALFWORD_MASK) + 1);
}

void gte_rot_matrix_x(s32 angle, s16 *m) {
    s32 c = gte_rcos(angle);
    s32 s = gte_rsin(angle);
    s32 a;

    a = m[3];
    m[3] = (a * c - m[6] * s) >> 12;
    m[6] = (a * s + m[6] * c) >> 12;

    a = m[4];
    m[4] = (a * c - m[7] * s) >> 12;
    m[7] = (a * s + m[7] * c) >> 12;

    a = m[5];
    m[5] = (a * c - m[8] * s) >> 12;
    m[8] = (a * s + m[8] * c) >> 12;
}

void gte_rot_matrix_y(s32 angle, MATRIX *mtx) {
    s32 c = gte_rcos(angle);
    s32 s = gte_rsin(angle);
    s32 t;

    t = mtx->m[0][0];
    mtx->m[0][0] = (t * c + mtx->m[2][0] * s) >> 12;
    mtx->m[2][0] = (mtx->m[2][0] * c - t * s) >> 12;

    t = mtx->m[0][1];
    mtx->m[0][1] = (t * c + mtx->m[2][1] * s) >> 12;
    mtx->m[2][1] = (mtx->m[2][1] * c - t * s) >> 12;

    t = mtx->m[0][2];
    mtx->m[0][2] = (t * c + mtx->m[2][2] * s) >> 12;
    mtx->m[2][2] = (mtx->m[2][2] * c - t * s) >> 12;
}

void gte_rot_matrix_z(s32 angle, MATRIX *mtx) {
    s32 c, s, a;
    c = gte_rcos(angle);
    s = gte_rsin(angle);
    a = mtx->m[0][0];
    mtx->m[0][0] = (a * c - mtx->m[1][0] * s) >> 12;
    mtx->m[1][0] = (a * s + mtx->m[1][0] * c) >> 12;
    a = mtx->m[0][1];
    mtx->m[0][1] = (a * c - mtx->m[1][1] * s) >> 12;
    mtx->m[1][1] = (a * s + mtx->m[1][1] * c) >> 12;
    a = mtx->m[0][2];
    mtx->m[0][2] = (a * c - mtx->m[1][2] * s) >> 12;
    mtx->m[1][2] = (a * s + mtx->m[1][2] * c) >> 12;
}

void gte_mtx_transpose(GteMatrixU16 *src, GteMatrixU16 *dst) {
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[1][0];
    dst->m[0][2] = src->m[2][0];
    dst->m[1][0] = src->m[0][1];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[2][1];
    dst->m[2][0] = src->m[0][2];
    dst->m[2][1] = src->m[1][2];
    dst->m[2][2] = src->m[2][2];
}

void gte_mtx_orthonormalize_x(s16 *src, s16 *dst) {
    f32 m[9];
    f32 inv;

    m[0] = (f32)src[0] * (1.0f / GTE_FX_ONE_F);
    m[1] = (f32)src[1] * (1.0f / GTE_FX_ONE_F);
    m[2] = (f32)src[2] * (1.0f / GTE_FX_ONE_F);
    m[3] = (f32)src[3] * (1.0f / GTE_FX_ONE_F);
    m[4] = (f32)src[4] * (1.0f / GTE_FX_ONE_F);
    m[5] = (f32)src[5] * (1.0f / GTE_FX_ONE_F);

    inv = 1.0f / sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    m[0] *= inv;
    dst[0] = (s16)(m[0] * GTE_FX_ONE_F);
    m[1] *= inv;
    dst[1] = (s16)(m[1] * GTE_FX_ONE_F);
    m[2] *= inv;
    dst[2] = (s16)(m[2] * GTE_FX_ONE_F);

    inv = 1.0f / sqrtf(m[3] * m[3] + m[4] * m[4] + m[5] * m[5]);
    m[3] *= inv;
    m[4] *= inv;
    m[5] *= inv;

    m[6] = m[1] * m[5] - m[2] * m[4];
    m[7] = m[2] * m[3] - m[0] * m[5];
    m[8] = m[0] * m[4] - m[1] * m[3];

    inv = 1.0f / sqrtf(m[6] * m[6] + m[7] * m[7] + m[8] * m[8]);
    m[6] *= inv;
    dst[6] = (s16)(m[6] * GTE_FX_ONE_F);
    m[7] *= inv;
    dst[7] = (s16)(m[7] * GTE_FX_ONE_F);
    m[8] *= inv;
    dst[8] = (s16)(m[8] * GTE_FX_ONE_F);

    dst[3] = (s16)((m[2] * m[7] - m[1] * m[8]) * GTE_FX_ONE_F);
    dst[4] = (s16)((m[0] * m[8] - m[2] * m[6]) * GTE_FX_ONE_F);
    dst[5] = (s16)((m[1] * m[6] - m[0] * m[7]) * GTE_FX_ONE_F);
}

void gte_mtx_orthonormalize_y(s16 *src, s16 *dst) {
    f32 m[3][3];
    f32 inv;

    m[0][0] = (f32)src[0] * (1.0f / GTE_FX_ONE_F);
    m[0][1] = (f32)src[1] * (1.0f / GTE_FX_ONE_F);
    m[0][2] = (f32)src[2] * (1.0f / GTE_FX_ONE_F);
    m[1][0] = (f32)src[3] * (1.0f / GTE_FX_ONE_F);
    m[1][1] = (f32)src[4] * (1.0f / GTE_FX_ONE_F);
    m[1][2] = (f32)src[5] * (1.0f / GTE_FX_ONE_F);

    inv = 1.0f / sqrtf(m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2]);
    m[0][0] *= inv;
    m[0][1] *= inv;
    m[0][2] *= inv;

    inv = 1.0f / sqrtf(m[1][0] * m[1][0] + m[1][1] * m[1][1] + m[1][2] * m[1][2]);
    m[1][0] *= inv;
    dst[3] = (s16)(m[1][0] * GTE_FX_ONE_F);
    m[1][1] *= inv;
    dst[4] = (s16)(m[1][1] * GTE_FX_ONE_F);
    m[1][2] *= inv;
    dst[5] = (s16)(m[1][2] * GTE_FX_ONE_F);

    m[2][0] = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    m[2][1] = m[0][2] * m[1][0] - m[0][0] * m[1][2];
    m[2][2] = m[0][0] * m[1][1] - m[0][1] * m[1][0];

    inv = 1.0f / sqrtf(m[2][0] * m[2][0] + m[2][1] * m[2][1] + m[2][2] * m[2][2]);
    m[2][0] *= inv;
    dst[6] = (s16)(m[2][0] * GTE_FX_ONE_F);
    m[2][1] *= inv;
    dst[7] = (s16)(m[2][1] * GTE_FX_ONE_F);
    m[2][2] *= inv;
    dst[8] = (s16)(m[2][2] * GTE_FX_ONE_F);

    dst[0] = (s16)((m[1][1] * m[2][2] - m[1][2] * m[2][1]) * GTE_FX_ONE_F);
    dst[1] = (s16)((m[1][2] * m[2][0] - m[1][0] * m[2][2]) * GTE_FX_ONE_F);
    dst[2] = (s16)((m[1][0] * m[2][1] - m[1][1] * m[2][0]) * GTE_FX_ONE_F);
}

void gte_mtx_orthonormalize_y_alt(s16 *src, s16 *dst) {
    gte_mtx_orthonormalize_y(src, dst);
}

void gte_mtx_normalize_xz(GteRotMatrix3x3 *src, GteRotMatrix3x3 *dst) {
    f32 v[6];
    f32 inv;

    v[0] = (f32)src->m00 * (1.0f / GTE_FX_ONE_F);
    v[1] = (f32)src->m01 * (1.0f / GTE_FX_ONE_F);
    v[2] = (f32)src->m02 * (1.0f / GTE_FX_ONE_F);
    v[3] = (f32)src->m20 * (1.0f / GTE_FX_ONE_F);
    v[4] = (f32)src->m21 * (1.0f / GTE_FX_ONE_F);
    v[5] = (f32)src->m22 * (1.0f / GTE_FX_ONE_F);

    inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] *= inv;
    dst->m00 = (s16)(v[0] * GTE_FX_ONE_F);
    v[1] *= inv;
    dst->m01 = (s16)(v[1] * GTE_FX_ONE_F);
    v[2] *= inv;
    dst->m02 = (s16)(v[2] * GTE_FX_ONE_F);

    inv = 1.0f / sqrtf(v[3] * v[3] + v[4] * v[4] + v[5] * v[5]);
    v[3] *= inv;
    dst->m20 = (s16)(v[3] * GTE_FX_ONE_F);
    v[4] *= inv;
    dst->m21 = (s16)(v[4] * GTE_FX_ONE_F);
    v[5] *= inv;
    dst->m22 = (s16)(v[5] * GTE_FX_ONE_F);
}

f32 gte_vec3f_length(f32 *vec) {
    f32 x = vec[0];
    f32 y = vec[1];
    f32 z = vec[2];
    return sqrtf((x * x) + (y * y) + (z * z));
}

void gte_math_noop(void) {

}

f32 gte_f32_read_ptr(f32 *ptr) {
    return *ptr;
}

s32 gte_math_return_true(void) {
    return 1;
}
