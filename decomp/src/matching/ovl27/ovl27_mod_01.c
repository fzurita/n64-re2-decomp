/* Merged Pure-C TU: ovl27/ovl27_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad00[0x20];
    u16 f20;
} Sub2B4;
typedef struct {
    u8 pad00[0x2B4];
    Sub2B4 f2B4;
} TargetWork;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x19F];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x34];
    TargetWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4E];
    u8 f2BE;
    u8 pad2BF[7];
    u8 f2C6;
    u8 pad2C7;
    u8 f2C8;
} Work;
typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
} GState_u2;
typedef struct {
    u32 f00;
    u8 pad04[0x48];
    s32 f4C;
    u8 pad50[0x128];
} Part;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    u8 pad68[0xC4];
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
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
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
    u8 pad28C[0x18];
    void (*f2A4)(void);
    u8 pad2A8[0x16];
    s8 f2BE;
    u8 pad2BF;
    s16 f2C0;
    s16 f2C2;
    s8 f2C4;
    s8 f2C5;
    s8 f2C6;
    s8 f2C7;
    s8 f2C8;
    u8 pad2C9[3];
    s8 f2CC;
} Work_u2;

extern void (*ovl27_D_80163d54[])(Work *, s32, s32);
extern s32 ovl27_D_80163d50;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl27_80163b50(Work *);
extern s32 ovl27_80163c90();
extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void ovl27_8016375c(Work_u2 *, s32);
extern s32 ovl27_80163c44(Work_u2 *, s32);
extern s32 ovl27_80162064();
void ovl27_8016205c(void);

void ovl27_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2BE != 0) {
            arg0->f2BE--;
        }
        ovl27_D_80163d54[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        if (arg0->f2C8 == 0) {
            Sub2B4 *p = &arg0->f250->f2B4;
            if (arg0->f2C6 != 0 && p->f20 != 0) {
                ovl27_80163b50(arg0);
            }
        }
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}

void ovl27_80161dc4(void) {
    ovl27_80163c90();
}

void ovl27_80161de0(Work_u2 *arg0) {
    extern GState_u2 D_800c76b0;

    u32 i;
    Part *p;

    arg0->f04.w = 0x01000000;
    arg0->f1F2 = -1;
    arg0->f25C = 1;
    arg0->f25D = 0;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2BE = 0;
    arg0->f2C2 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    arg0->f2C6 = 0;
    arg0->f2C7 = 0;
    arg0->f00 |= 0x44A;
    for (i = 1; i < 3; i++) {
        p = &arg0->f234[i];
        p->f00 |= 0x8000;
    }
    arg0->f284 = 1;
    arg0->f134 = -0x1F4;
    arg0->f136 = 0x1F4;
    arg0->f138 = 0x1F4;
    arg0->f13A = 0x1F4;
    arg0->f12C = 0x1F4;
    arg0->f12E = 0x1F4;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f28A = 0x4B0;
    arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x700;
    arg0->f1AA |= 0x2000;
    if ((arg0->f1AA & 0xFF) == 0) {
        func_800339dc(arg0->f208, 0, 0x320190, 0, &p->f4C);
        D_800c76b0.f18284 = ovl27_80163c44(arg0, D_800c76b0.f18284);
        ovl27_D_80163d50 = 0;
        arg0->f00 |= 0x80400;
        arg0->f1AA |= 0x4000;
        return;
    }
    p = arg0->f234;
    p->f00 |= 0x4000;
    arg0->f2A4 = ovl27_80161dc4;
    arg0->f2C8 = 0;
    arg0->f2CC = 0;
    if ((arg0->f1AA & 0xFF) < 0x20U) {
        arg0->f1AA |= 0x4000;
        arg0->f2C0 = arg0->f66 = (func_80033604() & 0xFF) * 2;
        ovl27_8016375c(arg0, 0);
        return;
    }
    arg0->f64 = 0x400;
    arg0->f04.b.b1 = 9;
    arg0->f2C8 = 1;
    arg0->f00 |= 0x18010000;
    func_800339dc(arg0->f208, 0, 0x320190, 0, &p->f4C);
    if (arg0->f1AA == 0x2021) {
        arg0->f1F2 = -1;
    } else {
        arg0->f1F2 = 1;
        arg0->f66 = 0x800;
    }
}

void ovl27_80162024(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1AB))) == 0) {
        ovl27_8016205c();
        return;
    }
    ovl27_80162064();
}

void ovl27_8016205c(void) {

}
