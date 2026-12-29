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

typedef struct { u8 pad[0x18204]; s32 f18204; } S_c76b0;
typedef struct { u8 pad[0x204]; s32 f204; } S_df6b0;
typedef struct { u8 pad0[0x1C]; s8 r; s8 g; s8 b; u8 pad1F[7]; s16 f26; } PolyItem;
typedef struct { u8 pad0[0x6E0]; PolyItem items[5]; s32 *f7A8; } S_160c1c;
extern s32 func_80043988();
extern s32 func_80047b04();
extern S_c76b0 D_800c76b0;
extern S_df6b0 D_800df6b0;
extern S_160c1c ovl03_D_80160c1c;
extern s32 ovl03_D_80161480;
void ovl03_8015f9e4(s32 arg0, s32 arg1, s32 arg2) {
    u32 i;
    s32 *p1480;
    S_df6b0 *df;
    s8 *base;
    s8 *s0;
    s32 off;

    i = 0;
    p1480 = &ovl03_D_80161480;
    df = &D_800df6b0;
    base = (s8 *)&ovl03_D_80160c1c;
    s0 = &ovl03_D_80160c1c.items[0].r;
    off = 0x6E0;
    do {
        s8 *v0 = (s8 *)((u32)off + (u32)base);
        *(s32 **)(v0 + 0x28) = p1480;
        *(s16 *)(v0 + 0x26) = 0;
        *(s8 *)(v0 + 0x1E) = arg0;
        *(s8 *)(v0 + 0x1D) = arg0;
        *(s8 *)(v0 + 0x1C) = arg0;
        if (arg2 != 0) {
            func_80047b04(s0, 0);
        } else {
            func_80047b04(s0, 1);
        }
        off += 0x28;
        df->f204 = func_80043988(df->f204, s0, 0, 0);
        s0 += 0x28;
        i += 1;
    } while (i < 4U);
    ovl03_D_80160c1c.f7A8 = &ovl03_D_80161480;
    ovl03_D_80160c1c.items[4].f26 = 0x200;
    ovl03_D_80160c1c.items[4].b = arg1;
    ovl03_D_80160c1c.items[4].g = arg1;
    ovl03_D_80160c1c.items[4].r = arg1;
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, &ovl03_D_80160c1c.items[4].r, 0, 0);
}
