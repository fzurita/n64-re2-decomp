/* Merged Pure-C TU: ovl10/ovl10_mod_01 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x3];
    u8 f08;
} SubWork;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x247];
    SubWork *f19CD0;
    u8 pad19CD4[0x68];
    SubWork *f19D3C;
    u8 pad19D40[0x7C22];
    u8 f21962;
} GState;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
} Ovl10Work;
typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
} SubWork_u2;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x26C];
    SubWork_u2 *f19CD0;
} GState_u2;
typedef struct {
    /* 0x00 */ s16 f00;
    /* 0x02 */ u16 f02;
    /* 0x04 */ s16 f04;
    /* 0x06 */ s16 f06;
    /* 0x08 */ u8 pad08[0x2C];
    /* 0x34 */ s8 f34;
    /* 0x35 */ s8 f35;
    /* 0x36 */ s16 f36;
    /* 0x38 */ u16 f38;
} Ovl10Work_u2;
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[0x34];
    s16 unk38;
} Ovl10Struct;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u8 pad08[0x2C];
    u8 f34;
} Ovl10State;
typedef struct {
    u32 f00;
    u8 pad04[0x6C];
    void *f70;
    u8 pad74[0x2F4];
} Work368;
typedef struct {
    u8 pad0[2];
    u8 f02;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
    u8 pad19A84[0x24C];
    u8 *f19CD0;
    u8 pad19CD4[0x574];
    Work368 f1A248[2];
    u8 pad1A918[0x704A];
    u8 f21962;
} GState_u4;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
} Matrix;
typedef struct {
    u8 pad0[0x38];
    Matrix mat;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
} Work;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part *f19CB4;
    u8 pad19CB8[0x18];
    Work *f19CD0;
    u8 pad19CD4[0x68];
    Work *f19D3C;
} GState_u5;
typedef struct {
    s32 f00;
    s32 f04;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    u16 f10;
    s16 f12;
    u16 pad14;
    s16 f16;
    s16 f18;
    u16 pad1A;
} CutData;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} CamWork;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    CamWork cam;
    u8 pad24[4];
    s32 f28;
    u16 f2C;
    u16 f2E;
    s32 f30;
    u8 f34;
    u8 pad35;
    s16 f36;
    u8 pad38[4];
    CutData *f3C;
} Ovl10Work_u5;
typedef struct {
    u8 pad0[0x19AE6];
    u16 unk19AE6;
    u8 pad1[0x1CC];
    u8 *unk19CB4;
} S_800c76b0;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u16 f2C;
    s16 f2E;
    s32 f30;
    s16 f34;
    s16 f36;
    s32 f38;
    void *f3C;
} S_ovl10;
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
typedef struct {
    u8 pad00;
    u8 f01;
    u8 pad02[2];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 pad0D[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} Light;
typedef struct {
    u8 pad00[0x2C];
    Light *lights;
} LightTbl;
typedef struct {
    u8 pad00[0x12];
    u16 f12;
    u16 pad14;
    u16 f16;
    u16 pad18;
    u16 f1A;
} Ovl10Dat;
typedef struct {
    u8 pad00[0x16];
    u16 f16;
    u16 pad18;
    u16 f1A;
    u16 pad1C;
    u16 f1E;
} Mat;
typedef struct {
    u8 pad00[0x38];
    Mat mat;
} Obj;
typedef struct {
    u8 pad00[0x1827C];
    LightTbl *f1827C;
    u8 pad18280[0x1A34];
    Obj *f19CB4;
    u8 pad19CB8[0x7944];
    s16 f215FC;
} GState_u8;

extern u8 ovl10_D_8017e758;
extern void (*ovl10_D_8017e6e4[])(void);
extern u16 ovl10_D_8017e702;
extern s32 D_80115440;
extern void *D_8011a718;
extern u16 ovl10_D_8017e510[];
extern u8 ovl10_D_8017e6d4[];
extern s32 D_800e9028;
extern s32 D_800e1130;
extern PlayerArea D_800e1158;
extern Ovl10Dat ovl10_D_8017e708;

extern void func_8004cd88(s32);
extern void func_80004a6c(s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80026a98(void);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s16, s32, s32);
extern void func_80038f7c(void);
extern void func_80038ff0(void);
extern void func_80052c6c(s32, s32, s32);
extern void func_800777d8(u32);
extern void ovl10_8017e150(void);
extern u8 func_80033144(void *, Work *);
extern s32 func_80040bb4(s32);
void ovl10_8017b4f8(void);
void ovl10_8017bb20(void);
void ovl10_8017bdb0(void);
void ovl10_8017be6c(void);
void ovl10_8017c168(void);

void ovl10_8017b410(void) {
    extern GState D_800c76b0;
    extern Ovl10Work ovl10_D_8017e700;

    ovl10_D_8017e700.f02 = 0;
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e758 = D_800c76b0.f19CD0->f08;
    if (D_800c76b0.f19A5C & 0x10000000) {
        if (D_800c76b0.f19D3C->f04 == 3) {
            if (D_800c76b0.f19D3C->f08 & 4) {
                ovl10_D_8017e758 = 0xF;
            } else {
                ovl10_D_8017e758 = 0xE;
            }
        }
    } else {
        ovl10_D_8017e758 = D_800c76b0.f19A88;
    }
    if ((((D_800c76b0.f21962 & 0xC) >> 3) == 0) || (ovl10_D_8017e758 == 0xF)) {
        D_800c76b0.f19A3C &= ~0x100;
    }
    while (1) {
        ovl10_8017b4f8();
        func_8004cd88(1);
    }
}

void ovl10_8017b4f8(void) {
    ovl10_D_8017e6e4[ovl10_D_8017e702]();
}

void ovl10_8017b530(void) {
    extern GState_u2 D_800c76b0;
    extern Ovl10Work_u2 ovl10_D_8017e700;

    s8 idx = 0xE;

    ovl10_D_8017e700.f06 = 0x400;
    ovl10_D_8017e700.f00 = 0;
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f34 = 0;
    ovl10_D_8017e700.f36 = 0;
    ovl10_D_8017e700.f35 = 0;
    if (D_800c76b0.f19A3C & 0x100) {
        u8 c = D_800c76b0.f19CD0->f08;
        if (c == 0x34 && !(D_800c76b0.f19CD0->f1AA & 1)) {
            idx = 0xF;
        } else if (c < 0x20) {
            idx = 1;
        } else {
            if (c == 0x39) {
                c = 0x2E;
            }
            while (ovl10_D_8017e6d4[idx] != c && idx > 0) {
                idx--;
            }
        }
        ovl10_D_8017e700.f38 = ovl10_D_8017e510[idx];
    }
    D_800c76b0.f19A60 |= 0x02000000;
    D_800c76b0.f19A5C |= 0x140;
    if (D_800c76b0.f19A3C & 4) {
        D_8011a718 = &D_80115440;
        func_80004a6c(1, 0);
        D_800c76b0.f19A5C |= 0x20;
        func_80052bd0(5, 5);
        func_80052bd0(5, 0xF);
        func_80052bd0(0xA, 0x19);
        func_80052d10(0x28, 0xC8, 0xFA, 5);
    } else {
        D_800c76b0.f19A5C &= ~0x08000000;
    }
    ovl10_D_8017e700.f02 += 2;
}

void ovl10_8017b710(void) {
    extern Ovl10Struct ovl10_D_8017e700;

    if (--ovl10_D_8017e700.unk38 < 0) {
        ovl10_D_8017e700.unk2++;
    }
}

void ovl10_8017b744(void) {
    extern GState_u4 D_800c76b0;
    extern Ovl10State ovl10_D_8017e700;

    u32 i;

    if (ovl10_D_8017e700.f06 < 0x7FFFU) {
        ovl10_D_8017e700.f04 += ovl10_D_8017e700.f00;
        if (D_800c76b0.f19A3C & 0x100) {
            ovl10_D_8017e700.f00 += 0x18;
        } else {
            ovl10_D_8017e700.f00 += 2;
        }
        if (++ovl10_D_8017e700.f34 < 3U) {
            D_800c76b0.f19A60 |= 0xFF000000U;
        } else {
            ovl10_D_8017e700.f34 = 0;
            D_800c76b0.f19A60 ^= 0xFC000000U;
            func_800777d8(0x02000000U);
            func_800777d8(0x12000000U);
            func_800777d8(0x22000000U);
        }
        ovl10_D_8017e700.f06 += ovl10_D_8017e700.f04;
        if (ovl10_D_8017e700.f06 >= 0x7FFFU) {
            ovl10_D_8017e700.f06 = 0x7FFF;
            if (D_800c76b0.f19A3C & 4) {
                if (D_800c76b0.f19A5C & 0x20) {
                    func_80052c6c(1, 0xFA, 0);
                    ovl10_D_8017e700.f04 = 1;
                    ovl10_D_8017e700.f00 = 0;
                    ovl10_D_8017e700.f06 = 0x7FFE;
                } else {
                    func_80052d10(0x3C, 0xFA, 0x78, 0);
                }
            }
        }
        func_800274f8(0x100, 0, 7, 3);
        func_800275c0(0, ovl10_D_8017e700.f06, 0xFFFF, 0);
        return;
    }

    ovl10_D_8017e700.f34 = 0;
    ovl10_8017e150();
    D_800c76b0.f19A3C |= 0x100000;
    func_800274e4(4, 0);
    func_80026a98();
    func_8004cd88(1);
    if ((D_800c76b0.f19A3C & 4) || (((D_800c76b0.f21962 & 0xC) >> 3) == 0)) {
        func_80038ff0();
    } else {
        func_80038f7c();
    }
    D_800c76b0.f19A80 |= 8;
    {
        u8 cnt = D_800c76b0.f1827C->f02;
        for (i = 0; i < cnt; i++) {
            D_800c76b0.f1A248[i].f00 |= 0x80000;
        }
    }
    if (D_800c76b0.f19CD0[8] == 0x23) {
        if (D_800c76b0.f1A248[1].f70 != &D_800e9028) {
            D_800c76b0.f1A248[1].f00 &= ~0x80000;
        }
    }
    if (D_800c76b0.f19A3C & 0x100) {
        ovl10_8017bb20();
    } else {
        ovl10_8017bdb0();
    }
    func_8004cd88(1);
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f02 += (D_800c76b0.f19A3C & 0x100) ? 1 : 2;
    D_800c76b0.f19A60 &= 0x03FFFFFF;
    if (!(ovl10_D_8017e700.f34 & 1)) {
        D_800c76b0.f19A60 |= 0x40000000U;
    } else {
        D_800c76b0.f19A60 |= 0x80000000U;
    }
    func_800274f8(0x100, -0xBBC, 7, 3);
}

void ovl10_8017bb20(void) {
    extern void ovl10_8017c234(void);
    extern void ovl10_8017c664(void);
    extern GState_u5 D_800c76b0;
    extern CutData ovl10_D_8017e530[];
    extern Ovl10Work_u5 ovl10_D_8017e700;

    s8 idx = 0xE;
    u8 c;
    CutData *cd;
    Matrix *m;

    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f2E = 0;
    c = D_800c76b0.f19CD0->f08;
    if (c == 0x34 && !(D_800c76b0.f19CD0->f1AA & 1)) {
        c = 0x33;
    }
    if (c == 0x39) {
        c = 0x2E;
    }
    while (ovl10_D_8017e6d4[idx] != c && idx > 0) {
        idx--;
    }
    cd = &ovl10_D_8017e530[idx];
    ovl10_D_8017e700.f3C = cd;
    ovl10_D_8017e700.f28 = cd->f00;
    ovl10_D_8017e700.f30 = cd->f04;
    ovl10_D_8017e700.f2C = D_800c76b0.f19AE6 & 0xFFF;
    if (func_80033144(&D_800e1130, D_800c76b0.f19CD0)) {
        ovl10_D_8017e700.f2C += cd->f0C;
        ovl10_D_8017e700.f2E = cd->f0A;
    } else {
        ovl10_D_8017e700.f2C += cd->f10;
        ovl10_D_8017e700.f2E = cd->f0E;
    }
    switch (cd->f16) {
    case 0:
        if (!(ovl10_D_8017e700.f34 & 1)) {
            m = &D_800c76b0.f19CB4[cd->f18].mat;
        } else {
            m = &D_800c76b0.f19D3C->f234[cd->f18].mat;
        }
        break;
    case 1:
        m = &D_800c76b0.f19CD0->f234[cd->f18].mat;
        break;
    }
    {
        CamWork *cam = &ovl10_D_8017e700.cam;
        cam->f08 = m->f18 + cd->f12;
        ovl10_D_8017e700.f00 = cd->f08;
        ovl10_D_8017e700.f36 = 0;
        cam->f10 = m->f14;
        cam->f18 = m->f1C;
        cam->f14 = m->f18 - 0x12C;
    }
    ovl10_8017c234();
    ovl10_8017be6c();
    ovl10_8017c168();
    ovl10_8017c664();
}

void ovl10_8017bdb0(void) {
    extern s32 ovl10_8017c234();
    extern s32 ovl10_8017c664();
    extern S_800c76b0 D_800c76b0;
    extern s32 ovl10_D_8017e530;
    extern S_ovl10 ovl10_D_8017e700;

    u8 *temp_a1;
    s32 *temp_a0;
    s32 rot;

    ovl10_D_8017e700.f28 = 0xBB8;
    ovl10_D_8017e700.f4 = 0;
    ovl10_D_8017e700.f30 = 0;
    ovl10_D_8017e700.f0 = 8;
    ovl10_D_8017e700.f36 = 1;
    ovl10_D_8017e700.f2E = 0x10;
    rot = D_800c76b0.unk19AE6;
    temp_a1 = D_800c76b0.unk19CB4 + 0x38;
    ovl10_D_8017e700.f3C = &ovl10_D_8017e530;
    ovl10_D_8017e700.f2C = (u16)rot;
    temp_a0 = &ovl10_D_8017e700.f8;
    temp_a0[2] = *(s32 *)(temp_a1 + 0x18) - 0x3E8;
    temp_a0[4] = *(s32 *)(temp_a1 + 0x14);
    temp_a0[6] = *(s32 *)(temp_a1 + 0x1C);
    temp_a0[5] = *(s32 *)(temp_a1 + 0x18) - 0x12C;
    ovl10_8017c234(temp_a0, temp_a1, rot);
    ovl10_8017be6c();
    ovl10_8017c168();
    ovl10_8017c664();
}

void ovl10_8017be6c(void) {
    extern GameState D_800c76b0;
    extern Ovl10Data ovl10_D_8017e700;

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

void ovl10_8017c168(void) {
    extern GState_u8 D_800c76b0;

    Ovl10Dat *d = &ovl10_D_8017e708;
    Light *p;
    Mat *m;

    p = &D_800c76b0.f1827C->lights[D_800c76b0.f215FC];
    m = &D_800c76b0.f19CB4->mat;
    p->f1C = d->f12 + 500;
    p->f1E = d->f16 + 3000;
    p->f20 = d->f1A + 500;
    p->f0A = 132;
    p->f0B = 132;
    p->f0C = 132;
    p->f26 = 8000;
    p->f10 = m->f16;
    p->f12 = m->f1A - 300;
    p->f14 = m->f1E;
    p->f04 = 120;
    p->f05 = 120;
    p->f06 = 120;
    p->f22 = 4000;
    p->f01 = 0;
    p->f07 = 0;
    p->f08 = 0;
    p->f09 = 0;
}
