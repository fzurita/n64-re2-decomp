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
} S96d90Pair;

typedef struct {
    u8 pad[0x204];
    s32 f204;
} S96d90Df6b0;

typedef struct {
    u8 pad[0x38];
    s16 f38;
    s16 f3a;
} S96d90Bf98;

extern s32 func_80043988(s32, u32, s32, s32);
extern void func_800478b8(u32, u32, u32);
extern u32 D_800c52dc;
extern S96d90Df6b0 D_800df6b0;
extern S96d90Bf98 D_8012bf98;
extern S96d90Pair D_80131258[17];

void func_80096d90(void) {
    u32 b;
    u32 a;
    u32 base;
    s32 i;
    s16 ox, oy;

    a = D_800c52dc + 0x3C004;
    b = D_800c52dc + 0x3BB64;
    if (b < a) {
        b = a;
    }
    base = b + 0x758;
    i = 17;
    ox = D_8012bf98.f38;
    oy = D_8012bf98.f3a;
    do {
        i--;
        func_800478b8(base, (D_80131258[i].x + ox) & 0xFFFF, (D_80131258[i].y + oy) & 0xFFFF);
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, base, 0, 0);
        base += 0x14;
    } while (i != 0);
}
