/* Merged Pure-C TU: ovl01/game/ovl01_mod_207 (33 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x2D8];
    void *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
} Arg_79470;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x1760];
    Mat32 dst;
} Sub79560;
typedef struct {
    u8 pad[0x234];
    Sub79560 *f234;
} Arg79560;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x15E8];
    Mat32 dst;
} Sub79664;
typedef struct {
    u8 pad[0x234];
    Sub79664 *f234;
} Arg79664;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
} Sys79818;
typedef struct {
    u8 pad0[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
} Sub79818;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            s8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x123];
    u16 f12C;
    u16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u16 f136;
    u16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[8];
    u8 f208[0x2C];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
    void *f254;
    u8 pad258[4];
    u8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[8];
    s16 f278;
    u16 f27A;
    u8 pad27C[8];
    s32 f284;
} Enemy79818;
typedef struct {
    u16 v[28];
} Arr28;
typedef struct {
    u16 v[2][28];
} Arr2x28u;
typedef struct {
    s16 v[2][28];
} Arr2x28s;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} S_sub;
typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0x40];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    S_sub *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} S_part;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    S_part *f234;
} S_arg0;
typedef struct {
    u32 f00;
    u8 pad04[0xA4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
} PartCopy;
typedef struct {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0x12C - 0x68];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1780;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x1028 - 0x38];
    PartCopy f1028;
    u8 pad10F8[0x1608 - 0x10F8];
    PartCopy f1608;
    u8 pad16D8[0x1780 - 0x16D8];
    Sub1780 f1780;
} Sub234;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 pad06[0x1AA - 6];
    u16 f1AA;
    u8 pad1AC[0x1ED - 0x1AC];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub234 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x2A0 - 0x25D];
    void (*f2A0)(void);
    void (*f2A4)(void);
    u8 pad2A8[0x10];
    s16 f2B8;
    s16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Obj79f14;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x19A5C - 0x18288];
    u32 f19A5C;
    u8 pad19A60[0x21960 - 0x19A60];
    u16 f21960;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xC];
    s16 f0c;
} Sub120;
typedef struct {
    s32 f00;
    u8 pad04[4];
    s32 f08[5];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0xB8];
    Sub120 *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} Part7a0f8;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part7a0f8 *f234;
} Arg7a0f8;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GlobalC76B0_u18;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7F00];
    u16 f21960;
} S_800c76b0_u19;
typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u16 pad5E;
    u8 pad60[4];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1608;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x15D0];
    Sub1608 f1608;
} Sub_7a250;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[0x1E7];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub_7a250 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x5B];
    s16 f2B8;
    u16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Arg_7a250;
typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x58];
    s32 f60;
    u8 pad64[0x44];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x4C];
    s16 f11C;
    u8 pad11E[0x5A];
} Part7a3e0;
typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;
typedef struct {
    u8 pad0[0x1A8];
    u16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x5C];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part7a3e0 *f234;
} Arg7a3e0;
typedef struct {
    u8 pad[0x18284];
    s32 f18284;
} S7a54c;
typedef struct {
    u8 pad[0x19E80];
    void (*f19e80[28])(void);
} S7a754G;

extern void (*D_8011a870[])(void *, s32, s32);
extern void (*D_8011a894[])(void *);
extern s32 D_800e8ce0;
extern s32 D_800e8eb8;
extern const Arr28 D_800b9a9c;
extern const Arr2x28u D_800b9ad4;
extern const Arr2x28s D_800b9b44;
extern void (*D_8011a904[])(Enemy79818 *);
extern s32 D_800e1130;
extern s32 D_800e8cc0;
extern Pair2 D_8011a860[];
extern s32 D_80124838;
extern s32 D_8011a974;
extern s32 D_8011a984;
extern s32 D_8011a988;

extern void func_80034280(void *, s32);
extern void func_8004db5c(void *);
extern void func_8004dcb8(void *, s32);
extern void func_8007ba00(void);
extern s32 func_8007a904();
extern s32 func_8007acc0();
extern s32 func_8007ad14();
extern s32 func_8007aa2c(Arg79664 *);
extern s32 func_800351e8();
extern s32 func_8007aaa8();
extern s32 func_8007ab24();
extern s32 func_8007a8e8();
extern s32 func_8007a7e4();
extern s32 func_800350e8();
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Enemy79818 *, s32, s32, s32);
extern void func_8007ac14(S_arg0 *);
extern s32 func_80035c08(Obj79f14 *, s32);
extern void func_800805d8(void);
extern void func_800805f4(void);
extern void func_8004a5b4(void *, s32);
extern s32 func_80035e34();
extern s32 func_80035e3c();

void func_80079470(Arg_79470 *arg0) {
    extern S_800c76b0 D_800c76b0;

    u8 pad[24];
    func_8007ba00();
    if (arg0 == D_800c76b0.f19D3C) {
        if (D_800c76b0.f19A60 & 0x40000000) {
            return;
        }
    } else {
        if (D_800c76b0.f19A60 & 0x20000000) {
            return;
        }
    }
    D_8011a870[arg0->f4](arg0, arg0->f1A4, arg0->f218);
    func_80034280(arg0, arg0->f66);
    D_8011a894[arg0->f8 - 0x40](arg0);
    func_8004db5c(arg0);
    if (arg0->f8 == 0x45 || arg0->f8 == 0x4F) {
        func_8004dcb8(arg0, 0x800);
    } else {
        func_8004dcb8(arg0, 0x1000);
    }
}

void func_80079560(Arg79560 *arg0) {
    Sub79560 *p = arg0->f234;
    p->dst = p->src;
}

void func_800795ac(void) {
    func_8007a904();
}

void func_800795c8(void *arg0, void *arg1) {
    u16 temp_v1;
    void *temp_a0;
    void *temp_v1_2;
    void *var_a1;

    var_a1 = arg1;
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x800) {
        var_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xF7FF);
        temp_a0 = (unsigned char *)(var_a1) + 0x1608;
        temp_v1_2 = (unsigned char *)(var_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(var_a1) + (0x1028))) = 1;
        (*(s32 *)((s8 *)(var_a1) + (0x1608))) = 0;
    }
    func_8007acc0(arg0, var_a1);
    func_8007ad14(arg0);
}

s32 func_80079664(Arg79664 *arg0) {
    Sub79664 *p = arg0->f234;
    p->dst = p->src;
    return func_8007aa2c(arg0);
}

void func_800796c4(s32 arg0) {
    extern s32 func_800837ac();

    if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
        func_800351e8(arg0);
    }
}

void func_80079704(void) {
    func_8007aaa8();
}

void func_80079720(void) {
    func_8007ab24();
}

void func_8007973c(void) {
    func_8007a8e8();
}

void func_80079758(void) {
    func_8007a7e4();
}

void func_80079774(void) {

}

void func_8007977c(void *arg0) {
    extern s32 func_800837ac();
    extern s32 func_8008794c();

    u16 temp_v1;

    if ((func_800837ac(&D_800e8eb8, 5) == 0) && (func_800837ac(&D_800e8eb8, 0xF) == 0)) {
        temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
        if (temp_v1 & 0x100) {
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
            func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        }
    }
}

void func_800797f4(void) {
    func_800350e8();
}

void func_80079810(void) {

}

void func_80079818(Enemy79818 *e, s32 arg1, s32 arg2) {
    extern Sys79818 D_800c76b0;

    Arr28 t1 = D_800b9a9c;
    Arr2x28u t2 = D_800b9ad4;
    Arr2x28s t3 = D_800b9b44;
    u16 hp;

    e->f04.w = 0x01000000;
    hp = t1.v[e->f08 - 0x40];
    e->f26C = 0;
    e->f268 = 0;
    e->f278 = 0;
    e->f264 = 0;
    e->f26F = 0;
    e->f250 = e;
    e->f254 = e;
    e->f1E8 = 0;
    e->f27A = hp;
    func_80089d54(e, arg1, arg2, 0x100);
    if (e->f08 != 0x4B) {
        Sub79818 *sub;
        e->f25D = 8;
        e->f25C = 0;
        sub = (Sub79818 *)(e->f234 + 0xBC0);
        sub->f134 = 0x60;
        sub->f136 = 0x60;
        sub->f138 = 0x200;
        sub->f130 = 0;
        sub->f132 = 0;
        sub->f13A = 0x138;
        e->f25C |= 0x92;
    }
    e->f284 = 1;
    e->f130 = 0;
    {
        s32 w = t2.v[0][e->f08 - 0x40];
        e->f132 = 0;
        e->f134 = -w * 0x12;
    }
    e->f136 = t2.v[1][e->f08 - 0x40];
    e->f13A = t2.v[0][e->f08 - 0x40] * 0x12;
    e->f138 = t2.v[1][e->f08 - 0x40];
    e->f12C = t2.v[1][e->f08 - 0x40];
    e->f12E = t2.v[1][e->f08 - 0x40];
    func_800339dc(e->f208, 0, t3.v[0][e->f08 - 0x40] | (t3.v[1][e->f08 - 0x40] << 16), 0, e->f234 + 0x4C);
    e->f1AA |= 0x1000;
    if (e->f1AA & 0x400) {
        D_800c76b0.f19A5C |= 0x10000000;
        e->f1AA &= ~0x1000;
    } else {
        e->f1AA |= 0x4000;
        e->f1F2 = -1;
        e->f1FE = -1;
        if (e->f08 == 0x41 || e->f08 == 0x43 || e->f08 == 0x45 || e->f08 == 0x4F) {
            D_800c76b0.f19A5C &= ~0x10000000;
        }
    }
    if (e->f1AA & 0x4000) {
        e->f04.b.b0 = 4;
        e->f04.b.b1 = 6;
    }
    D_8011a904[e->f08 - 0x40](e);
}

void func_80079cb0(S_arg0 *arg0) {
    extern void func_80040e58(void *, void *);
    extern void func_80066288(S_arg0 *, S_part *);
    extern void func_8008794c(S_arg0 *, S_part *, s32);
    extern S_800c76b0_u15 D_800c76b0;

    S_part *p;

    arg0->f234[15].f0 = 0;
    if (arg0->f1AA & 0x800) {
        S_part *base = arg0->f234;
        S_part *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        base[15].f0 = 0;
        base[11].f0 = 1;
    }
    {
        S_part *base = arg0->f234;
        p = &base[16];
        base[16].f0 = 0;
        p->f64 = base->f64;
        p->f12C = base->f12C;
        p->f1C = base->f1C;
        p->f20 = base->f20;
        p->f24 = base->f24;
        p->f58 = 0;
        p->f5A = 0;
        p->f5C = 0;
        func_80040e58(&base[16].f58, &base[16].f8);
    }
    func_8008794c(arg0, &arg0->f234[0], 0);
    func_8008794c(arg0, &arg0->f234[9], 0);
    func_8008794c(arg0, &arg0->f234[10], 0);
    func_8008794c(arg0, &arg0->f234[12], 0);
    func_8008794c(arg0, &arg0->f234[13], 0);
    p = &arg0->f234[0];
    p->f120->f10 = 0;
    func_80066288(arg0, p);
    p = &arg0->f234[16];
    p->f120->f10 = 0;
    func_80066288(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (D_800c76b0.f21962 & 8) {
            p = &arg0->f234[0];
            p->f120->f10 = 0x1000;
            func_80066288(arg0, p);
            {
                S_part *base = arg0->f234;
                base[16].f0 |= 1;
                p = &base[16];
                p->f120->f10 = 0x1000;
                func_80066288(arg0, p);
            }
        }
        func_8007ac14(arg0);
    }
}

void func_80079e9c(void *arg0) {
    void *temp_a0;
    void *temp_a1;
    void *temp_v1;

    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1608))) = 0;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x800) {
        temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        temp_a0 = (unsigned char *)(temp_a1) + 0x1608;
        temp_v1 = (unsigned char *)(temp_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(temp_a1) + (0x1608))) = 0;
        (*(s32 *)((s8 *)(temp_a1) + (0x1028))) = 1;
    }
}

void func_80079f14(Obj79f14 *arg0) {
    extern s32 func_800837ac(void *, s32);
    extern GlobalC76B0 D_800c76b0;

    u8 *s;
    u8 *p;

    if (arg0->f1AA & 0x400) {
        arg0->f1AA |= 0x800;
    }
    arg0->f234->f1608.f00 = 0;
    if (arg0->f1AA & 0x800) {
        Sub234 *v = arg0->f234;
        arg0->f1AA &= ~0x800;
        s = (u8 *)&v->f1608;
        p = (u8 *)&v->f1028;
        ((PartCopy *)p)->fA8 = ((PartCopy *)s)->fA8;
        ((PartCopy *)p)->fAC = ((PartCopy *)s)->fAC;
        ((PartCopy *)p)->fB0 = ((PartCopy *)s)->fB0;
        ((PartCopy *)p)->fB4 = ((PartCopy *)s)->fB4;
        ((PartCopy *)p)->fC4 = ((PartCopy *)s)->fC4;
        ((PartCopy *)p)->fC6 = ((PartCopy *)s)->fC6;
        ((PartCopy *)p)->fCC = ((PartCopy *)s)->fCC;
        ((PartCopy *)p)->fC8 = ((PartCopy *)s)->fC8;
        v->f1028.f00 = 1;
        v->f1608.f00 = 0;
    }
    p = (u8 *)&arg0->f234->f1780;
    s = (u8 *)arg0->f234;
    ((Sub234 *)s)->f1780.f00 = 0;
    ((Sub1780 *)p)->f64 = ((Sub234 *)s)->f38;
    ((Sub1780 *)p)->f1C = 0x42;
    ((Sub1780 *)p)->f12C = s;
    ((Sub1780 *)p)->f20 = -0x28E;
    ((Sub1780 *)p)->f24 = 0;
    ((Sub1780 *)p)->f58 = 0;
    ((Sub1780 *)p)->f5A = 0;
    ((Sub1780 *)p)->f5C = 0;
    ((Sub1780 *)p)->f130 = 0;
    ((Sub1780 *)p)->f132 = 0;
    if (func_800837ac(&D_800e8cc0, 0x50) != 0) {
        ((Sub234 *)s)->f1780.f00 = 1;
    }
    arg0->f234->f00 |= 0x4000;
    arg0->f2A0 = func_800805d8;
    arg0->f2A4 = func_800805f4;
    if (!(arg0->f1AA & 0x80)) {
        D_800c76b0.f18284 = func_80035c08(arg0, D_800c76b0.f18284);
    }
    arg0->f1AA |= 0x80;
    if (D_800c76b0.f19A5C & 0x10000000) {
        arg0->f254 = &D_800e1130;
        arg0->f04 = 1;
        arg0->f25C = 0;
        arg0->f05 = 0;
        arg0->f1F2 = D_800c76b0.f21960;
        arg0->f1FE = 200;
    }
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
}

void func_8007a0f8(Arg7a0f8 *arg0) {
    extern void func_80040e58(s16 *, s32 *);
    extern void func_80066288(Arg7a0f8 *, Part7a0f8 *);
    extern void func_8008794c(Arg7a0f8 *, Part7a0f8 *, s32);
    extern GlobalC76B0_u18 D_800c76b0;

    Part7a0f8 *base = arg0->f234;
    Part7a0f8 *p = &base[15];
    Sub120 *sub;

    p->f00 = 0;
    p->f64 = base->f64;
    p->f12C = base->f12C;
    p->f1C = base->f1C;
    p->f20 = base->f20;
    p->f24 = base->f24;
    p->f58 = 0;
    p->f5A = 0;
    p->f5C = 0;
    func_80040e58(&p->f58, p->f08);
    func_8008794c(arg0, arg0->f234, 0);
    func_8008794c(arg0, &arg0->f234[9], 0);
    func_8008794c(arg0, &arg0->f234[12], 0);
    p = arg0->f234;
    sub = p->f120;
    sub->f0c = 0;
    func_80066288(arg0, p);
    p = &arg0->f234[15];
    sub = p->f120;
    sub->f0c = 0;
    func_80066288(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (D_800c76b0.f21962 & 8) {
            p = arg0->f234;
            sub = p->f120;
            sub->f0c = 0x1000;
            func_80066288(arg0, p);
            p = &arg0->f234[15];
            p->f00 |= 1;
            sub = p->f120;
            sub->f0c = 0x1000;
            func_80066288(arg0, p);
        }
        arg0->f1AA |= 0x100;
    }
}

void func_8007a250(Arg_7a250 *arg0) {
    extern void func_80040e58(void *, void *);
    extern s32 func_800837ac(void *, s32);
    extern S_800c76b0_u19 D_800c76b0;

    Sub_7a250 *s1;
    Sub1608 *s0;

    if (D_800c76b0.f19A5C & 0x10000000) {
        u16 hp;
        arg0->f254 = &D_800e1130;
        arg0->f4 = 1;
        arg0->f25C = 0;
        arg0->f5 = 0;
        hp = D_800c76b0.f21960;
        arg0->f1FE = 0xC8;
        arg0->f1F2 = hp;
    }
    s1 = arg0->f234;
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
    s0 = &s1->f1608;
    s1->f1608.f0 = 0;
    s0->f64 = s1->f38;
    s0->f1C = 8;
    s0->f12C = s1;
    s0->f20 = -0x1AD;
    s0->f24 = 0;
    s0->f58 = 0;
    s0->f5A = 0;
    s0->f5C = 0;
    func_80040e58(&s1->f1608.f58, s1->f1608.f8);
    s0->f130 = 0;
    s0->f132 = 0;
    s1->f1608.f0 |= 0x40;
    if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
        s1->f1608.f0 |= 1;
    }
}

void func_8007a360(void *arg0) {
    void *temp_a0;
    void *temp_a1;
    void *temp_v1;

    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1608))) = 0;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x800) {
        temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        temp_a0 = (unsigned char *)(temp_a1) + 0x1608;
        temp_v1 = (unsigned char *)(temp_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(temp_a1) + (0x1608))) = 0;
        (*(s32 *)((s8 *)(temp_a1) + (0x1028))) = 1;
    }
}

void func_8007a3d8(void) {

}

void func_8007a3e0(Arg7a3e0 *arg0) {
    s32 i;
    Part7a3e0 *p;

    D_80124838 = 0xFF;
    arg0->f208->f0E = 0;
    if (arg0->f1AA & 0x800) {
        Part7a3e0 *base = arg0->f234;
        Part7a3e0 *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        src->f00 = 0;
        p->f00 = 1;
    }
    i = 7;
    if ((*(s32 *)&arg0->f1A8) & 0x300) {
        D_80124838 = 0;
        arg0->f1AA &= 0xFCFF;
        return;
    }
    do {
        p = &arg0->f234[D_8011a860[i - 1].f0];
        func_8004a5b4(&p->f04, 1);
        p->f11C = 0;
        p->f60 = 0;
        p->f04 |= 2;
        i--;
    } while (i != 0);
}

void func_8007a510(void *arg0) {
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x20))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
    (*(s8 *)((s8 *)(arg0) + (4))) = 4;
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0x14;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0xA);
}

void func_8007a544(void) {

}

void func_8007a54c(void *arg0) {
    extern S7a54c D_800c76b0;

    s32 *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    *temp_v1 |= 0x4000;
    (*(s32 **)((s8 *)(arg0) + (0x2A0))) = (s32 *)&func_80035e3c;
    (*(s32 **)((s8 *)(arg0) + (0x2A4))) = (s32 *)&func_800805f4;
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x80)) {
        D_800c76b0.f18284 = func_80035e34(arg0, D_800c76b0.f18284);
    }
    (*(s16 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x80);
}

void func_8007a5ec(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    temp_v1 = (unsigned char *)(temp_a0) + 0x1608;
    (*(s32 *)((s8 *)(temp_v1) + (0x1C))) = -0x28;
    (*(s32 *)((s8 *)(temp_v1) + (0x20))) = -0x170;
    (*(s32 *)((s8 *)(temp_v1) + (0x24))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x5A))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (0x1608))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x1608))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x194))) = -0x30;
    (*(s32 *)((s8 *)(temp_v1) + (0x198))) = -0x20;
    (*(s32 *)((s8 *)(temp_v1) + (0x30C))) = -0x5B;
    (*(s32 *)((s8 *)(temp_v1) + (0x310))) = 0x61;
    (*(s32 *)((s8 *)(temp_v1) + (0x484))) = -1;
    (*(s32 *)((s8 *)(temp_v1) + (0x488))) = 0x7F;
    (*(s32 *)((s8 *)(temp_v1) + (0x19C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2A8))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2AA))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x1D2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x314))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x420))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x422))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x34A))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x48C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x598))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x59A))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x4C2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x178))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x178))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x2F0))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x2F0))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x468))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x468))) | 0x41);
}

void func_8007a6a8(void) {

}

void func_8007a6b0(void *arg0) {
    ((s32 (*)()) (&D_8011a974)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void func_8007a6e4(void *arg0) {
    ((s32 (*)()) (&D_8011a984)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void func_8007a718(void *arg0) {
    ((s32 (*)()) (&D_8011a988)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void func_8007a74c(void) {

}

void func_8007a754(void) {
    extern S7a754G D_800c76b0;

    D_800c76b0.f19e80[0] = func_80079470;
    D_800c76b0.f19e80[1] = func_80079470;
    D_800c76b0.f19e80[2] = func_80079470;
    D_800c76b0.f19e80[3] = func_80079470;
    D_800c76b0.f19e80[4] = func_80079470;
    D_800c76b0.f19e80[5] = func_80079470;
    D_800c76b0.f19e80[6] = func_80079470;
    D_800c76b0.f19e80[7] = func_80079470;
    D_800c76b0.f19e80[8] = func_80079470;
    D_800c76b0.f19e80[9] = func_80079470;
    D_800c76b0.f19e80[10] = func_80079470;
    D_800c76b0.f19e80[11] = func_80079470;
    D_800c76b0.f19e80[12] = func_80079470;
    D_800c76b0.f19e80[13] = func_80079470;
    D_800c76b0.f19e80[14] = func_80079470;
    D_800c76b0.f19e80[15] = func_80079470;
    D_800c76b0.f19e80[16] = func_80079470;
    D_800c76b0.f19e80[17] = func_80079470;
    D_800c76b0.f19e80[18] = func_80079470;
    D_800c76b0.f19e80[19] = func_80079470;
    D_800c76b0.f19e80[20] = func_80079470;
    D_800c76b0.f19e80[21] = func_80079470;
    D_800c76b0.f19e80[22] = func_80079470;
    D_800c76b0.f19e80[23] = func_80079470;
    D_800c76b0.f19e80[24] = func_80079470;
    D_800c76b0.f19e80[25] = func_80079470;
    D_800c76b0.f19e80[26] = func_80079470;
    D_800c76b0.f19e80[27] = func_80079470;
}
