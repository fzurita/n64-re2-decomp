/* Merged Pure-C TU: ovl16/ovl16_mod_03 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
} Player;
typedef struct {
    u8 pad0[0x18288];
    Player *f18288;
} GState;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[0x4];
    s32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x4A];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x4];
    s8 f2CE;
} Work;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad0[0x1828C];
    u8 ***f1828C;
    u8 pad18290[0x17D0];
    u32 f19A60;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E8];
        void (*f2E8)(void *);
        u8 pad2EC[0x1750];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    s32 f04;
} PlayerWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x234];
        s16 f1C74;
    } s18000;
} GameState_u4;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} TargetWork;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    u16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x34];
    TargetWork *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    s8 f2CF;
    u8 pad2D0[8];
    void *f2D8;
    u8 pad2DC[1];
    s8 f2DD;
    u16 f2DE;
    s16 f2E0;
} Work_u4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
typedef struct {
    SVECTOR_u5 v[4];
} Sv4;
typedef struct {
    u8 pad0[0x2CF];
    u8 f2CF;
    u8 pad2D0[8];
    s32 f2D8;
} Work_u5;
typedef struct {
    u8 pad0[0x19C74];
    s16 f19C74;
} GlobalC76B0_u5;

extern SVECTOR ovl16_D_8016700c;
extern s32 D_800e1158;
extern u8 **D_800e13e8[];
extern void (*ovl16_D_80167488[])(void *, s32, s32);
extern s32 D_800e8ce0;
extern Chunk32 D_800e9028;
extern u16 ovl16_D_80167154[];
extern u16 ovl16_D_80167174[];
extern u8 ovl16_D_801671c0[];
extern s32 ovl16_D_80167540;
extern s32 ovl16_D_80167498;
extern s32 D_800e1134;
extern Sv4 ovl16_D_80167070;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80036e70(Work *);
extern void func_8008383c(s16, s32, SVECTOR *, SVECTOR *);
extern s32 func_80033648();
extern s32 func_8004d3a0();
extern s32 func_8004da40();
extern s32 func_8004dcb8();
extern s32 func_800653d0();
extern s32 func_80082200();
extern s32 func_800838c0();
extern s32 ovl16_8016237c();
extern s32 ovl16_80162e10();
extern u32 func_80033604(void);
extern void func_800339dc(void *, u32, u32, s32, void *);
extern s32 func_800837ac(void *, u32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl16_8016257c(void *);
extern s32 ovl16_801629c0(void *);
extern void ovl16_80162a30(void *);
extern void ovl16_80166d84(void *);
extern void func_80032b5c(Work_u4 *, s32);
extern void func_80032dbc(Work_u4 *, s32, s32, s32);
extern u32 func_80033144(Work_u4 *, void *);
extern s32 func_80036be4(Work_u4 *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80077d18(s32, Work_u4 *);
extern s32 ovl16_80166ee0(Work_u4 *);
extern void ovl16_80166e8c(void *, s32, s32, s32, s32, s32, void *);
void ovl16_8016514c(Work_u5 *arg0);

void ovl16_801643a0(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8008a994(Work *, s32, s32, s32);
    extern GState D_800c76b0;

    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f2BC = 0;
        arg0->f270 = 0;
        arg0->f1E8 = 0x03000000;
        func_8008a994(arg0, arg1, arg2, 0x1000);
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f1AA |= 0x4000;
        arg0->state.b.b2++;
    case 1:
        if (arg0->f270 != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x0C000000;
            arg0->f1F4 = -1;
            arg0->f1AA &= ~0x4000;
            arg0->state.b.b2++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x0D000000;
            arg0->state.b.b2++;
        }
        break;
    case 3:
        sv = ovl16_D_8016700c;
        arg0->f2C += 0xA8C;
        func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
        D_800c76b0.f18288->f66 = (func_80032d14(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        func_80036e70(arg0);
        arg0->state.b.b2++;
    case 4:
        arg0->f1E8 = 0x0D000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x0D000000;
            arg0->state.b.b2++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->state.w = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}

void ovl16_80164608(u8 *arg0) {
    extern s32 func_80040e58();
    extern void func_800837d0();
    extern GlobalC76B0 D_800c76b0;
    extern SVECTOR ovl16_D_80167538;

    VECTOR sp10;
    VECTOR sp20;
    SVECTOR sp30;
    SVECTOR sp38;
    u8 *parts;
    u8 ***pp;

    parts = *(u8 **)(arg0 + 0x234);
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    *(s32 *)&ovl16_D_80167538.vx = 0;
    ovl16_D_80167538.vz = 0;
    if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
        *(u8 *)(arg0 + 0x26F) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2CA) != 0) {
        *(u8 *)(arg0 + 0x2CA) -= 1;
    }
    ovl16_D_80167488[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
    ovl16_80162e10(arg0, *(u8 *)(arg0 + 0x2CE));
    if (ovl16_D_80167538.vx != 0 || ovl16_D_80167538.vy != 0 || ovl16_D_80167538.vz != 0) {
        func_800838c0(arg0 + 0x28, arg0 + 0x1D8, arg0 + 0x1B8, &ovl16_D_80167538);
        *(u16 *)(arg0 + 0x1D8) = (*(u16 *)(arg0 + 0x1D8) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DA) = (*(u16 *)(arg0 + 0x1DA) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DC) = (*(u16 *)(arg0 + 0x1DC) + 0x40) & ~0x7F;
        func_80040e58(arg0 + 0x1D8, *(void **)(arg0 + 0x70));
    }
    ovl16_8016237c(arg0);
    if (!(*(u16 *)(arg0 + 0x2C8) & 4)) {
        func_80033648(arg0);
    }
    if (*(void (**)(u8 *))(arg0 + 0x2D8) != NULL) {
        (*(void (**)(u8 *))(arg0 + 0x2D8))(arg0);
    }
    sp10.vx = *(s32 *)(parts + 0x4C);
    sp10.vy = *(s32 *)(parts + 0x50);
    sp10.vz = *(s32 *)(parts + 0x54);
    func_8004da40(arg0, &sp10);
    *(u8 *)(arg0 + 0xD) = 0xFF;
    for (pp = (u8 ***)D_800e13e8; pp != D_800c76b0.f1828C; pp++) {
        u8 *other = (u8 *)*pp;
        if (arg0 != other && (*(u32 *)other & 1)) {
            func_8004d3a0(other, arg0);
        }
    }
    func_80082200(&sp38, 0, 8);
    sp38.vx = *(s16 *)(arg0 + 0x2D6);
    sp30 = sp38;
    func_800837d0(*(s16 *)(arg0 + 0x66), &sp30, &sp30);
    sp20.vx = *(s32 *)(parts + 0x1C4) + sp30.vx;
    sp20.vy = *(s32 *)(parts + 0x1C8) + sp30.vy;
    sp20.vz = *(s32 *)(parts + 0x1CC) + sp30.vz;
    func_8004da40(arg0, &sp20);
    if (*(u16 *)(arg0 + 0x2C8) & 0x100) {
        *(u16 *)(arg0 + 0x2C8) &= 0xFEFF;
        *(u16 *)(arg0 + 0x1B4) = *(u16 *)(arg0 + 0x122);
        *(u16 *)(arg0 + 0x1B6) = *(u16 *)(arg0 + 0x12A);
    } else {
        func_8004dcb8(arg0, 0x400);
    }
    func_8004da40(arg0, &sp10);
}

void ovl16_801648e0(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80040e58(void *, void *);
    extern GameState D_800c76b0;
    extern s32 D_800e1130;
    extern SVECTOR_u2 ovl16_D_80167538;

    u8 *p;
    u8 *q;

    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x1000);
    D_800c76b0.s18000.f2E8 = ovl16_80166d84;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(u32 *)arg0 |= 0x1C000000;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        *(u16 *)(arg0 + 0x1F2) = ovl16_D_80167154[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x28;
        }
    } else {
        *(u16 *)(arg0 + 0x1F2) = ovl16_D_80167174[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x1E;
        }
    }
    *(s8 *)(arg0 + 0x25D) = 8;
    *(s8 *)(arg0 + 0x25C) = 0;
    p = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(u32 *)arg0 |= 0x02000000;
    *(s16 *)(p + 0x134) = 0x60;
    *(s16 *)(p + 0x136) = 0x60;
    *(s16 *)(p + 0x138) = 0x200;
    *(s16 *)(p + 0x130) = 0;
    *(s16 *)(p + 0x132) = 0;
    *(s16 *)(p + 0x13A) = 0x138;
    q = *(u8 **)(arg0 + 0x234);
    p = q + 0x2050;
    *(s32 *)(q + 0x2050) = 0;
    *(s32 *)(p + 0x64) = (s32)(*(u8 **)(arg0 + 0x234) + 0xBF8);
    {
        u8 *tmp = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x1C) = 0;
        *(s32 *)(p + 0x20) = 0;
        *(s32 *)(p + 0x24) = 0;
        *(s16 *)(p + 0x58) = 0x400;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x5C) = 0x400;
        *(s32 *)(p + 0x12C) = (s32)(tmp + 0xBC0);
    }
    func_80040e58(q + 0x20A8, q + 0x2058);
    ovl16_D_80167540 = 0;
    *(s16 *)(arg0 + 0x1DC) = 0;
    *(s16 *)(arg0 + 0x1DA) = 0;
    *(s16 *)(arg0 + 0x1D8) = 0;
    *(Chunk32 *)(arg0 + 0x1B8) = D_800e9028;
    *(void **)(arg0 + 0x2C4) = &D_800e1130;
    *(u16 *)(arg0 + 0x2B8) = 0x44C;
    *(u16 *)(arg0 + 0x2BA) = 0x352;
    *(s16 *)(arg0 + 0x2D6) = -0x1F4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x270) = 0;
    *(s16 *)(arg0 + 0x272) = 0;
    *(s16 *)(arg0 + 0x274) = 0;
    *(s16 *)(arg0 + 0x276) = 0;
    *(s16 *)(arg0 + 0x1F6) = 0;
    *(s16 *)(arg0 + 0x1F4) = 0;
    *(s32 *)(arg0 + 0x2BC) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s16 *)(arg0 + 0x2C8) = 0;
    *(s8 *)(arg0 + 0x2CA) = 0;
    *(s8 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2B7) = 0;
    *(s8 *)(arg0 + 0x2CF) = 0;
    *(s32 *)(arg0 + 0x2D8) = 0;
    *(u32 *)arg0 &= ~0xA;
    *(u8 *)(arg0 + 5) = ovl16_D_801671c0[*(u16 *)(arg0 + 0x1AA) & 0xF];
    ovl16_D_80167538.vz = 0;
    ovl16_D_80167538.vy = 0;
    ovl16_D_80167538.vx = 0;
    switch ((*(u16 *)(arg0 + 0x1AA) >> 8) & 0xF) {
    case 0:
        ovl16_801629c0(arg0);
        break;
    case 1:
        ovl16_D_80167538.vz = 0x400;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u32 *)arg0 |= 8;
        ovl16_80162a30(arg0);
        break;
    case 2:
        ovl16_D_80167538.vz = -0x400;
        *(s8 *)(arg0 + 0x207) = 2;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 3:
        ovl16_D_80167538.vx = -0x400;
        *(s8 *)(arg0 + 0x207) = 3;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 4:
        ovl16_D_80167538.vx = 0x400;
        *(s8 *)(arg0 + 0x207) = 1;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 5:
        ovl16_D_80167538.vx = 0x800;
        ovl16_D_80167538.vy = 0x800;
        ovl16_801629c0(arg0);
        break;
    }
    *(u32 *)arg0 = (*(u32 *)arg0 & 0xE3FFFFFF) | 0x0C000000;
    func_800339dc(arg0 + 0x208, 0U, *(u16 *)(arg0 + 0x2B8) | (*(u16 *)(arg0 + 0x2BA) << 16), 0, *(u8 **)(arg0 + 0x234) + 0x33C);
    **(s16 **)(arg0 + 0x208) = 0xFA;
    p = *(u8 **)(arg0 + 0x234);
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    p = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    *(void (**)(void *))(arg0 + 0x2A0) = ovl16_8016257c;
}

void ovl16_80164d00(void *arg0) {
    ((s32 (*)()) (&ovl16_D_80167498)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl16_80164d34(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8008a994(Work_u4 *, s32, s32, s32);
    extern GameState_u4 D_800c76b0;
    extern u8 D_800e1130[];

    static const SVECTOR init = { 0, 400, 0, 0 };
    SVECTOR sv = init;
    TargetWork *t;

    switch (arg0->f06) {
    case 0:
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f2DD = 0;
        arg0->f2DE = 0;
        arg0->f1F4 = 0;
        arg0->f2E0 = *(u16 *)((u8 *)arg0 + 0x2E);
        if (arg0->f2C8 & 2) {
            arg0->f1E8.w = 0x06000300;
            arg0->f06++;
        } else {
            arg0->f06 = 2;
            goto case_2;
        }
    case 1:
        arg0->f06 += func_8008a994(arg0, arg1, arg2, 0x10400);
        break;
    case 2:
    case_2:
        arg0->f2CE = 3;
        arg0->f2DD = -10;
        arg0->f2DE = 0;
        arg0->f2C8 &= ~2;
        func_80077d18(8, arg0);
        arg0->f06++;
    case 3:
        arg0->f06 += func_80036be4(arg0, 0x17, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 6);
        break;
    case 4:
        arg0->f1E0 = 0x226;
        arg0->f1E2 = -0xF5;
        arg0->f2DD = -8;
        arg0->f2DE = 0x23;
        arg0->f2C -= 0x72F;
        arg0->f2C8 |= 0x200;
        arg0->f06++;
    case 5:
        arg0->f06 += func_80036be4(arg0, 0x18, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x20);
        if (arg0->f2C4->f26F == 0 && (u32)(arg0->f1E8.b.b1 - 0xB) < 4U) {
            if ((u32)(ovl16_80166ee0(arg0) + 0xC7) < 0x38FU && arg0->f28C < 0x898U && arg0->f1F4 == 0) {
                arg0->f2D8 = ovl16_8016514c;
                arg0->f2CF = 0;
                arg0->f1F4 = 1;
                arg0->f2C4->f250 = arg0;
                func_80052bd0(0xA, 0);
                func_80052d10(0x16, 0xFF, 0x32, 3);
                func_80052d10(0xC, 0x37, 0x28, 0x16);
                func_80059e00(arg0->f2C4->f1F2 >= 0x6F ? 0x64 : 0x50, 0);
                func_80077d18(0xA, arg0);
                t = arg0->f2C4;
                if (t->f1F2 < 0) {
                    s32 off1 = 0x18000;
                    s32 mask1 = 0x04000100;
                    u8 *base_g;
                    u8 *gs;
                    u32 v;
                    s32 *p1134;
                    if (((u32)arg0 << 1) & 1U) { s32 u0 = *((s32 *)D_800e1130 + 2); s32 u1 = *((s32 *)D_800e1130 + 3); s32 u2 = *((s32 *)D_800e1130 + 4); s32 u3 = *((s32 *)D_800e1130 + 5); t = (TargetWork *)(off1 + mask1 + (u0 + u1 + u2 + u3) + (u0 ^ u3)); }
                    t->f1F2 = -1;
                    p1134 = &D_800e1134;
                    base_g = (u8 *)((u32)&D_800c76b0 | (((u32)arg0 << 2) & 1U));
                    gs = base_g + off1;
                    v = *(u32 *)(gs + 0x1A3C);
                    *p1134 = 0x03000000;
                    *(u32 *)(gs + 0x1A3C) = v | mask1;
                    *(s16 *)(gs + 0x1C74) = func_80033144(arg0, D_800e1130) & 0xFF;
                } else {
                    if (t->f1F2 < 0x28) {
                        t->f1F2 = 0x28;
                    }
                    *(s32 *)&arg0->f2C4->f04 = 0x02020000;
                    arg0->f2C4->f05 += func_80033144(arg0, D_800e1130);
                }
            }
        }
        break;
    case 6:
        arg0->f1E8.w = 0x181C0000;
        if (arg0->f2E0 - 0x60F < arg0->f2C) {
            arg0->f2DD = -0x3C;
            arg0->f1E2 = 0;
            arg0->f2DE = 0;
            arg0->f2C = arg0->f2E0;
            arg0->f2C8 &= ~0x200;
            arg0->f06++;
        } else {
            break;
        }
    case 7:
        if (func_80036be4(arg0, 0x19, 0, 0) != 0) {
            *(s32 *)&arg0->f04 = 0x010F0000;
        }
        break;
    }

    arg0->f2C += arg0->f1E2;
    func_80032b5c(arg0, 0);
    arg0->f1E0 += (s8)arg0->f2DD;
    arg0->f1E2 += arg0->f2DE;
    if ((s16)arg0->f1E0 < 0) {
        arg0->f2DD = 0;
        arg0->f1E0 = 0;
    }
}

void ovl16_8016514c(Work_u5 *arg0) {
    extern void func_800837d0(s32, void *, void *);
    extern GlobalC76B0_u5 D_800c76b0;
    extern s32 D_800e1130;

    Sv4 buf = ovl16_D_80167070;

    if (!(arg0->f2CF & 1)) {
        if (((u32)arg0 << 1) & 1U) {
            arg0->f2CF = 0;
        }
        func_800837d0((D_800c76b0.f19C74 << 27) >> 16, &buf.v[arg0->f2CF >> 1], &buf.v[arg0->f2CF >> 1]);
        ovl16_80166e8c(&D_800e1130, 0, 2, 0x2400, 0, 0, &buf.v[arg0->f2CF >> 1]);
    }
    if (++arg0->f2CF == 7) {
        arg0->f2D8 = 0;
    }
}
