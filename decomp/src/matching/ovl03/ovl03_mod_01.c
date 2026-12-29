/* Merged Pure-C TU: ovl03/ovl03_mod_01 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad[0xCD];
    u8 fCD;
} S_e9174;
typedef struct {
    s32 w[5];
    s32 f14;
    s32 w6;
} Block28;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0;
typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xBC];
    s8 fCB;
} S_800e9174;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    u8 pad9[3];
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;
typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
} S_c76b0_u7;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0xA];
    s16 fE;
    s16 f10;
    s16 f12;
} S_160c1c;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad[0x11];
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25E];
        u16 f25E;
        u8 pad260[0x17DC];
        u32 f1A3C;
        u8 pad1A40[0xB];
        u8 f1A4B;
        u8 pad1A4C[0x10];
        u32 f1A5C;
    } s18000;
} GameState;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[8];
    u16 f0E;
    s16 f10;
    s16 f12;
} Ovl03State;
typedef struct {
    u8 pad[5];
    u8 f5;
    u8 f6;
} S_80160c1c_u10;
typedef struct {
    u8 data[0x6EC];
} SaveData;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x7835];
    SaveData f21280;
} S_800c76b0_u11;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GState;
typedef struct {
    u8 pad0[0x2];
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    s8 f09;
    u8 padA[0x2];
    s8 f0C;
} Ovl03Work;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
} S_c1c;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    u32 f19A3C;
} S_c76b0_u13;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x17F0];
        u32 f1A5C;
    } s18000;
} GameState_u14;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    s8 f0D;
} Ovl03State_u14;

extern s32 D_800e90f8;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_8010bfa8;
extern s32 ovl03_D_80160b38;
extern u8 D_800e923f;
extern u8 D_800e9243;
extern s32 D_800c52d8;
extern s32 ovl03_D_80161510;
extern Block28 ovl03_D_80161480;
extern s32 ovl03_D_801614b8;
extern s32 ovl03_D_80161520;
extern void (*ovl03_D_80160b4c[])(void);
extern u8 ovl03_D_80160c1d;
extern s32 D_801317c8;
extern s32 ovl03_D_80160410;
extern u16 ovl03_D_80160b64[];
extern s32 ovl03_D_80160440;
extern s32 ovl03_D_801614e0;
extern s32 ovl03_D_801614e4;
extern s32 D_8010b6f8;
extern s32 ovl03_D_801614e8;
extern s32 ovl03_D_8016150c;

extern s32 func_80052bbc();
extern s32 func_80075c9c();
extern s32 func_8007608c();
extern s32 func_8009f320();
extern void func_80026910(s32);
extern void func_80026980(s32);
extern void ovl03_8015e1d0(void);
extern void func_80043620(void);
extern s32 func_8004cd08();
extern void ovl03_8015fd54();
extern void ovl03_8015c60c(void);
extern void ovl03_8015cae0(void);
extern void ovl03_8015ce7c(void);
extern void ovl03_8015d268(void);
extern s32 ovl03_8015f298();
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void ovl03_8015e670(s32);
extern s32 func_8009bea0(s32);
extern void ovl03_8015e934(s32);
void ovl03_8015b234(void);
void ovl03_8015b26c(void);
void ovl03_8015ba60(void);
void ovl03_8015bc3c(void);
void ovl03_8015be7c(void);
void ovl03_8015c23c(void);

void ovl03_8015b030(void) {
    extern s32 func_8004cd88();
    extern s32 ovl03_8015fc08();
    extern u8 ovl03_D_80160c1c;

    D_800e911c = -1;
    D_800e9120 = -1;
    D_8010bfa8 = 1;
    D_800e90f8 = 1;
    func_80052bbc(0x5000, 0xA02);
    ovl03_D_80160c1c = 0;
    do {
        if ((u8) ovl03_D_80160c1c >= 2U) {
            ovl03_8015fc08();
        }
        ((s32 (*)()) (&ovl03_D_80160b38)[ovl03_D_80160c1c])();
        func_8004cd88(1);
    } while (1);
}

void ovl03_8015b0c8(void) {
    extern s32 func_8004cd88();
    extern S_c76b0 D_800c76b0;
    extern S_e9174 D_800e9174;
    extern u8 ovl03_D_80160c1c;

    func_80075c9c();
    func_8007608c(0x11, 0);
    D_800e9174.fCD = 2;
    func_8004cd88(1);
    if (D_800c76b0.f19A3C & 2) {
        ovl03_8015b234();
        while (D_800e9174.fCD != 0) {
            func_8004cd88(1);
        }
        ovl03_8015b26c();
        func_8009f320(0);
        while (D_800c76b0.f19A3C & 0x200) {
            func_8004cd88(1);
        }
        if (D_800e9243 == 2) {
            D_800c76b0.f19A3C &= ~2;
        }
    } else {
        ovl03_8015b234();
        ovl03_8015b26c();
    }
    D_800e923f = 1;
    if (D_800c76b0.f19A3C & 8) {
        ovl03_D_80160c1c = 3;
        return;
    }
    ovl03_D_80160c1c = 1;
}

void ovl03_8015b234(void) {
    extern s32 func_800479c8();
    extern s32 ovl03_D_8016149c;

    ovl03_D_80161510 = func_800479c8(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
}

void ovl03_8015b26c(void) {
    extern s32 func_800479c8(s32, Block28 *, s32, s32);
    extern Block28 ovl03_D_8016149c;

    s32 r = func_800479c8(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
    ovl03_D_80161480 = ovl03_D_8016149c;
    ovl03_D_80161510 = r;
    ovl03_D_80161480.f14 += 0x100;
    func_80026980(0);
    func_80026910(0x14BA);
}

void ovl03_8015b310(void) {
    extern void func_800274e4(s32, s32);
    extern void func_800274f8(s32, s32, s32, s32);
    extern void func_800275c0(s32, s32, s32, s32);
    extern void func_800479c8(void *, void *, s32, s32);
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;
    extern S_80160c1c ovl03_D_80160c1c;

    func_80026980(0);
    func_800479c8(&ovl03_D_80161520, &ovl03_D_801614b8, 0x14D7, 0);
    D_800e9174.fCB = 1;
    D_800e9174.fE = 0;
    ovl03_D_80160c1c.f16 = -0x2E;
    ovl03_D_80160c1c.f5 = 0;
    ovl03_D_80160c1c.f6 = 0;
    ovl03_D_80160c1c.f7 = 0;
    ovl03_D_80160c1c.f8 = 1;
    ovl03_D_80160c1c.f1 = 0;
    ovl03_D_80160c1c.f2 = 0;
    ovl03_D_80160c1c.f3 = 0;
    ovl03_D_80160c1c.f4 = 0;
    ovl03_D_80160c1c.fE = 0;
    ovl03_D_80160c1c.fC = 0;
    ovl03_D_80160c1c.fD = 0;
    ovl03_D_80160c1c.f14 = 0;
    ovl03_D_80160c1c.f18 = -1;
    if (D_800c76b0.f19A3C & 2) {
        D_800c76b0.f19A3C &= ~2;
        ovl03_8015b26c();
        func_800274f8(0x100, 0, 7, 1);
        func_800275c0(0, 0x7F80, 0, 0);
        ovl03_D_80160c1c.f16 = 0xF0;
        ovl03_D_80160c1c.f1 = 5;
    } else {
        func_800274e4(0, 0);
        ovl03_8015b26c();
        func_800274f8(0x200, 0, 7, 1);
        func_800275c0(0, 0x7C00, 0, 0);
        ovl03_D_80160c1c.f12 = -0x400;
        ovl03_D_80160c1c.f10 = 0x7C00;
        ovl03_D_80160c1c.f1 = 1;
    }
    ovl03_8015e1d0();
    ovl03_D_80160c1c.f0++;
}

void ovl03_8015b488(void) {
    func_80043620();
    ovl03_D_80160b4c[ovl03_D_80160c1d]();
}

void ovl03_8015b4c8(void) {
    func_8004cd08(7);
}

void ovl03_8015b4e4(void) {
    extern s32 func_800274f8();
    extern s32 func_800275c0();
    extern s32 func_8002767c();
    extern f32 func_80077adc();
    extern s32 ovl03_8015fbb8();
    extern S_c76b0_u7 D_800c76b0;
    extern S_160c1c ovl03_D_80160c1c;

    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, (s16)ovl03_D_80160c1c.f10, 0, 0);
    if (func_8002767c(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    if ((D_800c76b0.f1825E & 0x9FF) || (func_8002767c(0) != 0)) {
        if (D_800c76b0.f1825E & 0x9FF) {
            func_80077adc(0x04060000, 0);
        }
        ovl03_D_80160c1c.f12 = -0x1000;
        ovl03_D_80160c1c.fE = 0;
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        ovl03_D_80160c1c.f3 = 0;
    }
    ovl03_8015fbb8();
}

void ovl03_8015b5d0(void) {
    extern void func_800274e4();
    extern S_80160c1c_u8 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f2) {
    case 0:
        func_800274e4(0, 0);
        ovl03_D_80160c1c.f14 = 0x36;
        ovl03_D_80160c1c.f18 = 0x16;
        ovl03_D_80160c1c.f16 = 0;
        ovl03_D_80160c1c.f2 = 1;
    case 1:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    case 2:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    }
    ovl03_8015fd54();
}

void ovl03_8015b678(void) {
    extern void func_80004cfc(u16, void *, u32, void *);
    extern void func_800274f8(s32, s32, s32, s32);
    extern void func_800275c0(s32, s32, s32, s32);
    extern s32 func_8002767c(s32);
    extern void func_8004cd88(s32);
    extern void func_80077adc(s32, s32);
    extern void ovl03_8015fbb8(void);
    extern void ovl03_8015fc08(void);
    extern GameState D_800c76b0;
    extern Ovl03State ovl03_D_80160c1c;

    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, ovl03_D_80160c1c.f10, 0, 0);
    if (func_8002767c(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    ovl03_D_80160c1c.f0E++;
    if (ovl03_D_80160c1c.f0E >= 1800) {
        if (ovl03_D_80160c1c.f0E == 1800) {
            ovl03_D_80160c1c.f12 = 0x100;
            ovl03_D_80160c1c.f10 = 0;
        } else if (func_8002767c(0) != 0) {
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 0, 0);
            D_800c76b0.s18000.f1A3C |= 0x2000;
            if (D_800c76b0.s18000.f1A4B & 1) {
                D_800c76b0.s18000.f1A5C |= 0x80000000;
            } else {
                D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
            }
            func_80004cfc(ovl03_D_80160b64[D_800c76b0.s18000.f1A4B], &D_801317c8, 0x80000000, &ovl03_D_80160410);
            D_800c76b0.s18000.f1A4B++;
            if (D_800c76b0.s18000.f1A4B >= 6) {
                D_800c76b0.s18000.f1A4B = 0;
            }
            ovl03_D_80160c1c.f01 = 3;
        }
        if (D_800c76b0.s18000.f25E & 0x9FF) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f0E = 0;
            ovl03_D_80160c1c.f12 = -0x1000;
            ovl03_D_80160c1c.f03 = 0;
        }
    } else {
        if (D_800c76b0.s18000.f25E != 0) {
            ovl03_D_80160c1c.f0E = 0;
        }
        switch (ovl03_D_80160c1c.f02) {
        case 0:
            ovl03_8015bc3c();
            break;
        case 1:
            ovl03_8015be7c();
            break;
        case 2:
            ovl03_8015d268();
            break;
        case 3:
            ovl03_8015c23c();
            break;
        case 4:
            ovl03_8015cae0();
            break;
        case 5:
            ovl03_8015ce7c();
            break;
        case 6:
            ovl03_D_80160c1c.f01 = ovl03_D_80160c1c.f05 + 2;
            if (ovl03_D_80160c1c.f01 != 4) {
                func_80077adc(0x04000000, 0);
                func_800274f8(0x100, -0x800, 7, 1);
                while (func_8002767c(0) == 0) {
                    ovl03_8015ba60();
                    ovl03_8015fc08();
                    func_8004cd88(1);
                }
                func_800274f8(0x200, 0x800, 7, 1);
                func_800275c0(0, 0x200, 0x1085, 0);
                while (func_8002767c(0) == 0) {
                    ovl03_8015ba60();
                    ovl03_8015fc08();
                    func_8004cd88(1);
                }
            } else {
                func_80077adc(0x04060000, 0);
                func_800274f8(0x200, 0x1800, 7, 1);
                func_800275c0(0, 0x200, 0x1085, 0);
                while (func_8002767c(0) == 0) {
                    ovl03_8015fc08();
                    ovl03_8015ba60();
                    func_8004cd88(1);
                }
            }
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 0xFFFF, 0);
            func_8004cd88(1);
        case 7:
            ovl03_8015c60c();
            break;
        }
    }
    ovl03_8015fbb8();
}

void ovl03_8015ba60(void) {
    extern s32 ovl03_8015e384();
    extern s32 ovl03_8015fbb8();
    extern S_80160c1c_u10 ovl03_D_80160c1c;

    ovl03_8015fbb8();
    if (ovl03_D_80160c1c.f5 == 1) {
        ovl03_8015f298(ovl03_D_80160c1c.f6);
        ovl03_8015e384(1, 1, 0x1B, 0);
    } else {
        ovl03_8015e384(ovl03_D_80160c1c.f6, ovl03_D_80160c1c.f6, 0, 0);
    }
}

void ovl03_8015bac8(void) {
    extern void func_80004cfc(s32, void *, s32, void *);
    extern S_800c76b0_u11 D_800c76b0;

    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = D_800c52d8;
    D_800c76b0.f18284 = raw;
    buf = (SaveData *)((raw + 7) & ~7);
    func_80004cfc(0x1F94, buf, 0, &ovl03_D_80160440);
    saved = D_800c76b0.f21280.data[0x6E2];
    buf += D_800c76b0.f19A4A;
    D_800c76b0.f21280 = *buf;
    D_800c76b0.f21280.data[0x6E2] = saved;
}

void ovl03_8015bc3c(void) {
    extern void func_80077adc(s32, s32);
    extern void ovl03_8015e384(s32, s32, s32, s32);
    extern GState D_800c76b0;
    extern Ovl03Work ovl03_D_80160c1c;

    D_800c76b0.f19A3C &= ~0x20;
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        if (D_800c76b0.f19A3C < 0) {
            if ((D_800c76b0.f1825C & 0x4000) && ovl03_D_80160c1c.f06 < 2) {
                ovl03_D_80160c1c.f06++;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.f1825C & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 > 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        ovl03_8015e384(ovl03_D_80160c1c.f06, 0, 0, 0);
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            switch (ovl03_D_80160c1c.f06) {
            case 0:
                ovl03_D_80160c1c.f05 = 0;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                func_80052bd0(7, 0);
                func_80052c6c(9, 0xFF, 0);
                func_80052d10(4, 0xFF, 0x3C, 0xA);
                break;
            case 1:
                func_80077adc(0x04060000, 0);
                ovl03_D_80160c1c.f06 = 0;
                ovl03_D_80160c1c.f02 = 1;
                ovl03_D_80160c1c.f03 = 0;
                ovl03_D_80160c1c.f0C = 0;
                break;
            case 2:
                ovl03_D_80160c1c.f05 = 2;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                break;
            }
        }
        break;
    }
}

void ovl03_8015be7c(void) {
    extern void func_80077adc(u32, s32);
    extern void ovl03_8015e384(s32, s32, s32, s32);
    extern S_c76b0_u13 D_800c76b0;
    extern S_c1c ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e0 = 0;
        ovl03_D_80160c1c.f03 = 1;
        ovl03_D_801614e4 = ovl03_D_80160c1c.f0D;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if ((D_800c76b0.f1825E & 0x4000) && ovl03_D_80160c1c.f06 == 0) {
            ovl03_D_80160c1c.f06++;
            func_80077adc(0x04040000, 0);
        }
        if ((D_800c76b0.f1825E & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
            ovl03_D_80160c1c.f06--;
            func_80077adc(0x04040000, 0);
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.f1825E & 0x8000) && ovl03_D_80160c1c.f0D == 1) {
                ovl03_D_80160c1c.f0D = 0;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.f1825E & 0x2000) && ovl03_D_80160c1c.f0D == 0) {
                ovl03_D_80160c1c.f0D = 1;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
            ovl03_D_80160c1c.f0D = ovl03_D_801614e4;
        }
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                if (ovl03_D_80160c1c.f0D == 1) {
                    D_800c76b0.f19A3C |= 0x20;
                }
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 3;
                func_80077adc(0x04060000, 0);
                func_80052bd0(7, 0);
                func_80052c6c(9, 0xFF, 0);
                func_80052d10(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case 3:
        ovl03_D_801614e0 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        if (--ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }

    ovl03_8015e670(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_801614e0);
}

void ovl03_8015c23c(void) {
    extern void func_80077adc(s32, s32);
    extern void ovl03_8015e384(s32, s32, s32, s32);
    extern GameState_u14 D_800c76b0;
    extern Ovl03State_u14 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_8016150c = 0;
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e8 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                func_80077adc(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                func_80077adc(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.s18000.f25E & 0x8000) && ovl03_D_8016150c != 0) {
                ovl03_D_8016150c--;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.s18000.f25E & 0x2000) && ovl03_D_8016150c == 0) {
                ovl03_D_8016150c = 1;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                if (func_8009bea0(D_8010b6f8) & 1) {
                    ovl03_D_80160c1c.f02 = 7;
                } else {
                    ovl03_D_80160c1c.f02 = 4;
                }
                if (ovl03_D_8016150c & 1) {
                    D_800c76b0.s18000.f1A5C |= 0x80000000;
                } else {
                    D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
                }
                func_80077adc(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614e8 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    ovl03_8015e934(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_801614e8);
}
