#include "common.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
} PosBox;

typedef struct {
    u8 pad00[0x50];
    s32 f50;
} Part;

typedef struct Work Work;
struct Work {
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
    PosBox f28;
    s32 pad_chk;
};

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
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x7];
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x20];
    u32 f290;
    u8 pad294[0x22];
    u16 f2B6;
    u8 pad2B8[0xC];
    u32 f2C4;
    u8 pad2C8[0x4];
    u8 f2CC;
    u8 pad2CD[0x4];
    u8 f2D1;
    u16 f2D2;
    u8 pad2D4;
    u8 f2D5;
    u8 pad2D6[0x4];
    u8 f2DA;
} Enemy;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad1[0x19A78 - 0x19A64];
    u16 f19A78;
    u8 pad2[0x19AAC - 0x19A7A];
    s32 f19AAC;
    u8 pad3[0x19C2A - 0x19AB0];
    u16 f19C2A;
    u8 pad4[0x19C70 - 0x19C2C];
    u16 f19C70;
    s16 f19C72;
    u8 pad5[0x19D3C - 0x19C74];
    u8 *f19D3C;
} S_c76b0;

extern void func_80033648(Enemy *);
extern void func_800347b0(Enemy *, s32);
extern void func_8004db5c(Enemy *);
extern void func_8004dcb8(Enemy *, s32);
extern void func_800653d0(Enemy *, PosBox *, s32, s32);
extern u32 func_8006568c(s32, s32);
extern void ovl11_8016cec4(Enemy *, s32, s32);
extern void ovl11_8016d348(Enemy *);
extern void ovl11_8016d778(Enemy *);
extern void ovl11_8016d960(Enemy *);

extern S_c76b0 D_800c76b0;
extern s32 D_800e1130;
extern PosBox D_800e1158;
extern void (*ovl11_D_8016e150[])(Enemy *, s32, s32);

void ovl11_80161cf0(Enemy *arg0) {
    s32 pad[2];
    PosBox *tgt = &D_800e1158;

    if (D_800c76b0.f19A5C & 0x10000000) {
        if ((arg0->f290 & 0xC0000000) == 0x40000000) {
            tgt = (PosBox *)(D_800c76b0.f19D3C + 0x28);
        }
        if ((u8)func_8006568c(tgt->f02, tgt->f0A) == 0xFF) {
            tgt = &D_800e1158;
        }
    }

    func_800653d0(arg0, tgt, arg0->f2D1, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    if ((arg0->f1AA & 1) || (arg0->f2B6 & 2)) {
        arg0->f00 |= 0x04000000;
    }

    if ((arg0->f00 & 0x0C000000) == 0x04000000) {
        u16 w;
        arg0->f00 |= 0x04000000;
        w = D_800c76b0.f19C2A & 0xFFF;
        if (w != 0xE && w != 0x12) {
            if ((D_800c76b0.f19C70 & 0x8000) && (D_800c76b0.f19AAC - 0x5DC < arg0->f2C)) {
                arg0->f00 &= ~0x04000000;
            }
            if ((D_800c76b0.f19C70 & 0x4000) && (D_800c76b0.f19AAC - 0x3E8 < arg0->f2C)) {
                arg0->f00 &= ~0x04000000;
            }
        }
    }

    if (arg0->f2D5 != 0) {
        arg0->f2D5--;
    }
    if (arg0->f2DA != 0) {
        arg0->f2DA--;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CC != 0) {
        arg0->f2CC--;
        D_800c76b0.f19A78 |= 0x100;
    }

    ovl11_D_8016e150[arg0->st.b.f04](arg0, arg0->f21C, arg0->f220);
    ovl11_8016d960(arg0);

    arg0->f250 = &D_800e1130;
    arg0->f2D2++;
    arg0->f25C &= ~2;
    if ((arg0->f1AA & 0x4000) || (arg0->f2B6 & 0x200)) {
        arg0->f25C |= 2;
    }

    func_800347b0(arg0, arg0->f66);
    ovl11_8016cec4(arg0, arg0->f21C, arg0->f220);

    if (arg0->f1A8 != 0 && D_800c76b0.f19C72 >= 0) {
        if (arg0->f234->f50 - 0x1F4 < arg0->f1A8 && (arg0->f1E9 & 0xF) == 1 && arg0->f1E0 >= 0xB) {
            ovl11_8016d778(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x08000000) {
            ovl11_8016d778(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x48000000) {
            ovl11_8016d778(arg0);
        }
    }

    ovl11_8016d348(arg0);
    arg0->f2C4 = arg0->st.w;
    func_80033648(arg0);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
}
