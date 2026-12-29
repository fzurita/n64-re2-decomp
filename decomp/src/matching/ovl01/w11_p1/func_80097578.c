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
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr97578;

typedef struct {
    u8 pad0[0xF];
    u8 fF;
    u8 pad10[0x38];
    s16 f48;
    s16 f4A;
} S_bf98;

typedef struct {
    u8 pad0[0x200];
    s32 f200;
} S_df6b0;

extern void func_80043620(void);
extern s32 func_80043988(s32, Spr97578 *, s32, s32);
extern void func_8004786c(Spr97578 *, s32, s32, s32);
extern void func_800478b8(Spr97578 *, u32, u32);
extern u32 D_800c52dc;
extern S_df6b0 D_800df6b0;
extern S_bf98 D_8012bf98;
extern s32 D_8012f584;
extern PairU16 D_80131388[];

void func_80097578(s32 arg0) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Spr97578 *spr;
    s32 x, y;
    u32 sel;
    u32 i;

    if (base < alt) {
        base = alt;
    }
    x = D_8012bf98.f48;
    y = D_8012bf98.f4A;
    sel = D_8012bf98.fF;
    spr = (Spr97578 *)(base + 0x94C);
    func_80043620();
    if (arg0 != 0) {
        D_80131388[0].y = 0x4D;
        i = 9;
    } else {
        D_80131388[0].y = 0x38;
        i = 8;
    }
    do {
        i--;
        func_800478b8(spr++, (u16)(D_80131388[i].x + x), (u16)(D_80131388[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (i == sel) {
            func_8004786c(spr, 0x40, 0x40, 0x80);
        } else {
            func_8004786c(spr, 0x80, 0x80, 0x80);
        }
        func_800478b8(spr, (u16)(D_80131388[i].x + x), (u16)(D_80131388[i].y + y));
        spr->fC = &D_8012f584;
        spr->fA = 0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        D_800df6b0.f200 = func_80043988(D_800df6b0.f200, spr, 0, 0);
        a = D_800c52dc + 0x3C004;
        b = D_800c52dc + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x94C) {
            break;
        }
    } while (1);
}
