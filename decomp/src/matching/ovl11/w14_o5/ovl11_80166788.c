#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    s16 f30;
    s16 f32;
    u8 pad34[4];
    u8 f38[0x7C];
    u32 fB4;
    u32 fB8;
    u32 fBC;
    u32 fC0;
    u8 padC4[0x4D];
    s8 f111;
    u8 pad112[0xC];
    s16 f11E;
    u8 pad120[0x58];
} Part11;

typedef struct Work11 Work11;
struct Work11 {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x42];
    s8 f1EE;
    u8 pad1EF[0x18];
    s8 f207;
    u8 pad208[0x2C];
    Part11 *f234;
    u8 pad238[0x34];
    u16 f26C;
    u8 f26E;
    u8 pad26F[0x47];
    u16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    s8 f2BF;
    u8 pad2C0[0x16];
    u8 f2D6;
};

typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 f19A84;
    u8 pad19A85[0x24B];
    Work11 *f19CD0;
    u8 pad19CD4[8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
    u8 pad19CF0[0x7C72];
    u8 f21962;
} GameState;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, Work11 *);
extern void ovl11_80167910(Work11 *);
extern void ovl11_80167abc(Work11 *);
extern void ovl11_80167ba4(Work11 *);
extern void ovl11_80167c88(Work11 *);
extern void ovl11_8016922c(Work11 *, s32, s32);

extern GameState D_800c76b0;
extern u32 D_800e1134;
extern void (*ovl11_D_8016e284[][9])(Work11 *, s32, s32);
extern void (*ovl11_D_8016e50c[])(Work11 *, s32, s32);

void ovl11_80166788(Work11 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    s32 lim;
    Part11 *p;
    Part11 *p15;

    if (D_800c76b0.f19A84 == 5 && D_800c76b0.f19CD0 == arg0) {
        D_800c76b0.f19CEF &= 0x7F;
        D_800c76b0.f19CDC &= 0xED;
        arg0->f00 &= ~0x1004;
        D_800e1134 = 0x01000000;
        D_800c76b0.f19A80 &= ~0x1004;
    }
    if (arg0->f1AA & 1) {
        ovl11_D_8016e50c[arg0->f05 - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 0x10) {
        ovl11_8016922c(arg0, arg1, arg2);
        return;
    }
    lim = 0;
    if ((arg0->f1AA & 0x40) && arg0->f05 != 1) {
        lim = 0x17;
    }
    if (arg0->f06 == 0 && lim >= arg0->f2BF) {
        if (arg0->f2BE == 1 || arg0->f05 == 1) {
            arg0->f2BE = 1;
            *(u32 *)&arg0->f04 = 0x01050000;
            arg0->f2BF = (func_80033604() & 0xF) + 0x10;
            if ((u8)(arg0->f26E % 3) == 0) {
                p = &arg0->f234[1];
                vec.vx = 0;
                vec.vy = 800;
                vec.vz = 0;
                func_80037780(0x17D0, arg0->f66, &p->f38, &vec);
                return;
            }
            p = &arg0->f234[8];
            vec.vx = p->f1E;
            vec.vy = p->f22 + 500;
            vec.vz = p->f26;
            p = arg0->f234;
            func_80037780(0x1000, arg0->f66, &p->f38, &vec);
            return;
        }
        arg0->f2BE = 1;
    }
    if (arg0->f2B6 & 2) {
        arg0->f207 = 1;
        *(u32 *)&arg0->f04 = 0x01050600;
        if (arg0->f05 == 10 && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
            arg0->f2B6 |= 0x800;
        }
        if (arg0->f05 == 11) {
            ovl11_80167abc(arg0);
        }
        if (arg0->f05 == 9 && !(arg0->f1AA & 0x80)) {
            ovl11_80167ba4(arg0);
        }
        if (arg0->f05 == 14) {
            ovl11_80167c88(arg0);
        }
        if (arg0->f05 == 16) {
            if (!(arg0->f1AA & 0x80) && arg0->f2D6 >= 9) {
                ovl11_80167910(arg0);
                arg0->f2B6 |= 0x800;
            }
            arg0->f2D6++;
        }
        return;
    }
    if (!(arg0->f2B6 & 0x60) && arg0->f1EE < 0 && (arg0->f26C & 0xC0)) {
        func_80077d18(9, arg0);
        if (arg0->f26C & 0x80) {
            p = &arg0->f234[12];
            arg0->f2B6 |= 0x40;
        } else {
            p = &arg0->f234[9];
            arg0->f2B6 |= 0x20;
        }
        if ((func_80033604() & 1) && arg0->f08 != 0x1E) {
            p15 = &arg0->f234[15];
            p->fB4 = p15->fB4;
            p->fBC = p15->fBC;
            p->fB8 = p15->fB8;
            p->fC0 = p15->fC0;
        }
        func_80037780(0x1F40, (func_80033604() & 0xFF) << 4, &p->f38, NULL);
        p++;
        {
            u32 flg = p->f00;
            if (D_800c76b0.f21962 & 8) {
                flg |= 0x1062;
            }
            p->f00 = flg;
        }
        p->f28 = arg0->f66 + 0x800;
        p->f2C = 10;
        p->f2A = -200;
        p->f11E = 0;
        p->f111 = 50;
        p->f2E = 0;
        p->f30 = arg0->f66;
        p->f32 = 0x400;
        func_80037780(0x1B58, (func_80033604() & 0xFF) << 4, &p->f38, NULL);
    }
    ovl11_D_8016e284[arg0->f05 - 1][arg0->f26E](arg0, arg1, arg2);
}
