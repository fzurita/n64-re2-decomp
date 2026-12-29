/* Merged Pure-C TU: ovl01/game/ovl01_mod_203 (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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

extern s32 D_800b9a2c;
extern u16 D_80115f60[];
extern s32 D_80115f88[];
extern u16 D_80115fd8[];
extern s8 D_80119ea8[];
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
extern s32 D_80119ecc[];
extern u8 D_8011a28e;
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
extern u8 D_80119e70;

extern s32 func_80004f98();
extern s32 func_800b2138();
extern void func_8004cd88(s32);
extern void func_80075608(s32, s32);
extern void func_80075ef8(void);
extern s8 func_80076c84(void);
extern s8 func_80076fd0(void);
extern void func_80078c48(s32, s32, s32, s32);
extern void func_80079344(s32, s32, s32);
extern void func_80077430(s32, s32);
extern s16 func_80079418(s8, s32);
extern void func_80078fc0(s32);

void func_80076044(void) {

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
        if (func_80076c84() != 0) {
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
        if (func_80076fd0() != 0) {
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
