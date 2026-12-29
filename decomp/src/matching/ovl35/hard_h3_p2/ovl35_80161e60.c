#include "common.h"

typedef struct {
    u8 pad0[0x18340];
    void *f18340;
    u8 pad18344[0x16F8];
    s32 f19A3C;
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
} Work;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl35_8016598c();
extern void ovl35_801665a0(Work *, s32);
extern GState D_800c76b0;
extern s32 D_800e1130;

void ovl35_80161e60(Work *arg0, s32 arg1, s32 arg2) {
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
