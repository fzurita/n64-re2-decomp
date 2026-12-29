#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;

typedef struct Part Part;
struct Part {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0x64];
    u32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    u8 pad124[8];
    Part *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
};

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x5D];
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
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x8C];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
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
    u8 pad26E;
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    s32 f28C;
    u8 pad290[0x14];
    void (*f2A4)(void);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    s8 f2B7;
    s16 f2B8;
    u8 pad2BA[5];
    s8 f2BF;
    s8 f2C0;
    s8 f2C1;
    u8 pad2C2[2];
    s8 f2C4;
    s8 f2C5;
} Enemy;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x10];
} Ovl32Entry;

typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
} Unk19D44;

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 f19A3C;
    u8 pad19A40[0x19D44 - 0x19A40];
    Unk19D44 *f19D44;
} GState;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80066288(Enemy *, Part *, Part *);
extern void func_80089d54(Enemy *, s32, s32, s32);
extern void ovl32_80161fc0(void);
extern s32 ovl32_8016534c();
extern s32 ovl32_80165390();
extern s32 ovl32_80165568(Enemy *, s32);
extern GState D_800c76b0;
extern Ovl32Entry ovl32_D_80166f54[2];

void ovl32_80161fdc(Enemy *arg0, s32 arg1, s32 arg2) {
    s32 pad[10];
    Part *p;
    Part *p2;

    arg0->f04 = 0x01000000;
    arg0->f1F2 = 0x258;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = 0x190;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25C = 1;
    arg0->f25D = 1;
    arg0->f66 = 0;
    p = &arg0->f234[1];
    p->f134 = 8;
    p->f136 = 8;
    p->f138 = 0xD4;
    p->f13A = 0xD4;
    p->f130 = 0;
    p->f132 = 0;
    arg0->f28C = 0x7530;
    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2B8 = 0;
    arg0->f2B7 = 0;
    arg0->f2BF = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    ovl32_D_80166f54[0].f00 = 0;
    ovl32_D_80166f54[0].f01 = 0;
    ovl32_D_80166f54[0].f02 = 0;
    ovl32_D_80166f54[0].f03 = 0;
    ovl32_D_80166f54[0].f04 = 0;
    ovl32_D_80166f54[0].f06 = 0;
    ovl32_D_80166f54[0].f08 = 0;
    ovl32_D_80166f54[0].f0A = 0;
    ovl32_D_80166f54[1].f00 = 0;
    ovl32_D_80166f54[1].f01 = 0;
    ovl32_D_80166f54[1].f02 = 0;
    ovl32_D_80166f54[1].f03 = 0;
    ovl32_D_80166f54[1].f04 = 0;
    ovl32_D_80166f54[1].f06 = 0;
    ovl32_D_80166f54[1].f08 = 0;
    ovl32_D_80166f54[1].f0A = 0;
    arg0->f130 = -0x7D0;
    arg0->f134 = -0x5DC;
    arg0->f284 = 2;
    arg0->f132 = 0;
    arg0->f136 = 0x1770;
    arg0->f138 = 0x1770;
    arg0->f12C = 0x1770;
    arg0->f154 = -0x5DC;
    arg0->f13A = 0x5DC;
    arg0->f12E = 0x1770;
    arg0->f152 = 0;
    arg0->f150 = 0x898;
    arg0->f156 = 0x514;
    arg0->f158 = 0x514;
    arg0->f14C = 0x514;
    arg0->f14E = 0x514;
    arg0->f00 |= 8;
    arg0->f15A = 0x5DC;
    arg0->f00 |= 2;
    arg0->f28A = 0x1644;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f18298[arg0->f08 - 0x10] = &ovl32_8016534c;
    D_800c76b0.f18398[arg0->f08 - 0x10] = &ovl32_80165390;
    arg0->f00 |= 4;
    func_800339dc(arg0->f208, 0, 0x0FA00FA0, 0, (u8 *)arg0->f234 + 0x4C);
    arg0->f234->f00 |= 0x4000;
    if (D_800c76b0.f19D44->f2C == 0) {
        D_800c76b0.f18284 = ovl32_80165568(arg0, D_800c76b0.f18284);
    }
    arg0->f2A4 = &ovl32_80161fc0;
    p = &arg0->f234[0];
    p->fCC = 0x808080FF;
    p = &arg0->f234[1];
    p->fCC = 0x808080FF;

    p = &arg0->f234[2];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x708;
    p->f20 = 0x1194;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[3];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x320;
    p->f20 = 0x1F4;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[4];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[2];
    p->f00 = 1;
    p->f1C = 0x6A2;
    p->f20 = -0x576;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[5];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x598;
    p->f20 = -0xA83;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = 0x3FF;

    p = &arg0->f234[6];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x596;
    p->f20 = -0x8EC;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = -0x81E;

    p = &arg0->f234[2];
    p->f120->f0C = 0;
    p->f120->f10 = 0;
    func_80066288(arg0, p, p2);
    ((u8 *)arg0)[5] = 2;
}
