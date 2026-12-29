/* Merged Pure-C TU: ovl01/game/ovl01_mod_104 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
} GlobalC76B0;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} Struct28;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry3;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} Global12BF98;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x79FF];
    u8 f21488;
    u8 pad21489[0x1F];
    s32 f214A8;
    u8 pad214AC[0x378];
    u8 f21824;
    u8 f21825;
    u8 f21826;
    u8 pad21827[0x11D];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} GlobalC76B0_u1;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4_u2;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19A5C - 0x19A40];
    s32 f19A5C;
    u8 pad19A60[0x19C70 - 0x19A60];
    u16 f19C70;
    u8 pad19C72[0x2148E - 0x19C72];
    u8 f2148E;
    u8 pad2148F[0x214A8 - 0x2148F];
    u8 f214A8[0x21818 - 0x214A8];
    Slot4_u2 f21818[12];
} GlobalC76B0_u2;
typedef struct {
    u8 f00[8];
    u8 f08;
    u8 pad09[7];
    u8 f10;
    u8 pad11[0xA];
    u8 f1B;
    u8 pad1C[0x10];
    s16 f2C;
    u8 pad2E[0x358A - 0x2E];
    u8 f358A;
    u8 f358B;
} S_12bf98;
typedef struct {
    u8 pad0[0xF];
    u8 f0F;
    u8 pad10[0xF];
    u8 f1F;
    u8 pad20[0xF];
    u8 f2F;
    u8 pad30[0x50];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 f83;
    s16 f84;
    s16 f86;
    u8 pad88[0x9F - 0x88];
    u8 f9F;
    u8 padA0[0xF];
    u8 fAF;
} SubCB4;
typedef struct {
    SubCB4 *arr[1];
    u8 pad04[4];
} EntCB4;
typedef void (*Fn8b794)(void);
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8b794;
typedef struct {
    u8 pad0[0x2C];
    void *f2C;
} Room8b794;
typedef struct {
    u8 pad0[0x1827C];
    Room8b794 *f1827C;
    u8 pad18280[0x17DC];
    s32 f19A5C;
    u8 pad19A60[0x7A28];
    u8 f21488;
    u8 pad21489[0x173];
    union {
        u16 f215FC;
        struct {
            u8 f215FC_b;
            u8 f215FD;
        } b;
    } u215FC;
    u8 pad215FE[0x21A];
    Slot8b794 slots[10];
    u8 f21840;
} S_c76b0;
typedef struct {
    u8 pad0[0x215FD];
    u8 f215FD;
} S_c76b0_b;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
    u8 padE[2];
    u8 f10;
    u8 pad11[5];
    u8 f16;
    u8 pad17[4];
    u8 f1B;
    u8 pad1C[0x24];
    u16 f40;
    u16 f42;
    u8 pad44[0x3547];
    u8 f358B;
    u8 f358C;
    u8 f358D;
} S_bf98;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Flag8b794;
typedef struct {
    u8 f0;
} S_12f528;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;
typedef struct {
    u8 pad0[2];
    u16 f2;
    u8 pad4[0x1C];
} S_cam;
typedef struct {
    u8 pad0[0x24];
    S_cam *f24;
    u8 pad28[4];
    s32 f2C;
} S_rdt;
typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x1CA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f19C2A;
    u8 pad19C2C[0x44];
    u16 f19C70;
    u8 pad19C72[0x795A];
    s16 f215CC;
    u8 pad215CE[0x2E];
    s16 f215FC;
    u8 pad215FE[0x21A];
    S_slot4 f21818[16];
} S_800c76b0;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u8 fA;
    u8 fB;
    u8 padC[4];
    u8 f10;
    u8 pad11[0x357A];
    s8 f358B;
    u8 f358C;
    u8 f358D;
} S_8012bf98;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4_u7;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Slot3;
typedef struct {
    u8 pad0[0x1853A];
    u8 f1853A;
    u8 f1853B;
    Slot4_u7 f1853C[12];
    u8 pad1856C[0x21488 - 0x1856C];
    u8 f21488;
    u8 pad21489[0x21818 - 0x21489];
    Slot4_u7 f21818[12];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} S_12bf98_u7;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} S_800c76b0_u1;
typedef struct {
    u8 pad[0x215F8];
    s16 unk215F8;
    s16 unk215FA;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad1[6];
} S8c25cElem;
typedef struct {
    u8 pad[0x21818];
    struct {
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } arr[16];
} S_8008c314;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
} S8c33cItem;
typedef struct {
    u8 pad[0x21818];
    S8c33cItem arr[32];
} S8c33c;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad1[0xA];
    s16 f19C7E;
    u8 pad2[0xB4];
    u16 f19D34;
} S_800c76b0_u6;
typedef struct {
    u8 f0;
    u8 pad[3];
} S8c414Slot;
typedef struct {
    u8 pad0[0x21818];
    S8c414Slot f21818[32];
} S8c414C76b0;
typedef struct {
    u8 pad0[0xC];
    u8 f0c;
    u8 f0d;
    u8 pad1[0x26 - 0xE];
    u8 f26;
    u8 f27;
} S8c414Menu;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S8c414Pair;
typedef struct {
    u8 pad0[3];
    u8 cnt;
    S8c414Pair *pairs;
} S8c414Item;
typedef struct {
    u8 pad0[0x21818];
    struct {
        u8 f0;
        u8 pad[3];
    } arr[256];
} S8c4b8A;
typedef struct {
    u8 pad0[0x1488];
    u8 f1488;
} S8c4b8B;
typedef struct {
    u8 f0;
    u8 pad[3];
} Entry4;
typedef struct {
    u8 pad[0x21818];
    Entry4 arr[32];
} S_800c76b0_u10;
typedef struct {
    u8 pad[0x1488];
    u8 f1488;
} S_800e76b0;
typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0_u11;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x3583];
    u8 f358C;
} S_8012bf98_u1;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    S_slot4 f21818[16];
} S_800c76b0_u12;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    s8 fA;
} S_8012bf98_u12;

extern s32 D_8010b6e8;
extern s32 D_8012f530;
extern s32 D_8012f548;
extern Struct28 D_8012f54c;
extern Struct28 D_8012f568;
extern s32 D_8012f584;
extern s32 D_800e8b58;
extern s32 D_800e8ce0;
extern Slot4 D_800e8ef4[64];
extern Entry3 D_8012bd90[];
extern u8 D_80160c18;
extern s32 D_800e8dac;
extern EntCB4 D_80130cb4[];
extern u8 *D_80130d3c;
extern s32 D_800e8cc0;
extern s32 D_800e8d48;
extern u8 D_800e9182;
extern u32 D_8010bfa8;
extern Fn8b794 D_8012be14[][3];
extern s32 D_8012be50;
extern u8 D_8012f528;
extern s32 D_80130724;
extern s32 D_801307d4;
extern void *D_80130ce4;
extern s32 D_8013a370;
extern s32 D_800e1130;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern u8 D_800e9183;
extern s32 D_800e924c;
extern u8 D_8012bf99;
extern Slot3 D_8012be78[];
extern s32 D_800e8d94;
extern s32 D_800e8d98;
extern s32 D_800e8d78;

extern s32 func_800479c8(s32, void *, s32, s32);
extern void func_8008d2e4(void *);
extern void func_80083780(void *, s32);
extern s32 func_80025b0c(void);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8004ce90(s32);
extern void func_80052bbc(u32, s32);
extern void func_8008ccbc(s32);
extern void func_80095b90(void);
extern void func_800961dc(void);
extern void func_800964c0(void);
extern void func_80096794(void);
extern void func_80096c8c(void);
extern void func_80097068(void);
extern void func_80097764(void);
extern void func_80097b68(void);
extern void func_80097f14(void);
extern void func_80098088(void);
extern void func_80026910(s32);
extern void func_80026a88(void);
extern void func_8004a0a0(void *);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
extern void func_8005a3d0(void *);
extern void func_8005aaf8(void *);
extern void func_8006c070(s32);
extern void func_800761ac(u8);
extern s32 func_800274f8();
extern s32 func_800275c0();
extern s32 func_8002767c();
extern s32 func_80091738(s32, s32);
extern void func_8004bf6c(s32, s32, s32, u32);
extern void func_8008cb48(s32, s32);
extern void func_8008cc1c(s32);
void func_8008c054(void *arg0);
void func_8008c568(void);

void func_8008b130(void) {
    extern void func_8008c970(s32, void *);
    extern u8 *D_800c52dc;
    extern GlobalC76B0 D_800c76b0;
    extern Slot4 D_800e8ec8[10];

    s32 tmp;
    s32 base;
    u32 i;
    Slot4 *p;

    base = D_8010b6e8;
    if (D_800c76b0.f19A5C >= 0) {
        tmp = func_800479c8(base, &D_8012f530, 0x14D0, 1);
    } else {
        tmp = func_800479c8(base, &D_8012f530, 0x14D1, 1);
    }
    tmp = func_800479c8(tmp, &D_8012f54c, 0x14D5, 1);
    D_8012f568 = D_8012f54c;
    D_8012f568.f18 = D_8012f548;
    D_8012f568.f14 += D_8012f568.f04 * 60;
    func_800479c8(tmp, &D_8012f584, 0x14D2, 0);
    {
        u8 *buf = D_800c52dc + 0x3B800;
        Slot4 *q = D_800e8ec8;
        p = q + 10;
        func_8008d2e4(buf);
    }
    i = 10;
    do {
        p--;
        i--;
        if (p->f2 == 2) {
            func_8008c970((i >> 1) + i, D_800c52dc + ((p->f0 + 86) * 0x4B0 + 0x3B800));
        } else {
            func_8008c970((i >> 1) + i, D_800c52dc + (p->f0 * 0x4B0 + 0x3B800));
        }
    } while (i != 0);
}

void func_8008b2e4(void) {
    extern void func_80083758(void *, s32);
    extern GlobalC76B0_u1 D_800c76b0;
    extern Slot4 D_800e8ec8[11];
    extern Global12BF98 D_8012bf98;

    Slot4 *slot;
    s32 i;
    s32 base;
    Global12BF98 *bf;

    slot = D_800e8ec8;
    i = 11;
    base = 0;
    bf = &D_8012bf98;
    if (D_800c76b0.f19A5C < 0) {
        base = 11;
    }
    if (D_800c76b0.f19A88 == 12) {
        base = 22;
    }
    if (D_800c76b0.f19A88 == 13) {
        base = 33;
    }
    do {
        Entry3 *e;
        i--;
        e = &D_8012bd90[i + base];
        slot[i].f0 = e->f0;
        slot[i].f1 = e->f1;
        slot[i].f2 = e->f2;
    } while (i != 0);
    i = 64;
    slot = D_800e8ef4;
    {
        u8 v = D_8012bd90[base].f0;
        bf->f08 = 0;
        bf->f0A = v;
    }
    do {
        i--;
        slot[i].f0 = 0;
        slot[i].f1 = 0;
        slot[i].f2 = 0;
    } while (i != 0);
    D_800c76b0.f21488 = 8;
    D_800c76b0.f214A8 = 0;
    func_80083758(&D_800e8b58, 18);
    func_80083780(&D_800e8ce0, 126);
    i = 24;
    do {
        i--;
        D_800c76b0.f21944[i] = 0xFF;
    } while (i != 0);
    if (D_80160c18 == 0) {
        i = 8;
        do {
            i--;
            D_800c76b0.f21963[i] = 0;
        } while (i != 0);
        D_800c76b0.f2196B = 0xFF;
    }
    if (D_800c76b0.f19A5C & 0x04000000) {
        if (!(D_800c76b0.f19A3C & 0x200000) && !(D_800c76b0.f19A5C & 0x40000000)) {
            if (D_800c76b0.f19A5C >= 0) {
                D_800c76b0.f21944[0] = 23;
            } else {
                D_800c76b0.f21944[0] = 24;
            }
        }
        D_800c76b0.f21824 = 20;
        D_800c76b0.f21825 = 120;
        D_800c76b0.f21826 = 0;
        slot[1].f0 = 35;
        slot[1].f1 = 1;
        slot[1].f2 = 0;
        slot[2].f0 = 35;
        slot[2].f1 = 1;
        slot[2].f2 = 0;
        slot[3].f0 = 35;
        slot[3].f1 = 1;
        slot[3].f2 = 0;
    }
}

void func_8008b548(void) {
    extern void func_80083758(void *, s32);
    extern GlobalC76B0_u2 D_800c76b0;
    extern S_12bf98 D_8012bf98;

    func_8008b130();
    D_8012bf98.f10 = 0;
    D_8012bf98.f2C = 0;
    D_8012bf98.f1B = 0;
    D_8012bf98.f358A = 0;
    D_8012bf98.f358B = 0;
    D_8012bf98.f00[0] = 0;
    D_8012bf98.f00[1] = 0;
    D_8012bf98.f00[2] = 0;
    D_8012bf98.f00[3] = 0;
    D_8012bf98.f00[4] = 0;
    D_8012bf98.f00[5] = 0;
    D_8012bf98.f00[6] = 0;
    D_8012bf98.f00[7] = 0;
    if (D_800c76b0.f21818[D_8012bf98.f08].b != 0) {
        D_800c76b0.f19C70 |= 1;
    }
    if (D_800c76b0.f2148E & 1) {
        func_80083780(D_800c76b0.f214A8, 0x1F);
    } else {
        func_80083758(D_800c76b0.f214A8, 0x1F);
    }
    if (D_800c76b0.f19A5C & 0x40000000) {
        D_80130d3c[0x42] = 0x2C;
    } else {
        D_80130d3c[0x42] = 0x5F;
    }
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A5C & 0x02000000) {
            SubCB4 *p = D_80130cb4[6].arr[0];
            if ((D_800c76b0.f19A3C & 0x200000) == 0) {
                func_80083758(&D_800e8dac, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = D_80130cb4[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = D_80130cb4[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    } else {
        if (D_800c76b0.f19A5C & 0x42000000) {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f80 = 0x30;
            p->f81 = 0x48;
            p->f82 = 0x28;
            p->f83 = 0x21;
            p->f84 = 0x67;
            p->f86 = 0x67;
            if ((D_800c76b0.f19A3C & 0x200000) == 0) {
                func_80083758(&D_800e8dac, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = D_80130cb4[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f80 = 0x28;
            p->f81 = 0x78;
            p->f82 = 0x14;
            p->f83 = 0x12;
            p->f84 = 0x7B;
            p->f86 = 0x66;
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = D_80130cb4[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    }
}

void func_8008b794(void) {
    extern Flag8b794 D_8012ffa8[];

    extern s32 func_800837ac(void *, u32);
    extern void func_8008c970(u32, void *);
    extern u32 D_800c52dc;
    extern S_c76b0 D_800c76b0;
    extern S_bf98 D_8012bf98;
    extern void *D_8012f52c;

    S_bf98 *bf = &D_8012bf98;
    S_c76b0 *g = &D_800c76b0;
    u32 i;

    func_8004ce90(0);
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    D_8013a370 = func_80025b0c();
    func_80026980(0);
    func_800274e4(4, 13);
    func_80052bbc(0xF01C, 2566);
    func_800428e0(208);
    D_800e9182 = 0;
    func_8008b130();
    if (g->f19A5C >= 0) {
        D_80130ce4 = &D_80130724;
    } else {
        D_80130ce4 = &D_801307d4;
    }
    if (bf->f1B != 0) {
        func_8008d2e4((void *)(D_800c52dc + 0x3B800));
        i = 10;
        do {
            i--;
            if (g->slots[i].f2 == 2) {
                func_8008c970((i >> 1) + i, (void *)(D_800c52dc + 0x3B800 + (g->slots[i].f0 + 86) * 1200));
            } else {
                func_8008c970((i >> 1) + i, (void *)(D_800c52dc + 0x3B800 + g->slots[i].f0 * 1200));
            }
        } while (i != 0);
        bf->f1B = 0;
    }
    if (func_800837ac(&D_800e8d48, 63) != 0) {
        D_800c76b0.f21488 = 10;
    }
    if (D_800c76b0.f19A5C >= 0 && func_800837ac(&D_800e8cc0, 162) != 0) {
        D_800c76b0.f21840 = 47;
    }
    for (i = 1; i < 20U; i++) {
        if (func_800837ac(&D_800e8b58, i) != 0) {
            D_8012ffa8[i].f2 |= 0x10;
        } else {
            D_8012ffa8[i].f2 &= ~0x10;
        }
    }
    D_8012f528 = D_800c76b0.u215FC.b.f215FD;
    D_8012f52c = D_800c76b0.f1827C->f2C;
    D_800c76b0.u215FC.f215FC = 0;
    D_800c76b0.f1827C->f2C = &D_8012be50;
    func_80097764();
    func_80095b90();
    func_80097b68();
    func_80098088();
    func_80096794();
    func_800961dc();
    func_800964c0();
    func_80097068();
    func_80097f14();
    func_80096c8c();
    bf->f0 = 0;
    bf->f1 = 0;
    bf->f2 = 0;
    bf->f3 = 0;
    bf->f4 = 0;
    bf->f5 = 0;
    bf->f6 = 0;
    bf->f7 = 0;
    bf->fC = 0;
    bf->fD = 0;
    if (bf->f358B != 0) {
        bf->f9 = 0x80;
        bf->fB = 0;
        bf->f358B = 0;
        bf->f8 = bf->f358C;
        bf->fA = bf->f358D;
    } else {
        bf->f9 = bf->f8;
        bf->fB = bf->fA;
    }
    bf->f16 = 1;
    bf->f40 = 0;
    bf->f42 = 0;
    func_8008ccbc(0);
    func_8008c568();
    while (1) {
        func_80043620();
        D_8012be14[bf->f10][bf->f0]();
        func_8004cd88(1);
    }
}

void func_8008bb10(void) {
    extern S_800c76b0 D_800c76b0;
    extern S_8012bf98 D_8012bf98;
    extern s32 D_8012f52c;

    S_8012bf98 *m;

    func_8006c070(0);
    m = &D_8012bf98;
    func_8008ccbc(1);
    if (D_800c76b0.f215CC == 0x32 || D_800c76b0.f215CC == 0x4B || D_800c76b0.f215CC == 0x43) {
        u8 t0 = m->f8;
        u8 t1 = m->fA;
        D_8012bf98.f8 = 0x80;
        D_8012bf98.fA = 0;
        m->f358B = 1;
        m->f358C = t0;
        m->f358D = t1;
    }
    if (m->f10 == 1) {
        func_8008c054(&D_800e1130);
        func_8005aaf8(&D_800e1130);
        func_8005a3d0(&D_800e1130);
    }
    if (m->fB != m->fA) {
        D_800c76b0.f19C2A.h &= 0xF000;
        if (m->fA != 0) {
            D_800c76b0.f19C2A.h |= D_800c76b0.f21818[m->f8].f0;
        } else {
            D_800c76b0.f19C2A.h &= 0xF000;
        }
        func_8005aaf8(&D_800e1130);
        func_8005a3d0(&D_800e1130);
        if (D_800c76b0.f19A5C & 0x10000) {
            func_8004a0a0(&D_800e1130);
        }
        func_800761ac(D_800c76b0.f19C2A.b.lo);
    }
    if (m->f10 == 2) {
        D_800e9183 = 1;
    } else {
        D_800e9183 = 2;
    }
    m->f10 = 0;
    if (D_800c76b0.f21818[m->f8].f1 != 0) {
        D_800c76b0.f19C70 |= 1;
    }
    D_800e9182 = 2;
    func_80026980(D_8013a370);
    func_800274e4(0, 0);
    {
        s32 cam = D_8012f528;
        D_800c76b0.f215FC = cam;
        func_800428e0(D_800c76b0.f1827C->f24[cam].f2 >> 7);
    }
    D_800c76b0.f1827C->f2C = D_8012f52c;
    func_8004cec4(0);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 >>= 1;
    func_80026910(D_800e924c);
    func_80026a88();
    func_8004cdd4();
}

void func_8008bda0(void) {
    func_800274f8(0x200, 0x1800, 7, 1);
    D_8012bf99 = 1;
}

void func_8008bdd4(void) {
    extern u8 D_8012bf98;

    if (func_8002767c(0) != 0) {
        func_800274f8(0x200, 0, 7, 1);
        func_800275c0(0, 0x7FFF, 0xFFFF, 0);
        D_8012bf98 = 2;
    }
}

void func_8008be28(s32 arg0) {
    extern void func_80083758(void *, s32, u32);
    extern s32 func_800837ac(void *, s32);
    extern GlobalC76B0_u7 D_800c76b0;
    extern S_12bf98_u7 D_8012bf98;

    GlobalC76B0_u7 *g = &D_800c76b0;
    S_12bf98_u7 *m = &D_8012bf98;
    u32 i = 0;

    if ((u32)(arg0 - 14) < 2U) {
        u32 base;
        u32 cur;
        cur = m->f08;
        g->f1853A = cur;
        g->f1853B = g->f21488;
        func_80083758(&D_800e8ce0, 0x7F, cur);
        if (arg0 == 14) {
            base = 0;
            m->f0A = 3;
            m->f08 = 0;
        } else {
            base = 11;
            m->f0A = 0;
            m->f08 = 0x80;
        }
        g->f21488 = 8;
        while (i < 11) {
            g->f1853C[i].a = g->f21818[i].a;
            g->f1853C[i].b = g->f21818[i].b;
            g->f1853C[i].c = g->f21818[i].c;
            g->f21818[i].a = D_8012be78[base + i].a;
            g->f21818[i].b = D_8012be78[base + i].b;
            g->f21818[i].c = D_8012be78[base + i].c;
            i++;
        }
    } else {
        if (func_800837ac(&D_800e8ce0, 0x7F) != 0) {
            for (i = 0; i < 10; i++) {
                g->f21818[i].a = g->f1853C[i].a;
                g->f21818[i].b = g->f1853C[i].b;
                g->f21818[i].c = g->f1853C[i].c;
            }
            g->f21488 = g->f1853B;
            if ((m->f08 = g->f1853A) != 0x80) {
                m->f0A = g->f21818[g->f1853A].a;
            } else {
                m->f0A = 0;
            }
            if (arg0 & 1) {
                g->f21818[10].a = 0x30;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            } else {
                g->f21818[10].a = 0x2F;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            }
        }
        func_80083780(&D_800e8ce0, 0x7F);
    }
}

void func_8008c054(void *arg0) {

}

s32 func_8008c05c(s32 arg0) {
    extern S_800c76b0_u1 D_800c76b0;

    u32 i = 0;

    if ((u32)(arg0 - 25) < 16U) {
        u8 idx;
        u8 mod;
        if (D_800c76b0.f2196B == 0xFF) {
            D_800c76b0.f2196B = 1;
        } else {
            D_800c76b0.f2196B++;
            if (D_800c76b0.f2196B >= 17) {
                func_8004cdd4();
                return 0;
            }
        }
        idx = (D_800c76b0.f2196B - 1) / 2;
        mod = (D_800c76b0.f2196B - 1) % 2;
        if (mod == 0) {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0x0F) | ((arg0 - 25) << 4);
            return D_800c76b0.f2196B - 1;
        } else {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0xF0) | (arg0 - 25);
            return D_800c76b0.f2196B - 1;
        }
    }

    for (; i < 24U; i++) {
        if (D_800c76b0.f21944[i] == 0xFF) {
            D_800c76b0.f21944[i] = arg0;
            return i;
        }
    }
}

void func_8008c194(void) {
    extern void func_80083758(void *, s32);

    extern S_800c76b0_u2 D_800c76b0;

    s32 var_a2;

    var_a2 = 0;
    switch (D_800c76b0.unk215F8) {
    case 0:
        break;
    case 1:
        var_a2 = 0x1E;
        break;
    case 2:
        var_a2 = 0x3A;
        break;
    case 3:
        var_a2 = 0x48;
        break;
    case 4:
        var_a2 = 0x59;
        break;
    case 5:
        var_a2 = 0x63;
        break;
    case 6:
        var_a2 = 0x7B;
        break;
    }
    var_a2 += D_800c76b0.unk215FA;
    func_80083758(&D_800e8d98, var_a2);
    func_80083758(&D_800e8d94, func_80091738(D_800c76b0.unk215F8, D_800c76b0.unk215FA));
}

void func_8008c25c(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern s32 func_800837ac(void *, s32);

    extern S8c25cElem D_8012ffa8[];

    s32 v = 0;

    if (arg3 < 100U) {
        v = D_8012ffa8[arg3].f1 & 0xF;
    }
    arg2 |= 0x4000;
    if (v != 0 && func_800837ac(&D_800e8d78, v) != 0) {
        func_8004bf6c(arg0, arg1, arg2, v + 0x91);
    } else {
        func_8004bf6c(arg0, arg1, arg2, arg3);
    }
}

void func_8008c314(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    extern S_8008c314 D_800c76b0;

    D_800c76b0.arr[arg0].a = arg1;
    D_800c76b0.arr[arg0].b = arg2;
    D_800c76b0.arr[arg0].c = arg3;
}

void func_8008c33c(s32 arg0, s8 arg1) {
    extern S8c33c D_800c76b0;

    if (D_800c76b0.arr[arg0].f2 == 1) {
        D_800c76b0.arr[arg0 + 1].f1 = arg1;
    }
    if (D_800c76b0.arr[arg0].f2 == 2) {
        D_800c76b0.arr[arg0 - 1].f1 = arg1;
    }
    D_800c76b0.arr[arg0].f1 = arg1;
}

s32 func_8008c3a0(void) {
    extern S_800c76b0_u6 D_800c76b0;

    u32 hp = D_800c76b0.f19C72;
    u32 max_hp = D_800c76b0.f19C7E;
    if (D_800c76b0.f19D34 != 0) {
        return 4;
    }
    if ((max_hp >> 1) < hp) {
        return 0;
    }
    if (hp >= 41U) {
        return 1;
    }
    if (hp >= 21U) {
        return 2;
    }
    return 3;
}

s32 func_8008c408(s32 arg0) {
    return (u32) (arg0 - 0xE) < 6U;
}

u8 func_8008c414(void) {
    extern S8c414C76b0 D_800c76b0;
    extern S8c414Menu D_8012bf98;
    extern S8c414Item D_8012ffa8[];

    S8c414Menu *m = &D_8012bf98;
    u32 c = m->f0c;
    u32 d = m->f0d;
    u32 vc = D_800c76b0.f21818[c].f0;
    u32 vd = D_800c76b0.f21818[d].f0;
    u32 i = 0;
    S8c414Pair *p;

    if (d != c && vd != 0) {
        u32 cnt = D_8012ffa8[vc].cnt;
        if (cnt != 0) {
            p = D_8012ffa8[vc].pairs;
            do {
                i++;
                if (p->f0 == vd) {
                    goto found;
                }
                p++;
            } while (i < cnt);
        }
    }
    return 0;
found:
    m->f26 = p->f2;
    m->f27 = p->f3;
    return p->f1;
}

s32 func_8008c4b8(s32 arg0) {
    extern S8c4b8A D_800c76b0;
    extern S8c4b8B D_800e76b0;

    u32 i = 0;
    u32 cnt = 0;

    do {
        if (D_800c76b0.arr[i].f0 == 0) {
            cnt++;
            if (arg0 == 0) {
                return i;
            }
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return arg0 ? (s32)cnt : -1;
}

u32 func_8008c51c(s32 arg0) {
    extern S_800c76b0_u10 D_800c76b0;
    extern S_800e76b0 D_800e76b0;

    u32 i = 0;

    do {
        if (D_800c76b0.arr[i].f0 == arg0) {
            return i;
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return -1U;
}

void func_8008c568(void) {
    extern S_800c76b0_u11 D_800c76b0;
    extern S_8012bf98_u1 D_8012bf98;

    S_800c76b0_u11 *g = &D_800c76b0;
    S_8012bf98_u1 *m = &D_8012bf98;
    s32 slot = func_8008c4b8(0);
    u32 i = slot + 1;

    if (slot == 9) {
        func_8008cc1c(13);
        g->f21818[slot].id = 0;
        g->f21818[slot].qty = 0;
        g->f21818[slot].f2 = 0;
        return;
    }
    if (slot >= 0 && i < 10) {
        do {
            func_8008cb48((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->f21818[i - 1].id = g->f21818[i].id;
            g->f21818[i - 1].qty = g->f21818[i].qty;
            g->f21818[i - 1].f2 = g->f21818[i].f2;
            if (m->f8 == i) {
                m->f8 = i - 1;
            }
            if (m->f358C == i) {
                m->f358C = i - 1;
            }
            i++;
        } while (i < g->f21488);
        func_8008cc1c(((i - 1) >> 1) + (i - 1));
        g->f21818[i - 1].id = 0;
        g->f21818[i - 1].qty = 0;
        g->f21818[i - 1].f2 = 0;
    }
}

void func_8008c6c8(s32 arg0) {
    extern S_800c76b0_u12 D_800c76b0;
    extern S_8012bf98_u12 D_8012bf98;

    S_800c76b0_u12 *g = &D_800c76b0;
    S_8012bf98_u12 *m = &D_8012bf98;
    u32 i;

    if (arg0 == 1) {
        i = g->f21488 - 2;
        do {
            i--;
            g->f21818[i + 2].f0 = g->f21818[i].f0;
            g->f21818[i + 2].f1 = g->f21818[i].f1;
            g->f21818[i + 2].f2 = g->f21818[i].f2;
            func_8008cb48((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (m->f8 < g->f21488 - 2 && m->f8 != 0x80) {
            m->f8 += 2;
            return;
        }
        m->f8 = 0x80;
        m->fA = 0;
        return;
    }
    i = 0;
    do {
        g->f21818[i].f0 = g->f21818[i + 2].f0;
        g->f21818[i].f1 = g->f21818[i + 2].f1;
        g->f21818[i].f2 = g->f21818[i + 2].f2;
        func_8008cb48((i >> 1) + i + 3, (i >> 1) + i);
        i++;
    } while (i < (u32)(g->f21488 - 2));
    func_8008c314(g->f21488 - 1, 0, 0, 0);
    func_8008cc1c(0xB);
    func_8008c314(g->f21488 - 2, 0, 0, 0);
    func_8008cc1c(0xC);
    if (m->f8 < 2 || m->f8 == 0x80) {
        m->f8 = 0x80;
        m->fA = 0;
    } else {
        m->f8 -= 2;
    }
}
