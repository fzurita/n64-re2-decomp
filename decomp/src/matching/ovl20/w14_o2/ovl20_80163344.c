#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    s16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 pad2B6[0x4];
    u16 f2BA;
    s8 f2BC;
    u8 pad2BD;
    s8 f2BE;
} Work;

typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad1[0x19CEF - 0x19A77];
    u8 f19CEF;
    u8 pad2[0x19D44 - 0x19CF0];
    u32 *f19D44;
} S_c76b0;

extern Work *func_80031ff0(s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern s32 func_80089d54(Work *, s32, s32, s32);

extern S_c76b0 D_800c76b0;
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_80163344(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Work *sp;
    Part *p;

    if (arg0->f2BE < 3) {
        arg0->f2BE |= 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x05003F00;
        arg0->st.b.f06 = 1;
        if (!(arg0->f2BA & 0x400)) {
            *D_800c76b0.f19D44 = 0;
            arg0->f2BA |= 0x400;
            D_800c76b0.f19A76--;
        }
        sp = func_80031ff0(0x27);
        p = &arg0->f234[4];
        sp->f28 = p->f4C;
        sp->f2C = arg0->f2C;
        sp->f30 = p->f54;
        sp->f66 = arg0->f66 - ((func_80033604() & 0xFF) - 0x80);
        sp->f1AA = 2;
        arg0->f1F4 = 0x78;
        arg0->f25C |= 2;
    case 1:
        if (arg0->f1F4 == 0x64 && D_800c76b0.f19A76 < 5) {
            sp = func_80031ff0(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (func_80033604() & 0xFF) + 0x880;
            sp->f1AA = 2;
        }
        if (arg0->f1F4 == 0x5A && D_800c76b0.f19A76 < 5 && (func_80033604() & 1)) {
            sp = func_80031ff0(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (func_80033604() & 0xFF) + 0x480;
            sp->f1AA = 2;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x40)) {
            arg0->f1E8.b.b2 = 0x3F;
            ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
            ovl20_D_80167fcb = 15 - ((func_80033604() & 0xFF) % 30U);
        }
        if (arg0->f1F4 < 0x3C && !(arg0->f1F4 & 0xF)) {
            Part *p2 = arg0->f234;
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0;
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(0x00151000, arg0->f66, p2[4].f38, &vec);
        }
        if (--arg0->f1F4 == -1) {
            u32 t;
            arg0->st.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            t = (func_80033604() & 0xFF) + 0x12C;
            arg0->f2B4 = t;
            if (D_800c76b0.f19A76 < 4) {
                arg0->f2B4 = t >> 1;
            }
            if (arg0->f28C < 0xFA0U && D_800c76b0.f19CEF == 0) {
                arg0->st.w = 0x01030000;
            }
        }
        break;
    case 2:
        break;
    }
}
