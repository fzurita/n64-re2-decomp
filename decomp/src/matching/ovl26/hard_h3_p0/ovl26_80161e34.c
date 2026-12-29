typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
} Table8;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x310];
        void *f310;
        u8 pad314[0x28];
        void *f33C;
        u8 pad340[0xD0];
        void *f410;
        u8 pad414[0x28];
        void *f43C;
        u8 pad440[0x15FC];
        u32 f1A3C;
    } s18000;
} GameState;

extern u8 *func_80031ff0();
extern u32 func_80033604(void);
extern s32 func_800339dc();
extern s32 func_80036ed8();
extern s32 func_800837ac();
extern s32 func_80089d54();
extern s32 ovl26_80165e28();
extern s32 ovl26_8016624c();
extern GameState D_800c76b0;
extern u8 D_800e8ce0;
extern u16 ovl26_D_80167190[];
extern u16 ovl26_D_801671b0[];
extern Table8 ovl26_D_801671e0[];
extern u8 ovl26_D_80167220[][4];
extern u8 ovl26_D_80167260[];

typedef struct {
    u8 pad0[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
} Part26;

typedef struct {
    u32 f00;
    s32 f04;
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u16 pad1F0;
    u16 f1F2;
    u8 pad1F4[0x40];
    u8 *f234;
    u8 pad238[0x18];
    u8 *f250;
    u8 pad254[8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    s16 pad266;
    s16 f268;
    s16 pad26A;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    u8 pad270[0x14];
    s32 f284;
    s16 pad288;
    s16 f28A;
    u8 pad28C[0x28];
    s32 f2B4[12];
} Work26;

void ovl26_80161e34(Work26 *arg0, s32 arg1, s32 arg2) {
    u8 *s4 = (u8 *)arg0 + 0x2B4;
    u8 i;
    s32 pen;
    Part26 *p;
    u8 *tbl;
    s32 rnd;

    {
        u32 b = ovl26_D_80167260[arg0->f1AA & 0xF];
        arg0->f26C = 0;
        arg0->f268 = 0;
        arg0->f264 = 0;
        arg0->f04 = (b << 16) + 0x01000000;
    }
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        pen = 0x14;
        arg0->f1F2 = ovl26_D_801671b0[func_80033604() & 0xF];
    } else {
        pen = 0x32;
        arg0->f1F2 = ovl26_D_80167190[func_80033604() & 0xF];
    }
    arg0->f1F2 += func_80033604() & 3;
    if (func_800837ac(&D_800e8ce0, 0xA4) != 0) {
        arg0->f1F2 -= pen;
    }
    arg0->f1ED = 0xD;
    arg0->f1EE = 0xD;
    arg0->f1EF = 0xD;
    *(s16 *)(s4 + 0x10) = (s16)arg0->f1F2 >> 1;
    if (((u32)arg0 << 1) & 1U) { arg0->f1E0 = i; }
    arg0->f250 = &D_800e8ce0 - 0x7BB0;
    arg0->f25D = 9;
    i = 0;
    arg0->f25C = 0;
    p = (Part26 *)(arg0->f234 + 0xD38);
    arg0->f00 |= 0x0C000000;
    p->f134 = 0xC;
    p->f138 = 0x200;
    p->f130 = 0;
    p->f132 = 0;
    p->f136 = 0;
    p->f13A = 0;
    arg0->f284 = 1;
    arg0->f130 = 0x320;
    arg0->f134 = -0x5DC;
    arg0->f136 = 0x2BC;
    arg0->f138 = 0x258;
    arg0->f132 = 0;
    arg0->f13A = 0x5DC;
    arg0->f12C = 0x320;
    arg0->f12E = 0x320;
    arg0->f28A = 0x320;
    while (i < 26) {
        p = (Part26 *)((u32)arg0->f234 + (u32)(i * 0x178));
        *(u32 *)p |= 0x8000;
        i++;
    }
    *(s8 *)(s4 + 1) = func_80036ed8(arg0, s4 + 0x1C, 0x2E, 1);
    do { do { *(s8 *)(s4 + 0xB) = 0x5A; } while (0); } while (0);
    tbl = ovl26_D_80167220[func_80033604() & 3];
    {
        u32 r = func_80033604();
        Table8 *tbase;
        i = 0;
        do { tbase = ovl26_D_801671e0; } while (0);
        do { rnd = r & 3; } while (0);
    do {
        s32 ok;
        Table8 *t;
        u8 *sub;
        {
            s32 f1aa = arg0->f1AA & 0x10;
            s32 ii = i;
            if (f1aa) {
                ok = ii < 3;
            } else {
                ok = ii < 4;
            }
        }
        if (!ok) {
            break;
        }
        t = (Table8 *)((u32)(*tbl++ * sizeof(Table8)) + (u32)tbase);
        sub = func_80031ff0(0x2F);
        if (sub != 0) {
            s32 idx = i;
            s32 bit = 1;
            *(s16 *)(sub + 0x1AA) = t->f0 + 1;
            *(u8 *)(sub + 0x2B5) = t->f1;
            *(u16 *)(sub + 0x2B6) = t->f2;
            *(u16 *)(sub + 0x2B8) = t->f4;
            *(u16 *)(sub + 0x2BA) = t->f6;
            *(Work26 **)(sub + 0x250) = arg0;
            *(u8 *)(sub + 0x1A2) = arg0->f1A2;
            *(s8 *)(sub + 0x2BF) = (idx == rnd);
            *(u8 *)(sub + 0x2B4) = i;
            if ((((u32)sub) << 1) & 1U) {
                bit = 0;
            }
            *(u8 *)(s4 + 0xE) |= bit << idx;
            func_800339dc(sub + 0x208, 0, 0x320190, 0, sub + 0x28);
        }
        do { i++; } while (0);
    } while (1);
    }
    arg0->f1AA &= 0xFF0F;
    if (arg0->f08 == 0x2E) {
        D_800c76b0.s18000.f310 = ovl26_80165e28;
        D_800c76b0.s18000.f410 = ovl26_8016624c;
    } else {
        D_800c76b0.s18000.f33C = ovl26_80165e28;
        D_800c76b0.s18000.f43C = ovl26_8016624c;
    }
    switch (arg0->f1AA) {
    case 0x6004:
    case 0x6005:
        arg0->f1E8 = 0x0C5A0000;
        func_80089d54(arg0, arg1, arg2, 0x40);
        arg0->f00 |= 0x408;
        arg0->f26F |= 0x80;
        func_800339dc((u8 *)arg0 + 0x208, 0xFE0C, 0x03840708, 0, arg0->f234 + 0xEFC);
        break;
    case 6:
        arg0->f00 &= 0xE7FFFFFF;
        func_800339dc((u8 *)arg0 + 0x208, 0xFD440000, 0x07080384, 0, (u8 *)arg0 + 0x28);
        arg0->f130 = 0x64;
        arg0->f132 = -0x12C;
        arg0->f136 = 0x3E8;
        arg0->f138 = 0x1F4;
        break;
    default:
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x40);
        func_800339dc((u8 *)arg0 + 0x208, 0xFE70, 0x03E80898, 0, arg0->f234 + 0xEFC);
        break;
    }
    arg0->f00 |= 0x800000;
}
