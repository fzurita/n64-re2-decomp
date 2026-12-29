/* Merged Pure-C TU: ovl01/game/ovl01_mod_005 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
    s32 f_0x10;
    s32 f_0x14;
    s32 f_0x18;
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
} S_28;
typedef struct {
    u8 pad[0x28];
    u64 *f28;
    u64 *f2C;
} Task;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Unk25ef0B;
typedef struct {
    s32 f0;
    Unk25ef0B *f4;
} Unk25ef0A;
typedef struct { s32 f0; u8 pad[0x10]; s32 f14; } S_768c;
typedef struct { s32 f0; S_768c *f4; } S_7678;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s32 f10;
    u8 pad0[2];
    s8 f16;
    s8 f17;
    u8 pad1[4];
    s16 f1C;
    s16 f1E;
    s32 f20;
} S_buf;
typedef struct {
    u8 pad[0x14];
    s32 f14;
    s32 f18;
} Arg2;
typedef struct { u8 pad[0x16]; s8 f16; s8 f17; } S_4eb8;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} Unk2607c;

extern S_28 D_800c4f80[];
extern s32 D_800c7640;
extern s32 D_800c764c;
extern s32 D_800c7650;
extern s32 D_800c7654;
extern s32 D_800c7658;
extern s32 D_800c765c;
extern s32 D_800c7660;
extern s32 D_800c7664;
extern s32 D_800c7668;
extern s32 D_800c766c;
extern s32 D_800c7670;
extern s32 D_800c7674;
extern u32 D_800c4ea0;
extern u32 D_800c4ea4;
extern u32 D_800c56e4;
extern Task *D_800c56ec;
extern Task *D_800c56f0;
extern Task *D_800c763c;
extern Task *D_800c7648;
extern s32 D_800c52c8;
extern Unk25ef0B D_800c7680;
extern S_768c D_800c768c;
extern s32 D_800c4f34;
extern s32 D_800c4f4c;
extern s32 D_800c56e8;
extern s32 D_800c4ec8;
extern s32 D_800c4f18;
extern Unk2607c D_800c76b0;
extern s32 D_8010b6f8;
extern s32 D_801137d8;

extern void func_80025d80(S_28 *);
extern s32 func_8006b374();
extern void func_80025a60(void);

void func_80025dbc(void) {
    S_28 *base = D_800c4f80;
    S_28 *temp_v0;

    temp_v0 = &base[D_800c7640];
    temp_v0->f_0x0 = D_800c764c;
    temp_v0->f_0x4 = D_800c7650;
    temp_v0->f_0x8 = D_800c7654;
    temp_v0->f_0xC = D_800c7658;
    temp_v0->f_0x10 = D_800c765c;
    temp_v0->f_0x14 = D_800c7660;
    temp_v0->f_0x18 = D_800c7664;
    temp_v0->f_0x1C = D_800c7668;
    temp_v0->f_0x20 = D_800c766c;
    temp_v0->f_0x24 = D_800c7670;
    func_80025d80(base);
}

void func_80025e6c(void) {
    func_8006b374(D_800c7674);
}

void func_80025e90(void) {
    D_800c56e4 = D_800c4ea0 + D_800c4ea4;
    D_800c56ec->f28 = (u64 *)D_800c4ea0;
    D_800c56ec->f2C = (u64 *)D_800c56e4;
    D_800c56f0->f28 = (u64 *)D_800c4ea0;
    D_800c56f0->f2C = (u64 *)D_800c56e4;
    D_800c7648->f28 = (u64 *)D_800c4ea0;
    D_800c7648->f2C = (u64 *)D_800c56e4;
    D_800c763c->f28 = (u64 *)D_800c4ea0;
    D_800c763c->f2C = (u64 *)D_800c56e4;
}

void func_80025ef0(void) {
    extern void func_800879a0(Unk25ef0A *);
    extern Unk25ef0A D_800c7678;

    D_800c7680.f8 = 0;
    D_800c7678.f0 = 2;
    D_800c7678.f4 = &D_800c7680;
    D_800c7680.f0 = D_800c52c8;
    func_800879a0(&D_800c7678);
}

void func_80025f34(void) {
    extern void func_800879a0(S_7678 *);
    extern S_7678 D_800c7678;

    D_800c768c.f14 = 0;
    D_800c7678.f0 = 3;
    D_800c7678.f4 = &D_800c768c;
    D_800c768c.f0 = D_800c52c8;
    func_800879a0(&D_800c7678);
}

void func_80025f78(u16 arg0, u16 arg1, Arg2 *arg2) {
    extern S_buf D_800c4eb8;
    extern S_buf D_800c4f08;

    S_buf *p;

    if (arg0 != 0) {
        p = &D_800c4f08;
        D_800c4f4c = arg2->f18;
    } else {
        p = &D_800c4eb8;
        D_800c4f34 = arg2->f18;
        D_800c56e8 = arg2->f14;
    }
    p->f10 = arg2->f14;
    p->f16 = arg1;
    if (arg1 == 0) {
        p->f17 = 2;
    } else if (arg1 == 2) {
        p->f17 = 1;
    }
    D_800c4f08.f1E = 0x400;
    D_800c4eb8.f1E = 0x400;
    D_800c4f08.f1C = 0x400;
    D_800c4eb8.f1C = 0x400;
    D_800c4f08.f20 = 0;
    D_800c4eb8.f20 = 0;
    D_800c4f08.f2 = 0x500;
    D_800c4eb8.f2 = 0x500;
    D_800c4f08.fE = 0x3C0;
    D_800c4eb8.fE = 0x3C0;
    D_800c4f08.fA = 0x3C0;
    D_800c4eb8.fA = 0x3C0;
    D_800c4f08.f6 = 0x500;
    D_800c4eb8.f6 = 0x500;
}

void func_80026040(void) {
    extern S_4eb8 D_800c4eb8;
    extern S_4eb8 D_800c4f08;

    D_800c4f08.f17 = 2;
    D_800c4eb8.f17 = 2;
    D_800c4f08.f16 = 0;
    D_800c4eb8.f16 = 0;
    func_80025a60();
}

void func_8002607c(s32 arg0) {
    D_800c56e8 = arg0;
    D_800c4ec8 = arg0 - D_800c76b0.f21270 * (D_801137d8 << 1);
    D_800c4f18 = D_8010b6f8;
}
