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
    u8 r, g, b, code;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    s16 clut;
    void *f0C;
    u16 f10;
    u16 f12;
} Sprite;

typedef struct {
    u8 pad00[0x07];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sprite sprites[52][2];
} Menu0C1C;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} OtStruct;

typedef struct {
    u8 pad00[0x18204];
    s32 f18204;
    u8 pad18208[0x975A];
    u8 f21962;
} GState;

extern s32 func_80043988(s32, Sprite *, s32, s32);
extern GState D_800c76b0;
extern OtStruct D_800df6b0;
extern Sprite ovl03_D_8016048c;
extern u16 ovl03_D_80160c14[4];
extern Menu0C1C ovl03_D_80160c1c;

void ovl03_8015f298(s32 arg0) {
    Sprite sp = ovl03_D_8016048c;
    u32 i, j;
    s32 sel;
    OtStruct *ot;
    Sprite *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &ovl03_D_80160c1c.sprites[ovl03_D_80160c14[i] + j][0];
            c = ovl03_D_80160c1c.f0B;
            p->b = c;
            p->g = c;
            p->r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (arg0 == 0) {
            ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x12][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x12 + j][D_800df6b0.f538].clut = 0x100;
            }
        } else {
            ovl03_D_80160c1c.sprites[0x12 + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x1E][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            }
            sel = 1;
        }
    }
    i = 0;
    {
        u8 c;
        u16 *base = ovl03_D_80160c14;
        u16 *tp = &base[sel];
        ot = &D_800df6b0;
        p = &ovl03_D_80160c1c.sprites[*tp][0];
        c = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        p->b = c;
        p->g = c;
        p->r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->f204 = func_80043988(ot->f204, &ovl03_D_80160c1c.sprites[ovl03_D_80160c14[i] + j][0], 0, 0);
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (D_800c76b0.f21962 & 3) << 5;
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, &sp, 0, 0);
    if (((u32)i << 1) & 1U) { ot->f204 = 0; }
}
