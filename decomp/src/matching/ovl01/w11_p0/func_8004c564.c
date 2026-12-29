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
    s16 f08;
    s16 f0A;
    void *f0C;
    s16 f10;
    s16 f12;
} Sprt20;

typedef struct {
    Sprt20 arr[1536];
    u8 pad7800[0x5004];
    Sprt20 *ptr;
} GlobalFE288;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xD008];
    s32 fD008;
} Arg2C564;

extern s32 func_80043868(s32, Sprt20 *, Sprt20 *);
extern s16 func_800844cc(s32);
extern GlobalC76B0 D_800c76b0;
extern GlobalFE288 D_800fe288;
extern s32 D_8010b2bc;

u32 func_8004c564(u8 *arg0, u32 arg1, Arg2C564 *arg2) {
    Sprt20 *p;
    Sprt20 *end;
    s32 t;
    s16 clut;
    u8 *s;

    p = D_800fe288.ptr;
    end = &D_800fe288.arr[1536];
    if (p == end) {
        return arg2->fD008;
    }
    t = func_800844cc(*(s16 *)arg0);
    {
        u32 hi = ((u32)t >> 8) & 1;
        u32 lo = (u32)(t & 0xF0) >> 3;
        clut = (lo + hi) << 6;
    }
    s = arg0 + 2;
    do {
        if (*s != ' ') {
            s32 ch;
            p->f00 = 0x80808000;
            *((u8 *)p + 3) = 0;
            p->f04 = (arg1 << 16) | (arg1 >> 16);
            ch = *s - ' ';
            p->f08 = func_800844cc(((ch & 0x1F) * 8) | ((ch & 0xE0) << 6));
            if (*((u8 *)p + 9) == 0x10) {
                p->f12 = 11;
            } else {
                p->f12 = 8;
            }
            p->f10 = 8;
            p->f0A = clut;
            p->f0C = &D_8010b2bc;
            p++;
            if (p == end) {
                break;
            }
        }
        s++;
        arg1 += 8;
    } while (*s != 0);
    if (D_800fe288.ptr != p) {
        D_800c76b0.f18204 = func_80043868(D_800c76b0.f18204, D_800fe288.ptr, p);
    }
    D_800fe288.ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}
