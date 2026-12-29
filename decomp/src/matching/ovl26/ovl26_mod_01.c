/* Merged Pure-C TU: ovl26/ovl26_mod_01 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x46];
    u8 f2B6;
    u8 pad2B7[0xA];
    u8 f2C1;
    u8 f2C2;
    s8 f2C3;
    u8 pad2C4[0x5];
    u8 f2C9;
    u8 pad2CA[0xE];
    u8 f2D8;
    u8 pad2D9[0x2];
    u8 f2DB;
} Work;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
} Table8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x310];
        void *f310;
        u8 pad314[0x28];
        void *f33C;
        u8 pad340[0xD0];
        void *f410;
        u8 pad414[0x28];
        void *f43C;
        u8 pad440[0x15FC];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
} Part26;
typedef struct {
    u32 f00;
    s32 f04;
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u16 pad1F0;
    u16 f1F2;
    u8 pad1F4[0x40];
    u8 *f234;
    u8 pad238[0x18];
    u8 *f250;
    u8 pad254[8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    s16 pad266;
    s16 f268;
    s16 pad26A;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    u8 pad270[0x14];
    s32 f284;
    s16 pad288;
    s16 f28A;
    u8 pad28C[0x28];
    s32 f2B4[12];
} Work26;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x19C72 - 0x19A7A];
    s16 unk19C72;
} S_800c76b0;
typedef struct {
    u8 pad0[5];
    s8 f5;
    union {
        u16 h;
        struct {
            u8 b0, b1;
        } b;
    } f6;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x13];
    s16 f270;
    u8 pad272[0x1A];
    u32 f28C;
    u32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[1];
    s8 f2B6;
    u8 pad2B7[0xA];
    s8 f2C1;
    u8 pad2C2[1];
    s8 f2C3;
    u8 pad2C4[5];
    s8 f2C9;
    u8 pad2CA[3];
    u8 f2CD;
} Work_u3;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    Work_u3 *f19D3C;
} S_800c76b0_u3;
typedef struct {
    u8 f00;
    u8 pad01;
    s8 f02;
    u8 pad03[5];
    s8 f08;
    u8 pad09[2];
    u8 f0B;
    u8 pad0C;
    s8 f0D;
    u8 pad0E;
    s8 f0F;
    u8 pad10[5];
    u8 f15;
} Sub2B4;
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
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[3];
    s16 f260;
    s16 f262;
    u8 pad264[0xC];
    s16 f270;
    u8 pad272[0x42];
    Sub2B4 f2B4;
    u8 pad2CA[3];
    u8 f2CD;
} Work_u5;
typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x19D3C - 0x19A7A];
    Work_u5 *f19D3C;
} GState_u5;
typedef struct {
    u8 pad00[5];
    u8 f05;
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 f1F2;
    u8 pad1F4[0x98];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[0x18];
    u8 f2CD;
    u8 f2CE;
} Work_u6;
typedef struct {
    u8 pad00[0x19D3C];
    Work_u6 *f19D3C;
} GState_u6;
typedef struct {
    u8 pad0[0x5A];
    s16 f5A;
    u8 pad5C[0x11C];
} Part178;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    u8 *f19D3C;
} GlobalC76B0;

extern u8 ovl26_D_80167230[];
extern void (*ovl26_D_80167240[])(Work *, s32, s32);
extern u8 D_800e8ce0;
extern u16 ovl26_D_80167190[];
extern u16 ovl26_D_801671b0[];
extern Table8 ovl26_D_801671e0[];
extern u8 ovl26_D_80167220[][4];
extern u8 ovl26_D_80167260[];
extern s32 ovl26_D_80167268;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl26_80166b98(Work *, s32, s32);
extern void ovl26_80166db8(Work *);
extern void ovl26_801670b8(Work *);
extern u8 *func_80031ff0();
extern s32 func_800339dc();
extern s32 func_80036ed8();
extern s32 func_800837ac();
extern s32 ovl26_80165e28();
extern s32 ovl26_8016624c();
extern s32 func_800347b0();
extern s32 ovl26_80166584();
extern s32 ovl26_80166644();
extern s32 ovl26_80166978();
extern s32 ovl26_80166a44();
extern void func_80032b5c(Work_u5 *, s32);
extern void func_800334c8(Work_u5 *, s32, s32, s32);
extern void func_800653d0(Work_u5 *, s32 *, s32, s32);
extern void func_80033648(Work_u6 *);
extern void func_80052bd0();
extern void func_80052c6c();
extern s16 ovl26_80166f84();
extern s32 ovl26_80162e60();
extern s32 ovl26_80163094();
void ovl26_80162678(void *arg0);
void ovl26_80162948(Work_u6 *arg0);
void ovl26_80162a6c(u8 *arg0);

void ovl26_80161cf0(Work *arg0) {
    extern s32 func_80033604(void);
    extern GState D_800c76b0;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f2C1 != 0) {
        arg0->f2C1 = 0;
        arg0->f2C3 = 0;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2DB != 0) {
        arg0->f2DB--;
    }
    ovl26_D_80167240[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    if (arg0->f2D8 != 0) {
        arg0->f2D8--;
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 9);
    }
    if (arg0->f2B6 != 0) {
        ovl26_801670b8(arg0);
    } else {
        func_8004db5c(arg0);
    }
    func_8004dcb8(arg0, 0x400);
    ovl26_80166db8(arg0);
    if (arg0->f28 == arg0->f34 && arg0->f30 == arg0->f38) {
        arg0->f2C9++;
    } else {
        arg0->f2C9 = 0;
    }
}

void ovl26_80161e34(Work26 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80089d54();
    extern GameState D_800c76b0;

    u8 *s4 = (u8 *)arg0 + 0x2B4;
    u8 i;
    s32 pen;
    Part26 *p;
    u8 *tbl;
    s32 rnd;

    {
        u32 b = ovl26_D_80167260[arg0->f1AA & 0xF];
        arg0->f26C = 0;
        arg0->f268 = 0;
        arg0->f264 = 0;
        arg0->f04 = (b << 16) + 0x01000000;
    }
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        pen = 0x14;
        arg0->f1F2 = ovl26_D_801671b0[func_80033604() & 0xF];
    } else {
        pen = 0x32;
        arg0->f1F2 = ovl26_D_80167190[func_80033604() & 0xF];
    }
    arg0->f1F2 += func_80033604() & 3;
    if (func_800837ac(&D_800e8ce0, 0xA4) != 0) {
        arg0->f1F2 -= pen;
    }
    arg0->f1ED = 0xD;
    arg0->f1EE = 0xD;
    arg0->f1EF = 0xD;
    *(s16 *)(s4 + 0x10) = (s16)arg0->f1F2 >> 1;
    if (((u32)arg0 << 1) & 1U) { arg0->f1E0 = i; }
    arg0->f250 = &D_800e8ce0 - 0x7BB0;
    arg0->f25D = 9;
    i = 0;
    arg0->f25C = 0;
    p = (Part26 *)(arg0->f234 + 0xD38);
    arg0->f00 |= 0x0C000000;
    p->f134 = 0xC;
    p->f138 = 0x200;
    p->f130 = 0;
    p->f132 = 0;
    p->f136 = 0;
    p->f13A = 0;
    arg0->f284 = 1;
    arg0->f130 = 0x320;
    arg0->f134 = -0x5DC;
    arg0->f136 = 0x2BC;
    arg0->f138 = 0x258;
    arg0->f132 = 0;
    arg0->f13A = 0x5DC;
    arg0->f12C = 0x320;
    arg0->f12E = 0x320;
    arg0->f28A = 0x320;
    while (i < 26) {
        p = (Part26 *)((u32)arg0->f234 + (u32)(i * 0x178));
        *(u32 *)p |= 0x8000;
        i++;
    }
    *(s8 *)(s4 + 1) = func_80036ed8(arg0, s4 + 0x1C, 0x2E, 1);
    do { do { *(s8 *)(s4 + 0xB) = 0x5A; } while (0); } while (0);
    tbl = ovl26_D_80167220[func_80033604() & 3];
    {
        u32 r = func_80033604();
        Table8 *tbase;
        i = 0;
        do { tbase = ovl26_D_801671e0; } while (0);
        do { rnd = r & 3; } while (0);
    do {
        s32 ok;
        Table8 *t;
        u8 *sub;
        {
            s32 f1aa = arg0->f1AA & 0x10;
            s32 ii = i;
            if (f1aa) {
                ok = ii < 3;
            } else {
                ok = ii < 4;
            }
        }
        if (!ok) {
            break;
        }
        t = (Table8 *)((u32)(*tbl++ * sizeof(Table8)) + (u32)tbase);
        sub = func_80031ff0(0x2F);
        if (sub != 0) {
            s32 idx = i;
            s32 bit = 1;
            *(s16 *)(sub + 0x1AA) = t->f0 + 1;
            *(u8 *)(sub + 0x2B5) = t->f1;
            *(u16 *)(sub + 0x2B6) = t->f2;
            *(u16 *)(sub + 0x2B8) = t->f4;
            *(u16 *)(sub + 0x2BA) = t->f6;
            *(Work26 **)(sub + 0x250) = arg0;
            *(u8 *)(sub + 0x1A2) = arg0->f1A2;
            *(s8 *)(sub + 0x2BF) = (idx == rnd);
            *(u8 *)(sub + 0x2B4) = i;
            if ((((u32)sub) << 1) & 1U) {
                bit = 0;
            }
            *(u8 *)(s4 + 0xE) |= bit << idx;
            func_800339dc(sub + 0x208, 0, 0x320190, 0, sub + 0x28);
        }
        do { i++; } while (0);
    } while (1);
    }
    arg0->f1AA &= 0xFF0F;
    if (arg0->f08 == 0x2E) {
        D_800c76b0.s18000.f310 = ovl26_80165e28;
        D_800c76b0.s18000.f410 = ovl26_8016624c;
    } else {
        D_800c76b0.s18000.f33C = ovl26_80165e28;
        D_800c76b0.s18000.f43C = ovl26_8016624c;
    }
    switch (arg0->f1AA) {
    case 0x6004:
    case 0x6005:
        arg0->f1E8 = 0x0C5A0000;
        func_80089d54(arg0, arg1, arg2, 0x40);
        arg0->f00 |= 0x408;
        arg0->f26F |= 0x80;
        func_800339dc((u8 *)arg0 + 0x208, 0xFE0C, 0x03840708, 0, arg0->f234 + 0xEFC);
        break;
    case 6:
        arg0->f00 &= 0xE7FFFFFF;
        func_800339dc((u8 *)arg0 + 0x208, 0xFD440000, 0x07080384, 0, (u8 *)arg0 + 0x28);
        arg0->f130 = 0x64;
        arg0->f132 = -0x12C;
        arg0->f136 = 0x3E8;
        arg0->f138 = 0x1F4;
        break;
    default:
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x40);
        func_800339dc((u8 *)arg0 + 0x208, 0xFE70, 0x03E80898, 0, arg0->f234 + 0xEFC);
        break;
    }
    arg0->f00 |= 0x800000;
}

void ovl26_8016234c(s32 arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v0_5;
    u8 temp_v0_6;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    temp_v0 = (*(u8 *)((s8 *)(temp_s0) + (8)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (8))) = (u8) (temp_v0 - 1);
    }
    temp_v0_2 = (*(u8 *)((s8 *)(temp_s0) + (9)));
    if (temp_v0_2 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (9))) = (u8) (temp_v0_2 - 1);
    }
    temp_v0_3 = (*(u8 *)((s8 *)(temp_s0) + (0xA)));
    if (temp_v0_3 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0xA))) = (u8) (temp_v0_3 - 1);
    }
    temp_v0_4 = (*(u8 *)((s8 *)(temp_s0) + (0x22)));
    if (temp_v0_4 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x22))) = (u8) (temp_v0_4 - 1);
    }
    temp_v0_5 = (*(u8 *)((s8 *)(temp_s0) + (0x23)));
    if (temp_v0_5 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x23))) = (u8) (temp_v0_5 - 1);
    }
    temp_v0_6 = (*(u8 *)((s8 *)(temp_s0) + (0x1A)));
    if (temp_v0_6 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x1A))) = (u8) (temp_v0_6 - 1);
    }
    ovl26_80166644(arg0);
    ((s32 (*)(s32, s32, s32)) (&ovl26_D_80167268)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ovl26_80166a44(arg0);
    ovl26_80166584(arg0);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ovl26_80166978(arg0);
    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(arg0) + (0x2CB))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(arg0) + (0x2CC))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    if ((*(u8 *)((s8 *)(temp_s0) + (1))) != 0) {
        if ((*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x1C)))) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(temp_s0) + (1))) = 0U;
        }
    }
    if ((D_800c76b0.unk19A78 & 0x20) && (D_800c76b0.unk19C72 > 0)) {
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
}

void ovl26_801624c0(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl26_80166a04(void *);
    extern S_800c76b0_u3 D_800c76b0;
    extern Work_u3 D_800e1130;

    Work_u3 *pl;

    if (arg0->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    switch (arg0->f6.b.b0) {
    case 0:
        if (arg0->f1AA == 0x6002) {
            if (arg0->f270 == 0) {
                return;
            }
            arg0->f1AA &= 0xFFF;
        }
        arg0->f6.b.b0 = 1;
        arg0->f2C1 = 1;
        arg0->f2C3 = 3;
        arg0->f1E8 = ((arg0->f2CD * 13) << 24) + 0x3F00;
        arg0->f25C |= 2;
        D_800c76b0.f19A78 &= 0xFFBF;
        arg0->f2B6 = 1;
    case 1:
        if ((arg0->f2B4 ? (arg0->f290 & 0x3FFFFFFF) : arg0->f28C) < 10000) {
            if (pl->f1F2 >= 0) {
                arg0->f6.b.b0 = 2;
                arg0->f1F4 = 30;
                arg0->f2C1 = 3;
                arg0->f2C3 = 3;
                arg0->f25C &= 0xFD;
            }
        }
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f5 = 1;
            arg0->f6.h = 0;
            arg0->f2C9 = 0;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
    ovl26_80166a04(arg0);
    ovl26_80162678(arg0);
}

void ovl26_80162678(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2D4))) == 0x8000) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x030A0000;
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl26_801626ac(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(Work_u5 *, s32, s32, s32);
    extern s16 ovl26_80166d64(Work_u5 *, s16, s16, s32);
    extern GState_u5 D_800c76b0;
    extern Work_u5 D_800e1130;

    Work_u5 *target;
    Sub2B4 *sub;

    if (arg0->f2B4.f00 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    sub = &arg0->f2B4;
    switch (arg0->f04.b.b2) {
    case 0:
        if (arg0->f1AA == 0x6002) {
            if (arg0->f270 == 0) {
                return;
            }
            arg0->f1AA &= 0xFFF;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1E8 = ((arg0->f2CD * 0xD + 1) << 24) + 0x3F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        arg0->f25C &= ~2;
        sub->f0D = 3;
        sub->f0F = 3;
        D_800c76b0.f19A78 &= ~0x40;
        arg0->f00 &= ~4;
        sub->f02 = 0;
        arg0->f2B4.f15 = 0;
        break;
    case 1:
        func_800653d0(arg0, &target->f28, 0, 0);
        arg0->f66 += ovl26_80166d64(arg0, arg0->f260, arg0->f262, 6);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        func_80032b5c(arg0, 0);
        if (sub->f0B == 0) {
            arg0->f04.b.b2 = 2;
        }
        if (sub->f15 >= 0x79) {
            arg0->f04.b.b1 = 3;
            arg0->f04.h.h2 = 0;
        }
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1F4 = 0x5A;
    case 3:
        func_800653d0(arg0, &target->f28, 0, 0);
        arg0->f66 += ovl26_80166d64(arg0, arg0->f260, arg0->f262, 6);
        sub->f08 = 0;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.b2 = 1;
            arg0->f2B4.f15 = 0;
        }
        break;
    }
    ovl26_80162948(arg0);
}

void ovl26_80162948(Work_u6 *arg0) {
    extern s32 func_80032e74(Work_u6 *, s32, s32, s32);
    extern void ovl26_80166a04(Work_u6 *);
    extern GState_u6 D_800c76b0;
    extern Work_u6 D_800e1130;

    Work_u6 *target;
    s32 dist;
    s16 r;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    if (arg0->f2B4 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    func_80033648(arg0);
    arg0->rot_y = (u16)(arg0->rot_y + 0x800) + (arg0->f2CD << 11);
    r = func_80032e74(arg0, target->f28, target->f30, 0x200);
    arg0->rot_y = (u16)(arg0->rot_y - 0x800) - (arg0->f2CD << 11);
    if (dist < 3000 && r == 0 && arg0->f2CE == 0) {
        arg0->f05 = 2;
        arg0->f06 = 0;
    }
    if (target->f1F2 < 0) {
        arg0->f05 = 0;
        arg0->f06 = 0;
    }
    ovl26_80162a6c(arg0);
    ovl26_80166a04(arg0);
    ovl26_80162678(arg0);
}

void ovl26_80162a6c(u8 *arg0) {
    extern s16 func_80032e74();
    extern s16 ovl26_80166d64();
    extern GlobalC76B0 D_800c76b0;
    extern u8 D_800e1130[];

    s32 sp10;
    u8 *target;
    u8 *sub;
    s32 dist;
    s16 ang;
    s16 res;

    target = (*(u8 *)(arg0 + 0x2B4) != 0) ? D_800c76b0.f19D3C : D_800e1130;
    sub = arg0 + 0x2B4;
    dist = (*(u8 *)(arg0 + 0x2B4) != 0) ? (*(s32 *)(arg0 + 0x290) & 0x3FFFFFFF) : *(s32 *)(arg0 + 0x28C);
    if (*(s16 *)(target + 0x1F2) < 0) {
        return;
    }
    if (D_800c76b0.f19A78 & 0x80) {
        sub[9] = 0x1E;
        sub[8] = 0x1E;
        return;
    }
    {
        s16 res0;
        Part178 *pt = (Part178 *)(*(u8 **)(arg0 + 0x234) + *(u8 *)(arg0 + 0x25D) * 0x178);
        ang = pt->f5A;
        if (sub[0] == 0 && (D_800c76b0.f19A78 & 0x20) && !(*(u16 *)(arg0 + 0x2D4) & 0x8000) && sub[0x19] == 0) {
            res0 = func_80032e74(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), (s16)((*(u8 *)(arg0 + 0x2CD) << 11) + 0x100));
            if (dist < 0xA8D && res0 == 0 && *(s16 *)(target + 0x1F2) == 0) {
                *(s8 *)(arg0 + 5) = 6;
                *(s16 *)(arg0 + 6) = 0;
                *(s16 *)(target + 0x1F2) = -1;
                *(u8 *)(arg0 + 0x26F) |= 0x80;
            }
        } else if (sub[1] == 0 || *(*(u8 **)(sub + 0x1C) + 0x2CD) != 0 || !(D_800c76b0.f19A78 & 0x20)) {
            if (sub[9] == 0) {
                s16 r1 = ovl26_80166f84(arg0, 0xB, 1, &sp10);
                res = ovl26_80166f84(arg0, 0xB, 0x200, &sp10);
                if (sp10 < 0x5DD && res == 0 && ((0x800 - ang) * r1) >= 0 && !(*(u16 *)(arg0 + 0x2D4) & 0x8000) && sub[0] == 0 && !(*(u8 *)(target + 0x26F) & 0x80)) {
                    *(s8 *)(arg0 + 5) = 0xA;
                    *(s16 *)(arg0 + 6) = 0;
                    D_800c76b0.f19A78 |= 0x80;
                    func_80052bd0(3, 0);
                    func_80052c6c(6, 0x96, 0);
                    return;
                }
            }
            *(s16 *)(arg0 + 0x66) += ang;
            res = ovl26_80166d64(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100);
            *(s16 *)(arg0 + 0x66) -= ang;
            if (dist < 0xFA1 && res == 0 && sub[8] == 0 && !(D_800c76b0.f19A78 & 0x40) && *(u8 *)(target + 4) == 1 && *(u8 *)(target + 5) != 2) {
                *(s8 *)(arg0 + 5) = 4;
                *(s16 *)(arg0 + 6) = 0;
                return;
            }
            *(s16 *)(arg0 + 0x66) += ang;
            res = ovl26_80166d64(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100);
            *(s16 *)(arg0 + 0x66) -= ang;
            if (dist >= 0xFA0 && dist < 0x2329 && res == 0 && sub[0xA] == 0 && !(*(u16 *)(arg0 + 0x2D4) & 0x8000)) {
                *(s8 *)(arg0 + 5) = 5;
                *(s16 *)(arg0 + 6) = 0;
                sub[0x26] = 0;
            }
        }
    }
}

void ovl26_80162e28(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_80162e60();
        return;
    }
    ovl26_80163094();
}
