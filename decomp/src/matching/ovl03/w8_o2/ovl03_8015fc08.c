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
    u8 pad00[0x18204];
    s32 f18204;
} GState;

typedef struct {
    u8 pad00[0x14];
    s16 f14;
    s16 f16;
    s32 f18;
    u8 pad1C[0x7A8];
    u8 f7C4[6];
    s16 f7CA;
    u8 pad7CC[0x20];
    u8 f7EC[6];
    s16 f7F2;
    u8 pad7F4[0x20];
    u8 f814[6];
    s16 f81A;
} Ovl03Dat;

extern s32 func_80043988(s32, void *, s32, s32);
extern GState D_800c76b0;
extern Ovl03Dat ovl03_D_80160c1c;

void ovl03_8015fc08(void) {
    s16 y;

    if (ovl03_D_80160c1c.f14 != 0) {
        ovl03_D_80160c1c.f14 -= 2;
    }
    if (ovl03_D_80160c1c.f18 >= 0) {
        ovl03_D_80160c1c.f18--;
        ovl03_D_80160c1c.f16 = ((ovl03_D_80160c1c.f18 * 46) * ovl03_D_80160c1c.f18) / 484 - 46;
    }
    y = ovl03_D_80160c1c.f16 + 76;
    ovl03_D_80160c1c.f7CA = y;
    ovl03_D_80160c1c.f7F2 = y;
    ovl03_D_80160c1c.f81A = y;
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, ovl03_D_80160c1c.f7C4, 0, 0);
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, ovl03_D_80160c1c.f7EC, 0, 0);
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, ovl03_D_80160c1c.f814, 0, 0);
}
