typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0xA4];
    u32 *f250;
} Work10;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x288];
    Work10 *enemies[1];
} PlayerArea;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        Work10 **f28C;
        u8 pad290[0x17AC];
        u32 f1A3C;
        u8 pad1A40[0x40];
        u32 f1A80;
        u8 pad1A84[0x24C];
        u32 *f1CD0;
        u8 pad1CD4[0x68];
        Work10 *f1D3C;
        u8 pad1D40[0x62C0];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;

typedef struct {
    u8 pad0[0x34];
    u8 f34;
} Ovl10Data;

extern s32 func_80040bb4(s32);
extern GameState D_800c76b0;
extern PlayerArea D_800e1158;
extern Ovl10Data ovl10_D_8017e700;
extern u8 ovl10_D_8017e758;

void ovl10_8017be6c(void) {
    Work10 **p;
    Work10 *w;

    if ((D_800c76b0.s18000.f1A3C & 4) || (((u32)(D_800c76b0.s20000.f1962 & 0xC) >> 3) == 0) || ovl10_D_8017e758 == 0xF) {
        for (p = D_800e1158.enemies; p != D_800c76b0.s18000.f28C; p++) {
            w = *p;
            if (w->f00 & 1) {
                w->f00 |= 0x80000;
            }
        }
        D_800c76b0.s18000.f1A80 |= 0x80000;
    } else {
        for (p = D_800e1158.enemies; p != D_800c76b0.s18000.f28C; p++) {
            w = *p;
            if (w->f00 & 1) {
                if (w->f1AA & 0xC400) {
                    w->f00 |= 0x80000;
                } else if (!(ovl10_D_8017e700.f34 & 1)) {
                    s32 dx = D_800e1158.f00 - w->f28;
                    s32 dz = D_800e1158.f08 - w->f30;
                    if (func_80040bb4(dx * dx + dz * dz) >= 0x1C21) {
                        if (w->f08 != 0x29) {
                            w->f00 |= 0x80000;
                        }
                    } else {
                        w->f00 |= 8;
                    }
                } else {
                    s32 dx = D_800c76b0.s18000.f1D3C->f28 - w->f28;
                    s32 dz = D_800c76b0.s18000.f1D3C->f30 - w->f30;
                    if (func_80040bb4(dx * dx + dz * dz) >= 0x1C21) {
                        if (w->f08 != 0x29) {
                            w->f00 |= 0x80000;
                        }
                    } else {
                        w->f00 |= 8;
                    }
                }
            }
        }
        if (!(ovl10_D_8017e700.f34 & 1)) {
            *D_800c76b0.s18000.f1CD0 &= ~0x80000;
            *D_800c76b0.s18000.f1CD0 |= 8;
        } else {
            *D_800c76b0.s18000.f1D3C->f250 &= ~0x80000;
            *D_800c76b0.s18000.f1D3C->f250 |= 8;
            D_800c76b0.s18000.f1A80 |= 0x80000;
            D_800c76b0.s18000.f1D3C->f00 &= ~0x80000;
        }
    }
}
