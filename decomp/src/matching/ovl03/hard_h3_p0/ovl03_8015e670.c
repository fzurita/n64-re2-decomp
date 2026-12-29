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
    u8 pad0C[1];
    u8 f0D;
    u8 pad0E[0x0E];
    Sprite sprites[52][2];
} Menu0C1C;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} OtStruct;

extern s32 func_80043988(s32, Sprite *, s32, s32);
extern OtStruct D_800df6b0;
extern Menu0C1C ovl03_D_80160c1c;
extern Sprite ovl03_D_80160c38[52][2];

void ovl03_8015e670(s32 arg0) {
    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + 0xD) * 2 + j) * sizeof(Sprite) * 2;
            Sprite *p;
            u8 col;
            do { p = (Sprite *)((u8 *)&ovl03_D_80160c1c.sprites[0][0] + off); } while (0);
            col = ovl03_D_80160c1c.f0B;
            j++;
            p->b = col;
            p->g = col;
            p->r = col;
            if (((u32)j << 1) & 1U) { p->r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (ovl03_D_80160c1c.f0D == 1) {
                ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.sprites[0x1C][D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0;
                }
                sel = 1;
            } else {
                ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.sprites[0x1A][D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0;
                }
                sel = 0;
            }
            ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
        } else {
            ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0x100;
            ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x1E][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        Sprite *p;
        OtStruct *g;
        u32 k;
        u8 val;
        do { p = &ovl03_D_80160c1c.sprites[0x1A + sel * 2][0]; } while (0);
        i = 0;
        g = &D_800df6b0;
        do { val = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07; k = 26; } while (0);
        p->b = val;
        p->g = val;
        p->r = val;
        if (((u32)arg0 << 1) & 1U) { p->r = arg0; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = func_80043988(g->f204, &ovl03_D_80160c38[k + j][0], 0, 0);
                j++;
            } while (0);
        }
        i++;
        do { do { k += 2; } while (0); } while (0);
        if (i < 3) {
            goto loop3;
        }
    }
}
