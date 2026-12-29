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
    u8 pad[0x14];
} Sprt20;

typedef struct {
    u16 x;
    u16 y;
} Coord4;

typedef struct {
    u8 pad0[0xD];
    u8 f0D;
    u8 pad0E[0x14];
    s8 f22;
    s8 f23;
    u8 pad24[6];
    u8 f2A;
    u8 f2B;
    u8 pad2C[8];
    s16 f34;
    s16 f36;
} Global12BF98;

typedef struct {
    u8 pad0[0x208];
    s32 f208;
} GlobalDF6B0;

extern void func_80043620(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern void func_8004786c(void *, s32, s32, s32);
extern void func_800478b8(void *, s32, s32);
extern u32 D_800c52dc;
extern GlobalDF6B0 D_800df6b0;
extern Global12BF98 D_8012bf98;
extern Coord4 D_80131138[];

void func_800965e4(s32 arg0) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Global12BF98 *bf;
    Sprt20 *p;
    s32 i;
    s32 y, x;
    u32 d;
    u32 lo;

    if (base < alt) {
        base = alt;
    }
    p = (Sprt20 *)(base + 0xA3C);
    i = 2;
    bf = &D_8012bf98;
    arg0 *= 3;
    x = bf->f34 + bf->f22;
    y = bf->f36 + bf->f23;
    if (bf->f2B != 0) {
        if (bf->f2A < 70) {
            bf->f2B = 0;
        }
        bf->f2A -= 3;
    } else {
        if (bf->f2A >= 125) {
            bf->f2B = 1;
        }
        bf->f2A += 3;
    }
    d = bf->f0D;
    lo = d & 1;
    if (d == 10) {
        x += 40;
        y -= 38;
    } else {
        x += lo * 40;
        y += (d >> 1) * 30;
    }
    if (((u32)p << 1) & 1U) {
        bf->f34 = 1;
        bf->f36 = 2;
        bf->f22 = 3;
        bf->f23 = 4;
    }
    do {
        Coord4 *c;
        i--;
        c = &D_80131138[i + arg0];
        func_800478b8(p, (c->x + x) & 0xFFFF, (c->y + y) & 0xFFFF);
        func_8004786c(p, bf->f2A, bf->f2A, bf->f2A);
        func_80043620();
        D_800df6b0.f208 = func_80043988(D_800df6b0.f208, p, 0, 0);
        p++;
    } while (i != 0);
}
