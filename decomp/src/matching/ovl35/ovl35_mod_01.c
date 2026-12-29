/* Merged Pure-C TU: ovl35/ovl35_mod_01 (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x8];
    u8 f11;
    u8 pad12[0x8];
    u8 f1A;
    u8 f1B;
    u8 pad1C[0x6];
    s8 f22;
} SubWork;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad5[0x19F];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x18340];
    void *f18340;
    u8 pad18344[0x16F8];
    s32 f19A3C;
} GState_u1;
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
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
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
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[0x2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[0x6];
    s16 f264;
    u8 pad266[0x2];
    s16 f268;
    u8 pad26A[0x2];
    s16 f26C;
    u8 pad26E[0x2];
    s16 f270;
    u8 pad272[0x12];
    s32 f284;
    u8 pad288[0x2];
    s16 f28A;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad0[0x8];
            s8 f08;
            s8 f09;
            u8 padA[0x7];
            s8 f11;
            u8 pad12[0x3];
            s8 f15;
            u8 pad16[0x1];
            s8 f17;
        } s;
    } f2B4;
} Work_u1;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_c76b0;
typedef struct {
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[1];
    u8 f2C6;
    u8 f2C7;
} Work_u9;
typedef struct {
    u8 pad[0x19D3C];
    Work_u9 *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0_u11;
typedef struct Work_u13 Work_u13;
struct Work_u13 {
    u32 flags;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u13 *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[0x29];
    u8 f2DE;
};
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    s8 f207;
    u8 pad208[0xB5];
    u8 f2BD;
} Work_u14;
typedef struct {
    u8 pad00[0x19A85];
    s8 f19A85;
    s8 f19A86;
    u8 pad19A87[0x21];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u14;
typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} U32Parts;
typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x24];
    /* 0x02C */ s32 f2C;
    /* 0x030 */ u8 pad30[0x36];
    /* 0x066 */ s16 f66;
    /* 0x068 */ u8 pad68[0x178];
    /* 0x1E0 */ s16 f1E0;
    /* 0x1E2 */ s16 f1E2;
    /* 0x1E4 */ u8 pad1E4[0x4];
    /* 0x1E8 */ u32 f1E8;
    /* 0x1EC */ u8 pad1EC[0x8];
    /* 0x1F4 */ s16 f1F4;
    /* 0x1F6 */ u8 pad1F6[0x10];
    /* 0x206 */ s8 f206;
    /* 0x207 */ u8 pad207[0x57];
    /* 0x25E */ s16 f25E;
    /* 0x260 */ u8 pad260[0xF];
    /* 0x26F */ u8 f26F;
    /* 0x270 */ u8 pad270[0x4C];
    /* 0x2BC */ u8 f2BC;
    /* 0x2BD */ u8 f2BD;
    /* 0x2BE */ u8 pad2BE[0xA];
    /* 0x2C8 */ u8 f2C8;
} Work_u15;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState_u15;
typedef struct Work_u16 {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0x8];
    u8 f2BD;
    u8 pad2BE[0x1];
    s8 f2BF;
    u8 pad2C0[0x8];
    u8 f2C8;
} Work_u16;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad19C74[0xC8];
    Work_u16 *f19D3C;
} GState_u16;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[0x1C6];
    s16 f1F2;
} StructE1130;
typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA;
    s8 fB;
} Sub2B4;
typedef struct {
    u8 pad0[0x64];
    u16 f64;
    s16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x1E];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    Sub2B4 sub;
} Obj_ovl35_8016304c;

extern void (*ovl35_D_80166650[])(Work *, s32, s32);
extern void (*ovl35_D_80166670[])(void *, s32, s32);
extern u8 ovl35_D_801666a4[];
extern u8 ovl35_D_801666ac[];
extern s32 ovl35_D_801666b4;
extern s16 ovl35_D_801666c4[];
extern s32 ovl35_D_801666f4;
extern u8 ovl35_D_80166700[];
extern u16 ovl35_D_801666e4[];

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl35_80165c74(Work *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void ovl35_8016598c();
extern void ovl35_801665a0(Work_u1 *, s32);
extern s32 ovl35_80165f44();
extern s8 ovl35_80166074(void *);
extern u8 func_80033144(Work_u13 *, Work_u13 *);
extern void func_80032dbc(Work_u14 *, s32, s32, s32);
extern s32 func_800331b8(void);
extern s32 func_80059e00(s32, s32);
extern void ovl35_8016622c(s32);
extern void func_800653d0(void *, void *, s32, s32);
void ovl35_801623ac(void *arg0);
void ovl35_80162564(s32 arg0);

void ovl35_80161cf0(Work *arg0) {
    extern s32 func_80033604(void);
    extern void ovl35_80166270(Work *, s32, s32);
    extern void ovl35_801663a4(Work *, s32, s32);
    extern GState D_800c76b0;

    SubWork *sub = &arg0->sub;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    } else {
        sub->f22 = 0;
    }
    if (sub->f1A != 0) {
        sub->f1A--;
    }
    ovl35_D_80166650[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl35_80165c74(arg0);
    if (sub->f1B != 0) {
        u8 r = func_80033604() & 3;
        if (r != 0) {
            ovl35_80166270(arg0, (u8)(r - 1), 0xA);
        } else {
            ovl35_801663a4(arg0, 0xA, func_80033604() & 3);
            ovl35_801663a4(arg0, 0xA, (func_80033604() & 3) | 4);
        }
        sub->f1B--;
    }
    arg0->f00 &= ~0x1C000000;
    arg0->f00 |= (sub->f08 != 0 || sub->f11 != 0) ? 0x18000000 : 0x0C000000;
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
}

void ovl35_80161e60(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(Work_u1 *, s32, s32, s32);
    extern GState_u1 D_800c76b0;
    extern s32 D_800e1130;

    u32 i;
    s16 hp;
    s8 third;
    Part *p;

    arg0->state.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f00 |= 0xC00000;
    for (i = 0; i < 12; i++) {
        arg0->f2B4.w[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    hp = 0xFA;
    if (D_800c76b0.f19A3C & 0x20) {
        hp = 0xC8;
    }
    third = hp / 3;
    arg0->f1F2 = hp;
    arg0->f00 |= 0x0C000000;
    arg0->f1EF = third;
    arg0->f1EE = third;
    arg0->f1ED = third;
    func_800339dc(arg0->f208, 0, 0x057807D0, 0, &arg0->f28);
    arg0->f250 = &D_800e1130;
    arg0->f25C = 1;
    p = arg0->f234;
    arg0->f25D = 0;
    p->f134 = 8;
    p->f138 = 0x100;
    p->f130 = 0;
    p->f132 = 0;
    p->f136 = 0;
    p->f13A = 0;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f134 = -0x320;
    arg0->f136 = 0x320;
    arg0->f138 = 0x578;
    arg0->f13A = 0x3E8;
    arg0->f12C = 0x320;
    arg0->f12E = 0x578;
    arg0->f28A = 0x384;
    ovl35_801665a0(arg0, 0);
    p = &arg0->f234[13];
    for (i = 0; i < 4; i++) {
        p->f00 |= 0x4000;
        p++;
    }
    arg0->f2B4.s.f09 = 1;
    arg0->f2B4.s.f15 = 2;
    arg0->f2B4.s.f17 = 0x1E;
    if (arg0->f1AA & 0x10) {
        arg0->state.b.b1 = 0xA;
        arg0->f1E8 = 0x08000000;
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f2B4.s.f11 = 1;
        arg0->f2B4.s.f08 = 1;
        arg0->f270 = 0;
    } else {
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    D_800c76b0.f18340 = ovl35_8016598c;
}

void ovl35_801620a4(void *arg0, s32 arg1, s32 arg2) {
    extern S_c76b0 D_800c76b0;

    u8 *temp_s0 = (u8 *)arg0 + 0x2B4;
    ovl35_80165f44(arg0);
    if (temp_s0[0x14] != 0) {
        temp_s0[0x14]--;
    }
    ovl35_D_80166670[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    temp_s0[0xC] = *(u8 *)((u8 *)arg0 + 5);
    temp_s0[0xD] = *(u8 *)((u8 *)arg0 + 6);
    temp_s0[0xE] = *(u8 *)((u8 *)arg0 + 7);
    *(u16 *)(temp_s0 + 0x1C) = *(u16 *)((u8 *)arg0 + 0x1E0);
    *(u16 *)(temp_s0 + 0x1E) = *(u16 *)((u8 *)arg0 + 0x1E2);
    *(u16 *)(temp_s0 + 0x20) = *(u16 *)((u8 *)arg0 + 0x1E4);
    if (D_800c76b0.f19A78 & 0x20) {
        temp_s0[0x14] = 0x3C;
    }
}

void ovl35_8016217c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;
    u16 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        if ((*(u8 *)((s8 *)(arg0) + (0x2DF))) == 0) {
            var_v0 = (func_80033604() & 0x1F) + 0x1E;
        } else {
            var_v0 = 0x14;
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = var_v0;
        (*(u8 *)((s8 *)(arg0) + (0x2DF))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl35_80162228(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 var_v1;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if (var_v1 >= 0x2711) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666a4[func_80033604() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else if ((var_v1 >= 0x1771) || ((*(u8 *)((s8 *)(temp_s0) + (0x14))) != 0)) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 1;
        (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666a4[func_80033604() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 2;
        (*(u8 *)((s8 *)(arg0) + (5))) = 4U;
        if ((*(u8 *)((s8 *)(temp_s0) + (9))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666ac[func_80033604() & 7];
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_801623ac(void *arg0) {
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) && ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0) && ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01060000;
    }
}

void ovl35_801623e4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033648();
    extern s32 func_80089d54();

    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801666b4)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_80162454(void *arg0) {
    s32 s1;
    s32 s2;

    s2 = *(u8 *)((s8 *)arg0 + 0x2BE);
    s1 = s2 << 2;
    if (*(u8 *)((s8 *)arg0 + 7) == 0) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x14;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = ovl35_D_801666c4[s1 + 2];
        *(u16 *)((s8 *)arg0 + 0x2DA) = *(u16 *)((s8 *)arg0 + 0x2A);
        *(u16 *)((s8 *)arg0 + 0x2DC) = *(u16 *)((s8 *)arg0 + 0x32);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000700;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        ovl35_80162564(arg0);
    }
    *(s16 *)((s8 *)arg0 + 0x1E2) -= 0x14;
    *(s32 *)((s8 *)arg0 + 0x2C) += (*(s16 *)((s8 *)arg0 + 0x1E2) >> 4) - 0x36;
    if (*(s16 *)((s8 *)arg0 + 0x1E2) < ovl35_D_801666c4[s1 + 1]) {
        s16 spd = ovl35_D_801666c4[s2 * 4];
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000700;
        *(s16 *)((s8 *)arg0 + 0x1E0) = spd;
    }
}

void ovl35_80162564(s32 arg0) {
    extern s32 ovl35_801663a4();

    ovl35_801663a4(arg0, 0x86, 1);
    ovl35_801663a4(arg0, 0x86, 8);
    ovl35_801663a4(arg0, 0x86, 3);
    ovl35_801663a4(arg0, 0x86, 0xA);
    ovl35_801663a4(arg0, 0x86, 6);
    ovl35_801663a4(arg0, 0x86, 7);
}

void ovl35_801625e0(Work_u9 *arg0) {
    extern void func_80032bd8(void *, s32, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 ovl35_80165fb4(void *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;
    extern Work_u9 D_800e1130;

    Work_u9 *pl;
    s32 v;

    if (arg0->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += func_80032e74(arg0, pl->f28, pl->f30, 4);
        arg0->f207 = ovl35_80166074(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (func_80033604() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    func_80032bd8(arg0, 0, 0);
    if (arg0->f1E2 >= 0 && arg0->f2C + 0x30F >= arg0->f25E) {
        arg0->f6 = 0x200;
        return;
    }
    v = arg0->f1E2;
    if (v < 0) {
        v = -v;
    }
    if (v < arg0->f1F4 * 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f5 = 7;
            arg0->f6 = 0;
        }
        if (arg0->f2C6 != 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f5 = 3;
            arg0->f6 = 0;
        }
    }
}

void ovl35_80162784(void *arg0) {
    extern s32 func_80032bd8();
    extern f32 func_80077d18();

    s16 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        ovl35_80162564(arg0);
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x50;
        func_80077d18(7, arg0);
    }
    func_80032bd8(arg0, 0, 0);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA;
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) = temp_v0;
    if ((s16) temp_v0 < 0xB) {
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 5U;
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x1E;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) > 0) {
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
            (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 0;
            func_80077d18(7, arg0);
        }
    }
}

void ovl35_80162858(void *arg0) {
    extern s32 func_80033604();
    extern S_800c76b0_u11 D_800c76b0;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0xF;
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        if (D_800c76b0.f19C72 < 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
        }
    }
    ovl35_801623ac(arg0);
}

void ovl35_801628e0(void *arg0) {
    ((s32 (*)()) (&ovl35_D_801666f4)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl35_80162914(Work_u13 *arg0) {
    extern Work_u13 D_800e1130;

    s32 dist;
    s32 sub;

    *(s16 *)((u8 *)arg0 + 6) = 0x100;
    arg0->flags |= 2;
    arg0->f26F |= 0x80;
    D_800e1130.f250 = arg0;
    D_800e1130.f224 = arg0->f224;
    D_800e1130.f04 = 0x05000000;
    D_800e1130.f228 = arg0->f228;
    D_800e1130.f26F |= 0x80;
    arg0->f1E8 = 0x09000F00;
    if (arg0->f2B4 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (func_80033144(arg0, &D_800e1130)) {
        sub = 500;
    } else {
        sub = 1000;
    }
    arg0->f64 = 0;
    arg0->f2DE = 0;
    arg0->f1E0 = (dist - sub) / 26;
}

void ovl35_80162a04(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u14 *, s32);
    extern u32 func_80033604(void);
    extern void func_80033648(Work_u14 *);
    extern s32 func_80089d54(Work_u14 *, s32, s32, s32);
    extern void ovl35_80166270(Work_u14 *, s32, s32);
    extern GState_u14 D_800c76b0;

    if (arg0->f04.b.b3 == 0) {
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b3 = 1;
            arg0->f1F4 = 0x14;
            arg0->f207 = 0x14;
            arg0->f206 = 0;
            arg0->f1E8 = 0x0A000000;
            func_80089d54(arg0, arg1, arg2, 0x100);
            D_800c76b0.f19A86 = 1;
        }
        func_80032b5c(arg0, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x18);
        if (!(arg0->f2BD & 1)) {
            arg0->f2C -= 0x37;
        }
        return;
    }
    arg0->f1F4 -= func_800331b8();
    if (arg0->f1F4 <= 0 || arg0->f207 <= 0) {
        arg0->f04.h.h2 = 0x200;
        D_800c76b0.f19A85 = 3;
        return;
    }
    if (!(func_80033604() & 7)) {
        ovl35_80166270(arg0, ovl35_D_80166700[func_80033604() & 3], 2);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
    arg0->f2C += (arg0->f206++ & 2) ? 0x20 : -0x20;
    if (!(arg0->f206 & 3)) {
        arg0->f207 -= 3;
        if (func_80059e00(3, 0) == 2) {
            ovl35_8016622c(0);
            arg0->f04.h.h2 = 0x200;
        }
    }
}

void ovl35_80162c00(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern GState_u15 D_800c76b0;
    extern void func_80032bd8(Work_u15 *, s32, s32);
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, Work_u15 *);
    extern void func_80089d54(Work_u15 *, s32, s32, s32);

    switch (arg0->f04.b.f3) {
    case 0:
        arg0->f1E0 = -0x64;
        arg0->f1E2 = 0x28;
        arg0->f04.b.f3 = 1;
        arg0->f26F &= 0x7F;
        arg0->f1F4 = arg0->f66;
        arg0->f206 = (func_80033604() & 1) ? 0x80 : -0x80;
        arg0->f1E8 = 0x04000F00;
    case 1:
        if (arg0->f1E2 < 0x1F4) {
            arg0->f1E2 += 0x28;
        }
        arg0->f66 += (s8)arg0->f206;
        func_80032bd8(arg0, arg0->f1F4 - arg0->f66, 0);
        if (arg0->f1E2 >= 0) {
            if (arg0->f2C + 0x30F >= arg0->f25E) {
                arg0->f2C = arg0->f25E;
                arg0->f2BC = 0;
                arg0->f00 &= ~2;
                func_80077d18(7, arg0);
                D_800c76b0.f19A78 &= ~0x20;
                if (arg0->f2BD & 1) {
                    arg0->f04.b.f1 = 1;
                    arg0->f2C8 = 0x78;
                    arg0->f04.h.h1 = 0;
                    arg0->f1E8 = 0x04000000;
                } else {
                    arg0->f04.b.f3 = 2;
                    arg0->f1F4 = 0x1E;
                    arg0->f1E8 = 0;
                }
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.f1 = 1;
            arg0->f04.h.h1 = 0;
            arg0->f2C8 = 0x3C;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    }
}

void ovl35_80162de0(Work_u16 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74(Work_u16 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80033648(Work_u16 *);
    extern void func_80089d54(Work_u16 *, s32, s32, s32);
    extern s32 ovl35_80165fb4(Work_u16 *, s32, s32, s32);
    extern GState_u16 D_800c76b0;
    extern Work_u16 D_800e1130;

    Work_u16 *target;
    s16 turn;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    turn = func_80032e74(arg0, target->f28, target->f30, 0x30);
    if (target->f1F2 < 0) {
        turn = -turn;
    }
    switch (arg0->f06.b.b0) {
    case 0:
        arg0->f06.b.b0 = 1;
        arg0->f2BF = turn;
        arg0->f1F6 = 0x3C;
        arg0->f64 = 0;
    case 1:
        arg0->f06.b.b0 = 2;
        arg0->f1F4 = (func_80033604() & 0xF) + 0xF;
        arg0->f1E8 = 0x03000F00;
    case 2:
        arg0->f66 += arg0->f2BF;
        arg0->f64 = ovl35_D_801666e4[arg0->f1F4 & 7];
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 3;
        }
        break;
    case 3:
        arg0->f06.b.b0 = 4;
        arg0->f1E8 = 0xF00;
        arg0->f1F4 = (func_80033604() & 0xF) + 0xF;
        arg0->f64 = 0;
    case 4:
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 1;
        }
        break;
    }
    if (--arg0->f1F6 == 0 || turn == 0) {
        if ((arg0->f2BD & 1) && D_800c76b0.f19C72 >= 0) {
            arg0->f05 = 0xB;
        } else {
            arg0->f05 = 9;
        }
        arg0->f06.s = 0;
    }
    if (!(arg0->f2BD & 1) && arg0->f2C8 == 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
        arg0->f26F |= 0x80;
        target->f26F |= 0x80;
        arg0->f05 = 3;
        arg0->f06.s = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_8016304c(Obj_ovl35_8016304c *arg0) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern StructE1130 D_800e1130;

    StructE1130 *e1130 = &D_800e1130;
    Sub2B4 *sub = &arg0->sub;
    s32 v;
    s32 cur;
    u16 spd;

    func_800653d0(arg0, &e1130->f28, 0, 0);
    v = func_80032e74(arg0, arg0->f260, arg0->f262, sub->fB);
    cur = arg0->f66;
    { s32 res;
    if (e1130->f1F2 >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    arg0->f66 = res; }
    arg0->f64 = ovl35_D_801666e4[(arg0->f1F4 & 0xE) >> 1];
    spd = (sub->f9 & 1) ? 0x32 : 0x4B;
    arg0->f1E0 = spd;
    if (!(*arg0->f214 & 0x10000)) {
        arg0->f1E0 = spd >> 1;
    }
    func_80032b5c(arg0, 0);
}
