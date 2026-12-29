/* Merged Pure-C TU: ovl15/ovl15_mod_01 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        void ***f28C;
        u8 pad290[0x17D0];
        u32 f1A60;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x8D8];
    u8 f8D8[0x50];
    u8 f928[4];
    u16 f92C;
    u8 pad92E[0x122];
    u8 fA50[0x30];
    u8 fA80[0x14];
    VECTOR fA94;
    u8 fAA0[4];
    u16 fAA4;
} Parts15;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[8];
    u8 f0D;
    u8 pad0E[0x56];
    SVECTOR6 f64;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x130];
    s32 f1A4;
    u8 pad1A8[0x6C];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    Parts15 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
    u8 f25C;
    s8 f25D;
    u8 pad25E[0x11];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[6];
    u32 f2BC;
    u8 pad2C0[3];
    s8 f2C3;
    u16 f2C4;
    u16 f2C6;
    u8 f2C8;
    u8 pad2C9;
    u8 f2CA;
    u8 pad2CB[3];
    u8 f2CE;
    u8 f2CF;
    void (*f2D0)(void *);
    u8 f2D4;
} Work15;
typedef struct {
    u8 pad0[4];
    u32 f04_32;
} Work15Hdr;
typedef struct {
    u32 f00;
} OtherWork;
typedef struct {
    u8 pad0[0x2B8];
    OtherWork *enemies[1];
} PlayerArea;
typedef struct {
    u8 pad00[0x182E4];
    void (*f182E4)(void);
    u8 pad182E8[0x1754];
    u32 f19A3C;
    u8 pad19A40[0x264];
    s32 f19CA4;
    s32 f19CA8;
} GState;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x10];
    s16 f16C;
    s16 f16E;
    s16 f170;
    s16 f172;
    s16 f174;
    s16 f176;
    s16 f178;
    s16 f17A;
    u8 pad17C[0x10];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0x4C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x1C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x1C];
    s32 *f254;
    u8 pad258[4];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[2];
    s16 f270;
    u8 pad272[0x12];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    s16 f2B4;
    s8 f2B6;
    u8 pad2B7[1];
    s16 f2B8;
    s16 f2BA;
    s32 f2BC;
    s8 f2C0;
    s8 f2C1;
    s8 f2C2;
    s8 f2C3;
    s16 f2C4;
    s16 f2C6;
    s8 f2C8;
    s8 f2C9;
    s8 f2CA;
    s8 f2CB;
    s8 f2CC;
    s8 f2CD;
    u8 pad2CE[1];
    s8 f2CF;
    s32 f2D0;
    s8 f2D4;
} Work;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x28];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x86];
    s16 f270;
    u8 pad272[0x42];
    u16 f2B4;
    u8 pad2B6[0x1E];
    s8 f2D4;
} Work_u4;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState_u4;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1D8];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 f2B6;
    u8 pad2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 pad2C3[5];
    u8 f2C8;
    u8 pad2C9[0xB];
    u8 f2D4;
} Work_u5;
typedef struct {
    u8 pad00[0x1A5E0];
    s32 f1A5E0;
} GState_u5;
typedef struct {
    u8 pad[0x1A5E0];
    s32 f1A5E0;
} S_800c76b0;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x88];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[3];
    s16 f2C4;
    s16 f2C6;
} Work_u12;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x20];
    u32 f19A80;
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 f19C72;
    s16 f19C74;
    u8 pad19C76[0x2E];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u12 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
    u8 pad19CF0[0x1A5B0 - 0x19CF0];
    s32 f1A5B0;
} GState_u12;
typedef struct {
    u8 pad[0x19C72];
    s16 unk19C72;
} S_800c76b0_u18;

extern s32 D_800e9028;
extern void (*ovl15_D_801660b0[])(void *, s32, s32);
extern u16 ovl15_D_80166080;
extern u16 ovl15_D_80166082;
extern s32 ovl15_D_801660d0;
extern s32 ovl15_D_801660f0;
extern s32 D_800e90f8;
extern Work_u5 D_800e1c60;
extern s32 D_800e8d00;
extern u16 D_800e1136;
extern s32 D_800e8eb8;
extern s8 D_800e9183;

extern void func_80033648(void *);
extern void func_80034280(void *, s16);
extern void func_800347b0(void *, s16);
extern void func_80040e58(void *, void *);
extern void func_8004d3a0(void *, void *);
extern void func_8004da40(void *, VECTOR *);
extern void ovl15_80162e00(void *);
extern void ovl15_80163138(void *);
extern void ovl15_80163210(void *);
extern void ovl15_80163764(void *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl15_801646a8(void);
extern void func_80083c14(s32);
extern s32 func_800837ac(void *, s32);
extern f32 func_80077d18();
extern void func_800331fc(Work_u12 *, s32, s32, s32);
extern void func_8003331c(Work_u12 *, s32, s32, s32);
extern void func_80036b84(Work_u12 *, s32, s32, s32);

void ovl15_80161cf0(Work15 *arg0) {
    extern void func_80036c44(void *, u32);
    extern GameState D_800c76b0;
    extern PlayerArea D_800e1130;

    VECTOR pos;
    SVECTOR6 rot;
    Parts15 *parts = arg0->f234;
    OtherWork **p;

    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        arg0->f25D = 5;
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl15_D_801660b0[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        func_80036c44(arg0, arg0->f2BC);
        arg0->f250 = &D_800e1130;
        arg0->f2BC = ((Work15Hdr *)arg0)->f04_32;
        pos.vx = parts->fA94.vx;
        pos.vy = parts->fA94.vy;
        pos.vz = parts->fA94.vz;
        arg0->f70 = parts->fA80;
        arg0->f00 |= 0x02000000;
        rot.vx = arg0->f64.vx;
        rot.vy = arg0->f64.vy;
        rot.vz = arg0->f64.vz;
        arg0->f64.vx = 0;
        arg0->f64.vy = 0;
        arg0->f64.vz = 0;
        func_8004da40(arg0, &pos);
        arg0->f64.vx = rot.vx;
        arg0->f64.vy = rot.vy;
        arg0->f64.vz = rot.vz;
        arg0->f00 &= ~0x02000000;
        arg0->f70 = &D_800e9028;
        arg0->f0D = 0xFF;
        for (p = D_800e1130.enemies; p != (OtherWork **)D_800c76b0.s18000.f28C; p++) {
            if ((OtherWork *)arg0 != *p && ((*p)->f00 & 1)) {
                func_8004d3a0(*p, arg0);
            }
        }
        ovl15_80163210(arg0);
        ovl15_80162e00(arg0);
        if (arg0->f2B4 & 4) {
            if (arg0->f25C & 4) {
                func_80034280(arg0, arg0->f64.vy);
            } else {
                func_800347b0(arg0, arg0->f64.vy);
            }
        }
        parts->f92C += arg0->f2C6;
        func_80040e58(parts->f928, parts->f8D8);
        parts->f92C -= arg0->f2C6;
        parts->fAA4 += arg0->f2C4;
        func_80040e58(parts->fAA0, parts->fA50);
        parts->fAA4 -= arg0->f2C4;
        if (!(arg0->f2B4 & 2)) {
            ovl15_80163138(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x28000000) {
            arg0->f2C3 = 1;
        }
        ovl15_80163764(arg0);
        if ((*arg0->f214 & 0xF8000000) == 0x48000000) {
            arg0->f2CE = 0x37;
        }
        func_80033648(arg0);
        if (arg0->f2CE != 0) {
            arg0->f2CE--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2D0 != 0) {
            arg0->f2D0(arg0);
        }
        if (arg0->f2CF != 0) {
            arg0->f2CF--;
        }
        if (arg0->f2CA != 0) {
            arg0->f2CA--;
        }
        if (arg0->f2D4 != 0) {
            arg0->f2D4--;
        }
        arg0->f25D = 6;
    }
}

void ovl15_80162010(Work *arg0, s32 arg1, s32 arg2) {
    extern GState D_800c76b0;
    extern s32 D_800e1130;

    Part *part = arg0->f234;
    Part *p5;
    u32 i;

    D_800c76b0.f182E4 = ovl15_801646a8;
    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = ovl15_D_80166080 + 25000;
    } else {
        arg0->f1F2 = ovl15_D_80166082 + 25000;
    }
    arg0->f25D = 5;
    arg0->f254 = &D_800e1130;
    arg0->f25C = 0;
    p5 = &arg0->f234[5];
    p5->f134 = 0x14;
    p5->f136 = 0x14;
    p5->f138 = 0x230;
    p5->f130 = 0;
    p5->f132 = 0;
    p5->f13A = 0x138;
    for (i = 0; i < 0x16; i++) {
        part[i].f00 |= 0x9000;
    }
    D_800c76b0.f19CA4 = arg0->f224;
    D_800c76b0.f19CA8 = arg0->f228;
    arg0->f1E8 = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f284 = 3;
    arg0->f150 = 0x1C2;
    arg0->f14C = 0x5AA;
    arg0->f156 = 0x5AA;
    arg0->f14E = 0x5AA;
    arg0->f158 = 0x5AA;
    arg0->f2B4 = 0;
    arg0->f2B6 = 0;
    arg0->f2BA = 0;
    arg0->f2B8 = 0;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C2 = 0;
    arg0->f2C3 = 0;
    arg0->f2C4 = 0;
    arg0->f2C6 = 0;
    arg0->f2C8 = 0;
    arg0->f2C9 = 0;
    arg0->f2CA = 0;
    arg0->f2CB = 0;
    arg0->f2CC = 0;
    arg0->f2CD = 0;
    arg0->f2D0 = 0;
    arg0->f2CF = 0;
    arg0->f2D4 = 0;
    arg0->f270 = 0;
    arg0->f154 = 0;
    arg0->f152 = 0;
    arg0->f15A = 0x7D0;
    arg0->f190 = -0x898;
    arg0->f00 |= 0x4C;
    arg0->f194 = 0;
    arg0->f18C = 0xAF0;
    arg0->f196 = 0xAF0;
    arg0->f18E = 0xAF0;
    arg0->f198 = 0xAF0;
    arg0->f170 = 0x76C;
    arg0->f16C = 0x3B6;
    arg0->f176 = 0x3B6;
    arg0->f16E = 0x3B6;
    arg0->f178 = 0x3B6;
    arg0->f130 = 0xBB8;
    arg0->f12C = 0x258;
    arg0->f136 = 0x258;
    arg0->f12E = 0x258;
    arg0->f138 = 0x258;
    arg0->f28A = 0x44C;
    arg0->f192 = 0;
    arg0->f19A = 0x7D0;
    arg0->f174 = 0;
    arg0->f172 = 0;
    arg0->f17A = 0x7D0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f13A = 0x7D0;
    arg0->f00 |= 0x1C000000;
    func_800339dc(arg0->f208, 0, 0, 0, &arg0->f28);
}

void ovl15_80162270(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80036c44();

    ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660d0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    func_80036c44(arg0, (*(s32 *)((s8 *)(arg0) + (0x2BC))));
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
    ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660f0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl15_80162300(void) {

}

void ovl15_80162308(Work_u4 *arg0) {
    extern s32 func_80036c68(Work_u4 *, s32, s32, s32);
    extern GState_u4 D_800c76b0;

    switch (arg0->f04.b.b2) {
    case 0:
        if (arg0->f270 != 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 1:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f2B4 |= 2;
        if (arg0->f1E9 == 0x46) {
            func_80083c14(0);
        }
        if (func_80036c68(arg0, 6, 0, 0) != 0) {
            func_80083c14(1);
            arg0->f30 = -0x52DC;
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        if (func_80036c68(arg0, 3, 0, 0) != 0) {
            D_800c76b0.f19A5C &= ~0x10;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            arg0->f2D4 = 0x6E;
            arg0->f04.w = 0x01010000;
            arg0->f2B4 &= ~2;
            arg0->f66 += 0x400;
            arg0->f2B4 |= 4;
        }
        break;
    }
}

void ovl15_8016248c(Work_u5 *arg0) {
    extern void ovl15_80162d84(Work_u5 *);
    extern GState_u5 D_800c76b0;

    Work_u5 *other = &D_800e1c60;
    u8 c2;

    ovl15_80162d84(arg0);
    if (arg0->f2B6 == 0 && arg0->f28 < -0x45D5) {
        arg0->f2B6 = 1;
        arg0->f04.w = 0x01030000;
        arg0->f2BA = 0;
        arg0->f2B8 = -0x45D5 - arg0->f28;
        return;
    }
    if (arg0->f2B6 == 1) {
        if (arg0->f30 >= -0x1C9A) {
            arg0->f2B6 = 2;
            arg0->f2B8 = 0;
            arg0->f04.w = 0x01030000;
            arg0->f2BA = arg0->f30 + 0x1C9B;
            return;
        }
        if (arg0->f2C8 != 0) {
            return;
        }
        if (func_800837ac(&D_800e8d00, 1) != 0 && arg0->f2C2 < 2) {
            arg0->f25C |= 4;
            arg0->f20C = arg0->f28;
            arg0->f20E = arg0->f2C - 0x320;
            arg0->f210 = other->f30;
        }
        if ((D_800c76b0.f1A5E0 - arg0->f30) - 0x2328 < -0x78 && arg0->f2C2 == 0) {
            arg0->f25C &= ~4;
        }
        if (func_800837ac(&D_800e8d00, 0) != 0) {
            s32 dz = D_800c76b0.f1A5E0 - arg0->f30;
            if (dz > 0x2198 && dz < 0x2328 && arg0->f2C2 == 0) {
                arg0->f2C2 = 1;
                if (arg0->f04.b.b1 == 2) {
                    arg0->f04.w = 0x01010000;
                }
            }
            return;
        }
    }
    c2 = arg0->f2C2;
    if (c2 == 0 || c2 == 7) {
        if (arg0->f04.b.b1 == 1) {
            if (arg0->f2C8 != 0) {
                arg0->f04.w = 0x01020000;
            }
            if (arg0->f2D4 == 0) {
                if (arg0->f2B4 & 0x20) {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                } else {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                }
            }
        } else if (arg0->f2C8 == 0) {
            if (c2 != 0 && c2 != 7) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f28C < 0x5AU) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f2D4 != 0) {
                arg0->f04.w = 0x01010000;
            }
        }
    }
}

void ovl15_80162710(void *arg0) {
    extern s32 func_80036c68();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        func_80036c68(arg0, 0, 0x20, 0);
    }
}

void ovl15_8016273c(void *arg0) {
    extern s32 ovl15_80162d84();
    extern S_800c76b0 D_800c76b0;

    ovl15_80162d84(arg0);
    if (*(u8 *)((u8 *)arg0 + 0x2B6) == 1 && (D_800c76b0.f1A5E0 - *(s32 *)((u8 *)arg0 + 0x30)) < 0x251C) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x5AU) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)((u8 *)arg0 + 0x2D4) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
}

void ovl15_801627c0(void *arg0) {
    extern s32 func_80036c68();

    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && (func_80036c68(arg0, 1, 4, 0) != 0)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
}

void ovl15_80162804(void) {

}

void ovl15_8016280c(void *arg0) {
    extern s32 func_80036c68();
    extern s32 ovl15_80162d84();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s0;
    u8 temp_v1;

    ovl15_80162d84();
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        func_80077d18(4, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            var_s0 = func_80036c68(arg0, 2, 0x10, 0) + func_80036c68(arg0, 2, 0x10, 0);
        } else {
            var_s0 = func_80036c68(arg0, 2, 0x10, 0);
        }
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + (var_s0 != 0));
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            temp_s0_2 = func_80036c68(arg0, 3, 0, 0);
            var_s0 = temp_s0_2 + func_80036c68(arg0, 3, 0, 0);
        } else {
            var_s0 = func_80036c68(arg0, 3, 0, 0);
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) && ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 3) && ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x72U)) {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 0x10);
        }
        if (var_s0 != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x400);
            if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
                (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
        }
        break;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2B8))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + 6);
        (*(s16 *)((s8 *)(arg0) + (0x2B8))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2B8))) - 6);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2BA))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) - 6);
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2BA))) - 6);
    }
}

void ovl15_80162a00(void) {

}

void ovl15_80162a08(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80036c68(Work_u12 *, s32, s32, s32);
    extern GState_u12 D_800c76b0;
    extern Work_u12 D_800e1130;

    switch (arg0->f04.b.b2) {
    case 0:
        D_800c76b0.f19A5C |= 0x100;
        if ((D_800c76b0.f19A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10) != 0) {
            func_80083c14(0xE);
        } else {
            func_80083c14(7);
        }
        D_800e9183 = 1;
        D_800c76b0.f1A5B0 = 0;
        arg0->f2B4 |= 2;
        D_800e1136 = 0;
        D_800c76b0.f19A84 = 5;
        D_800c76b0.f19A85 = 0;
        D_800c76b0.f19C72 = -1;
        arg0->f28 = -0x5A26;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 &= ~4;
        D_800c76b0.f19CD0 = arg0;
        D_800c76b0.f19AA8 = arg0->f28 + 0x2993;
        D_800c76b0.f19AB0 = -0x393;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        arg0->f00 |= 0x100A;
        D_800c76b0.f19A80 |= 0x1008;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f04.b.b2++;
    case 1:
        func_80036c68(arg0, 4, 0, 0);
        if (arg0->f1E8.b.b1 == 0xD) {
            D_800c76b0.f19A3C |= 0x04000100;
            func_800331fc(&D_800e1130, arg1, arg2, 0);
            arg0->f04.b.b2++;
            D_800c76b0.f19C74 = 1;
            D_800c76b0.f19AE6 = arg0->f66;
        }
        break;
    case 2:
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80036c68(arg0, 5, 0, 0) != 0) {
            D_800c76b0.f19A80 |= 0x80000;
            arg0->f04.b.b2++;
        }
        break;
    case 3:
        func_8003331c(arg0, arg1, arg2, 0);
        func_80036b84(arg0, 0xB, 0, 0);
        break;
    }
}

void ovl15_80162c94(void) {

}

void ovl15_80162c9c(void) {

}

void ovl15_80162ca4(void) {

}

void ovl15_80162cac(void) {

}

void ovl15_80162cb4(void) {

}

void ovl15_80162cbc(void *arg0) {
    extern s32 func_80036c68();
    extern s32 ovl15_80162d84();
    extern S_800c76b0_u18 D_800c76b0;

    s32 var_v0;
    u16 temp_a0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        ovl15_80162d84(arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
        func_80036c68(arg0, 0, 0x20, 0);
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x10;
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x43U) {
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
            return;
        }
        return;
    case 1:
        temp_a0 = ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 2) & 0xFFEF;
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) = temp_a0;
        if (D_800c76b0.unk19C72 < 0) {
            var_v0 = 0x01060000;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) (temp_a0 | 4);
            var_v0 = 0x01040000;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = var_v0;
        break;
    }
}
