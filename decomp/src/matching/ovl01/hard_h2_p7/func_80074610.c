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
    u16 f0;
    u16 f2;
    u16 f4;
} S_arg0;

typedef struct {
    u8 pad0[0x10];
    u16 f10;
    u8 f12;
} S_184B0;

typedef struct {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
} S_18294;

typedef struct {
    u32 f0;
    u8 pad4[0x364];
} S_en;

typedef struct {
    u8 pad0[0x18294];
    S_18294 *f18294;
    u8 pad18298[0x218];
    S_184B0 *f184B0[32];
    s32 f18530;
    u8 pad18534[0x1528];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x28B];
    u8 f19CEF;
    u8 pad19CF0[0x558];
    S_en f1A248[1];
    u8 pad1A5B0[0x69BD];
    s8 f20F6D;
    u8 pad20F6E[0x306];
    void *f21274;
    u8 pad21278[0x380];
    s16 f215F8;
    u8 pad215FA[0x9E];
    u32 f21698[8];
    u32 f216B8[8];
    u8 pad216D8[0x138];
    u32 f21810;
    u8 pad21814[0x2C];
    u8 f21840;
} S_800c76b0;

typedef struct {
    u32 f0;
} S_801317c4;

extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80074860(void);
extern void func_80077adc(s32, s32);
extern s32 func_800837ac(void *, u16);
extern void func_80083c14(u16);
extern s32 func_8008c51c(s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_801152cc;
extern S_801317c4 D_801317c4;

s32 func_80074610(S_arg0 *arg0) {
    S_800c76b0 *g = &D_800c76b0;

    if (g->f21274 == NULL && g->f19CEF == 0 && !(g->f19A5C & 0x8040)) {
        if (((u32)arg0 << 1) & 1U) { s32 t0 = arg0->f0; s32 t1 = arg0->f2; D_801152cc = t0 + t1; }
        if (func_800837ac((g->f215F8 >= 4) ? g->f216B8 : g->f21698, g->f184B0[arg0->f2]->f10) == 0) {
            if (func_800837ac(&g->f21810, arg0->f0) == 0) {
                if (func_8008c51c(0x1F) >= 0 || g->f21840 == 0x30) {
                    g->f18530 = D_801152cc;
                    g->f20F6D = 1;
                    g->f21274 = &func_80074860;
                } else {
                    func_8004ac04(0, 0x100, 2, 0xFF000000);
                }
            } else {
                g->f18530 = D_801152cc;
                func_80077adc(0x02280000, 0);
                g->f1A248[g->f184B0[arg0->f2]->f12].f0 |= 0x11;
                func_80083c14(arg0->f4);
                D_801317c4.f0 = D_800c76b0.f19A60;
                D_800c76b0.f19A60 |= 0xFF000000;
                D_800c76b0.f19A5C |= 0x40;
                g->f18294->f4 = -0x7FBC;
                g->f18294->f8 = -0x7FBC;
                g->f18294->fC = -0x7F58;
                g->f18294->f10 = -0x7F58;
                g->f18294->f6 = -0x7FBC;
                g->f18294->fA = -0x7F58;
                g->f18294->fE = -0x7F58;
                g->f18294->f12 = -0x7FBC;
                g->f20F6D = 0x23;
                g->f21274 = &func_80074860;
            }
        } else {
            func_8004ac04(0, 0x100, 4, 0xFF000000);
        }
    }
    return 0;
}
