typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u16 f08;
    u16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
} ScriptCmd26;

typedef struct {
    u8 pad0[0x1C];
    ScriptCmd26 *pc;
} ScriptCtx;

typedef struct {
    s32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[7];
    s32 f10;
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    u8 f44[0x20];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0xBC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x174];
    void *f360;
    u8 pad364[4];
} Omodel368;

typedef struct {
    u8 pad0[8];
    u8 f08[0x4C];
    s32 f54;
    u8 pad58[0x58];
} RoomEntryB0;

typedef struct {
    u8 pad0[0x30];
    RoomEntryB0 *f30;
} RoomPtr;

typedef struct {
    u8 pad0[0x1827C];
    RoomPtr *f1827C;
    u8 pad18280[0x1814];
    u8 f19A94[0x2A4];
    u8 *f19D38[0x144];
    Omodel368 omodels[32];
    Omodel368 *omodel_end;
} G800c76b0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x14];
    Omodel368 *f18;
} Entry1C;

typedef struct {
    Entry1C entries[30];
    u8 pad348[2];
    u8 count;
} G8010bc34;

extern void func_80040e58(void *, void *);
extern void func_800424ec(void *, void *, void *);
extern void func_8004f9f0(s32, void *);
extern void func_80050eb8(Omodel368 *);
extern G800c76b0 D_800c76b0;
extern s32 D_800e9028;
extern G8010bc34 D_8010bc34;

s32 func_8006f448(ScriptCtx *arg0) {
    ScriptCmd26 *cmd = arg0->pc;
    G800c76b0 *g = &D_800c76b0;
    s32 t0, t1, t2;
    s32 id;
    Omodel368 *om;
    s32 old_f00;
    s32 parent_flag;
    RoomEntryB0 *re;

    t0 = cmd->f02;
    t1 = cmd->f06;
    id = cmd->f01;
    t2 = cmd->f08;
    om = &g->omodels[id];
    old_f00 = om->f00;
    om->f08 = t0;
    om->f1A2 = t1;
    om->f1AA = t2;
    parent_flag = cmd->f07;
    if (old_f00 != 0) {
        om->f00 = 0;
    } else {
        om->f00 = (s16)(cmd->f0A | 1);
    }
    if (D_800c76b0.omodel_end < om + 1) {
        D_800c76b0.omodel_end = om + 1;
    }
    {
        s32 f12 = cmd->f12;
        t0 = cmd->f0C;
        t1 = cmd->f0E;
        t2 = cmd->f10;
        om->f30 = f12;
        om->f10 = t0;
        om->f28 = t1;
        om->f2C = t2;
    }
    if (t0 & 0x20) {
        om->f00 &= ~1;
    }
    t0 = cmd->f14;
    t1 = cmd->f16;
    t2 = cmd->f18;
    om->f64 = t0;
    om->f66 = t1;
    om->f68 = t2;
    t0 = cmd->f1A;
    t1 = cmd->f1C;
    t2 = cmd->f1E;
    om->f130 = t0;
    om->f134 = t1;
    om->f132 = t2;
    t0 = cmd->f20;
    t1 = cmd->f22;
    t2 = cmd->f24;
    om->f1E8 = 1;
    om->f136 = t0;
    om->f13A = t1;
    om->f138 = t2;
    switch ((u32)(parent_flag & 0xC0)) {
    case 0x00:
        om->f70 = &D_800e9028;
        break;
    case 0x40:
        om->f70 = g->f19A94;
        break;
    case 0x80:
        om->f70 = g->f19D38[parent_flag & 0x3F] + 0x14;
        break;
    case 0xC0:
        om->f70 = g->omodels[parent_flag & 0x3F].f44;
        break;
    }
    { RoomEntryB0 *base = g->f1827C->f30; t0 = (s32)((u32)(id * 0xB0) + (u32)base); }
    if (((RoomEntryB0 *)t0)->f54 != 0) {
        func_8004f9f0(id, ((RoomEntryB0 *)t0)->f08);
    } else {
        om->f00 = 0;
    }
    func_80040e58(&om->f64, om->f14);
    func_800424ec(om->f70, om->f14, om->f44);
    t0 = cmd->f03;
    t1 = cmd->f04;
    t2 = cmd->f05;
    if (t0 & 0xC0) {
        Entry1C *e = &D_8010bc34.entries[D_8010bc34.count];
        e->f00 = t0;
        e->f02 = t1;
        e->f03 = t2;
        e->f01 = 0;
        e->f18 = om;
        om->f360 = e;
        D_8010bc34.count++;
    } else {
        om->f360 = NULL;
    }
    func_80050eb8(om);
    arg0->pc = (ScriptCmd26 *)((u8 *)cmd + 0x26);
    return 1;
}
