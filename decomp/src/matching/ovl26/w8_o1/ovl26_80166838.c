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

typedef struct { u8 pad0[0x1A5C]; s32 f1A5C; u8 pad1[0x1D3C - 0x1A60]; s32 *f1D3C; } S_df6b0;
extern s32 ovl26_801666c8();
extern S_df6b0 D_800df6b0;
extern s32 D_800e1130;
extern u16 ovl26_D_801671d0[];
s32 ovl26_80166838(s32 arg0) {
    u16 *p0;
    u32 i;
    p0 = ovl26_D_801671d0;
    for (i = 0; i < 4; i++) {
        if (ovl26_801666c8(arg0, &D_800e1130, *p0, *(s16 *)(p0 + 1)) != 0) {
            return 1;
        }
        if ((D_800df6b0.f1A5C & 0x10000000) && (ovl26_801666c8(arg0, D_800df6b0.f1D3C, *p0, *(s16 *)(p0 + 1)) != 0)) {
            return 1;
        }
        p0 += 2;
    }
    return 0;
}
