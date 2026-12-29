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
    u8 id;
    u8 qty;
    u8 f02;
    u8 pad;
} Slot;

typedef struct {
    u8 pad0[0x18539];
    u8 f18539;
    u8 pad1853A[0x19A3C - 0x1853A];
    u32 f19A3C;
    u8 pad19A40[0x19A4A - 0x19A40];
    u8 f19A4A;
    u8 pad19A4B[0x19A5C - 0x19A4B];
    s32 f19A5C;
    u8 pad19A60[0x19A88 - 0x19A60];
    u8 f19A88;
    u8 pad19A89[0x19AA8 - 0x19A89];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19AE6 - 0x19AB4];
    s16 f19AE6;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 f19C72;
    u8 pad19C74[0x19D34 - 0x19C74];
    s16 f19D34;
    u8 f19D36;
    u8 pad19D37[0x21480 - 0x19D37];
    s32 f21480;
    s32 f21484;
    u8 f21488;
    u8 f21489;
    u8 f2148A;
    u8 f2148B;
    u8 f2148C;
    u8 f2148D;
    u8 f2148E;
    u8 f2148F;
    s16 f21490;
    u16 f21492;
    s32 f21494;
    u8 pad21498[2];
    s16 f2149A;
    u16 f2149C;
    s16 f2149E;
    u16 f214A0;
    u8 pad214A2[6];
    s32 f214A8;
    u8 pad214AC[0x215F8 - 0x214AC];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
    u8 pad215FE[6];
    s16 f21604;
    u8 pad21606[0x21808 - 0x21606];
    s32 f21808;
    s32 f2180C;
    u8 pad21810[0x21844 - 0x21810];
    Slot inv[16];
    u8 pad21884[0x2195E - 0x21884];
    u8 f2195E;
    u8 f2195F;
    s16 f21960;
    u8 f21962;
} GameState;

typedef struct {
    u8 pad0[0x1C];
    u16 f1C;
    u8 pad1E[2];
    u16 f20;
    u8 pad22[0x388 - 0x22];
    s32 f388;
    s32 f38C;
    u8 pad390[0x4DE - 0x390];
    u8 f4DE;
} Ovl07Dat;

extern s32 func_80007000(void);
extern void func_80083758(void *, s32);
extern s32 func_800837ac(void *, s32);
extern void func_8008b2e4(void);
extern void func_8008b548(void);
extern void ovl07_80171000(void);

extern GameState D_800c76b0;
extern u8 D_800e923e;
extern s32 D_800f9e30;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern u8 ovl07_D_80160c18;
extern u16 ovl07_D_80171df4;
extern Ovl07Dat ovl07_D_80171e80;
extern s32 ovl07_D_80171ea8;

static inline s32 rand_1_15(void) {
    s32 r;
    f32 f, a, frac;

    D_800f9e30 = D_800f9e30 * 0x41C64E6D + 0x3039;
    r = (D_800f9e30 >> 16) & 0x7FFF;
    f = (f32)((((f64)(r % 32767) / 32767.0) * 14.0) + 1.0);
    a = f < 0.0f ? -f : f;
    frac = a;
    frac = frac - (f32)(s32)frac;
    if ((f64)frac > 0.5) {
        if ((f64)f > 0.0) {
            f = (f32)((f64)f + (1.0 - (f64)frac));
        } else {
            f = f - frac;
        }
    } else {
        if ((f64)f >= 0.0) {
            f = f - frac;
        } else {
            f = (f32)((f64)f - (1.0 - (f64)frac));
        }
    }
    return (s32)f;
}

void ovl07_801708a4(void) {
    u8 tab[5] = { 15, 16, 15, 16, 17 };
    GameState *g = &D_800c76b0;
    s32 idx;

    if (g->f19A3C & 8) {
        g->f19A4A = 4;
    } else if (g->f19A5C & 0x40000000) {
        g->f19A4A = 1;
        if (g->f19A5C < 0) {
            g->f19A4A = 3;
        }
    } else {
        g->f19A4A = 0;
        if (g->f19A5C < 0) {
            g->f19A4A = 2;
        }
    }

    if (g->f21962 & 0xF0) {
        u8 prev;
        s32 val;

        D_800f9e30 = func_80007000();
        prev = g->f21962 >> 4;
        val = rand_1_15();
        while (1) {
            if (prev != (u8)val) {
                break;
            }
            val = rand_1_15();
        }
        g->f21962 = (g->f21962 & 0xF) | (val << 4);
    }

    ovl07_80171000();

    if (D_800c76b0.f19A3C & 8) {
        g->f215F8 = 2;
        g->f215FA = 4;
        g->f215FC = 3;
        g->f19AA8 = -0x1CFF;
        g->f19AB0 = -0x5FAC;
        g->f19AAC = 0;
        g->f19AE6 = 0x800;
        if (D_800c76b0.f19A3C & 1) {
            g->f19A88 = 0xD;
            g->f2148A = 0xD;
            g->f21604 = 0x190;
            g->f2149A = 0x190;
            g->f19C72 = 0x190;
            g->f21960 = 0x190;
        } else {
            g->f19A88 = 0xC;
            g->f2148A = 0xC;
            g->f21604 = 0xC8;
            g->f2149A = 0xC8;
            g->f19C72 = 0xC8;
            g->f21960 = 0xC8;
        }
    } else {
        if (D_800c76b0.f19A5C & 0x40000000) {
            g->f215FA = 4;
            g->f215F8 = 0;
            g->f215FC = 0;
            g->f19AA8 = -0x4600;
            g->f19AB0 = -0x54DA;
            g->f19AAC = 0;
            g->f19AE6 = 0x190;
        } else {
            g->f215F8 = 0;
            g->f215FA = 0;
            g->f215FC = 0;
            g->f19AA8 = 0x4972;
            g->f19AB0 = -0xC5C;
            g->f19AAC = 0;
            g->f19AE6 = 0x800;
        }
        g->f19A88 = 0;
        g->f2148A = 0;
        if (D_800c76b0.f19A5C < 0) {
            g->f19A88 = 1;
            g->f2148A = 1;
        }
        g->f21604 = 0xC8;
        g->f2149A = 0xC8;
        g->f19C72 = 0xC8;
        g->f21960 = 0xC8;
        g->f2195F = 0;
    }

    ovl07_D_80160c18 = 1;
    func_8008b2e4();
    func_8008b548();
    ovl07_D_80160c18 = 0;

    g->f21480 = 0;
    g->f21488 = 8;
    g->f21489 = g->f18539;
    g->f2148B = tab[D_800c76b0.f19A4A];
    g->f2148C = D_80119e73;
    g->f2148D = D_80119e74;
    g->f2148E = D_800e923e;
    g->f2148F = 0;
    g->f19D36 = 0;
    g->f21490 = 0;
    g->f19D34 = 0;
    g->f21492 = ovl07_D_80171e80.f20;
    {
        s32 mask = g->f19A5C & 0xC4000000;
        g->f21494 = mask;
        g->f19A5C = mask;
    }

    if (D_800c76b0.f19A3C & 8) {
        func_80083758(&g->f19A5C, 6);
        func_80083758(&g->f21494, 6);
    }
    if (D_800c76b0.f19A3C & 1) {
        func_80083758(&g->f19A5C, 6);
        func_80083758(&g->f21494, 6);
    }

    g->f2149E = 0;
    g->f214A0 = 0xFFFF;

    if (!(D_800c76b0.f19A3C & 8)) {
        g->f2149C = ovl07_D_80171e80.f1C;
        if (D_800c76b0.f19A5C & 0x40000000) {
            g->f21484 = 0;
            g->f2195E = ovl07_D_80171e80.f4DE;
            g->f21808 = ovl07_D_80171e80.f388;
            g->f2180C = ovl07_D_80171e80.f38C;
        } else {
            g->f21484 = 0;
            g->f2195E = ovl07_D_80171e80.f4DE + 1;
            if (func_800837ac(&ovl07_D_80171e80.f388, 0x14) != 0) {
                func_80083758(&g->f21808, 0x14);
            }
            if (func_800837ac(&ovl07_D_80171e80.f388, 0x13) != 0) {
                func_80083758(&g->f21808, 0x13);
            }
        }
        idx = 2;
        g->f214A8 = ovl07_D_80171ea8 & 1;
        if (ovl07_D_80171df4 & 0x10) {
            g->inv[idx].id = 0xF;
            g->inv[idx].qty = 0xFF;
            g->inv[idx].f02 = 1;
            idx++;
        }
        if (ovl07_D_80171df4 & 0x20) {
            g->inv[idx].id = 0x11;
            g->inv[idx].qty = 0xFF;
            g->inv[idx].f02 = 1;
            idx++;
        }
        if (ovl07_D_80171df4 & 0x40) {
            func_80083758(&g->f214A8, 0x12);
            g->inv[idx].id = 0x12;
            g->inv[idx].qty = 1;
            g->inv[idx].f02 = 1;
        }
    }
}
