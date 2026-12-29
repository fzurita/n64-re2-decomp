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

extern void ovl35_80162564();
extern s16 ovl35_D_801666c4[];

void ovl35_80162454(void *arg0) {
    s32 s1;
    s32 s2;

    s2 = *(u8 *)((s8 *)arg0 + 0x2BE);
    s1 = s2 << 2;
    if (*(u8 *)((s8 *)arg0 + 7) == 0) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x14;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = ovl35_D_801666c4[s1 + 2];
        *(u16 *)((s8 *)arg0 + 0x2DA) = *(u16 *)((s8 *)arg0 + 0x2A);
        *(u16 *)((s8 *)arg0 + 0x2DC) = *(u16 *)((s8 *)arg0 + 0x32);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000700;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        ovl35_80162564(arg0);
    }
    *(s16 *)((s8 *)arg0 + 0x1E2) -= 0x14;
    *(s32 *)((s8 *)arg0 + 0x2C) += (*(s16 *)((s8 *)arg0 + 0x1E2) >> 4) - 0x36;
    if (*(s16 *)((s8 *)arg0 + 0x1E2) < ovl35_D_801666c4[s1 + 1]) {
        s16 spd = ovl35_D_801666c4[s2 * 4];
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000700;
        *(s16 *)((s8 *)arg0 + 0x1E0) = spd;
    }
}
