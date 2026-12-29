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
} Spr97174;

typedef struct {
    u8 pad0;
    u8 f1;
    u8 pad2[0xC];
    u8 fE;
    u8 padF;
    u8 f10;
    u8 pad11[0x33];
    s16 f44;
    s16 f46;
} S_bf98;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
} S_df6b0;

extern s32 func_80043988(s32, Spr97174 *, s32, s32);
extern void func_8004786c(Spr97174 *, s32, s32, s32);
extern void func_800478b8(Spr97174 *, u32, u32);
extern u32 D_800c52dc;
extern S_df6b0 D_800df6b0;
extern S_bf98 D_8012bf98;
extern s32 D_8012f584;
extern PairU16 D_80131344[];

void func_80097174(void) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Spr97174 *spr;
    u32 i;
    s32 x, y;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr97174 *)(base + 0x8AC);
    i = 8;
    x = D_8012bf98.f44;
    y = D_8012bf98.f46;
    do {
        i--;
        func_800478b8(spr++, (u16)(D_80131344[i].x + x), (u16)(D_80131344[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (D_8012bf98.f10 == 0 && D_8012bf98.fE == i) {
            if (D_8012bf98.f1 >= 3) {
                func_8004786c(spr, 0x80, 0x40, 0x40);
            } else {
                func_8004786c(spr, 0x80, 0x80, 0x80);
            }
        } else {
            func_8004786c(spr, 0x28, 0x28, 0x28);
        }
        func_800478b8(spr, (u16)(D_80131344[i].x + x), (u16)(D_80131344[i].y + y));
        spr->fC = &D_8012f584;
        spr->fA = 0xC0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, spr, 0, 0);
        a = D_800c52dc + 0x3C004;
        b = D_800c52dc + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x8AC) {
            break;
        }
    } while (1);
}
