typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 w[8];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 pad0A[2];
    s8 f0C;
    u8 pad0D[7];
    u16 m[3][3];
    u8 pad26[2];
    s32 f28;
    s32 f2C;
    s32 f30;
    u16 f34;
    u16 f36;
    u16 f38;
    u8 pad3A[0x2A];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[2];
    u32 f6C;
    s32 f70;
    u8 pad74[0x50];
    s32 fC4;
    u8 padC8[4];
    s32 fCC;
    u8 padD0[0xC];
    u32 fDC;
    u8 padE0[0x40];
    MATRIX f120;
    MATRIX f140;
    MATRIX f160;
    u8 pad180[0x20];
    u8 f1A0;
    u8 f1A1;
    u8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0xC];
    MATRIX f1B8;
    SVECTOR f1D8;
    u8 pad1E0[6];
    s8 f1E6;
    u8 pad1E7[5];
    s8 f1EC;
    u8 pad1ED[3];
    s16 f1F0;
    u8 pad1F2[2];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1A];
    u16 f212;
    u8 pad214[4];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    s32 f22C;
    s32 f230;
    u8 pad234[0x24];
    s32 f258;
    u8 pad25C[2];
    u16 f25E;
    u8 pad260[8];
    s16 f268;
    u8 f26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    s16 f278;
    s16 f27A;
    u8 pad27C[4];
    s32 f280;
    s32 f284;
    u8 pad288[0x18];
    s32 f2A0;
    s32 f2A4;
    u8 pad2A8[0x58];
} Work33;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        Work33 *f284;
        u8 pad288[4];
        Work33 **f28C;
        u8 pad290[0x17E6];
        u8 f1A76;
    } s18000;
    u8 pad19A77[0x2C8];
    Work33 *f1D40[32];
} GameState;

extern s32 func_80082674(Work33 *, Work33 *, void *);
extern Work33 *func_80088eec(Work33 *, s32);
extern GameState D_800c76b0;
extern u16 D_800e9048[3][3];

Work33 *ovl33_80166a34(s32 arg0, Work33 *arg1) {
    GameState *g = &D_800c76b0;
    Work33 **slot;
    Work33 *p;
    Work33 *dst;
    s32 cnt;
    s32 i;
    s32 j;
    s32 res;

    slot = g->f1D40;
    cnt = 32;
    while ((*slot)->f00 & 1) {
        cnt--;
        slot++;
        if (cnt == 0) {
            break;
        }
    }
    if (slot >= g->s18000.f28C) {
        g->s18000.f28C = slot + 1;
    }
    p = g->s18000.f284;
    *slot = p;
    g->s18000.f1A76++;
    dst = p;
    dst->f258 = arg1->f258;
    dst->f218 = arg1->f218;
    dst->f1A4 = arg1->f1A4;
    dst->f220 = arg1->f220;
    dst->f21C = arg1->f21C;
    dst->f228 = arg1->f228;
    dst->f224 = arg1->f224;
    dst->f230 = arg1->f230;
    dst->f22C = arg1->f22C;
    dst->fC4 = arg1->fC4;
    dst->f6C = 0x808080;
    dst->fDC = 0x808080FF;
    dst->f26B = arg1->f26B;
    dst->f1A1 = arg1->f1A1;
    dst->f1A0 = arg1->f1A0;
    dst->fCC = dst->fC4 + 0x1C;
    dst->f08 = arg1->f08;
    dst->f1AA = arg1->f1AA;
    dst->f1A2 = arg1->f1A2;
    dst->f25E = arg1->f25E;
    dst->f2A0 = arg1->f2A0;
    dst->f2A4 = arg1->f2A4;
    dst->f09 = arg1->f09;
    dst->f120 = arg1->f120;
    dst->f140 = arg1->f140;
    dst->f160 = arg1->f160;
    dst->f1B8 = arg1->f1B8;
    dst->f1D8 = arg1->f1D8;
    dst->f70 = arg1->f70;
    dst->f34 = arg1->f34;
    dst->f36 = arg1->f36;
    dst->f38 = arg1->f38;
    dst->f212 = arg1->f212;
    dst->f26A = arg1->f26A;
    dst->f284 = arg1->f284;
    res = func_80082674(arg1, p, (u8 *)dst + 0x300);
    dst->f28 = arg1->f28;
    dst->f2C = arg1->f2C;
    dst->f30 = arg1->f30;
    dst->f64 = 0;
    dst->f66 = 0;
    dst->f68 = 0;
    {
        u16 *d = &dst->m[0][0];
        u16 *s;
        i = 2;
        s = &D_800e9048[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
    }
    dst->f00 = 1;
    dst->f0C = cnt;
    dst->f04 = 0;
    dst->f26C = 0;
    dst->f26F = 0;
    dst->f1F0 = 0;
    dst->f1E6 = 0;
    dst->f268 = 0;
    dst->f278 = 0;
    dst->f27A = 0x1000;
    dst->f270 = 0;
    dst->f272 = 0;
    dst->f274 = 0;
    dst->f276 = 0;
    dst->f1F4 = 0;
    dst->f1F6 = 0;
    dst->f1EC = g->s18000.f1A76 & 7;
    dst->f2A0 = 0;
    dst->f2A4 = 0;
    dst->f280 = 0;
    g->s18000.f284 = func_80088eec(dst, res);
    if (((u32)dst << 1) & 1U) {
        s32 a = dst->f258;
        s32 b = dst->f218;
        p = (Work33 *)dst->f1A4;
        dst->f258 = a + b;
        dst->f1A4 = (s32)p;
        dst->f218 = a - b;
    }
    return dst;
}
