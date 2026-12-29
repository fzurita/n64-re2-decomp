/* Merged Pure-C TU: ovl19/ovl19_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x23];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u16 f2BC;
    u16 f2BE;
    u16 f2C0;
    u16 f2C2;
} Work;
typedef struct { u8 pad[0x19A60]; u32 f19A60; } GState;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[0xE];
    u8 f0E;
} Sub208;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            s8 f05;
            s8 f06;
            u8 f07;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xF8];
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
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    Sub208 *f208;
    u8 pad20C[6];
    s16 f212;
    u8 pad214[0x10];
    u32 f224;
    u32 f228;
    u8 pad22C[8];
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
    u8 pad26E[1];
    u8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x3C];
    s16 f2C8;
} EnemyWork;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x18A8];
    EnemyWork *f19D40;
} GState_u1;

extern s32 D_800e1158;
extern void (*ovl19_D_801654a0[])(Work *, s32, s32);

extern void func_80033648(Work *);
extern void func_8004da40(Work *, void *);
extern void func_8004dcb8(Work *, s32);
extern void func_800653d0(Work *, void *, s32, s32);
extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_8004276c(void *, SVec *, SVec *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl19_80165078(void);
extern void ovl19_8016535c(void);
extern s32 ovl19_801621c4();

void ovl19_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    s32 pad[2];
    u16 t3, t0, t1, t2, t4, t5, t6;
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        { u32 i = arg0->f04; (*(void (**)(Work *, s32, s32))((u32)(i << 2) + (u32)ovl19_D_801654a0))(arg0, arg0->f1A4, arg0->f218); }
        t0 = arg0->f2B6;
        arg0->f2B4 = t0;
        t1 = arg0->f2B8;
        arg0->f2B6 = t1;
        t2 = arg0->f2BA;
        arg0->f2B8 = t2;
        t3 = arg0->f2BC;
        arg0->f2BA = t3;
        t4 = arg0->f2C0;
        arg0->f2BA = t4;
        t5 = arg0->f2C2;
        arg0->f2C0 = t5;
        t6 = arg0->f66;
        arg0->f2C2 = t6;
        func_80033648(arg0);
        func_8004da40(arg0, arg0->f28);
        func_8004dcb8(arg0, 0x400);
        if (((u32)arg0 << 1) & 1U) {
            t3 = arg0->f2BC;
            t0 = arg0->f2B6;
            t1 = arg0->f2B8;
            t2 = arg0->f2BA;
            t4 = arg0->f2C0;
            t5 = arg0->f2C2;
            t6 = arg0->f66;
            arg0->f2BE = t3;
            arg0->f2B4 = t3 + t0;
            arg0->f2B6 = t3 + t0 + t1;
            arg0->f2B8 = t3 + t0 + t1 + t2;
            arg0->f2BA = t3 + t0 + t1 + t2 + t4;
            arg0->f2C0 = t3 + t0 + t1 + t2 + t4 + t5;
            arg0->f2C2 = t3 + t0 + t1 + t2 + t4 + t5 + t6;
        }
    }
}

void ovl19_80161de0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern GState_u1 D_800c76b0;

    SVec sp18;
    s32 pad[10];
    Part *part;
    s32 i;
    s32 r;
    s16 c200;

    arg0->f04.word = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1E0 = 0x96;
    r = func_80033604() & 1;
    arg0->f1F2 = r + 1;
    arg0->f1E0 = 0x50;
    arg0->f134 = -0xC8;
    c200 = 0xC8 | (((u32)arg0 << 1) & 1U);
    arg0->f136 = c200;
    arg0->f284 = 1;
    arg0->f13A = c200 | (((u32)c200 << 1) & 1U);
    arg0->f138 = c200;
    arg0->f12C = c200;
    arg0->f12E = c200;
    arg0->f28A = 0x12C;
    arg0->f00 |= 0x400000;
    arg0->f25C = 0;
    arg0->f25D = 0;
    arg0->f2C8 = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f1AA |= 0x2000;
    arg0->f00 |= 2;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x04000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_800339dc(&arg0->f208, 0, 0x012C0190, 0, (u8 *)arg0->f234 + 0x4C);
    if ((arg0->f1AA & 0xFFF) == 0) {
        arg0->f284 = 0;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f1AA |= 0x4000;
        arg0->f208->f0E |= 8;
        part = arg0->f234;
        for (i = 10; i != 0; i--, part++) {
            part->f00 |= 0x4000;
        }
    }
    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->f04.b.f05 = 3;
        arg0->f04.b.f06 = 0;
        D_800c76b0.f19D40->f224 = arg0->f224;
        D_800c76b0.f19D40->f228 = arg0->f228;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f284 = 0;
        arg0->f1AA |= 0x4000;
        arg0->f208->f0E |= 8;
        part = arg0->f234;
        for (i = 10; i != 0; i--, part++) {
            part->f00 |= 0x4000;
        }
    }
    if ((arg0->f1AA & 0xFFF) == 2) {
        arg0->f04.b.f05 = 6;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f234[4].f00 |= 0x4000;
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        arg0->f234[9].f00 |= 0x4000;
        arg0->f234[1].f00 |= 0x4000;
        part = &D_800c76b0.f19D40->f234[4];
        sp18.x = 0;
        sp18.y = 0x32;
        sp18.z = 0;
        func_8004276c(part->f38, &sp18, &sp18);
        arg0->f28 = sp18.x + part->f4C;
        arg0->f2C = sp18.y + part->f50;
        arg0->f30 = sp18.z + part->f54;
        arg0->f00 |= 0x800;
        arg0->f212 = 0x800;
        arg0->f26F = 0x80;
    }
    if ((arg0->f1AA & 0xFFF) == 3) {
        arg0->f04.b.f05 = 1;
        r = func_80033604() & 1;
        arg0->f1F2 = r + 2;
    }
    D_800c76b0.f18298[arg0->f08 - 0x10] = &ovl19_80165078;
    D_800c76b0.f18398[arg0->f08 - 0x10] = &ovl19_8016535c;
}

void ovl19_801621a8(void) {
    ovl19_801621c4();
}
