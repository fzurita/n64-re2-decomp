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
    u16 x;
    u16 y;
} PairU16;

typedef struct {
    u8 raw[0x14];
} Spr14;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[9];
    u8 fC;
    u8 padD[0x11];
    s8 f1E;
    s8 f1F;
    u8 pad20[8];
    u8 f28;
    u8 f29;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
} S_bf98;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
} S_df6b0;

extern void func_80043620(void);
extern s32 func_80043988(s32, Spr14 *, s32, s32);
extern void func_8004786c(Spr14 *, s32, s32, s32);
extern void func_800478b8(Spr14 *, u32, u32);
extern u32 D_800c52dc;
extern S_df6b0 D_800df6b0;
extern S_bf98 D_8012bf98;
extern PairU16 D_80131108[];

void func_800962fc(s32 arg0) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Spr14 *spr;
    S_bf98 *bf;
    s32 i;
    s32 x, y;
    u32 c, b;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr14 *)(base + 0xA00);
    i = 3;
    bf = &D_8012bf98;
    arg0 *= 3;
    x = bf->f34 + bf->f1E;
    y = bf->f36 + bf->f1F;
    if (bf->f2 != 0) {
        bf->f28 = 0x3C;
    } else if (bf->f29 != 0) {
        if (bf->f28 < 50) {
            bf->f29 = 0;
        }
        bf->f28 -= 3;
    } else {
        if (bf->f28 >= 121) {
            bf->f29 = 1;
        }
        bf->f28 += 3;
    }
    c = bf->fC;
    b = c & 1;
    if (c == 10) {
        x += 40;
        y -= 38;
    } else {
        x += b * 40;
        y += (c >> 1) * 30;
    }
    do {
        PairU16 *p;
        i--;
        p = &D_80131108[i + arg0];
        func_800478b8(spr, (u16)(p->x + x), (u16)(p->y + y));
        func_8004786c(spr, bf->f28, bf->f28, bf->f28);
        func_80043620();
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, spr, 0, 0);
        spr++;
    } while (i != 0);
}
