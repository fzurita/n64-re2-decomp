/* engine/fast_math.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define FMATH_ASIN_LUT_SCALE      4096.0f
#define IEEE754_ONE_BITS          0x3F800000
#define IEEE754_EXP_MASK          0x7F800000
#define IEEE754_EXP_LSB           0x00800000
#define IEEE754_EXP_SHIFT         23
#define FMATH_SQRT_LUT_SHIFT      15
#define FMATH_RSQRT_EXP_BIAS      0x17C
#define FMATH_RSQRT_LUT_SHIFT     16
#define FMATH_RSQRT_MANT_SHIFT    15
#define FMATH_LN10_F              2.302585f
#define FMATH_LOG_LUT_SCALE       102.4f
#define FMATH_EXP10_F             22026.465f
#define FMATH_ATAN_LUT_SCALE      20.0f
#define FMATH_ATAN_LUT_MAX_IDX    400
#define FMATH_ATAN_COARSE_MAX_IDX 0x191

extern f32 k_fmath_asin_lut[];
extern u8 k_fmath_sqrt_even_exp_lut[];
extern u8 k_fmath_sqrt_odd_exp_lut[];
extern u8 k_fmath_rsqrt_mantissa_lut[];
extern s32 k_fmath_log_lut;
extern f32 k_fmath_exp_lut[];
extern f32 k_fmath_atan_lut[];

f32 fmath_rsqrtf(f32 val);

static __inline__ f32 lookup_asin(f32 x) {
    s32 idx = (s32)(x * FMATH_ASIN_LUT_SCALE);
    f32 *p = k_fmath_asin_lut;
    if (idx >= 0) {
        return k_fmath_asin_lut[idx];
    }
    return -k_fmath_asin_lut[-idx];
}

f32 fmath_atan2f(f32 y, f32 x) {
    f32 inv = fmath_rsqrtf(x * x + y * y);
    f32 ax = (y < 0.0f) ? -y : y;
    f32 ay = (x < 0.0f) ? -x : x;
    s32 cmp = (ax < ay);

    if (cmp) {
        if (x < 0.0f) {
            if (y < 0.0f) {
                return -(lookup_asin(y * inv) + PI_F);
            } else {
                return PI_F - lookup_asin(y * inv);
            }
        } else {
            return lookup_asin(y * inv);
        }
    } else {
        if (y < 0.0f) {
            return lookup_asin(x * inv) + -HALF_PI_F;
        } else {
            return HALF_PI_F - lookup_asin(x * inv);
        }
    }
}

f32 fmath_sqrtf(f32 val) {
    s32 tmp;
    s32 bits;
    s32 exp;
    if (val <= 0.0f) {
        return 0.0f;
    }
    bits = *(s32 *)&val;
    tmp = bits;
    exp = ((bits + IEEE754_ONE_BITS) >> 1) & IEEE754_EXP_MASK;
    if (bits & IEEE754_EXP_LSB) {
        tmp = exp | (k_fmath_sqrt_even_exp_lut[(bits >> FMATH_SQRT_LUT_SHIFT) & BYTE_MASK] << FMATH_SQRT_LUT_SHIFT);
    } else {
        tmp = exp | (k_fmath_sqrt_odd_exp_lut[(bits >> FMATH_SQRT_LUT_SHIFT) & BYTE_MASK] << FMATH_SQRT_LUT_SHIFT);
    }
    return *(f32 *)&tmp;
}

f32 fmath_rsqrtf(f32 val) {
    s32 guess_bits;
    f32 est;
    f32 half_val;

    half_val = val * 0.5f;
    guess_bits = (((u32) (FMATH_RSQRT_EXP_BIAS - (((*(u32 *) &(val)) >> IEEE754_EXP_SHIFT) & BYTE_MASK)) >> 1) << IEEE754_EXP_SHIFT) | (k_fmath_rsqrt_mantissa_lut[((*(u32 *) &(val)) >> FMATH_RSQRT_LUT_SHIFT) & BYTE_MASK] << FMATH_RSQRT_MANT_SHIFT);
    if (half_val == 0.0f) {
        guess_bits = 0;
    }
    est = (*(f32 *) &(guess_bits)) * (1.5f - ((*(f32 *) &(guess_bits)) * (*(f32 *) &(guess_bits)) * half_val));
    return (1.5f - (est * est * half_val)) * est;
}

f32 fmath_logf(f32 val) {
    f32 acc = 0.0f;
    f32 ln10 = FMATH_LN10_F;

    if (val < 0.0f) {
        return 0.0f;
    }
    while (val > 10.0f) {
        val /= 10.0f;
        acc += ln10;
    }
    while (val < 1.0f) {
        val *= 10.0f;
        acc -= ln10;
    }
    return acc + (*(f32 *)&((&k_fmath_log_lut)[(s32)(val * FMATH_LOG_LUT_SCALE)]));
}

f32 fmath_expf(f32 val) {
    f32 x;
    f32 res;
    f32 e10;
    f32 frac;
    f64 dx;
    s32 idx;

    dx = (f64) val;
    res = 1.0f;
    e10 = FMATH_EXP10_F;
    if (dx < 0.0) {
        dx = -dx;
    }
    x = (f32) dx;
    while (x > 10.0f) {
        res *= e10;
        x -= 10.0f;
    }
    idx = (s32) (x * 10.0f);
    frac = (x - ((f32) idx / 10.0f)) + 1.0f;
    res *= k_fmath_exp_lut[idx] * frac;
    if (val < 0.0f) {
        return (f32) (1.0 / (f64) res);
    }
    return res;
}

f32 fmath_atanf_asymptotic(f32 val) {
    if (val > 0.0f) {
        return HALF_PI_F - (1.0f / val);
    }
    return -HALF_PI_F - (1.0f / val);
}

f32 fmath_atanf(f32 val) {
    f32 x;
    f32 scaled;
    s32 idx;
    f32 t;
    f32 t2;
    f32 frac;
    f32 v;
    f32 sgn;

    x = (val < 0.0f) ? -val : val;
    scaled = x * FMATH_ATAN_LUT_SCALE;
    idx = (s32)scaled;
    if (idx >= FMATH_ATAN_LUT_MAX_IDX) {
        return fmath_atanf_asymptotic(val);
    }
    t = k_fmath_atan_lut[idx];
    t2 = k_fmath_atan_lut[idx + 1];
    frac = scaled - (f32)idx;
    v = t + (t2 - t) * frac;
    sgn = 1.0f;
    if (val < 0.0f) {
        sgn = -1.0f;
    }
    return sgn * v;
}

f32 fmath_atanf_coarse(f32 val) {
    f32 abs_scaled;
    f32 sgn;
    s32 idx;

    idx = (s32) (val * FMATH_ATAN_LUT_SCALE);
    abs_scaled = (f32) idx;
    if (abs_scaled < 0.0f) {
        abs_scaled = -abs_scaled;
    }
    idx = (s32) abs_scaled;
    if (idx >= FMATH_ATAN_COARSE_MAX_IDX) {
        return fmath_atanf_asymptotic(val);
    }
    sgn = 1.0f;
    if (val < 0.0f) {
        sgn = -1.0f;
    }
    return sgn * k_fmath_atan_lut[idx];
}

f32 fmath_atan2f_div(f32 y, f32 x) {
    f32 angle;

    if (y == 0.0f) {
        if (x > 0.0f) {
            return 0.0f;
        }
        return PI_F;
    }
    angle = fmath_atanf(y / x);
    if (x < 0.0f) {
        if (y < 0.0f) {
            angle -= PI_F;
        } else {
            angle += PI_F;
        }
    }
    return angle;
}

f32 fmath_atan2f_coarse(f32 y, f32 x) {
    f32 angle;

    if (y == 0.0f) {
        if (x > 0.0f) {
            return 0.0f;
        }
        return PI_F;
    }
    angle = fmath_atanf_coarse(y / x);
    if (x < 0.0f) {
        if (y < 0.0f) {
            angle -= PI_F;
        } else {
            angle += PI_F;
        }
    }
    return angle;
}
