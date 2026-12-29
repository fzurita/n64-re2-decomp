/* Merged Pure-C TU: ovl01/game/ovl01_mod_202 (8 TUs, profile=gcc281_o2_asn64) */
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
extern s32 D_800c52dc;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern s32 D_80119e7c;
extern s32 D_80119e80;
extern s32 D_80119e84;
extern s32 D_80119e88;
extern S_80119ecc D_80119ecc;
extern Pair2 D_80119efc[24];
extern s32 D_8011a2b0[24];
extern u8 D_80119e9c[];
extern u16 D_8011a378;

extern s32 func_80004930(s32);
extern s32 func_80004c9c(s32);
extern s32 func_80004cfc(s32, u32, s32, void *);
extern void *func_8008af80(s32);
extern void func_800aa4f8(void *, void *, void *, void *, void *, f32, f32, f32, s32, s32);
extern s32 func_800ab580(s32, s32, s32, s32, s32, s32);
extern void func_800b2694(S_80119db8 *);
extern void func_800b3f54(s32, s32);
extern void func_800b40c4(s32);
extern void func_80076044();
extern void func_800755c0(void);
extern void func_80078b5c(s32);
extern void func_800790a4(s32);
extern s16 func_80079418(s32, s32);
extern void func_800b202c(s32, s32, s32);
void func_80075c78(void);
void func_80075dbc(void);

void func_800759d8(void) {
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
