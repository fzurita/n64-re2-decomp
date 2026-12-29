/* Merged Pure-C TU: ovl33/ovl33_mod_04 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;
typedef struct {
    u8 pad0[0x4];
    u32 f04_w;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f30;
} Work2;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EWork;
typedef struct {
    u8 pad0[0x19D40];
    EWork *f19D40;
} GState;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[0x40];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u9;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState_u9;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} Target;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target *f19D40;
} GState_u10;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u10;
typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work2_u10;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x28];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
} Target_u11;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target_u11 *f19D40;
} GState_u11;
typedef struct {
    u8 pad[0x1E4];
    s32 unk1E4;
} S_80131550;
typedef struct { u8 pad0[0x2E]; s16 f2E; u8 pad30[2]; u16 f32; u8 pad34[0x30]; u16 f64; } Obj;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0xD];
    u8 fD;
    u8 padE[0x112];
    PosWord f120;
    PosWord f124;
    PosWord f128;
    u8 pad12C[0x14];
    PosWord f140;
    PosWord f144;
    PosWord f148;
    u8 pad14C[0x14];
    s32 f160;
    s32 f164;
    s32 f168;
    u8 pad16C[0x14];
    s32 f180;
    s32 f184;
    s32 f188;
    u8 pad18C[0xA8];
    Part *f234;
    u8 pad238[0x84];
    u16 f2BC;
} Work_u18;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u19;
typedef struct {
    u8 pad0[0x19D38];
    void *unk_19D38[8];
} GlobalC76B0;
typedef struct {
    u32 w[8];
} MATRIX_u20;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u20;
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
    MATRIX_u20 f120;
    MATRIX_u20 f140;
    MATRIX_u20 f160;
    u8 pad180[0x20];
    u8 f1A0;
    u8 f1A1;
    u8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0xC];
    MATRIX_u20 f1B8;
    SVECTOR_u20 f1D8;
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
typedef struct {
    u8 pad0[0x2B4];
    u8 f2B4;
    u8 pad1[9];
    u8 f2BE;
    u8 f2BF;
} Work33_u21;
typedef struct {
    u8 pad0[0x19D40];
    Work33_u21 *unk19D40;
} S_800c76b0;

extern s32 ovl33_D_801672c8;
extern s32 ovl33_D_80167340;
extern s32 ovl33_D_801673c8;
extern s32 ovl33_D_80167440;
extern S_80131550 D_80131550;
extern s32 D_800e1130;
extern u16 D_800e9048[3][3];

extern void func_80077adc(s32, void *);
extern void func_80032b5c(Work_u9 *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80077f30(s32, s32, EnemyWork *);
extern s32 func_800424ec();
extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036734();
extern s32 func_80082674(Work33 *, Work33 *, void *);
extern Work33 *func_80088eec(Work33 *, s32);
extern void func_80052d10(s32, s32, s32, s32);

void ovl33_80165b20(void) {

}

void ovl33_80165b28(void) {

}

void ovl33_80165b30(void *arg0, s32 arg1, s32 arg2) {
    extern void (*ovl33_D_801672b4[])(void *, s32, s32, s32);

    s32 row = *(u8 *)((u8 *)arg0 + 5) - 1;
    s32 col = *(u8 *)((u8 *)arg0 + 0x26E);

    ovl33_D_801672b4[row * 9 + col](arg0, arg1, arg2, col);
}

void ovl33_80165b78(void) {

}

void ovl33_80165b80(void *arg0) {
    extern s32 ovl33_D_801672b4;

    ((s32 (*)()) (&ovl33_D_801672b4)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl33_80165bb4(void) {

}

void ovl33_80165bbc(void) {

}

void ovl33_80165bc4(void *arg0) {
    extern s32 ovl33_D_801672b4;

    ((s32 (*)()) (&ovl33_D_801672b4)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl33_80165bf8(EWork *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, s16 *);
    extern s32 func_80089d54(EWork *, s32, s32, s32);
    extern GState D_800c76b0;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->state.b.b2 = 1;
        arg0->f1E8 = (((arg0->state.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->f26F |= 0x80;
        func_80077adc((((arg0->state.b.b1 & 1) + 1) << 16) | 0x04000001, &arg0->x.l);
        arg0->f25C |= 0x12;
        sv.vy = func_80032d14(arg0->x.s.lo, arg0->z.s.lo, D_800c76b0.f19D40->x.s.lo, D_800c76b0.f19D40->z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        func_80040e58(&sv, &mtx);
        sv.vx = 0x320;
        sv.vy = 0;
        func_8004276c(&mtx, &sv, &arg0->f1E0);
    case 1:
        arg0->state.b.b2 += func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x200);
        arg0->x.l += arg0->f1E0;
        arg0->z.l += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        arg0->state.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}

void ovl33_80165d8c(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void func_80052c6c(s32, s32, s32);
    extern s32 func_80089d54(Work_u9 *, s32, s32, s32);
    extern GState_u9 D_800c76b0;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x02060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        arg0->f00 |= 2;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f206 = 5;
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
    case 2:
        arg0->f28 -= 0x64;
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if ((arg0->f1AC & 1) && arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f1E8 = 0x300;
            arg0->f1E0 = 0;
            func_80077adc(0x04020001, &arg0->f28);
            func_80077adc(0x02290001, &arg0->f28);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x01000300;
            arg0->f04.b.b2 = 4;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->f04.b.b2 = 5;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    }
    func_80032b5c(arg0, 0x800);
}

void ovl33_80165fe8(Work2_u10 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, s16 *);
    extern s32 func_80089d54(Work2_u10 *, s32, s32, s32);
    extern GState_u10 D_800c76b0;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04070700;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
        func_80077adc(0x04020001, &arg0->f28);
        arg0->f25C |= 0x12;
        sv.vy = func_80032d14(((s16 *)&arg0->f28)[1], ((s16 *)&arg0->f30)[1], D_800c76b0.f19D40->f2A, D_800c76b0.f19D40->f32);
        sv.vx = 0;
        sv.vz = 0;
        func_80040e58(&sv, &mtx);
        sv.vx = 0x258;
        sv.vy = 0;
        func_8004276c(&mtx, &sv, &arg0->f1E0);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8 = 0x03000300;
            arg0->f06 = 2;
            arg0->f1F4 = 0xF;
        }
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->f1E8 = 0x01000300;
            arg0->f06 = 3;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->f06 = 4;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            *(s32 *)&arg0->f04 = 0x01000000;
        }
        break;
    }
}

void ovl33_8016624c(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern void func_80040e58(SVECTOR_u11 *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR_u11 *, s16 *);
    extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
    extern GState_u11 D_800c76b0;

    MATRIX sp10;
    SVECTOR_u11 sp30;

    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8.word = 0x05000700;
            arg0->state.b.f06 = 1;
            arg0->f26F |= 0x80;
            func_80077adc(0x04020001, &arg0->f28);
            arg0->f25C |= 0x12;
            sp30.vy = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19D40->f28.h.lo, D_800c76b0.f19D40->f30.h.lo);
            sp30.vx = 0;
            sp30.vz = 0;
            func_80040e58(&sp30, &sp10);
            sp30.vx = 600;
            sp30.vy = 0;
            func_8004276c(&sp10, &sp30, &arg0->f1E0);
        case 1:
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                arg0->f1E8.word = 0x03000300;
                arg0->state.b.f06 = 2;
                arg0->f1F4 = 15;
            }
            arg0->f28.w += arg0->f1E0;
            arg0->f30.w += arg0->f1E4;
            arg0->f1E0 >>= 1;
            arg0->f1E4 >>= 1;
            if (arg0->f1E8.bytes.b1 == 3 || arg0->f1E8.bytes.b1 == 11) {
                func_80077f30(2, 0, arg0);
            }
            break;
        case 2:
            func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                arg0->f1E8.word = 0x01000300;
                arg0->state.b.f06 = 3;
            }
            break;
        case 3:
            if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f1E8.word = 0x06000700;
                arg0->state.b.f06 = 4;
                arg0->f25C = 0;
                arg0->f00 &= ~2;
                arg0->f26F &= 0x7F;
                D_800c76b0.f19A5C &= ~0x40;
            }
            break;
        case 4:
            if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
                arg0->state.word = 0x01000000;
            }
            break;
    }
}

void ovl33_801664dc(void *arg0) {
    ((s32 (*)()) (&ovl33_D_801672c8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl33_80166510(s32 arg0, s32 arg1) {
    extern s32 func_80040e58();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;

    temp_s0 = arg0 + 0x14;
    func_80040e58(arg0 + 0x64, temp_s0);
    temp_s0_2 = arg1 + 0x38;
    func_800424ec(temp_s0, arg1 + 8, temp_s0_2);
    temp_s0_3 = arg1 + 0x1B0;
    func_800424ec(temp_s0_2, arg1 + 0x180, temp_s0_3);
    temp_s0_4 = arg1 + 0x328;
    func_800424ec(temp_s0_3, arg1 + 0x2F8, temp_s0_4);
    func_800424ec(temp_s0_4, arg1 + 0x470, arg1 + 0x4A0);
}

void ovl33_80166598(s32 arg0, s32 arg1) {
    extern s32 func_80040e58();

    func_80040e58(arg1 + 0x58, arg1 + 8);
    func_80040e58(arg1 + 0x1D0, arg1 + 0x180);
    func_80040e58(arg1 + 0x348, arg1 + 0x2F8);
    func_80040e58(arg1 + 0x4C0, arg1 + 0x470);
}

s32 ovl33_801665e8(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl33_D_80167440, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl33_D_801673c8, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl33_D_80167340, arg1)));
}

s32 ovl33_8016664c(s32 arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 n;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_80167340);
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_801673c8);
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_80167440);
    if (D_80131550.unk1E4 != 0) {
        D_80131550.unk1E4 += 1;
        if (D_80131550.unk1E4 == 8) {
            D_80131550.unk1E4 = 0;
        }
        n = (*(s16 *)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0xC8)))) + (4)))) + (0xE)));
        for (var_v1 = 0; var_v1 < n; var_v1++) {
        }
    }
    return func_80036734(arg0, temp_s0);
}

void ovl33_80166704(Obj *arg0, s16 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80032d14(s32, s32, s32, s32);

    s32 target;
    s32 diff;
    u16 cur;

    target = func_80032d14(arg0->f2E, (s16)(-arg0->f32), arg1, (s16)(-arg2));
    cur = arg0->f64;
    diff = (arg3 + (target - cur)) & 0xFFF;
    if (diff < ((s16)arg3 * 2)) {
        arg0->f64 = target;
    } else {
        arg0->f64 = cur - arg3;
        if ((u32)diff < 0x801U) {
            s32 d = arg3 * 2;
            arg0->f64 = (cur - arg3) + d;
            if (d & 1) {
                arg0->f64 = (u16)(arg3 ^ (arg3 >> 1) ^ (arg3 >> 2));
            }
        }
    }
}

void ovl33_801667a4(Work_u18 *arg0) {
    extern s32 func_8004d3a0(void *, void *);

    SVec d;
    Part *p0 = arg0->f234;
    Part *p1 = &p0[1];

    arg0->f120.l = p1->f4C;
    arg0->f124.l = p1->f50;
    arg0->f128.l = p1->f54;
    arg0->f140.l = p0->f4C;
    arg0->f144.l = p0->f50;
    arg0->f148.l = p0->f54;
    d.x = arg0->f140.h.lo - arg0->f120.h.lo;
    d.y = arg0->f144.h.lo - arg0->f124.h.lo;
    d.z = arg0->f148.h.lo - arg0->f128.h.lo;
    arg0->f160 = arg0->f120.l + (d.x >> 2);
    arg0->f164 = arg0->f124.l + (d.y >> 2);
    arg0->f168 = arg0->f128.l + (d.z >> 2);
    arg0->f180 = arg0->f120.l + (d.x >> 1);
    arg0->f184 = arg0->f124.l + (d.y >> 1);
    arg0->f188 = arg0->f128.l + (d.z >> 1);
    arg0->fD = 0xFF;
    arg0->f2BC &= 0xFFF9;
    arg0->f2BC |= func_8004d3a0(&D_800e1130, arg0) << 1;
}

void ovl33_801668ec(void *arg0) {
    extern s32 func_8004d3a0();
    extern GlobalC76B0 D_800c76b0;

    SVECTOR_u19 sp10;
    void *s0;
    u8 *v1;
    u8 *a1;

    s0 = D_800c76b0.unk_19D38[*(u8 *)((s8 *)arg0 + 0x2B4) - 1];
    v1 = *(u8 **)((s8 *)s0 + 0x234);
    a1 = v1 + 0x468;
    *(s32 *)((s8 *)arg0 + 0x120) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x124) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x128) = *(s32 *)(a1 + 0x54);
    a1 = v1 + 0x2F0;
    *(s32 *)((s8 *)arg0 + 0x140) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x144) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x148) = *(s32 *)(a1 + 0x54);
    a1 = v1 + 0x178;
    *(s32 *)((s8 *)arg0 + 0x160) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x164) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x168) = *(s32 *)(a1 + 0x54);
    sp10.vx = *(s16 *)((s8 *)arg0 + 0x142) - *(s16 *)((s8 *)arg0 + 0x162);
    sp10.vy = *(s16 *)((s8 *)arg0 + 0x146) - *(s16 *)((s8 *)arg0 + 0x166);
    sp10.vz = *(s16 *)((s8 *)arg0 + 0x14A) - *(s16 *)((s8 *)arg0 + 0x16A);
    *(s32 *)((s8 *)arg0 + 0x180) = *(s32 *)((s8 *)arg0 + 0x160) + (sp10.vx >> 1);
    *(s32 *)((s8 *)arg0 + 0x184) = *(s32 *)((s8 *)arg0 + 0x164) + (sp10.vy >> 1);
    *(s32 *)((s8 *)arg0 + 0x188) = *(s32 *)((s8 *)arg0 + 0x168) + (sp10.vz >> 1);
    *(u8 *)((s8 *)arg0 + 0xD) = 0xFF;
    *(u16 *)((s8 *)s0 + 0x2BC) &= 0xFFF9;
    *(u16 *)((s8 *)s0 + 0x2BC) |= func_8004d3a0(arg0, &D_800e1130) * 6;
}

Work33 *ovl33_80166a34(s32 arg0, Work33 *arg1) {
    extern GameState D_800c76b0;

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

void ovl33_80166e00(Work33_u21 *arg0) {
    extern void func_80052c6c(s32, s32, s32, Work33_u21 *);
    extern S_800c76b0 D_800c76b0;

    Work33_u21 *p;
    u32 tmp;
    u32 f;

    D_800c76b0.unk19D40->f2BF &= ~(2 << arg0->f2B4);
    tmp = arg0->f2BE;
    if (tmp != 0) {
        arg0->f2BE = tmp - 1;
        p = D_800c76b0.unk19D40;
        tmp = arg0->f2B4;
        f = p->f2BF;
        f |= (2 << tmp);
        p->f2BF = f;
        func_80052c6c(3, 0x82, 0, p);
        func_80052d10(0x19, 0x82, 0, 3);
    } else if ((((u32)arg0 << 1) & 1U) != 0) {
        f = arg0->f2B4;
        arg0->f2BF = f;
    }
}

void ovl33_80166e98(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (0x2BF)))) {
    case 0:
        break;
    case 1:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) & ~0x4000) | 0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 2U;
        (*(u16 *)((s8 *)(arg0) + (0x2C0))) = 0x96U;
    case 2:
        if (--(*(u16 *)((s8 *)(arg0) + (0x2C0))) == 0xFFFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 3U;
        }
        break;
    case 3:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) | 0x4000) & ~0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
        break;
    }
}
