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
    u8 pad00[0x0A];
    s16 clut;
    u8 pad0C[0x08];
} Sub20;

typedef union {
    struct {
        u8 r, g, b, code;
        u8 pad04[0x24];
    } c;
    Sub20 sub[2];
} Poly28;

typedef struct {
    u8 pad00[0x07];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Poly28 polys[0x26];
} Menu0C1C;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
    u8 f539;
} OtStruct;

extern s32 func_80043988(s32, Poly28 *, s32, s32);
extern OtStruct D_800df6b0;
extern Menu0C1C ovl03_D_80160c1c;

void ovl03_8015f550(s32 arg0) {
    u32 i, j;
    s32 sel;
    Poly28 *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &ovl03_D_80160c1c.polys[i * 2 + (0x20 + j)];
            c = ovl03_D_80160c1c.f0B;
            p->c.b = c;
            p->c.g = c;
            p->c.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (D_800df6b0.f539 != 0) {
                ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.polys[0x22].sub[D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    ovl03_D_80160c1c.polys[0x20].sub[D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0;
                }
                ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0x100;
                sel = 0;
            }
            ovl03_D_80160c1c.polys[0x24 + j].sub[D_800df6b0.f538].clut = 0x100;
        } else {
            ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0x100;
            ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.polys[0x24].sub[D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.polys[0x24 + j].sub[D_800df6b0.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        OtStruct *ot;
        u32 k;
        p = &ovl03_D_80160c1c.polys[0x20 + sel * 2];
        i = 0;
        ot = &D_800df6b0;
        c = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        k = 0x20;
        p->c.b = c;
        p->c.g = c;
        p->c.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->f204 = func_80043988(ot->f204, &ovl03_D_80160c1c.polys[k + j], 0, 0);
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if (((u32)ot << 1) & 1U) {
            s32 t = (s32)ovl03_D_80160c1c.f0B;
            t = (t ^ 1) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 2) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 3) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 4) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 5) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 6) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 7) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 8) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 9) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 10) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 11) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 12) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 13) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 14) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 15) + (s32)ovl03_D_80160c1c.f07;
            ot->f204 = t;
        }
    }
}
