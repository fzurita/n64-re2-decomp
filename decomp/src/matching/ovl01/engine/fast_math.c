/* Merged Pure-C TU: ovl01/game/ovl01_mod_054 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 k_fmath_asin_lut[];
extern u8 k_fmath_sqrt_even_exp_lut[];
extern u8 k_fmath_sqrt_odd_exp_lut[];
extern u8 k_fmath_rsqrt_mantissa_lut[];
extern s32 k_fmath_log_lut;
extern f32 k_fmath_exp_lut[];

f32 fmath_rsqrtf(f32 arg0);

static __inline__ f32 lookup_asin(f32 x) {
    s32 idx = (s32)(x * 4096.0f);
    f32 *p = k_fmath_asin_lut;
    if (idx >= 0) {
        return k_fmath_asin_lut[idx];
    }
    return -k_fmath_asin_lut[-idx];
}

f32 fmath_atan2f(f32 arg0, f32 arg1) {
    f32 inv = fmath_rsqrtf(arg1 * arg1 + arg0 * arg0);
    f32 ax = (arg0 < 0.0f) ? -arg0 : arg0;
    f32 ay = (arg1 < 0.0f) ? -arg1 : arg1;
    s32 cmp = (ax < ay);

    if (cmp) {
        if (arg1 < 0.0f) {
            if (arg0 < 0.0f) {
                return -(lookup_asin(arg0 * inv) + 3.1415927f);
            } else {
                return 3.1415927f - lookup_asin(arg0 * inv);
            }
        } else {
            return lookup_asin(arg0 * inv);
        }
    } else {
        if (arg0 < 0.0f) {
            return lookup_asin(arg1 * inv) + -1.5707964f;
        } else {
            return 1.5707964f - lookup_asin(arg1 * inv);
        }
    }
}

f32 fmath_sqrtf(f32 arg0) {
    s32 tmp;
    s32 bits;
    s32 exp;
    if (arg0 <= 0.0f) {
        return 0.0f;
    }
    bits = *(s32 *)&arg0;
    tmp = bits;
    exp = ((bits + 0x3F800000) >> 1) & 0x7F800000;
    if (bits & 0x800000) {
        tmp = exp | (k_fmath_sqrt_even_exp_lut[(bits >> 15) & 0xFF] << 15);
    } else {
        tmp = exp | (k_fmath_sqrt_odd_exp_lut[(bits >> 15) & 0xFF] << 15);
    }
    return *(f32 *)&tmp;
}

f32 fmath_rsqrtf(f32 arg0) {
    s32 sp0;
    f32 temp_f0;
    f32 temp_f12;

    temp_f12 = arg0 * 0.5f;
    sp0 = (((u32) (0x17C - (((*(u32 *) &(arg0)) >> 0x17) & 0xFF)) >> 1) << 0x17) | (k_fmath_rsqrt_mantissa_lut[((*(u32 *) &(arg0)) >> 0x10) & 0xFF] << 0xF);
    if (temp_f12 == 0.0f) {
        sp0 = 0;
    }
    temp_f0 = (*(f32 *) &(sp0)) * (1.5f - ((*(f32 *) &(sp0)) * (*(f32 *) &(sp0)) * temp_f12));
    return (1.5f - (temp_f0 * temp_f0 * temp_f12)) * temp_f0;
}

f32 fmath_logf(f32 arg0) {
    f32 acc = 0.0f;
    f32 ln10 = 2.302585f;

    if (arg0 < 0.0f) {
        return 0.0f;
    }
    while (arg0 > 10.0f) {
        arg0 /= 10.0f;
        acc += ln10;
    }
    while (arg0 < 1.0f) {
        arg0 *= 10.0f;
        acc -= ln10;
    }
    return acc + (*(f32 *)&((&k_fmath_log_lut)[(s32)(arg0 * 102.4f)]));
}

f32 fmath_expf(f32 arg0) {
    f32 x;
    f32 res;
    f32 e10;
    f32 frac;
    f64 dx;
    s32 idx;

    dx = (f64) arg0;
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
    if (arg0 < 0.0f) {
        return (f32) (1.0 / (f64) res);
    }
    return res;
}

f32 fmath_atanf_asymptotic(f32 arg0) {
    if (arg0 > 0.0f) {
        return 1.5707964f - (1.0f / arg0);
    }
    return -1.5707964f - (1.0f / arg0);
}

f32 fmath_atanf(f32 arg0) {
    extern f32 k_fmath_atan_lut[];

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
        return fmath_atanf_asymptotic(arg0);
    }
    t = k_fmath_atan_lut[idx];
    t2 = k_fmath_atan_lut[idx + 1];
    frac = scaled - (f32)idx;
    v = t + (t2 - t) * frac;
    sgn = 1.0f;
    if (arg0 < 0.0f) {
        sgn = -1.0f;
    }
    return sgn * v;
}

f32 fmath_atanf_coarse(f32 arg0) {
    extern s32 k_fmath_atan_lut;

    f32 var_f0;
    f32 var_f2;
    s32 temp_f6;

    temp_f6 = (s32) (arg0 * 20.0f);
    var_f0 = (f32) temp_f6;
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    temp_f6 = (s32) var_f0;
    if (temp_f6 >= 0x191) {
        return fmath_atanf_asymptotic(arg0);
    }
    var_f2 = 1.0f;
    if (arg0 < 0.0f) {
        var_f2 = -1.0f;
    }
    return var_f2 * (*(f32 *) &((&k_fmath_atan_lut)[temp_f6]));
}

f32 fmath_atan2f_div(f32 arg0, f32 arg1) {
    f32 var_f2;

    if (arg0 == 0.0f) {
        if (arg1 > 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    var_f2 = fmath_atanf(arg0 / arg1);
    if (arg1 < 0.0f) {
        if (arg0 < 0.0f) {
            var_f2 -= 3.1415927f;
        } else {
            var_f2 += 3.1415927f;
        }
    }
    return var_f2;
}

f32 fmath_atan2f_coarse(f32 arg0, f32 arg1) {
    f32 var_f2;

    if (arg0 == 0.0f) {
        if (arg1 > 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    var_f2 = fmath_atanf_coarse(arg0 / arg1);
    if (arg1 < 0.0f) {
        if (arg0 < 0.0f) {
            var_f2 -= 3.1415927f;
        } else {
            var_f2 += 3.1415927f;
        }
    }
    return var_f2;
}
