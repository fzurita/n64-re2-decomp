/* Merged Pure-C TU: ovl30/ovl30_mod_01 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x1];
    u8 f01;
    u8 pad2[0x2];
    u8 f04;
    u8 f05;
    u8 pad6[0x5];
    u8 f0B;
    u8 padC[0x1];
    u8 f0D;
    u8 padE[0x5];
    u8 f13;
} SubWork;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x4];
    s32 f1AC;
    u8 pad1B0[0x68];
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[2];
    u8 val;
} TblEntry;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x104];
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
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part178 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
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
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad00[0xE];
            s16 f0E;
        } s;
    } f2B4;
} Work_u1;
typedef struct {
    u8 pad00[0x18324];
    void *f18324;
    u8 pad18328[0xFC];
    void *f18424;
    u8 pad18428[0x19A3C - 0x18428];
    u32 f19A3C;
} GState_u1;

extern u8 ovl30_D_80167db0[];
extern void (*ovl30_D_80167dc4[])(Work *, s32, s32);
extern s32 D_800e1130;
extern s8 ovl30_D_80167d60;
extern s8 ovl30_D_80167d61;
extern s16 ovl30_D_80167d62;
extern s16 ovl30_D_80167d64;
extern u16 ovl30_D_80167d66;
extern u16 ovl30_D_80167d68;
extern s8 ovl30_D_80167d6a;
extern s8 ovl30_D_80167d6b;
extern s32 ovl30_D_80167de4;
extern s32 ovl30_D_80167e0c;
extern u8 ovl30_D_80167dbc[];

extern s32 func_80033604(void);
extern void func_800347b0(Work *, s16);
extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl30_8016578c(Work *);
extern void ovl30_80166ef4(Work *, SubWork *);
extern void ovl30_8016726c(Work *, SubWork *);
extern void ovl30_80167374(Work *, s32, s32);
extern void ovl30_801678e4(Work *, void *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void ovl30_801669f4(void);
extern void ovl30_80166c5c(void);
extern s32 ovl30_80167c1c();
extern s32 func_800334c8();
extern s32 func_80032b5c();
extern s32 func_80033648();

void ovl30_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    SubWork *sub = &arg0->sub;
    s32 dx, dz;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (sub->f04 != 0) {
        sub->f04--;
    }
    if (sub->f05 != 0) {
        sub->f05--;
    }
    if (sub->f13 != 0) {
        sub->f13--;
    }
    if (sub->f0B != 0) {
        sub->f0B--;
    }
    ovl30_D_80167dc4[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    func_800347b0(arg0, arg0->f66);
    if (sub->f01 != 0) {
        sub->f01--;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 7) + 2], 7);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 7) + 2], 7);
    }
    ovl30_80166ef4(arg0, sub);
    ovl30_801678e4(arg0, arg0->f234 + 0x1028);
    ovl30_8016726c(arg0, sub);
    ovl30_8016578c(arg0);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    dx = arg0->f28 - arg0->f34;
    if (dx < 0) {
        dx = -dx;
    }
    dz = arg0->f30 - arg0->f38;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 12 && dz < 12 && (arg0->f1AC & 1)) {
        arg0->sub.f0D++;
    } else {
        arg0->sub.f0D = 0;
    }
}

void ovl30_80161ec8(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(Work_u1 *, s32, s32, s32);
    extern void ovl30_80167bd8(Work_u1 *, s32, s32, s32);
    extern GState_u1 D_800c76b0;

    u32 i;
    Part178 *p;
    void *ex = &arg0->f2B4;

    arg0->f04.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4.w[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->f1F2 = (D_800c76b0.f19A3C & 0x20) ? 0x2EE : 0x384;
    *(s16 *)((u8 *)ex + 0xE) = 0x28;
    arg0->f00 |= 0x1C000000;
    func_800339dc(arg0->f208, 0, 0x06400640, 0, arg0->f28);
    arg0->f250 = &D_800e1130;
    arg0->f25D = 3;
    arg0->f25C = 0;
    p = &arg0->f234[3];
    p->f134 = 0x40;
    p->f136 = 0x10;
    p->f138 = 0x100;
    p->f130 = 0;
    p->f132 = 0;
    p->f13A = 0x20;
    p = arg0->f234;
    for (i = 0; i < 0x1D; i++, p++) {
        p->f00 |= 0x8000;
    }
    arg0->f284 = 1;
    arg0->f134 = -0x7D0;
    arg0->f136 = 0x44C;
    arg0->f138 = 0x44C;
    arg0->f13A = 0x7D0;
    arg0->f12C = 0x4B0;
    arg0->f12E = 0x4B0;
    arg0->f28A = 0x384;
    ovl30_D_80167d60 = 0;
    ovl30_D_80167d61 = 0;
    ovl30_D_80167d62 = 0;
    ovl30_D_80167d64 = 0;
    ovl30_D_80167d66 = 0;
    ovl30_D_80167d68 = 0;
    ovl30_D_80167d6a = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    ovl30_D_80167d6b = 0;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f18324 = ovl30_801669f4;
    D_800c76b0.f18424 = ovl30_80166c5c;
    switch (arg0->f1AA) {
    case 1:
        arg0->f04.b.b1 = 1;
        break;
    case 0x6002:
        arg0->f04.w = 0x04000000;
        break;
    }
    ovl30_80167bd8(arg0, 0xB, 0, 0);
}

void ovl30_80162114(void *arg0) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&ovl30_D_80167de4)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    (*(u8 *)((s8 *)(temp_s1) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(temp_s1) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x22))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
    ovl30_80167c1c(arg0);
}

void ovl30_80162194(void *arg0) {
    ((s32 (*)()) (&ovl30_D_80167e0c)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl30_801621c8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl30_80167bd8();

    u32 i;
    u8 *temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x212))) = 0xD98;
        (*(s32 *)(arg0)) |= 0x800;
        for (i = 0; i < 8U; i++) {
            ovl30_80167bd8(arg0, ovl30_D_80167dbc[i], 0, 0xFFF);
        }
        for (i = 0x14; i < 0x17U; i++) {
            temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s16 *)(temp_v0 + 0x124)) = 0x1000;
            (*(s16 *)(temp_v0 + 0x126)) = 0;
            (*(s16 *)(temp_v0 + 0x128)) = 0x1000;
            (*(s32 *)(temp_v0)) |= 0x400;
        }
        ovl30_80167bd8(arg0, 0xBU, 0, 0xFFF);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

s32 ovl30_80162314(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80032b5c(arg0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return func_80033648(arg0);
}

s32 ovl30_80162390(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80089d54();

    u16 temp_v0;

    func_80089d54(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - arg3;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    return (s32) *(*(u16 **)((s8 *)(arg0) + (0x214)));
}

void ovl30_801623e4(void *arg0) {
    extern s32 ovl30_80167bd8();

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 0x200;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    ovl30_80167bd8(arg0, 9, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
    ovl30_80167bd8(arg0, 6, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
}
