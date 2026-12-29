#include "common.h"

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
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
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
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x12];
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[1];
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    u16 f2B4;
    u8 pad2B6[2];
    s32 f2B8;
    s32 f2BC;
    s16 f2C0;
} EnemyWork;

typedef struct {
    u8 pad0[0x1830C];
    void *f1830C;
    u8 pad18310[0x1768];
    s16 f19A78;
} GState;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl25_80162d8c(void *, s32, s32);
extern void ovl25_80162e38(void);
extern GState D_800c76b0;
extern u8 ovl25_D_80163020[];
extern u8 ovl25_D_80163130;

void ovl25_80161dc0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Part *part;
    u8 i;

    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1E0 = 0;
    arg0->f1E4 = 0;
    arg0->f1E2 = 0;
    D_800c76b0.f1830C = &ovl25_80162e38;
    arg0->f1F4 = func_80033604() & 0xF;
    arg0->f1F2 = 0xFA;
    arg0->f2C0 = 0;
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f2B4 = arg0->f66;
    arg0->f2B8 = arg0->f28;
    arg0->f2BC = arg0->f30;
    if (arg0->f1AA & 1) {
        i = 7;
        part = &arg0->f234[ovl25_D_80163020[7]];
        arg0->f25C = 0;
        arg0->f25D = ovl25_D_80163020[7];
        part->f134 = 0x60;
        part->f136 = 0x60;
        part->f138 = 0x200;
        part->f130 = 0;
        part->f132 = 0;
        part->f13A = 0x138;
        do {
            part = &arg0->f234[ovl25_D_80163020[i - 1]]; part->f00 = 0;
        } while (--i);
        ovl25_80162d8c(arg0, 1, 0);
    } else {
        i = 7;
        part = &arg0->f234[ovl25_D_80163020[0]];
        arg0->f25C = 0;
        arg0->f25D = ovl25_D_80163020[0];
        part->f134 = 0x60;
        part->f136 = 0x60;
        part->f138 = 0x200;
        part->f130 = 0;
        part->f132 = 0;
        part->f13A = 0x138;
        do {
            part = &arg0->f234[ovl25_D_80163020[i + 6]]; part->f00 = 0;
        } while (--i);
        ovl25_80162d8c(arg0, 0, 0);
    }
    D_800c76b0.f19A78 = 0;
    ovl25_D_80163130 = 0;
    arg0->f284 = 1;
    arg0->f136 = 0x320;
    arg0->f138 = 0x320;
    arg0->f13A = 0x1F4;
    arg0->f12C = 0x320;
    arg0->f12E = 0x320;
    arg0->f28A = 0x320;
    arg0->f00 |= 0x0C000000;
    
    arg0->f130 = 0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f00 |= 0x1404;
    func_800339dc(arg0->f208, 0, 0x02BC0258, 0, (u8 *)arg0->f234 + 0x4C);
}
