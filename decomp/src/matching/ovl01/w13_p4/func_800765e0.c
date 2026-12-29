typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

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

extern void func_8004cd88(s32);
extern s8 func_80076c84(void);
extern s8 func_80076fd0(void);
extern void func_80078c48(s32, s32, s32, s32);
extern void func_80078ee4(s32, s32, s32);
extern void func_80079344(s32, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern BgmPair D_800e8b5c[];
extern u8 D_8011253c[];
extern u8 D_80112555;
extern u8 D_80117118[];
extern s32 D_80119d84;
extern u8 D_80119e70;
extern BgmPair D_80119e9c;
extern BgmPair *D_80119ea0;
extern SoundSlot D_80119ee4[3];

void func_800765e0(void) {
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
