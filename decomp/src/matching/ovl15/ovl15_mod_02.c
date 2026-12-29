/* Merged Pure-C TU: ovl15/ovl15_mod_02 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19A8E - 0x19A60];
    u16 f19A8E;
    u8 pad2[0x19CEF - 0x19A90];
    u8 f19CEF;
} S_800c76b0;
typedef struct {
    u8 pad00[0x1F4];
    s16 f1F4;
    u8 pad1F6[0xCA];
    s8 f2C0;
    u8 pad2C1[3];
    u16 f2C4;
    u16 f2C6;
} Work;
typedef struct {
    u8 pad0[0x19A85];
    u8 unk_19A85;
    u8 pad1[0x19A8E - 0x19A86];
    u16 unk_19A8E;
    u8 pad2[0x19CD0 - 0x19A90];
    void *unk_19CD0;
    u8 pad3[0x19CEF - 0x19CD4];
    u8 unk_19CEF;
} GlobalC76B0;
typedef struct {
    s32 unk_0;
    s32 unk_4;
} GlobalE1130;
typedef struct {
    u8 pad0[0x19A80];
    s32 f_19A80;
    u8 pad1[0x19AA8 - 0x19A84];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CD0 - 0x19C74];
    void *f_19CD0;
    u8 pad4[0x19CEF - 0x19CD4];
    u8 f_19CEF;
} GlobalC76B0_u3;
typedef struct {
    s32 f_0;
    u8 pad0[0x230];
    u8 *f_234;
    u8 pad1[0x7C];
    u16 f_2B4;
    u8 pad2[0x12];
    s8 f_2C8;
} Work_u3;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0x3C];
    s32 f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x65];
    u8 f2C2;
    u8 pad2C3;
    u16 f2C4;
    u16 f2C6;
} Work15;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    MATRIX f44;
    s32 f64;
    u8 pad68[8];
    s32 f70;
} Player15;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x212];
    s16 unk19C72;
    u8 pad2[0x7988];
    s16 unk215FC;
} S_800c76b0_u8;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x20];
        u32 f1A80;
    } s18000;
    u8 pad19A84[0x657C];
    struct {
        u8 pad00[0x15FC];
        s16 f15FC;
    } s20000;
} GameState;
typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    s32 f44;
    u8 pad48[0x10];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
    void *f70;
    u8 pad74[0x702C];
    s32 f70A0;
} CutWork;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x1D];
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u8 pad214[0x20];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[1];
    s8 f2C2;
    s8 f2C3;
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} Work_u11;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x5B];
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work_u12;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x1C];
    s32 f19A80;
} GState;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
} GState_u13;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xE4];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x30];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0xE];
    u16 f1AA;
    u8 pad1AC[0x60];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work_u13;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x17C];
    s32 f1A4;
    u8 pad1A8[0x40];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
} Work_u19;
typedef struct {
    u8 pad00[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x28B];
    u8 f19CEF;
} GState_u19;
typedef struct {
    u8 pad[0x19A3C];
    s32 unk19A3C;
} S_800c76b0_u20;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x28];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u22;

extern s32 D_800e1130;
extern s32 D_800e8d00;
extern s32 ovl15_D_80166110;
extern s32 ovl15_D_801660d0;
extern s32 ovl15_D_801660f0;
extern s32 D_800e8eb8;
extern s32 D_800e9028;
extern u8 D_800e9182;
extern s32 ovl15_D_80166350;
extern s16 ovl15_D_80166352;
extern s16 ovl15_D_80166354;
extern s32 D_800e90f8;
extern s32 ovl15_D_80166124;

extern s32 func_80033144();
extern s32 ovl15_8016525c();
extern s32 ovl15_801656e4();
extern s32 func_80040bb4();
extern void func_80049ff8(s32, MATRIX *, MATRIX *);
extern void func_80082200(void *, s32, s32);
extern s32 func_80033604();
extern s32 ovl15_80165364();
extern void func_80050f38(CutWork *);
extern void func_80052bd0(s32, s32);
extern void func_80083c14(s32);
extern void ovl15_80164d08(Work_u11 *, s32);
extern void ovl15_80165814(Work_u11 *);
extern void ovl15_80165c54(Work_u11 *, void *);
extern void func_8003331c(Work_u19 *, s32, s32, s32);
extern s16 func_80032d14();
extern s32 ovl15_80164e5c();
s32 ovl15_80162fdc(void *arg0);
s32 ovl15_801635d0(s32 arg0, s32 arg1, s32 arg2);
s32 ovl15_80163698(s32 arg0, s32 arg1, s32 arg2);

void ovl15_80162d84(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    u8 temp_v1;

    if ((D_800c76b0.f19A8E != 0) && !(D_800c76b0.f19A5C & 0x10) && (D_800c76b0.f19CEF == 0) && ((*(s8 *)((s8 *)(arg0) + (0x2C0))) == 0) && !((*(u8 *)((s8 *)(arg0) + (0x25C))) & 4) && ((temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C2))), (temp_v1 == 0)) || (temp_v1 == 7))) {
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    }
}

void ovl15_80162e00(Work *arg0) {
    s32 pad[2];

    switch (arg0->f2C0) {
    case 0:
        break;
    case 1:
        arg0->f1F4 = 0;
        arg0->f2C0++;
    case 2:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_801635d0(4, arg0->f1F4, 0x14);
        arg0->f2C4 += ovl15_801635d0(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 3:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_80163698(4, arg0->f1F4, 0x14);
        arg0->f2C4 += ovl15_80163698(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 4:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_801635d0(3, arg0->f1F4, -0x14);
        arg0->f2C4 += ovl15_801635d0(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        ovl15_80162fdc(arg0);
        break;
    case 5:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_80163698(3, arg0->f1F4, -0x14);
        arg0->f2C4 += ovl15_80163698(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0 = 0;
        }
        ovl15_80162fdc(arg0);
        break;
    }
}

s32 ovl15_80162fdc(void *arg0) {
    extern s32 func_80032ef4();
    extern GlobalC76B0 D_800c76b0;
    extern u32 D_800e1134;

    if (D_800c76b0.unk_19A8E != 0 && D_800c76b0.unk_19CEF == 0) {
        D_800c76b0.unk_19CD0 = arg0;
        D_800e1134 = 0x05020000;
        if (func_80033144(arg0, &D_800e1130) & 0xFF) {
            D_800c76b0.unk_19A85 += 1;
        }
        if (*(s32 *)((s8 *)arg0 + 0x30) >= -0x2327) {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0x800, 0x600);
            }
        } else if (*(s32 *)((s8 *)arg0 + 0x28) >= -0x3CEF) {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0x800, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0, 0x600);
            }
        } else {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0xC00, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0x400, 0x600);
            }
        }
        ovl15_8016525c((*(u16 *)((s8 *)arg0 + 0x2B4) & 0x20) ? 0x1E : 0x3C);
        *(s8 *)((s8 *)arg0 + 0x2D4) = 0x46;
        *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        ovl15_801656e4(arg0);
    }
}

void ovl15_80163138(Work_u3 *arg0) {
    extern GlobalC76B0_u3 D_800c76b0;
    extern s32 D_800e1134;

    u8 *p;
    s32 dx;
    s32 dz;

    p = arg0->f_234;
    if (D_800c76b0.f_19CEF == 0) {
        dx = D_800c76b0.f_19AA8 - *(s32 *)(p + 0x4C);
        dz = D_800c76b0.f_19AB0 - *(s32 *)(p + 0x54);
        if (func_80040bb4(dx * dx + dz * dz) < 0x1450) {
            arg0->f_2C8 = 8;
            arg0->f_2B4 |= 2;
            D_800c76b0.f_19CD0 = arg0;
            D_800e1134 = 0x05010000;
            arg0->f_0 |= 0x100A;
            D_800c76b0.f_19C72 = -1;
            D_800c76b0.f_19A80 |= 0x1008;
            D_800c76b0.f_19CEF |= 0x80;
        }
    }
}

s32 ovl15_80163210(Work15 *arg0) {
    extern void func_80036b2c(s32 *, s32, s32);
    extern void func_80083758(void *, s32);
    extern void func_800838c0(s32 *, s32 *, MATRIX *, SVECTOR *);
    extern Player15 D_800e1c60;

    MATRIX mat;
    s32 pad[4];
    SVECTOR sv;
    s32 pad2[2];
    Player15 *p;
    s32 s0;

    s0 = arg0->f234;
    p = &D_800e1c60;
    func_80082200(&sv, 0, sizeof(SVECTOR));
    switch (arg0->f2C2) {
    case 0:
        break;
    case 1:
        arg0->f1F6 = 0;
        func_80083758(&D_800e8d00, 0x1D);
        arg0->f2C2++;
    case 2:
        arg0->f2C6 += ovl15_801635d0(13, arg0->f1F6, 240);
        arg0->f2C4 += ovl15_801635d0(13, arg0->f1F6, -320);
        arg0->f1F6++;
        if (p->f30 - arg0->f30 < 8100) {
            p->f30 = arg0->f30 + 8100;
        }
        if (arg0->f1F6 == 13) {
            s32 a0 = s0 + 0x908;
            arg0->f1F6 = 0;
            p->f70 = a0;
            arg0->f25C &= ~4;
            func_80049ff8(a0, &p->f44, &mat);
            p->f28 = mat.t[0];
            p->f2C = mat.t[1];
            p->f30 = mat.t[2];
            p->f44 = mat;
            func_800838c0(&p->f28, &p->f64, &p->f44, &sv);
            arg0->f2C2++;
        }
        break;
    case 3:
        arg0->f2C6 += ovl15_801635d0(6, arg0->f1F6, -140);
        arg0->f2C4 += ovl15_801635d0(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 70);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 4:
        arg0->f2C6 += ovl15_80163698(6, arg0->f1F6, -140);
        arg0->f2C4 += ovl15_80163698(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 145);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 25);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 5:
        arg0->f2C6 += ovl15_801635d0(7, arg0->f1F6, 75);
        arg0->f2C4 += ovl15_801635d0(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 55);
        }
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 6:
        arg0->f2C6 += ovl15_80163698(7, arg0->f1F6, 75);
        arg0->f2C4 += ovl15_80163698(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 7:
        if (p->f28 != 1750) {
            func_80036b2c(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            func_80036b2c(&p->f2C, -210, 30);
        }
        break;
    }
}

s32 ovl15_801635d0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        return 0;
    }
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * (arg1 - 1) * (arg1 - 1)) / (arg0 * arg0);
}

s32 ovl15_80163698(s32 arg0, s32 arg1, s32 arg2) {
    s32 t;
    if (arg1 == 0) {
        return arg2;
    }
    t = arg0 - arg1;
    arg1 = t + 1;
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * t * t) / (arg0 * arg0);
}

void ovl15_80163764(void *arg0) {
    extern s32 func_80052d10();
    extern GlobalC76B0_u7 D_800c76b0;

    switch (*(u8 *)((s8 *)arg0 + 0x2C3)) {
    case 0:
        break;
    case 1:
        func_80052d10(0xA, 0x78, 0x32, 0);
        *(u8 *)((s8 *)arg0 + 0x206) = 2;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 2:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 3:
        *(u8 *)((s8 *)arg0 + 0x206) = 5;
        D_800c76b0.unk_19A5C |= 4;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 4:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x206) = 0xA;
            func_80052d10(8, 0x55, 0x28, 0);
            D_800c76b0.unk_19A5C = (D_800c76b0.unk_19A5C & ~4) | 8;
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 5:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            D_800c76b0.unk_19A5C &= ~8;
            *(u8 *)((s8 *)arg0 + 0x2C3) = 0;
        }
        break;
    }
}

void ovl15_801638cc(void *arg0) {
    extern S_800c76b0_u8 D_800c76b0;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8) {
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x20;
    }
    if (D_800c76b0.unk19C72 >= 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C2))) == 7) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) != 1) {
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
                return;
            }
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
            return;
        }
        if (((*(u16 *)((s8 *)(arg0) + (0x2B4))) & 0x10) && (D_800c76b0.unk215FC == 8) && ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8)) {
            if (D_800c76b0.unk19A5C & 0x40000000) {
                (*(s16 *)((s8 *)(arg0) + (0x2C4))) = 0;
                (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
            }
            return;
        }
        if ((*(s8 *)((s8 *)(arg0) + (0x2C1))) == 0) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
                if ((func_80033604() & 3) == 0) {
                    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
                    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (func_80033604() & 0x3F) + 0x78;
                    return;
                }
            }
        }
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 ovl15_801639f4(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CC))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl15_801638cc(arg0);
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
        if (temp_v1 >= 2U) {
            (*(u8 *)((s8 *)(arg0) + (0x1E9))) = (u8) (temp_v1 - 2);
        }
    }
    return ((s32 (*)(void *, s32, s32)) (&ovl15_D_80166110)[(*(u8 *)((s8 *)((void *) arg0) + (0x26E)))])((void *) arg0, arg1, arg2);
}

void ovl15_80163a84(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    if ((*(u16 *)((s8 *)(arg0) + (0x2CE))) == 0) {
        func_80077d18(5, arg0);
    }
    ovl15_80165364(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)(void *)) (&ovl15_D_801660d0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
        ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660f0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    }
}

void ovl15_80163b34(Work_u11 *arg0) {
    extern void func_80032b5c(Work_u11 *, s32);
    extern void func_80032ef4(Work_u11 *, s32, s32);
    extern void func_80035b84(Work_u11 *);
    extern void func_80036b2c(s32 *, s32, s32);
    extern s32 func_80036c68(Work_u11 *, s32, s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077adc(s32, s32 *);
    extern void func_80077d18(s32, Work_u11 *);
    extern void func_80083758(void *, u32);
    extern s32 func_800837ac(void *, u32);
    extern void func_800838c0(void *, void *, void *, void *);
    extern GameState D_800c76b0;
    extern CutWork D_800e1c60;
    extern u8 D_800e9183;

    SVECTOR_u11 sv;
    CutWork *cut = &D_800e1c60;
    u8 *parts;

    parts = arg0->f234;
    func_80082200(&sv, 0, 8);
    switch (arg0->f06) {
    case 0:
        func_80077d18(4, arg0);
        func_80035b84(arg0);
        D_800c76b0.s18000.f1A5C |= 0x100;
        if ((D_800c76b0.s20000.f15FC == 6 || D_800c76b0.s20000.f15FC == 0xD) && arg0->f30 < -0x33F4) {
            arg0->f2B4 |= 0x40;
            D_800c76b0.s18000.f1A80 |= 0x80400;
            func_80083c14(5);
            D_800e9183 = 1;
        } else {
            arg0->f2B4 &= ~0x40;
        }
        D_800c76b0.s18000.f1A5C |= 4;
        arg0->f2C2 = 0xD;
        arg0->f2C3 = 1;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 |= 2;
        arg0->f00 |= 0x80A;
        arg0->f26F |= 0x80;
        arg0->f212 = 0xE5E;
        cut->f70 = &D_800e9028;
        cut->f28 = cut->f58;
        cut->f2C = cut->f5C;
        cut->f30 = cut->f60;
        func_800838c0(&cut->f28, &cut->f64, &cut->f44, &sv);
        func_80052bd0(8, 3);
        func_80052d10(0x32, 0xFF, 0, 0);
        func_80050f38(cut);
        ovl15_80165c54(arg0, parts + 0xA48);
        D_800e9182 = 4;
        ovl15_80165814(arg0);
        ovl15_80164d08(arg0, 0);
        func_80077adc(0x020F0001, &arg0->f28);
        arg0->f207 = 9;
        arg0->f2C9 = 1;
        ovl15_D_80166350 = arg0->f66 + 0xA0;
        if (arg0->f66 == 0xC00) {
            if (arg0->f30 >= -0xBB7) {
                arg0->f30 = -0xBB8;
            }
            if (arg0->f1E8 == 2) {
                arg0->f66 += (arg0->f1E9 << 9) / 150;
            }
            if (arg0->f1E8 == 3) {
                arg0->f66 += ((arg0->f1E9 << 9) / 150) + 0x200;
            }
        }
        if (arg0->f28 >= -0x5AFE) {
            arg0->f30 -= 0x3E8;
        }
        arg0->f1E0 = -0x1F4;
        arg0->f06++;
        ovl15_D_80166354 = 0x28;
    case 1:
        if (func_80036c68(arg0, 9, 0, 0) != 0) {
            if (arg0->f2B4 & 0x40) {
                arg0->f2B4 &= ~0x40;
                if ((D_800c76b0.s18000.f1A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10U) != 0) {
                    func_80083c14(0xD);
                } else {
                    func_80083c14(6);
                }
                D_800e9183 = 1;
                D_800c76b0.s18000.f1A80 &= ~0x80400;
            }
            arg0->f06++;
        }
        if (arg0->f1E9 == 0x1F) {
            D_800c76b0.s18000.f1A5C |= 4;
            arg0->f2C3 = 1;
        }
        if (arg0->f207 > 0) {
            arg0->f207--;
        } else {
            cut->f00 = 0;
        }
        arg0->f1E0 += ovl15_D_80166354;
        if (ovl15_D_80166354 != 0) {
            ovl15_D_80166354 -= 2;
        }
        func_80032b5c(arg0, 0x800);
        if (ovl15_D_80166350 == 0xCA0) {
            if (arg0->f28 != -0x64C8) {
                func_80036b2c(&arg0->f28, -0x64C8, 0xC8);
            }
        } else {
            if (arg0->f30 != 0x258) {
                func_80036b2c(&arg0->f30, 0x258, 0xC8);
            }
        }
        func_80032ef4(arg0, ovl15_D_80166352, 0x4B);
        if (arg0->f212 >= 0xD97) {
            arg0->f212 -= 0x14;
        } else {
            arg0->f212 = 0xD96;
        }
        break;
    case 2:
        arg0->f2B4 &= ~4;
        arg0->f06++;
        break;
    case 3:
        arg0->f1AA |= 0x4000;
        func_80083758(&cut->f70A0, 0x1EU);
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        D_800e9182 = 2;
        D_800c76b0.s18000.f1A5C &= ~0x100;
        break;
    }
}

void ovl15_80164074(Work_u12 *arg0) {
    extern s32 func_80036c68(Work_u12 *, s32, s32, s32);
    extern void func_80077adc(s32, void *);
    extern GState D_800c76b0;
    extern u8 D_800e9183[1];

    switch (arg0->f06) {
    case 0:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f06++;
        break;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            break;
        }
        D_800c76b0.f19A80 |= 0x80400;
        func_80083c14(9);
        D_800e9183[0] = 1;
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0xC00;
        } else {
            arg0->f66 -= 0x400;
        }
        arg0->f06++;
    case 2:
        if (func_80036c68(arg0, 7, 0, 0) != 0) {
            arg0->f207 = 0;
            arg0->f06++;
            func_80077adc(0x020E0001, &arg0->f28);
        }
        break;
    case 3:
        arg0->f207 += func_80036c68(arg0, 1, 7, 0);
        if (arg0->f207 == 4) {
            arg0->f2B4 |= 8;
        }
        if (arg0->f207 == 5) {
            arg0->f06++;
            func_80083c14(8);
            D_800e9183[0] = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            arg0->f1AA |= 0x4000;
            D_800e90f8 = 1;
            D_800c76b0.f19A80 &= ~0x80400;
            func_80036c68(arg0, 8, 0, 0);
        }
        break;
    case 4:
        break;
    }
}

void ovl15_801642d4(Work_u13 *arg0) {
    extern void func_80035b84(Work_u13 *);
    extern u8 func_80036b2c(void *, s32, s32);
    extern s32 func_80036c68(Work_u13 *, s32, s32, s32);
    extern s32 func_800837ac(void *, s32);
    extern GState_u13 D_800c76b0;
    extern u8 D_800e9183;

    switch (arg0->state.b.b2) {
    case 0:
        func_80035b84(arg0);
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x10;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f20C = -0x2420;
        arg0->f20E = -0x708;
        arg0->f210 = 0x3CA;
        arg0->state.b.b3 = 0;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f25C |= 4;
        arg0->state.b.b2++;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            return;
        }
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0x1000;
        }
        D_800c76b0.f19A80 |= 0x80400;
        if ((D_800c76b0.f19A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10) != 0) {
            func_80083c14(0xE);
        } else {
            func_80083c14(7);
        }
        D_800e9183 = 1;
        arg0->state.b.b2++;
    case 2:
        if (arg0->state.b.b3 == 0) {
            arg0->state.b.b3 = func_80036b2c(&arg0->f30, 0, 0x14);
        }
        if (func_80036c68(arg0, 8, 0, 0) != 0) {
            arg0->f1AA |= 0x4000;
            func_80083c14(8);
            D_800e9183 = 1;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            D_800c76b0.f19A80 &= ~0x80400;
            arg0->state.w = 0x01060000;
            arg0->f190 = -0x7D0;
            arg0->f192 = 0x1B58;
            arg0->f18C = 0x1BEE;
            arg0->f196 = 0x1BEE;
            arg0->f18E = 0x1BEE;
            arg0->f198 = 0x1BEE;
            arg0->f194 = 0;
            arg0->f19A = 0x7D0;
            arg0->f150 = -0x96;
            arg0->f152 = 0x12C0;
            arg0->f154 = 0;
            arg0->f14C = 0x157C;
            arg0->f156 = 0x157C;
            arg0->f15A = 0x7D0;
            arg0->f14E = 0x157C;
            arg0->f158 = 0x157C;
        }
        break;
    }
}

void ovl15_80164588(void *arg0) {
    extern s32 func_80036c68();
    extern s32 func_80077d18();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        if ((*(u8 *)((s8 *)(arg0) + (0x2CE))) == 0) {
            func_80077d18(0, arg0);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        ovl15_80165364(arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (func_80036c68(arg0, 0xA, 3, 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        return;
    }
}

void ovl15_80164624(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 ovl15_8016462c(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl15_80164624(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl15_D_80166124)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void ovl15_801646a0(void) {

}

void ovl15_801646a8(void *arg0) {
    ((s32 (*)()) (&ovl15_D_80166124)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl15_801646dc(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077adc(s32, void *);
    extern s32 func_80089d54(Work_u19 *, s32, s32, s32);
    extern GState_u19 D_800c76b0;

    switch (arg0->f06) {
    case 0:
        func_80052d10(0xA, 0x28, 0x96, 0xB);
        func_80052bd0(3, 0x16);
        func_80052bd0(3, 0x1A);
        func_80052d10(0x41, 0xF0, 0x78, 0x15);
        func_80052d10(0xA, 0xF5, 0x46, 0x56);
        func_80052d10(5, 0x46, 0x8C, 0x6A);
        func_80052bd0(3, 0x6E);
        func_80052d10(0x14, 0xFF, 0x78, 0x6C);
        func_80052d10(0x14, 0xBE, 0x64, 0x80);
        func_80052d10(0x91, 0xA0, 0x1E, 0x94);
        arg0->f1F4 = 0;
        D_800c76b0.f19A60 |= 0x01000000;
        arg0->f06++;
    case 1:
        arg0->f1E8.b.b1 = 0;
        arg0->f1E8.w = 0x02000300;
        func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x400);
        if (arg0->f1F4 != 0) {
            arg0->f1E8.w = 0x01000000;
            arg0->f06++;
        }
        break;
    case 2:
        func_8003331c(arg0, arg1, arg2, 0);
        if (arg0->f1E8.b.b1 == 3) {
            func_80077adc(0x04020001, arg0->f28);
        }
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x1000);
        break;
    case 3:
        D_800c76b0.f19CEF = 0x80;
        break;
    }
}

void ovl15_801648e8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032ef4();
    extern s32 func_80052d10();
    extern f32 func_80077adc();
    extern s32 func_80089d54();
    extern S_800c76b0_u20 D_800c76b0;

    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 0:
        func_80077adc(0x04030001, (u8 *)arg0 + 0x28);
        func_80052d10(0x35, 0xF0, 0x28, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x30000;
        D_800c76b0.unk19A3C |= 0x04000000;
        (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) < 3U) {
            ovl15_80164e5c((s32) (*(u8 *)((s8 *)(arg0) + (7))));
            (*(u8 *)((s8 *)(arg0) + (7))) += 1;
        }
        func_80032ef4(arg0, func_80032d14((s32) (*(s16 *)((s8 *)(temp_s1) + (0x2A))), (s32) (*(s16 *)((s8 *)(temp_s1) + (0x32))), (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32)))), 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        break;
    }
}

void ovl15_80164a1c(void *arg0) {
    extern s32 func_80032b5c();
    extern f32 func_80077adc();
    extern s32 func_80089d54();

    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x12000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x96);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        func_80032b5c(arg0, 0);
        temp_s0 = func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        temp_s0 += func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u8 *)((s8 *)(arg0) + (6))) += temp_s0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += 0xF;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
        return;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        break;
    default:
        return;
    }
}

void ovl15_80164b88(Work_u22 *arg0) {
    extern void func_80032b5c(Work_u22 *, s32);
    extern void func_80077adc(s32, void *);
    extern s32 func_80089d54(Work_u22 *, s32, s32, s32);

    s32 r;

    switch (arg0->f04.b[2]) {
    case 0:
        func_80077adc(0x04020001, &arg0->f28);
        arg0->f1E8 = 0x14000300;
        arg0->f04.b[2] = 1;
        arg0->f1E0 = 800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
    case 1:
        func_80032b5c(arg0, 0);
        arg0->f04.b[2] += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        do { arg0->f1E0 -= 120; } while (0);
        if (((u32)arg0 << 1) & 1U) { arg0->f1E2 = 0; }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
    case 4:
        arg0->f1E8 = 0x11000300;
        arg0->f04.b[2] = 5;
        arg0->f26F = 0;
    case 5:
        r = func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        r += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        if (r != 0) {
            arg0->f04.b[2] = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= ~0x12;
        }
        break;
    }
}
