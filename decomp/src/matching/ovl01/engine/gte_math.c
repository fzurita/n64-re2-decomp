/* ovl01/engine/gte_math.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 r0[3];
    u16 r1[3];
    s16 r2[3];
    s16 pad;
    s32 tx;
    s16 ty_hi;
    u16 ty_lo;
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
extern void gte_mul_matrix0_asm(s32, s32, void *);
extern void gte_transpose_matrix_asm(void *, s32);
extern f32 sqrtf(f32);
s32 gte_sqrt_u32(s32 arg0);

s32 gte_rcos(s32 arg0) {
    arg0 &= 0xFFF;
    if (arg0 < 0x400) {
        return k_gte_rcos_q12_table[arg0 & 0x3FF];
    } else if (arg0 < 0x800) {
        return -k_gte_rcos_q12_table[0x400 - (arg0 & 0x3FF)];
    } else if (arg0 < 0xC00) {
        return -k_gte_rcos_q12_table[arg0 & 0x3FF];
    } else {
        return k_gte_rcos_q12_table[0x400 - (arg0 & 0x3FF)];
    }
}

s32 gte_rsin(s32 arg0) {
    arg0 &= 0xFFF;
    if (arg0 < 0x400) {
        return k_gte_rcos_q12_table[0x400 - (arg0 & 0x3FF)];
    } else if (arg0 < 0x800) {
        return k_gte_rcos_q12_table[arg0 & 0x3FF];
    } else if (arg0 < 0xC00) {
        return -k_gte_rcos_q12_table[0x400 - (arg0 & 0x3FF)];
    } else {
        return -k_gte_rcos_q12_table[arg0 & 0x3FF];
    }
}

s32 gte_ratan(s32 arg0) {
    return (s32) (fmath_atanf((f32) arg0 * 0.00024414062f) * 651.8986f);
}

s32 gte_ratan2(s32 arg0, s32 arg1) {
    return (s32) (fmath_atan2f((f32) arg0 * 0.00024414062f, (f32) arg1 * 0.00024414062f) * 651.8986f);
}

s32 gte_vec_normalize(VECTOR *arg0, VECTOR *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;

    temp_v0_2 = arg0->vx;
    temp_v0_3 = arg0->vy;
    temp_v0_4 = arg0->vz;
    temp_v0 = gte_sqrt_u32((temp_v0_2 * temp_v0_2) + (temp_v0_3 * temp_v0_3) + (temp_v0_4 * temp_v0_4));
    arg1->vx = (s32) ((s32) (arg0->vx << 0xC) / temp_v0);
    arg1->vy = (s32) ((s32) (arg0->vy << 0xC) / temp_v0);
    arg1->vz = (s32) ((s32) (arg0->vz << 0xC) / temp_v0);
    return temp_v0;
}

s32 gte_sqrt_u32(s32 arg0) {
    f32 temp_f20;
    f64 var_f2;

    var_f2 = (f64) arg0;
    if (arg0 < 0) {
        var_f2 += 4294967296.0;
    }
    temp_f20 = (f32) var_f2;
    return (s32) (temp_f20 * fmath_rsqrtf(temp_f20));
}

s32 gte_sqrt_q12(s32 arg0) {
    f32 temp_f20;
    f64 var_f2;

    var_f2 = (f64) arg0;
    if (arg0 < 0) {
        var_f2 += 4294967296.0;
    }
    temp_f20 = (f32) var_f2 * 0.00024414062f;
    return (s32) (temp_f20 * fmath_rsqrtf(temp_f20) * 4096.0f);
}

void gte_vec_cross(VECTOR *arg0, VECTOR *arg1, VECTOR *arg2) {
    arg2->vx = (s32) ((arg0->vy * arg1->vz) - (arg0->vz * arg1->vy));
    arg2->vy = (s32) ((arg0->vz * arg1->vx) - (arg0->vx * arg1->vz));
    arg2->vz = (s32) ((arg0->vx * arg1->vy) - (arg0->vy * arg1->vx));
}

s32 gte_mtx_mul_inplace(s32 arg0, s32 arg1) {
    u8 sp10[32];

    gte_mul_matrix0_asm(arg0, arg1, sp10);
    gte_transpose_matrix_asm(sp10, arg1);
    return arg1;
}

void gte_mtx_scale(MATRIX *arg0, VECTOR *arg1) {
    arg0->m[0][0] = (s16) ((s32) (arg0->m[0][0] * arg1->vx) >> 0xC);
    arg0->m[1][0] = (s16) ((s32) (arg0->m[1][0] * arg1->vx) >> 0xC);
    arg0->m[2][0] = (s16) ((s32) (arg0->m[2][0] * arg1->vx) >> 0xC);
    arg0->m[0][1] = (s16) ((s32) (arg0->m[0][1] * arg1->vy) >> 0xC);
    arg0->m[1][1] = (s16) ((s32) (arg0->m[1][1] * arg1->vy) >> 0xC);
    arg0->m[2][1] = (s16) ((s32) (arg0->m[2][1] * arg1->vy) >> 0xC);
    arg0->m[0][2] = (s16) ((s32) (arg0->m[0][2] * arg1->vz) >> 0xC);
    arg0->m[1][2] = (s16) ((s32) (arg0->m[1][2] * arg1->vz) >> 0xC);
    arg0->m[2][2] = (s16) ((s32) (arg0->m[2][2] * arg1->vz) >> 0xC);
}

s32 *gte_mtx_get_trans_ptr(MATRIX *arg0) {
    return arg0->t;
}

f32 gte_sin_f32(s32 arg0) {
    return k_gte_sin_f32_table[arg0 & 0xFFF];
}

f32 gte_cos_f32(u16 arg0) {
    return k_gte_sin_f32_table[(arg0 + 0x400) & 0xFFF];
}

void gte_rot_matrix_yxz(SVECTOR *arg0, MATRIX *arg1) {
    s32 cx = gte_rcos(arg0->vx);
    s32 sx = gte_rsin(arg0->vx);
    s32 cy = gte_rcos(arg0->vy);
    s32 sy = gte_rsin(arg0->vy);
    s32 cz = gte_rcos(arg0->vz);
    s32 sz = gte_rsin(arg0->vz);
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

    arg1->m[0][2] = sy;
    arg1->m[0][0] = m00;
    arg1->m[0][1] = m01;
    arg1->m[1][2] = m12;
    arg1->m[2][2] = m22;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    arg1->m[2][0] = m20;
    arg1->m[2][1] = (sx * cz + cx * ((sy * sz) >> 12)) >> 12;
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

void gte_mtx_to_n64_mtx(GteMatrixN64Src *arg0, N64FixedMtx *arg1) {
    s32 t;
    arg1->int_part[0] = (s32) (((arg0->r0[0] * 0x10) & 0xFFFF0000) | (((s32) (arg0->r1[0] << 0x10) >> 0x1C) & 0xFFFF));
    arg1->frac_part[0] = (s32) (((arg0->r0[0] << 0x14) & 0xFFFF0000) | (((s16) arg0->r1[0] * 0x10) & 0xFFFF));
    arg1->int_part[1] = (s32) ((arg0->r2[0] * 0x10) & 0xFFFF0000);
    arg1->frac_part[1] = (s32) ((arg0->r2[0] << 0x14) & 0xFFFF0000);
    arg1->int_part[2] = (s32) (((arg0->r0[1] * 0x10) & 0xFFFF0000) | (((s32) (arg0->r1[1] << 0x10) >> 0x1C) & 0xFFFF));
    arg1->frac_part[2] = (s32) (((arg0->r0[1] << 0x14) & 0xFFFF0000) | (((s16) arg0->r1[1] * 0x10) & 0xFFFF));
    arg1->int_part[3] = (s32) ((arg0->r2[1] * 0x10) & 0xFFFF0000);
    arg1->frac_part[3] = (s32) ((arg0->r2[1] << 0x14) & 0xFFFF0000);
    arg1->int_part[4] = (s32) (((arg0->r0[2] * 0x10) & 0xFFFF0000) | (((s32) (arg0->r1[2] << 0x10) >> 0x1C) & 0xFFFF));
    arg1->frac_part[4] = (s32) (((arg0->r0[2] << 0x14) & 0xFFFF0000) | (((s16) arg0->r1[2] * 0x10) & 0xFFFF));
    arg1->int_part[5] = (s32) ((arg0->r2[2] * 0x10) & 0xFFFF0000);
    arg1->frac_part[5] = (s32) ((arg0->r2[2] << 0x14) & 0xFFFF0000);
    arg1->int_part[6] = (s32) (((arg0->tx << 0x10) & 0xFFFF0000) | arg0->ty_lo);
    arg1->frac_part[6] = 0;
    t = arg0->tz;
    arg1->frac_part[7] = 0;
    arg1->int_part[7] = (s32) (((t << 0x10) & 0xFFFF0000) + 1);
}

void gte_rot_matrix_x(s32 arg0, s16 *m) {
    s32 c = gte_rcos(arg0);
    s32 s = gte_rsin(arg0);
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

void gte_rot_matrix_y(s32 arg0, MATRIX *arg1) {
    s32 c = gte_rcos(arg0);
    s32 s = gte_rsin(arg0);
    s32 t;

    t = arg1->m[0][0];
    arg1->m[0][0] = (t * c + arg1->m[2][0] * s) >> 12;
    arg1->m[2][0] = (arg1->m[2][0] * c - t * s) >> 12;

    t = arg1->m[0][1];
    arg1->m[0][1] = (t * c + arg1->m[2][1] * s) >> 12;
    arg1->m[2][1] = (arg1->m[2][1] * c - t * s) >> 12;

    t = arg1->m[0][2];
    arg1->m[0][2] = (t * c + arg1->m[2][2] * s) >> 12;
    arg1->m[2][2] = (arg1->m[2][2] * c - t * s) >> 12;
}

void gte_rot_matrix_z(s32 arg0, MATRIX *arg1) {
    s32 c, s, a;
    c = gte_rcos(arg0);
    s = gte_rsin(arg0);
    a = arg1->m[0][0];
    arg1->m[0][0] = (a * c - arg1->m[1][0] * s) >> 12;
    arg1->m[1][0] = (a * s + arg1->m[1][0] * c) >> 12;
    a = arg1->m[0][1];
    arg1->m[0][1] = (a * c - arg1->m[1][1] * s) >> 12;
    arg1->m[1][1] = (a * s + arg1->m[1][1] * c) >> 12;
    a = arg1->m[0][2];
    arg1->m[0][2] = (a * c - arg1->m[1][2] * s) >> 12;
    arg1->m[1][2] = (a * s + arg1->m[1][2] * c) >> 12;
}

void gte_mtx_transpose(GteMatrixU16 *arg0, GteMatrixU16 *arg1) {
    arg1->m[0][0] = arg0->m[0][0];
    arg1->m[0][1] = arg0->m[1][0];
    arg1->m[0][2] = arg0->m[2][0];
    arg1->m[1][0] = arg0->m[0][1];
    arg1->m[1][1] = arg0->m[1][1];
    arg1->m[1][2] = arg0->m[2][1];
    arg1->m[2][0] = arg0->m[0][2];
    arg1->m[2][1] = arg0->m[1][2];
    arg1->m[2][2] = arg0->m[2][2];
}

void gte_mtx_orthonormalize_x(s16 *arg0, s16 *arg1) {
    f32 m[9];
    f32 inv;

    m[0] = (f32)arg0[0] * (1.0f / 4096.0f);
    m[1] = (f32)arg0[1] * (1.0f / 4096.0f);
    m[2] = (f32)arg0[2] * (1.0f / 4096.0f);
    m[3] = (f32)arg0[3] * (1.0f / 4096.0f);
    m[4] = (f32)arg0[4] * (1.0f / 4096.0f);
    m[5] = (f32)arg0[5] * (1.0f / 4096.0f);

    inv = 1.0f / sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    m[0] *= inv;
    arg1[0] = (s16)(m[0] * 4096.0f);
    m[1] *= inv;
    arg1[1] = (s16)(m[1] * 4096.0f);
    m[2] *= inv;
    arg1[2] = (s16)(m[2] * 4096.0f);

    inv = 1.0f / sqrtf(m[3] * m[3] + m[4] * m[4] + m[5] * m[5]);
    m[3] *= inv;
    m[4] *= inv;
    m[5] *= inv;

    m[6] = m[1] * m[5] - m[2] * m[4];
    m[7] = m[2] * m[3] - m[0] * m[5];
    m[8] = m[0] * m[4] - m[1] * m[3];

    inv = 1.0f / sqrtf(m[6] * m[6] + m[7] * m[7] + m[8] * m[8]);
    m[6] *= inv;
    arg1[6] = (s16)(m[6] * 4096.0f);
    m[7] *= inv;
    arg1[7] = (s16)(m[7] * 4096.0f);
    m[8] *= inv;
    arg1[8] = (s16)(m[8] * 4096.0f);

    arg1[3] = (s16)((m[2] * m[7] - m[1] * m[8]) * 4096.0f);
    arg1[4] = (s16)((m[0] * m[8] - m[2] * m[6]) * 4096.0f);
    arg1[5] = (s16)((m[1] * m[6] - m[0] * m[7]) * 4096.0f);
}

void gte_mtx_orthonormalize_y(s16 *arg0, s16 *arg1) {
    f32 m[3][3];
    f32 inv;

    m[0][0] = (f32)arg0[0] * (1.0f / 4096.0f);
    m[0][1] = (f32)arg0[1] * (1.0f / 4096.0f);
    m[0][2] = (f32)arg0[2] * (1.0f / 4096.0f);
    m[1][0] = (f32)arg0[3] * (1.0f / 4096.0f);
    m[1][1] = (f32)arg0[4] * (1.0f / 4096.0f);
    m[1][2] = (f32)arg0[5] * (1.0f / 4096.0f);

    inv = 1.0f / sqrtf(m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2]);
    m[0][0] *= inv;
    m[0][1] *= inv;
    m[0][2] *= inv;

    inv = 1.0f / sqrtf(m[1][0] * m[1][0] + m[1][1] * m[1][1] + m[1][2] * m[1][2]);
    m[1][0] *= inv;
    arg1[3] = (s16)(m[1][0] * 4096.0f);
    m[1][1] *= inv;
    arg1[4] = (s16)(m[1][1] * 4096.0f);
    m[1][2] *= inv;
    arg1[5] = (s16)(m[1][2] * 4096.0f);

    m[2][0] = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    m[2][1] = m[0][2] * m[1][0] - m[0][0] * m[1][2];
    m[2][2] = m[0][0] * m[1][1] - m[0][1] * m[1][0];

    inv = 1.0f / sqrtf(m[2][0] * m[2][0] + m[2][1] * m[2][1] + m[2][2] * m[2][2]);
    m[2][0] *= inv;
    arg1[6] = (s16)(m[2][0] * 4096.0f);
    m[2][1] *= inv;
    arg1[7] = (s16)(m[2][1] * 4096.0f);
    m[2][2] *= inv;
    arg1[8] = (s16)(m[2][2] * 4096.0f);

    arg1[0] = (s16)((m[1][1] * m[2][2] - m[1][2] * m[2][1]) * 4096.0f);
    arg1[1] = (s16)((m[1][2] * m[2][0] - m[1][0] * m[2][2]) * 4096.0f);
    arg1[2] = (s16)((m[1][0] * m[2][1] - m[1][1] * m[2][0]) * 4096.0f);
}

void gte_mtx_orthonormalize_y_alt(s16 *arg0, s16 *arg1) {
    gte_mtx_orthonormalize_y(arg0, arg1);
}

void gte_mtx_normalize_xz(GteRotMatrix3x3 *arg0, GteRotMatrix3x3 *arg1) {
    f32 v[6];
    f32 inv;

    v[0] = (f32)arg0->m00 * (1.0f / 4096.0f);
    v[1] = (f32)arg0->m01 * (1.0f / 4096.0f);
    v[2] = (f32)arg0->m02 * (1.0f / 4096.0f);
    v[3] = (f32)arg0->m20 * (1.0f / 4096.0f);
    v[4] = (f32)arg0->m21 * (1.0f / 4096.0f);
    v[5] = (f32)arg0->m22 * (1.0f / 4096.0f);

    inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] *= inv;
    arg1->m00 = (s16)(v[0] * 4096.0f);
    v[1] *= inv;
    arg1->m01 = (s16)(v[1] * 4096.0f);
    v[2] *= inv;
    arg1->m02 = (s16)(v[2] * 4096.0f);

    inv = 1.0f / sqrtf(v[3] * v[3] + v[4] * v[4] + v[5] * v[5]);
    v[3] *= inv;
    arg1->m20 = (s16)(v[3] * 4096.0f);
    v[4] *= inv;
    arg1->m21 = (s16)(v[4] * 4096.0f);
    v[5] *= inv;
    arg1->m22 = (s16)(v[5] * 4096.0f);
}

f32 gte_vec3f_length(f32 *arg0) {
    f32 x = arg0[0];
    f32 y = arg0[1];
    f32 z = arg0[2];
    return sqrtf((x * x) + (y * y) + (z * z));
}

void gte_math_noop(void) {

}

f32 gte_f32_read_ptr(f32 *arg0) {
    return *arg0;
}

s32 gte_math_return_true(void) {
    return 1;
}
