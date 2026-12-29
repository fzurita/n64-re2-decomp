/* Merged Pure-C TU: ovl01/game/ovl01_mod_090 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s8 f28;
    u8 pad29[0x13];
} S_ch;
typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[0xC];
    s8 f12;
    s8 f13;
    u8 pad14[6];
    s8 f1A;
    s8 f1B;
    s8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
} S_80119db8;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad[5];
} Ent75c9c;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
    s32 f7;
    s32 f8;
} Entry36;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} S_80119ecc;
typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    s16 f04;
    u8 pad06[0xC];
    s16 f12;
    u8 pad14[0x10];
} S75ef8;
typedef struct {
    s16 f00;
    s16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    u8 f28;
    u8 pad[0x13];
} S75f54;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} S_8011a294;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x215F8 - 0x19A60];
    s16 unk215F8;
} S_800c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    s32 f8;
} S_1827c;
typedef struct {
    u8 pad0[0x1827C];
    S_1827c *f_1827c;
    u8 pad1[0x17BC];
    u32 f_19a3c;
    u8 pad2[0x7BB8];
    s16 f_215f8;
    s16 f_215fa;
} S_800c76b0_u5;
typedef struct {
    u8 pad[0x20F6F];
    u8 f20f6f;
} S76480C76b0;
typedef struct {
    u8 pad[0x214AC];
    u16 arr[0x8E];
} S_800c76b0_u8;
typedef struct {
    u8 f0;
    u8 f1;
} BgmPair;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    u16 f6;
} SoundSlot;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0_u10;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
} S_800c76b0_u11;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3[5];
} S_119ee4;

extern s32 D_800b9a00;
extern s32 D_800b9a0c;
extern s32 D_800b9a18;
extern f32 D_80119d88;
extern f32 D_80119d94;
extern f32 D_80119da0;
extern s32 D_80119dac;
extern S_80119db8 D_80119db8;
extern s32 D_8011a370;
extern s32 D_8011a374;
extern u32 D_8011a700;
extern s32 D_8011a704;
extern u32 D_8011a708;
extern u32 D_8011a70c;
extern u32 D_8011a714;
extern u16 D_8013a168;
extern s32 D_8013a170;
extern s32 D_80119e78;
extern u8 D_8011a28e;
extern s32 D_8011a290;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern s32 D_80119e7c;
extern s32 D_80119e80;
extern s32 D_80119e84;
extern s32 D_80119e88;
extern Pair2 D_80119efc[24];
extern s32 D_8011a2b0[24];
extern u16 D_8011a378;
extern s32 D_800b9a2c;
extern u16 D_80115f60[];
extern s32 D_80115f88[];
extern u16 D_80115fd8[];
extern s32 D_80119edc;
extern u8 D_800b9a38[];
extern u16 D_80115df0[];
extern s32 D_80115e18[];
extern u16 D_80115e64[];
extern s32 *D_80119e20[];
extern volatile s32 D_80119e28;
extern s32 D_8011a718;
extern s32 *D_80119754[];
extern s32 *D_80119770;
extern u16 *D_80119774[];
extern u16 *D_80119790;
extern s32 D_8011a29c[1];
extern s32 D_800b9a44;
extern u16 D_80116ed8[];
extern u16 D_80116f68[];
extern s32 D_80116ff8[];
extern s32 D_80119ed8[1];
extern u8 D_8011253c[];
extern u8 D_80112555;
extern u8 D_80117118[];
extern s32 D_80119d84;

extern s32 func_80004930(s32);
extern s32 func_80004c9c(s32);
extern void *func_8008af80(s32);
extern void func_800aa4f8(void *, void *, void *, void *, void *, f32, f32, f32, s32, s32);
extern s32 func_800ab580(s32, s32, s32, s32, s32, s32);
extern void func_800b2694(S_80119db8 *);
extern void func_800b3f54(s32, s32);
extern void func_800b40c4(s32);
extern void func_800755c0(void);
extern void func_80078b5c(s32);
extern void func_800790a4(s32);
extern void func_800b202c(s32, s32, s32);
extern s32 func_80004f98();
extern s32 func_800b2138();
extern void func_8004cd88(s32);
extern void func_80075608(s32, s32);
extern s32 func_80076c84(void);
extern s32 func_80076fd0(void);
extern void func_80078c48(s32, s32, s32, s32);
extern void func_80079344(s32, s32, s32);
extern void func_80077430(s32, s32);
extern void func_80078fc0(s32);
void func_80075c78(void);
void func_80075dbc(void);
void func_80076044(s32 arg0);

void func_800759d8(void) {
    extern s32 func_80004cfc(s32, u32, s32, void *);

    extern S_ch D_8011a37c[15];

    s32 i;

    D_8011a370 = 0;
    D_8011a374 = 0;
    D_8013a168 = 0;
    for (i = 0xE; i >= 0; i--) {
        D_8011a37c[i].f28 = 0;
    }
    if (func_800ab580(0x5622, 0x20, 0x18, 0xE, 0x3E8, 0x180000) != 0) {
        while (1) {
        }
    }
    func_800b40c4(1);
    D_80119db8.f0 = 0xA0;
    D_80119db8.f1A = 2;
    D_80119db8.f1B = 0x64;
    D_80119db8.f1C = 1;
    D_80119db8.f1E = 0xF5C;
    D_80119db8.f20 = 0x1999;
    D_80119db8.f22 = 0x800;
    D_80119db8.f24 = 0x68;
    D_80119db8.f2 = 0x65;
    D_80119db8.f4 = 0x9D;
    D_80119db8.f12 = 0x64;
    D_80119db8.f13 = 0x64;
    func_800b2694(&D_80119db8);
    D_8011a714 = (u32)func_8008af80(func_80004c9c(0x7BC) + func_80004c9c(0x7BD) + func_80004c9c(0x7BE) + 0x30);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a700 = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BC, D_8011a714, 0, &D_800b9a00);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a70c = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BD, D_8011a714, 0, &D_800b9a0c);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a708 = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BE, D_8011a714, 0, &D_800b9a18);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a704 = func_80004930(0x7BF);
    func_800b3f54(func_80004930(0x7BB), 0);
    func_800aa4f8(&D_8013a170, &D_80119d88, &D_80119d94, &D_80119da0, &D_80119dac, 5000.0f, 20000.0f, 20000.0f, 0, 0x7F);
    func_80075c78();
}

void func_80075c78(void) {
    func_80075dbc();
    func_80076044(1);
}

void func_80075c9c(void) {
    extern s16 func_80079418(s32, s32);

    extern void func_80078b40(s32);
    extern s8 D_80119ea8[];
    extern Ent75c9c D_80119ee4[];

    u32 i;

    func_800b202c(0x7F, 0, 0xFF);
    D_8011a290 = 0;
    D_80119e78 = 0;
    D_8011a28e = 0;
    for (i = 0; i < 3; i++) {
        if (D_80119ee4[i].f0 != 0) {
            if (func_80079418(D_80119ee4[i].f2, 0) != 0) {
                func_800790a4(D_80119ee4[i].f2);
            }
            D_80119ee4[i].f0 = 0;
        }
        if (D_80119ee4[i].f2 >= 0) {
            func_80078b5c(D_80119ee4[i].f2);
            D_80119ee4[i].f2 = -1;
        }
    }
    func_80078b40(0);
    for (i = 0; i < 8; i++) {
        if (D_80119ea8[i] >= 0) {
            D_80119ea8[i] = -1;
        }
    }
    func_800755c0();
}

void func_80075da0(void) {
    extern void func_80078b40();

    func_80078b40(0);
}

void func_80075dbc(void) {
    extern s32 D_800c52dc;
    extern S_80119ecc D_80119ecc;

    extern s8 D_80119ea8[8];
    extern u8 D_80119f2c[];

    s32 i;

    D_80119e70 = 0;
    D_80119e71 = 0;
    D_80119e7c = 0x7F007F;
    D_80119e80 = 0x400040;
    D_80119e84 = 0x400040;
    D_80119e88 = 0x7F007F;
    D_80119ea8[7] = -1;
    D_80119ea8[6] = -1;
    D_80119ea8[5] = -1;
    D_80119ea8[4] = -1;
    D_80119ea8[3] = -1;
    D_80119ea8[2] = -1;
    D_80119ea8[1] = -1;
    D_80119ea8[0] = -1;
    for (i = 24; i != 0; ) {
        i--;
        D_80119efc[i].a = 0;
        D_80119efc[i].b = 0;
        D_8011a2b0[i] = 0;
        *(s32 *)(D_80119f2c + i * 36 + 0) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 4) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 8) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 12) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 16) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 20) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 24) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 28) = 0;
    }
    D_80119ecc.f14 = 0;
    D_80119ecc.fC = 0;
    D_80119ecc.f8 = 0;
    D_80119ecc.f0 = D_800c52dc + 0x3000;
    D_80119ecc.f4 = D_800c52dc + 0x3100;
}

void func_80075ef8(void) {
    extern S75ef8 D_80119f2c[24];

    s32 i;

    for (i = 24; i != 0; ) {
        i--;
    }
    for (i = 24; i != 0; ) {
        i--;
        if (D_80119f2c[i].f04 != 4 || D_80119f2c[i].f01 != 3) {
            D_80119f2c[i].f00 = 0;
            D_80119f2c[i].f12 = 0;
        }
    }
}

void func_80075f54(void) {
    extern S75f54 D_8011a37c[15];

    u32 i;
    u32 j;

    for (i = 0; i < 15; i++) {
        D_8011a37c[i].f28 = 0;
        D_8011a37c[i].f02 = 0;
        D_8011a37c[i].f00 = 0;
        for (j = 0; j < 4; j++) {
            D_8011a37c[i].f04[j] = -1;
            D_8011a37c[i].f14[j] = 0;
            D_8011a37c[i].f24[j] = 0;
        }
    }
}

void func_80075fc0(void) {
    extern u8 D_80119e9c[];

    extern u32 D_80119ee4[];

    s32 i;

    func_80075f54();
    D_8011a290 = 0;
    D_80119e78 = 0;
    D_80119e9c[1] = 0xFF;
    D_80119e9c[0] = 0xFF;
    i = 3;
    do {
        i--;
        D_80119ee4[i * 2] = 0xFFFFFF;
        (D_80119ee4 + 1)[i * 2] = 0x6E006E;
    } while (i != 0);
    D_8011a378 = 0;
}

void func_80076044(s32 arg0) {

}

void func_8007604c(u8 arg0) {
    s32 var_a0;

    if (arg0) {
        func_800b2138(1);
        var_a0 = 0;
    } else {
        func_800b2138(0);
        var_a0 = 1;
    }
    func_80004f98(var_a0);
}

void func_8007608c(u8 arg0) {
    extern s8 D_80119ea8[];

    extern void func_80004cfc(u16, s32, s32, void *);
    extern s8 func_800752dc(u16, s32, s32);
    extern s32 D_800c52dc;
    extern S_8011a294 D_8011a294;

    s32 buf;

    func_8004cd88(1);
    if (D_80119ea8[4] >= 0) {
        func_80075608(4, 1);
        D_80119ea8[4] = -1;
    }
    buf = (D_800c52dc + 0x3210) & ~0xF;
    D_80119edc = buf;
    do {
        func_80004cfc(D_80115fd8[arg0], buf, 1, &D_800b9a2c);
        D_80119ea8[4] = func_800752dc(D_80115f60[arg0], 4, 1);
        D_8011a294.f10 = D_80115f88[arg0];
        func_8004cd88(1);
    } while (D_80119ea8[4] == -1);
}

void func_800761ac(u8 arg0) {
    extern s8 D_80119ea8[];

    extern void func_80004cfc(u16, void *, s32, void *);
    extern s8 func_800752dc(u16, s32, s32);
    extern u8 *D_800c52dc;
    extern s32 D_8011a294[];

    u8 *buf = D_800c52dc + 0x3100;
    if (D_80119ea8[1] >= 0) {
        func_80075608(5, 1);
        D_80119ea8[1] = -1;
    }
    do {
        func_80004cfc(D_80115e64[arg0], buf, 1, D_800b9a38);
        D_80119ea8[1] = func_800752dc(D_80115df0[arg0], 5, 1);
        D_8011a294[1] = D_80115e18[arg0];
    } while (D_80119ea8[1] == -1);
}

void func_800762b0(void) {
    extern S_800c76b0 D_800c76b0;

    D_80119e28 = 0;
    D_80119e28 = 1;
    D_8011a718 = D_80119e20[(D_800c76b0.unk19A5C & 0x80000000) != 0][D_800c76b0.unk215F8 + 1];
}

void func_80076314(void) {
    extern s8 D_80119ea8[];
    extern s32 D_80119ecc[];

    extern s8 func_800752dc(s32, s32, s32);
    extern S_800c76b0_u5 D_800c76b0;

    func_800762b0();
    D_80119ecc[2] = D_80119ecc[5] = D_800c76b0.f_1827c->f8;
    func_80075ef8();
    func_8004cd88(1);
    if (D_80119ea8[2] >= 0) {
        func_80075608(6, 1);
        D_80119ea8[2] = -1;
    }
    if (D_80119ea8[3] >= 0) {
        func_80075608(7, 1);
        D_80119ea8[3] = -1;
    }
    if (D_800c76b0.f_19a3c & 0x200000) {
        D_8011a29c[0] = *D_80119770;
        D_80119ea8[2] = func_800752dc(*D_80119790, 6, 1);
    } else {
        D_8011a29c[0] = D_80119754[D_800c76b0.f_215f8][D_800c76b0.f_215fa];
        D_80119ea8[2] = func_800752dc(D_80119774[D_800c76b0.f_215f8][D_800c76b0.f_215fa], 6, 1);
    }
    D_8011a28e = D_800c76b0.f_1827c->f6 << 2;
}

void func_80076480(void) {
    extern s8 D_80119ea8[];

    extern void func_80004cfc(u32, s32, s32, void *);
    extern s8 func_800752dc(u32, s32, s32);
    extern s32 D_800c52dc;
    extern S76480C76b0 D_800c76b0;
    extern s32 D_8011a294[];

    u8 idx = D_800c76b0.f20f6f;

    if (idx != 0xFF) {
        D_80119ed8[0] = (D_800c52dc + 0x3310) & ~0xF;
        func_80004cfc(D_80116f68[idx], D_80119ed8[0], 1, &D_800b9a44);
        func_8004cd88(1);
        if (D_80119ea8[3] >= 0) {
            func_80075608(7, 1);
            D_80119ea8[3] = -1;
        }
        do {
            D_80119ea8[3] = func_800752dc(D_80116ed8[idx], 7, 1);
            D_8011a294[3] = D_80116ff8[idx];
        } while (D_80119ea8[3] == -1);
    }
}

void func_8007659c(void) {

}

void func_800765a4(u16 *arg0) {
    extern S_800c76b0_u8 D_800c76b0;

    s32 i = 0x8E;

    do {
        i--;
        D_800c76b0.arr[i] = arg0[i];
    } while (i != 0);
}

void func_800765e0(void) {
    extern void func_80078ee4(s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;
    extern BgmPair D_800e8b5c[];
    extern BgmPair D_80119e9c;
    extern BgmPair *D_80119ea0;
    extern SoundSlot D_80119ee4[3];

    u32 b0, b1;
    s32 changed;

    D_8011253c[D_80112555]++;
    if ((D_800c76b0.f19A3C & 0x2000) != 0) {
        return;
    }
    D_8011253c[D_80112555]++;
    D_80119ea0 = &D_800e8b5c[D_80117118[D_800c76b0.f215F8]];
    D_80119ea0 += D_800c76b0.f215FA;
    b0 = D_80119ea0->f0;
    b1 = D_80119ea0->f1;
    D_8011253c[D_80112555]++;
    while (D_80119e70 != 0) {
        func_8004cd88(1);
    }
    D_8011253c[D_80112555]++;
    D_80112555++;
    if ((b0 & 0x3F) != (D_80119e9c.f0 & 0x3F)) {
        changed = 1;
        D_8011253c[D_80112555] = 0;
        if ((s8)func_80076c84() != 0) {
            D_80119ee4[0].f1 = 0xFF;
        } else {
            D_80119ee4[0].f1 = b0 >> 6;
        }
        D_8011253c[D_80112555] = 1;
    } else {
        D_8011253c[D_80112555] = 2;
        changed = 0;
        if ((b0 >> 6) != 0) {
            if (D_80119ee4[0].f0 != 0 && D_80119ee4[0].f0 != 0xFF) {
                D_8011253c[D_80112555] = 3;
                func_80078ee4(D_80119ee4[0].f2, 0x7F, 0x5A);
                D_8011253c[D_80112555] = 4;
                D_80119ee4[0].f0 = 0xF;
            }
        } else if (D_80119ee4[0].f0 == 2) {
            if (D_80119ee4[0].f2 >= 0) {
                if (D_80119d84 != 0) {
                    D_8011253c[D_80112555] = 5;
                    func_80078c48(D_80119ee4[0].f2, 0, 1, 0);
                    D_8011253c[D_80112555] = 6;
                }
                D_8011253c[D_80112555] = 7;
                func_80079344(D_80119ee4[0].f2, D_80119ee4[0].f4, D_80119ee4[0].f4);
                D_8011253c[D_80112555] = 8;
            }
            D_80119ee4[0].f1 = 0;
        }
    }
    if ((b1 & 0x3F) != (D_80119e9c.f1 & 0x3F) || changed == 1) {
        D_8011253c[D_80112555] = 9;
        if ((s8)func_80076fd0() != 0) {
            D_80119ee4[1].f1 = 0xFF;
            D_80119ee4[2].f1 = 0xFF;
        } else {
            D_80119ee4[1].f1 = ((b1 & 0xFFFF) >> 6) & 1;
            D_80119ee4[2].f1 = (b1 & 0xFFFF) >> 7;
        }
        D_8011253c[D_80112555] = 0xA;
    } else {
        if (((b1 >> 6) & 1) && D_80119ee4[1].f0 != 0) {
            D_8011253c[D_80112555] = 0xB;
            func_80078ee4(D_80119ee4[1].f2, 0x7F, 0x5A);
            D_8011253c[D_80112555] = 0xC;
        }
        if ((b1 >> 7) != 0 && D_80119ee4[2].f0 != 0) {
            D_8011253c[D_80112555] = 0xD;
            func_80078ee4(D_80119ee4[2].f2, 0x7F, 0x5A);
            D_8011253c[D_80112555] = 0xE;
        }
    }
    D_80112555--;
    D_80119e9c = *D_80119ea0;
}

void func_80076a08(void) {
    extern s16 func_80079418(s8, s32);

    extern void func_80078ee4(s8, s32, s32);
    extern S_800c76b0_u10 D_800c76b0;
    extern u8 D_800e8b5c[];
    extern u8 D_80119e9c[2];
    extern u8 *D_80119ea0;
    extern Entry8 D_80119ee4[3];

    s32 i;
    u8 *p;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    D_80119ea0 = &D_800e8b5c[D_80117118[D_800c76b0.f215F8] * 2];
    p = D_80119ea0 + D_800c76b0.f215FA * 2;
    D_80119ea0 = p;
    if ((p[0] & 0x3F) != (D_80119e9c[0] & 0x3F)) {
        func_80077430(90, 22);
        return;
    }
    if ((p[1] & 0x3F) != (D_80119e9c[1] & 0x3F)) {
        if (D_80119ee4[1].f0 == 1 && func_80079418(D_80119ee4[1].f2, 0) != 0) {
            func_80078ee4(D_80119ee4[1].f2, 127, 90);
            D_80119ee4[1].f0 = 50;
        }
        if (D_80119ee4[2].f0 == 1 && func_80079418(D_80119ee4[2].f2, 0) != 0) {
            func_80078ee4(D_80119ee4[2].f2, 127, 90);
            D_80119ee4[2].f0 = 50;
        }
    }
    i = 90;
    do {
        i--;
        func_8004cd88(1);
    } while (i != 0);
}

void func_80076b70(void) {
    extern S_800c76b0_u11 D_800c76b0;
    extern S_119ee4 D_80119ee4[3];

    if (!(D_800c76b0.f_19a3c & 0x2000)) {
        if (D_80119ee4[0].f1 != 0xFF) {
            if (D_80119ee4[0].f1 == 0) {
                if (D_80119ee4[0].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[0].f2);
                    }
                    D_80119ee4[0].f0 = 1;
                }
            }
        }
        if (D_80119ee4[1].f1 != 0xFF) {
            if (D_80119ee4[1].f1 == 0) {
                if (D_80119ee4[1].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[1].f2);
                    }
                    D_80119ee4[1].f0 = 1;
                }
            }
        }
        if (D_80119ee4[2].f1 != 0xFF) {
            if (D_80119ee4[2].f1 == 0) {
                if (D_80119ee4[2].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[2].f2);
                    }
                    D_80119ee4[2].f0 = 1;
                }
            }
        }
    }
}
