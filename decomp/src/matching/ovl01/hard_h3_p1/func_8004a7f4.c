typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0xD008];
    u8 *f_D008;
} S_800fe288;

extern s16 func_800844cc(s16);
extern u8 D_800fe254[];
extern S_800fe288 D_800fe288;
extern u8 D_8010b250[];

s32 func_8004a7f4(s16 arg0, s16 arg1, s16 arg2, u32 *arg3) {
    s32 a2v;
    u8 *fmt;
    u32 *ap = arg3 + 1;
    s32 arg_cnt = 0;
    u8 *out;
    u8 *start;
    u8 *tbl;
    s32 val;
    s32 width;
    s32 t_w;
    s32 t_ch;
    u8 c;

    fmt = (u8 *)arg3[0];
    if (*fmt == 0) {
        return 0;
    }
    out = D_800fe288.f_D008;
    if (out >= D_8010b250) {
        return 0;
    }
    ((s16 *)out)[0] = func_800844cc(arg0);
    ((s16 *)out)[1] = func_800844cc(arg1);
    ((s16 *)out)[2] = func_800844cc(arg2);
    out += 6;
    tbl = D_800fe254;
    do {
        if (*fmt == '%') {
            a2v = (s32)fmt;
            arg_cnt++;
            ap++;
            fmt = (u8 *)a2v + 1;
            c = ((u8 *)a2v)[1];
            val = ap[-1];
            width = 0;
            goto chk_digit;
        digit_loop:
            width *= 10;
            t_ch = *fmt++;
            t_w = width - '0';
            width = t_w + t_ch;
            c = *fmt;
        chk_digit:
            if ((u32)(c - '0') < 10U) {
                goto digit_loop;
            }
            switch (*fmt++) {
            case 's':
                while (*(u8 *)val != 0) {
                    *out++ = *(u8 *)val;
                    val++;
                }
                break;
            case 'd': {
                s32 sign = 1;
                s32 abs_n;
                s32 digits;
                if (val < 0) {
                    sign = -1;
                    *out++ = '-';
                }
                abs_n = val * sign;
                digits = 1;
                a2v = 1;
                while (abs_n / a2v >= 10) {
                    a2v *= 10;
                    digits++;
                }
                if (width != 0) {
                    s32 pad = width - digits;
                    if (sign == -1) {
                        pad--;
                        width--;
                        if (pad > 0) {
                            do {
                                out[0] = '-';
                                out[-1] = ' ';
                                out++;
                                pad--;
                                width--;
                            } while (pad > 0);
                        }
                    } else if (pad > 0) {
                        do {
                            *out++ = ' ';
                            pad--;
                            width--;
                        } while (pad > 0);
                    }
                    if (width != 0) {
                        do {
                            s32 q = val / a2v;
                            s32 d = (q % 10) * sign;
                            val %= a2v;
                            a2v /= 10;
                            *out++ = tbl[d];
                            width--;
                        } while (width != 0);
                    }
                } else {
                    do {
                        s32 q = val / a2v;
                        s32 d = (q % 10) * sign;
                        val %= a2v;
                        a2v /= 10;
                        *out++ = tbl[d];
                        digits--;
                    } while (digits != 0);
                }
                break;
            }
            case 'c':
                *out++ = (u8)val;
                break;
            default: {
                ap = arg3 + 1;
                arg_cnt--;
                for (a2v = 0; a2v < arg_cnt; a2v++) {
                    ap++;
                }
                fmt = (u8 *)a2v;
                goto copy_ch;
            }
            }
        } else {
        copy_ch:
            *out++ = *fmt++;
        }
    } while (*fmt != 0);
    if (((u32)arg3 << 1) & 1U) {
            val = (s32)arg3;
            do {
                val = (val ^ (s32)out) + (val ^ 1);
            val = (val ^ (s32)out) + (val ^ 2);
            val = (val ^ (s32)out) + (val ^ 3);
            val = (val ^ (s32)out) + (val ^ 4);
            val = (val ^ (s32)out) + (val ^ 5);
            val = (val ^ (s32)out) + (val ^ 6);
            val = (val ^ (s32)out) + (val ^ 7);
            val = (val ^ (s32)out) + (val ^ 8);
            val = (val ^ (s32)out) + (val ^ 9);
            val = (val ^ (s32)out) + (val ^ 10);
            } while (0);
            width = val;
            width = width ^ 1;
            c = (u8)width;
            c = (u8)((c ^ (s32)out) + 1); c = (u8)((c ^ (s32)out) + 2); c = (u8)((c ^ (s32)out) + 3);
            t_w = width + 1;
            t_w = (t_w ^ (s32)out) + 1;
            t_ch = width + 2;
            a2v = width + 3;
            *out = (u8)(width ^ t_w ^ t_ch ^ c ^ a2v);
        }
    *out++ = 0;
    start = D_800fe288.f_D008;
    D_800fe288.f_D008 = (u8 *)(((u32)(out + 1) >> 1) << 1);
    return (s32)(out - start) - 7;
}
