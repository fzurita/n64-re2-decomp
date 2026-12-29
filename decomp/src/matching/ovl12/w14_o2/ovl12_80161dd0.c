#include "common.h"

typedef struct {
    u8 pad00[0x130];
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
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u8 pad136[0x2];
    s16 f138;
    s16 f13A;
    u8 pad13C[0x1A];
    s16 f156;
    u8 pad158[0x52];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0x2];
    u32 f1E8;
    u8 pad1EC;
    u8 f1ED;
    u8 f1EE;
    u8 f1EF;
    u8 pad1F0[0x2];
    u16 f1F2;
    u8 pad1F4[0x12];
    u8 f206;
    u8 pad207;
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 f25D;
    u8 pad25E[0x6];
    s16 f264;
    u8 pad266[0x2];
    s16 f268;
    u8 pad26A[0x2];
    s16 f26C;
    u8 pad26E[0x16];
    u32 f284;
    u8 pad288[0x2];
    s16 f28A;
    u8 pad28C[0x28];
    u32 f2B4[12];
} Work;

typedef struct {
    u8 pad0[0x183D8];
    void *f183D8;
    u8 pad1[0x19A3C - 0x183DC];
    u32 f19A3C;
} S_c76b0;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl12_80166414(void);
extern S_c76b0 D_800c76b0;
extern s32 D_800e1130;
extern u16 ovl12_D_80166c98[];
extern u16 ovl12_D_80166cb8[];
extern u8 ovl12_D_80166d28[];

void ovl12_80161dd0(Work *arg0, s32 arg1, s32 arg2) {
    u8 *s2 = (u8 *)arg0->f2B4;
    u32 i;
    u32 r;

    arg0->st.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }

    r = func_80033604() & 3;
    arg0->f1F2 = ((D_800c76b0.f19A3C & 0x20) ? ovl12_D_80166cb8[func_80033604() & 0xF] : ovl12_D_80166c98[func_80033604() & 0xF]) + r;

    arg0->f1EF = 0xD;
    arg0->f1EE = 0xD;
    arg0->f1ED = 0xD;
    func_800339dc(arg0->f208, 0, 0x025804B0, 0, &arg0->f28);

    arg0->f284 = 1;
    arg0->f130 = 0x1F4;
    arg0->f132 = 0;
    arg0->f134 = -0x3E8;
    arg0->f156 = 0x258;
    arg0->f13A = 0x3E8;
    arg0->f138 = 0x258;
    arg0->f12C = 0x258;
    arg0->f12E = 0x258;
    arg0->f28A = 0x258;
    arg0->f250 = &D_800e1130;
    arg0->f25C = 0;
    arg0->f25D = 2;

    for (i = 2; i < 4; i++) {
        Part *p = &arg0->f234[i];
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0x20;
        p->f136 = 0;
        p->f138 = 0x180;
        p->f13A = 0x80;
    }

    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->st.b.f05 = ovl12_D_80166d28[arg0->f1AA & 0x7F];

    switch (arg0->f1AA) {
    case 0:
    case 1:
    case 4:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 2:
    case 6:
        arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x02000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 0x2003:
        arg0->f1E8 = 0x06000F00;
        arg0->f00 |= 0x04000000;
        break;
    case 7:
        arg0->f1E8 = ((func_80033604() & 0x1F) << 16) + 0x0B000F00;
        arg0->f206 = (func_80033604() & 3) + 1;
        arg0->f25C &= ~2;
        s2[0x15] = 1;
        arg0->st.b.f07 = 1;
    case 8:
        arg0->f1E8 = 0xF00;
        s2[0x15] = 1;
        arg0->f00 |= 0x08000000;
        break;
    case 9:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        s2[0x16] = 1;
        arg0->f00 |= 0x0C000000;
        break;
    default:
        arg0->f00 |= 0x0C000000;
        break;
    }

    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f183D8 = (void *)ovl12_80166414;
}
