/* Merged Pure-C TU: ovl21/ovl21_mod_01 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 pad08[6];
} Entry21;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x288];
        u8 *f288;
        u8 pad28C[0x2AC];
        u8 f538;
        u8 pad539[0x1503];
        u32 f1A3C;
        u8 pad1A40[0x20];
        u32 f1A60;
        u8 pad1A64[0x21];
        u8 f1A85;
        u8 pad1A86[0x26];
        s32 f1AAC;
        u8 pad1AB0[0x1C2];
        s16 f1C72;
        u8 pad1C74[0xCC];
        void *f1D40;
    } s18000;
} GameState;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x4A];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 f2C3;
    u8 f2C4;
} Work21;
typedef struct {
    u8 pad0[4];
    u8 f04_b0;
    u8 f05;
    u8 f06;
    u8 f07;
} Work21Bytes;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad00[0x182FC];
    void (*f182FC)(void);
} GState;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    u8 f0E;
    u8 f0F;
    u8 f10;
} Sub2B4;
typedef struct {
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x174];
    s32 f468;
} Parts;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0xC];
    Chunk32 f1B8;
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0xA];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Parts *f234;
    u8 pad238[0x25];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    Sub2B4 f2B4;
} Work;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x8];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0x2];
    s16 f1E0;
    u8 pad1E2[0xD2];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} Work_u6;
typedef struct {
    s16 vx, vy, vz;
} SVECTOR3;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 idx;
    s16 x, y, z;
    SVECTOR3 rot;
} TargetInfo;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x44];
        s8 f1A84;
        s8 f1A85;
        u8 pad1A86[0x22];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u8;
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
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xE];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x82];
    u16 f2BA;
    s16 f2BC;
    s16 f2BE;
    s16 f2C0;
    u8 f2C2;
} Work_u8;
typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u16 f08;
    u16 f0A;
    u16 f0C;
} Entry14;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part178;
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
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x180];
    s16 f1F4;
    u8 pad1F6[0xCC];
    u8 f2C2;
} Work_u10;
typedef struct {
    u8 pad00[0x1825E];
    u16 f1825E;
    u8 pad18260[0x19A84 - 0x18260];
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x19CB4 - 0x19A86];
    Part178 *f19CB4;
} GState_u10;
typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08[3];
} Ovl21Tbl;
typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
    u8 pad19AB4[0x200];
    u8 *f19CB4;
} GlobalC76B0;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u12;
typedef struct {
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x468 - 0x2F4];
    s32 f468;
} Parts_u17;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s16 f38;
    u8 pad3A[0x36];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    s16 f1DE;
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts_u17 *f234;
} Work_u17;
typedef union {
    s32 w;
    struct {
        s16 hi;
        s16 lo;
    } h;
} U32_16;
typedef struct {
    u8 pad[0x19A88];
    u8 f19A88;
} S_800c76b0;
typedef struct {
    u8 pad[0x2C4];
    s8 f2C4;
} Obj_ovl21_80163638;
typedef struct {
    u8 pad0[0x21962];
    u8 unk21962;
} S_800c76b0_u26;

extern s32 ovl21_D_80163860[];
extern void (*ovl21_D_801638ec[])(void *, s32, s32);
extern s32 ovl21_D_80163b08;
extern u32 ovl21_D_80163b10;
extern void (*ovl21_D_8016390c[])(void *);
extern void (*ovl21_D_80163920[])(void *, s32, s32);
extern s32 D_800e1134;
extern u16 D_800e1136;
extern s32 D_8010c274;
extern const SVECTOR_u12 ovl21_D_801637c0;
extern s32 ovl21_D_80163934;
extern void (*ovl21_D_801638e4[])(void *, s32, s32, s32);

extern void func_80033648(void *);
extern void func_8004da40(void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern s16 func_80032f64(Work_u6 *, s16, s32);
extern void func_80032dbc(Work_u8 *, s32, s32, s32);
extern s32 func_80040bb4(s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80077adc();
extern void func_80082200();
void ovl21_80163338(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void ovl21_801634c8(void *arg0);
u32 ovl21_8016358c(void);
void ovl21_80163638(Obj_ovl21_80163638 *arg0, s32 arg1);
void ovl21_801636e4(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void ovl21_80161cf0(Work21 *arg0) {
    extern GameState D_800c76b0;
    extern Entry21 ovl21_D_8016393c[];
    extern u32 ovl21_D_80163b04;
    extern s32 ovl21_D_80163b0c;

    Entry21 *ent = &ovl21_D_8016393c[arg0->f2C2];

    if (arg0 == D_800c76b0.s18000.f1D40) {
        if (ovl21_D_80163b04 != 0) {
            if (D_800c76b0.s18000.f1C72 > 0 && !(D_800c76b0.s18000.f1A3C & 0x04000000)) {
                func_80052c6c(1, ovl21_D_80163860[ovl21_D_80163b04], 0);
                ovl21_D_80163860[32] = 0xBE;
            } else {
                func_80052c6c(1, ovl21_D_80163860[32], 0);
                if (D_800c76b0.s18000.f538 != 0 && ovl21_D_80163860[31] != 0) {
                    ovl21_D_80163860[32]--;
                }
                ovl21_D_80163b10++;
            }
        }
    }
    if ((arg0->f04 & ~0xFF) == 0x01030100) {
        arg0->f28 = ent->f02;
        arg0->f2C = ent->f04;
        arg0->f30 = ent->f06;
    }
    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl21_D_801638ec[((Work21Bytes *)arg0)->f04_b0](arg0, arg0->f1A4, arg0->f218);
        func_80033648(arg0);
        if (arg0->f2BA & 8) {
            if (arg0->f28 >= -0x1C83) {
                arg0->f28 = -0x1C84;
            }
            if (arg0->f28 < -0x6978) {
                arg0->f28 = -0x6978;
            }
            if (arg0->f28C < 0x226U && (D_800c76b0.s18000.f1AAC - 0x20) < arg0->f2C && arg0->f2C3 == 0) {
                if ((u32)(D_800c76b0.s18000.f1A85 - 1) < 4U) {
                    arg0->f2C3 = 1;
                    arg0->f1F2 = -1;
                    arg0->f2BA |= 4;
                    arg0->f00 |= 0xA;
                    if (ovl21_D_80163b10 < 0xA0U) {
                        func_80052bd0(2, 0);
                    }
                    arg0->f04 = 0x03000000;
                }
            }
        }
        if (ovl21_D_80163b04 < 3U) {
            ovl21_D_80163b0c = 0;
        }
        if (ovl21_D_80163b08 != 0 && !(arg0->f2BA & 1)) {
            arg0->f04 = 0x01020000;
        }
        if (arg0->f2C4 != 0) {
            if (arg0->f2C4 == 1) {
                ovl21_801636e4(arg0, 6, 0, 0xC00);
            }
            arg0->f2C4--;
        }
        func_8004da40(arg0, D_800c76b0.s18000.f288 + 0x28);
    }
}

void ovl21_80161ffc(Work *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80036e70(Work *);
    extern void func_80089d54(Work *, s32, s32, s32);
    extern GState D_800c76b0;
    extern Chunk32 D_800e9028;
    extern s32 ovl21_D_80163b00;
    extern s32 ovl21_D_80163b04;
    extern s32 ovl21_D_80163b0c;

    Parts *parts = arg0->f234;
    Sub2B4 *sub;

    D_800c76b0.f182FC = ovl21_80163338;
    *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
    arg0->f1F2 = 0xA;
    arg0->f25D = 0;
    ovl21_D_80163b00 = 0;
    ovl21_D_80163b04 = 0;
    ovl21_D_80163b0c = 0;
    ovl21_D_80163b08 = 0;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2B4.f00 = 0;
    arg0->f2B4.f02 = 0;
    arg0->f2B4.f04 = 0;
    arg0->f2B4.f06 = 0;
    arg0->f2B4.f0E = 0;
    arg0->f1AA |= 0x2000;
    arg0->f00 |= 0x800000;
    sub = &arg0->f2B4;
    sub->f0C = 0;
    sub->f0A = 0;
    arg0->f2B4.f08 = 0;
    arg0->f2B4.f0F = 0;
    arg0->f2B4.f10 = 0;
    arg0->f1E8 = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    parts->f2F0 = 0;
    parts->f468 = 0;
    arg0->f1DA = 0xC00;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f00 |= 0x02000000;
    arg0->f1B8 = D_800e9028;
    arg0->f284 = 1;
    arg0->f13A = 0x64;
    arg0->f130 = 0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1;
    arg0->f136 = 1;
    arg0->f12E = 1;
    arg0->f138 = 1;
    arg0->f28A = 0x320;
    func_80036e70(arg0);
    arg0->f66 = (func_80033604() & 0xFF) * 0x10;
    arg0->f68 = 0;
    ovl21_801634c8(arg0);
    arg0->f00 |= 0x1C000002;
    func_800339dc(arg0->f208, 0, 0, 0, &arg0->f28);
}

void ovl21_801621d8(void *arg0, s32 arg1, s32 arg2) {
    ovl21_D_8016390c[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    ovl21_D_80163920[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void ovl21_80162254(void) {

}

void ovl21_8016225c(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80036b84();

    *(u16 *)((u8 *)arg0 + 0x2BA) |= 8;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        if (func_80036b84(arg0, 1, 0, 0) != 0) {
            if (!(func_80033604() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) += 1;
            }
        }
        break;
    case 1:
        *(u8 *)((u8 *)arg0 + 6) -= func_80036b84(arg0, 0, 0, 0);
        if (*(u8 *)((u8 *)arg0 + 6) != 0) {
            if (!(func_80033604() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) -= 1;
            }
        }
        break;
    }
}

void ovl21_80162330(void) {

}

void ovl21_80162338(Work_u6 *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern s32 func_80033604(void);
    extern s32 func_800408c0(s16);
    extern s32 func_80040968(s16);
    extern void func_80040e58(s16 *, void *);
    extern void func_80077d18(s32, Work_u6 *);
    extern void func_800837d0(s16, SVECTOR *, SVECTOR *);

    SVECTOR sp10;
    s16 d;

    arg0->f2BA |= 8;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f2B4 = func_80032d14(-0x6270, -0x708, arg0->z.s.lo, arg0->y.s.lo);
        arg0->f1E0 = 0;
        arg0->state.b.b2++;
    case 1:
        if (!(func_80033604() & 3)) {
            if (arg0->y.l < -0x708 && !(func_80033604() & 3)) {
                arg0->state.w = 0x01020000;
            } else {
                arg0->state.w = 0x01000000;
            }
            return;
        }
        if ((func_80033604() & 3) == 2) {
            func_80077d18(0, arg0);
        }
        arg0->f2B8 = (s16)(arg0->f66 - 0x400) + (func_80033604() & 0xFF) * 8;
        arg0->state.b.b2++;
    case 2:
        if (arg0->f1E0 < 0x8C) {
            arg0->f1E0 += 0x14;
        }
        sp10.vz = arg0->f1E0;
        sp10.vx = 0;
        sp10.vy = 0;
        d = func_80032f64(arg0, arg0->f2B8, 0x20);
        if (d == 0) {
            arg0->state.b.b2 = 1;
        }
        arg0->f66 += d;
        func_800837d0(arg0->f66, &sp10, &sp10);
        arg0->f2B6 = (sp10.vz * 0x64000) / 1130400;
        arg0->f2B4 = (arg0->f2B4 + arg0->f2B6) & 0xFFF;
        arg0->f28 += sp10.vx;
        arg0->z.l = (func_800408c0(arg0->f2B4) * 0x708) / 4096 - 0x6270;
        arg0->y.l = (-(func_80040968(arg0->f2B4) * 0x708)) / 4096 - 0x708;
        arg0->f1DA = 0xC00;
        arg0->f1DC = 0xC00 - arg0->f2B4;
        func_80040e58(&arg0->f1D8, arg0->f70);
        break;
    }
}

void ovl21_801625a4(void) {

}

void ovl21_801625ac(Work_u8 *arg0) {
    extern void func_80032b5c(Work_u8 *, s32);
    extern s32 func_80036b84(Work_u8 *, s32, s32, s32);
    extern void func_80036e70(Work_u8 *);
    extern void func_80040e58(SVECTOR3 *, MATRIX *);
    extern void func_800424ec(void *, MATRIX *, MATRIX *);
    extern void func_80077d18(s32, Work_u8 *);
    extern GameState_u8 D_800c76b0;
    extern TargetInfo ovl21_D_8016393c[];
    extern u32 ovl21_D_80163b00;
    extern s32 ovl21_D_80163b04;
    extern u32 ovl21_D_80163b0c;

    MATRIX mat2;
    MATRIX mat1;
    s32 pad[4];
    u8 *parts;

    parts = arg0->f234;
    arg0->f2BA |= 8;
    switch (arg0->f06) {
    case 0:
        func_80077d18(3, arg0);
        *(s32 *)(parts + 0x2F0) = 1;
        *(s32 *)(parts + 0x468) = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f2C2 = ovl21_8016358c();
        arg0->f2BA |= 1;
        arg0->f06++;
    case 1:
        if (func_80036b84(arg0, 2, 0, 0) != 0) {
            func_80036e70(arg0);
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
            arg0->f1F4 = 0;
            arg0->f00 |= 0x2000;
            arg0->f06++;
        }
        break;
    case 2:
        {
            s32 dy, dist, dz;
            TargetInfo *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            func_80036b84(arg0, 3, 0, 0);
            dz = -0x6270 - arg0->f30;
            dy = -0x708 - arg0->f2C;
            dist = func_80040bb4(dz * dz + dy * dy);
            if (++arg0->f206 == 0x10) {
                arg0->f206 = 0;
                func_80077d18(3, arg0);
            }
            if (dist >= 0x709) {
                if ((arg0->f2BA & 2) || arg0->f1F4 >= 0x5A) {
                    arg0->f2BA &= ~2;
                    ovl21_801634c8(arg0);
                    *(s32 *)(parts + 0x2F0) = 0;
                    *(s32 *)(parts + 0x468) = 0;
                    arg0->f2BA &= ~1;
                    ovl21_D_80163b00 &= ~(1 << arg0->f2C2);
                    arg0->f00 &= ~0x2000;
                    *(s32 *)&arg0->f04 = 0x01000000;
                    return;
                }
                arg0->f1E2 = 0;
                arg0->f30 = -0x6270 - (dz * 0x708) / dist;
                arg0->f2C = -0x708 - (dy * 0x708) / dist;
            }
            if (arg0->f1F4 < 0x5A) {
                arg0->f1F4++;
            }
            ti = &ovl21_D_8016393c[arg0->f2C2];
            p = D_800c76b0.s18000.f1CB4;
            func_80040e58(&ti->rot, &mat1);
            mat1.t[0] = ti->x;
            mat1.t[1] = ti->y;
            mat1.t[2] = ti->z;
            func_800424ec(p + ti->idx * 0x178 + 0x38, &mat1, &mat2);
            arg0->f2BC = mat2.t[0];
            arg0->f2BE = mat2.t[1];
            arg0->f2C0 = mat2.t[2];
            dx = arg0->f28 - mat2.t[0];
            dz2 = arg0->f30 - mat2.t[2];
            hit = 0;
            if (func_80040bb4(dx * dx + dz2 * dz2) < 0xC8) {
                s32 ady = arg0->f2C - arg0->f2BE;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < 0xC8) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                arg0->f2BA = (arg0->f2BA | 2) & ~8;
                ovl21_D_80163b04++;
                if (D_800c76b0.s18000.f1CEF == 0) {
                    D_800c76b0.s18000.f1A84 = 5;
                    D_800c76b0.s18000.f1A85 = 0;
                    D_800c76b0.s18000.f1CD0 = arg0;
                    D_800c76b0.s18000.f1CA4 = arg0->f224;
                    D_800e1136 = 0;
                    D_800c76b0.s18000.f1CA8 = arg0->f228;
                    if (ovl21_D_80163b0c >= 0xE2U) {
                        D_800e1134 = 0x03000000;
                        D_800c76b0.s18000.f1C72 = -1;
                        D_800c76b0.s18000.f1CEF = 0x80;
                        ovl21_D_80163b08 = 1;
                        D_800c76b0.s18000.f1A3C |= 0x04000000;
                    }
                }
                *(s32 *)&arg0->f04 = 0x01030000;
                arg0->f00 &= ~0x2000;
                if (ovl21_D_80163b10 < 0xA0U) {
                    func_80052bd0(4, 0);
                    func_80052d10(0xC, 0x8C, 0x32, 1);
                }
            } else {
                if (!(arg0->f2BA & 2) && arg0->f1F4 < 0x5A) {
                    func_80032dbc(arg0, arg0->f2BC, arg0->f2C0, 0x40);
                    dy = arg0->f2BE - (arg0->f2C + arg0->f1E2);
                    if (dy >= 0x65) {
                        dy = 0x64;
                    }
                    if (dy < -0x64) {
                        dy = -0x64;
                    }
                    arg0->f1E2 = dy;
                } else {
                    arg0->f1E2++;
                }
                arg0->f2C += arg0->f1E2;
                if (arg0->f1E0 < 0xC8) {
                    arg0->f1E0 += arg0->f1F6++;
                }
                func_80032b5c(arg0, 0);
            }
        }
        break;
    }
}

void ovl21_80162b58(void) {

}

void ovl21_80162b60(Work_u10 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80036b84(Work_u10 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u10 *);
    extern GState_u10 D_800c76b0;
    extern Entry14 ovl21_D_8016393c[];
    extern u32 ovl21_D_80163b04[1];
    extern s32 ovl21_D_80163b0c;

    Part178 *base = D_800c76b0.f19CB4;
    Entry14 *p = &ovl21_D_8016393c[arg0->f2C2];

    switch (arg0->f04.b.b2) {
    case 0:
        func_80077d18(3, arg0);
        arg0->f00 |= 0x03000000;
        arg0->f64 = p->f08;
        arg0->f66 = p->f0A;
        arg0->f68 = p->f0C;
        arg0->f70 = base[p->f00].f38;
        arg0->f1F4 = ((u8)func_80033604() >> 4) + 0x5A;
        arg0->f04.b.b2++;
    case 1:
        arg0->f28 = p->f02;
        arg0->f2C = p->f04;
        arg0->f30 = p->f06;
        func_80036b84(arg0, 2, 0, 0);
        if (D_800c76b0.f1825E != 0 || D_8010c274 != 0) {
            arg0->f1F4 -= 8;
        } else {
            arg0->f1F4--;
        }
        if (arg0->f1F4 < 0 && ovl21_D_80163b08 == 0) {
            arg0->f04.w = 0x01040000;
            if (--ovl21_D_80163b04[0] == 0) {
                D_800c76b0.f19A84 = 1;
                D_800c76b0.f19A85 = 0;
                D_800e1136 = 0;
            }
        }
        break;
    }
    if (ovl21_D_80163b04[0] >= 3U) {
        ovl21_D_80163b0c++;
    }
}

void ovl21_80162d4c(void) {

}

void ovl21_80162d54(u8 *arg0) {
    extern s32 func_80032b5c();
    extern s16 func_80032d14();
    extern void func_80036e70();
    extern s32 func_80040e58();
    extern s32 func_800424ec();
    extern s32 func_80069f1c();
    extern s32 func_80077d18();
    extern void func_800837d0();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_80112710;
    extern Ovl21Tbl ovl21_D_8016393c[];
    extern u32 ovl21_D_80163b00;

    SVECTOR_u12 sv;
    MATRIX m0;
    MATRIX m1;
    s32 pad[4];
    u8 *parts;

    parts = *(u8 **)(arg0 + 0x234);
    sv = ovl21_D_801637c0;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        Ovl21Tbl *tbl = &ovl21_D_8016393c[*(u8 *)(arg0 + 0x2C2)];
        u8 *p;
        s16 ang;
        *(u32 *)arg0 &= 0xFEFFFFFF;
        p = D_800c76b0.f19CB4;
        func_80040e58(tbl->f08, &m0);
        m0.t[0] = tbl->f02;
        m0.t[1] = tbl->f04;
        m0.t[2] = tbl->f06;
        func_800424ec(p + tbl->f00 * 0x178 + 0x38, &m0, &m1);
        *(s32 *)(arg0 + 0x28) = m1.t[0];
        *(s32 *)(arg0 + 0x2C) = m1.t[1];
        *(s32 *)(arg0 + 0x30) = m1.t[2];
        ang = func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, *(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32));
        *(s16 *)(arg0 + 0x1E0) = 0x32;
        *(s16 *)(arg0 + 0x1E4) = 0;
        func_800837d0(ang, arg0 + 0x1E0, arg0 + 0x1E0);
        *(s16 *)(arg0 + 0x64) = 0;
        *(s16 *)(arg0 + 0x66) = 0;
        *(s16 *)(arg0 + 0x68) = 0;
        *(u8 **)(arg0 + 0x70) = arg0 + 0x1B8;
        func_80036e70(arg0);
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(u16 *)(arg0 + 0x1E2) = 0x14;
        *(u8 *)(arg0 + 6) += 1;
    }
    case 1: {
        s32 diff;
        s16 flr;
        func_80032b5c(arg0, 0);
        *(u16 *)(arg0 + 0x1F4) += 2;
        *(s16 *)(arg0 + 0x1E2) += *(u16 *)(arg0 + 0x1F4);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1E2);
        diff = *(s16 *)(arg0 + 0x1DC) - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 0x10) {
            if (*(s16 *)(arg0 + 0x1DC) >= 0xC00) {
                *(s16 *)(arg0 + 0x1DC) += 0x10;
            } else {
                *(s16 *)(arg0 + 0x1DC) -= 0x10;
            }
            func_80040e58(arg0 + 0x1D8, *(void **)(arg0 + 0x70));
        }
        flr = func_80069f1c(arg0 + 0x28, 1, 0x400, 0);
        if (D_80112710 < flr) {
            flr = D_80112710;
        }
        if (*(s32 *)(arg0 + 0x2C) >= flr) {
            func_80077d18(1, arg0);
            *(s32 *)(arg0 + 0x2C) = flr;
            ovl21_801634c8(arg0);
            *(s32 *)(parts + 0x2F0) = 0;
            *(s32 *)(parts + 0x468) = 0;
            *(u16 *)(arg0 + 0x2BA) &= 0xFFFE;
            ovl21_D_80163b00 &= ~(1 << *(u8 *)(arg0 + 0x2C2));
            *(s32 *)(arg0 + 4) = 0x01000000;
        }
        break;
    }
    }
}

void ovl21_80163020(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 4) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 ovl21_80163040(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        ovl21_80163638(arg0, (*(u8 *)((s8 *)(arg0) + (5))));
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl21_80163020(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl21_D_80163934)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void ovl21_801630c8(void) {

}

void ovl21_801630d0(void) {

}

void ovl21_801630d8(Work_u17 *arg0) {
    extern s32 func_80036b84(Work_u17 *, s32, s32, s32);
    extern void func_80040e58(s16 *, void *);
    extern s32 func_80069f1c(s32 *, s32, s32, s32);
    extern U32_16 D_80112710;

    Parts_u17 *parts = arg0->f234;
    s32 diff;
    s16 y;

    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E2 = 0x32;
        arg0->f06++;
    case 1:
        arg0->f1F4 += 2;
        arg0->f1E2 += arg0->f1F4;
        arg0->f2C += arg0->f1E2;
        diff = arg0->f1DC - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= 0x11) {
            if (arg0->f1DC < 0xC00) {
                arg0->f1DC -= 0x10;
            } else {
                arg0->f1DC += 0x10;
            }
            func_80040e58(&arg0->f1D8, arg0->f70);
        }
        y = func_80069f1c(&arg0->f28, 1, 0x400, 0);
        if (D_80112710.w < y) {
            y = D_80112710.w;
        }
        if (y >= -0x1C1F && arg0->f2C >= y) {
            arg0->f2C = y;
            parts->f2F0 = 1;
            parts->f468 = 1;
            arg0->f1E2 = 0x14;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f06 += func_80036b84(arg0, 4, 0, 0);
    case 3:
        arg0->f2C += arg0->f1E2;
        ovl21_801634c8(arg0);
        if (arg0->f30 == arg0->f38) {
            arg0->f06++;
        }
        break;
    case 4:
        break;
    }
}

void ovl21_80163280(void *arg0) {
    extern s32 func_80036b84();
    extern s32 func_80037780();
    extern f32 func_80077d18();
    extern s32 D_800e9028;

    u16 sp10[3];
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {
    case 0:
        func_80077d18(2, arg0);
        sp10[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
        sp10[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
        sp10[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s32 *)((s8 *)(temp_s1) + (0x2F0))) = 1;
        (*(s32 *)((s8 *)(temp_s1) + (0x468))) = 1;
        func_80037780(0x100C00, 0, &D_800e9028, sp10);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        func_80036b84(arg0, 4, 0, 0);
        return;
    }
}

void ovl21_80163338(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0 D_800c76b0;

    s32 idx = (D_800c76b0.f19A88 == 0xF);
    ovl21_D_801638e4[idx](arg0, arg1, arg2, arg3);
}

void ovl21_80163388(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    }
}

void ovl21_80163454(void *arg0) {
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0F000000;
        func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        return;
    }
}

void ovl21_801634c8(void *arg0) {
    extern s32 func_80032d14();
    extern s32 func_800408c0();
    extern s32 func_80040968();
    extern s32 func_80040e58();

    s16 temp_v0;
    s32 var_v0;

    temp_v0 = func_80032d14(-0x6270, -0x708, (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg0) + (0x2E))));
    (*(s16 *)((s8 *)(arg0) + (0x2B4))) = temp_v0;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (((s32) (func_800408c0(temp_v0) * 0x708) / 4096) - 0x6270);
    var_v0 = -(func_80040968((*(s16 *)((s8 *)(arg0) + (0x2B4)))) * 0x708);
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((var_v0 >> 0xC) - 0x708);
    (*(s16 *)((s8 *)(arg0) + (0x1DA))) = 0xC00;
    (*(s16 *)((s8 *)(arg0) + (0x1DC))) = (s16) (0xC00 - (u16) (*(s16 *)((s8 *)(arg0) + (0x2B4))));
    func_80040e58((unsigned char *)(arg0) + 0x1D8, (*(s32 *)((s8 *)(arg0) + (0x70))));
}

u32 ovl21_8016358c(void) {
    extern s32 func_80033604();
    extern u32 ovl21_D_80163b00;

    u32 i;
    u32 r;
    u32 mask;

    for (i = 0; i < 0x20U; i++) {
        r = (u32)(func_80033604() & 0xFF) >> 3;
        mask = 1U << r;
        if (!(ovl21_D_80163b00 & mask)) {
            ovl21_D_80163b00 |= mask;
            return r;
        }
    }
    mask = 1;
    for (r = 0; r < 0x20U; r++) {
        if (!(ovl21_D_80163b00 & mask)) {
            ovl21_D_80163b00 |= r;
            return r;
        }
        mask <<= 1;
    }
}

void ovl21_80163638(Obj_ovl21_80163638 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 11:
        ovl21_801636e4(arg0, 4, 9, 0x800);
        break;
    case 13:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 14:
        arg0->f2C4 = 7;
        break;
    case 15:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 18:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        ovl21_801636e4(arg0, 5, 4, 0x1300);
        break;
    }
}

void ovl21_801636e4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80033604();
    extern void func_80037780();

    s16 sp10[4];
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80082200(sp10, 0, 8);
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s32) (func_80033604() << 0x18) >> 0x14, temp_s3 + 0x38, sp10);
}

void ovl21_80163760(void *arg0, void *arg1) {
    extern S_800c76b0_u26 D_800c76b0;

    u16 rot;

    if (D_800c76b0.unk21962 & 8) {
        (*(s32 *)(arg1)) |= 0x4A;
    } else {
        (*(s32 *)(arg1)) = 0;
    }
    rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(s16 *)((s8 *)(arg1) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x132))) = -0xA;
    (*(s16 *)((s8 *)(arg1) + (0x136))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x13C))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x130))) = (s16) (rot + 0x800);
}
