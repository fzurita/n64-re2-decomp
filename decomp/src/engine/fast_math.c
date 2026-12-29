/* engine/fast_math.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 k_fmath_asin_lut[];
extern u8 k_fmath_sqrt_even_exp_lut[];
extern u8 k_fmath_sqrt_odd_exp_lut[];
extern u8 k_fmath_rsqrt_mantissa_lut[];
extern s32 k_fmath_log_lut;
extern f32 k_fmath_exp_lut[];
extern f32 k_fmath_atan_lut[];

f32 fmath_rsqrtf(f32 val);

static __inline__ f32 lookup_asin(f32 x) {
    s32 idx = (s32)(x * 4096.0f);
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
                return -(lookup_asin(y * inv) + 3.1415927f);
            } else {
                return 3.1415927f - lookup_asin(y * inv);
            }
        } else {
            return lookup_asin(y * inv);
        }
    } else {
        if (y < 0.0f) {
            return lookup_asin(x * inv) + -1.5707964f;
        } else {
            return 1.5707964f - lookup_asin(x * inv);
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
    exp = ((bits + 0x3F800000) >> 1) & 0x7F800000;
    if (bits & 0x800000) {
        tmp = exp | (k_fmath_sqrt_even_exp_lut[(bits >> 15) & 0xFF] << 15);
    } else {
        tmp = exp | (k_fmath_sqrt_odd_exp_lut[(bits >> 15) & 0xFF] << 15);
    }
    return *(f32 *)&tmp;
}

f32 fmath_rsqrtf(f32 val) {
    s32 guess_bits;
    f32 est;
    f32 half_val;

    half_val = val * 0.5f;
    guess_bits = (((u32) (0x17C - (((*(u32 *) &(val)) >> 0x17) & 0xFF)) >> 1) << 0x17) | (k_fmath_rsqrt_mantissa_lut[((*(u32 *) &(val)) >> 0x10) & 0xFF] << 0xF);
    if (half_val == 0.0f) {
        guess_bits = 0;
    }
    est = (*(f32 *) &(guess_bits)) * (1.5f - ((*(f32 *) &(guess_bits)) * (*(f32 *) &(guess_bits)) * half_val));
    return (1.5f - (est * est * half_val)) * est;
}

f32 fmath_logf(f32 val) {
    f32 acc = 0.0f;
    f32 ln10 = 2.302585f;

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
    return acc + (*(f32 *)&((&k_fmath_log_lut)[(s32)(val * 102.4f)]));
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
    e10 = 22026.465f;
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
        return 1.5707964f - (1.0f / val);
    }
    return -1.5707964f - (1.0f / val);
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
    scaled = x * 20.0f;
    idx = (s32)scaled;
    if (idx >= 400) {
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

    idx = (s32) (val * 20.0f);
    abs_scaled = (f32) idx;
    if (abs_scaled < 0.0f) {
        abs_scaled = -abs_scaled;
    }
    idx = (s32) abs_scaled;
    if (idx >= 0x191) {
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
        return 3.1415927f;
    }
    angle = fmath_atanf(y / x);
    if (x < 0.0f) {
        if (y < 0.0f) {
            angle -= 3.1415927f;
        } else {
            angle += 3.1415927f;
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
        return 3.1415927f;
    }
    angle = fmath_atanf_coarse(y / x);
    if (x < 0.0f) {
        if (y < 0.0f) {
            angle -= 3.1415927f;
        } else {
            angle += 3.1415927f;
        }
    }
    return angle;
}
