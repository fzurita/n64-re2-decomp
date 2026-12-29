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

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    s16 f0A;
    void *f0C;
    u32 f10;
} Sprt20;

typedef struct {
    Sprt20 arr[256];
    u8 pad1400[0xB400];
    Sprt20 *ptr;
} GlobalFE288;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xD008];
    s32 fD008;
} Arg2C70C;

extern s32 func_80043868(s32, Sprt20 *, Sprt20 *);
extern s16 func_800844cc(s32);
extern GlobalC76B0 D_800c76b0;
extern s8 D_800f9ec0[];
extern GlobalFE288 D_800fe288;
extern s32 D_8010b2bc;

u32 func_8004c70c(u8 *arg0, u32 arg1, Arg2C70C *arg2) {
    Sprt20 *p;
    Sprt20 *end;
    s32 t;
    s32 prop;
    s16 clut;
    u8 *s;

    p = D_800fe288.ptr;
    end = &D_800fe288.arr[256];
    if (p == end) {
        return arg2->fD008;
    }
    t = func_800844cc(*(s16 *)arg0);
    s = arg0 + 2;
    {
        u32 hi;
        do { hi = ((u32)t >> 8) & 1; } while (0);
        prop = t & 0x4000;
        clut = ((((u32)t & 0xF0) >> 3) + hi) << 6;
    }
    do {
        s32 adv = 14;
        if (*s != ' ') {
            if (prop != 0) {
                u32 idx = *s - 36;
                if (idx < 87) {
                    s8 b0, b1;
                    idx <<= 1;
                    b0 = D_800f9ec0[idx];
                    b1 = D_800f9ec0[idx + 1];
                    arg1 -= b0;
                    adv = b1 + b0;
                }
            }
            p->f00 = 0x80808000;
            *((u8 *)p + 3) = 0;
            p->f04 = (arg1 << 16) | (arg1 >> 16);
            p->f08 = (u8)(*s % 18U) * 14;
            p->f09 = (u8)(*s / 18U) * 14;
            p->f0A = clut;
            p->f10 = 0x000E000E;
            p->f0C = &D_8010b2bc;
            p++;
            if (p == end) {
                break;
            }
        } else {
            if (prop != 0) {
                arg1 -= D_800f9ec0[0];
                adv = D_800f9ec0[1] + D_800f9ec0[0];
            }
        }
        s++;
        arg1 += adv;
    } while (*s != 0);
    if (D_800fe288.ptr != p) {
        D_800c76b0.f18204 = func_80043868(D_800c76b0.f18204, D_800fe288.ptr, p);
    }
    D_800fe288.ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}
