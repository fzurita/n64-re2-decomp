#include "common.h"

typedef struct {
    u8 pad0[0x18264];
    u32 f18264;
    u8 pad18268[0x17F4];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x46];
    s16 f19AAA;
    u8 pad19AAC[0x6];
    s16 f19AB2;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x142];
    u16 f19C2A;
} GState;

typedef struct Work {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x2];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4];
    s16 f274;
    s16 f276;
    u8 pad278[0x40];
    u16 f2B8;
    u8 pad2BA[0x2];
    void (*f2BC)(struct Work *);
    void (*f2C0)(struct Work *);
    u8 pad2C4[0x2];
    s8 f2C6;
    u8 pad2C7[0x9];
    u16 f2D0;
    u8 f2D2;
} Work;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80033648(Work *);
extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void func_800653d0(Work *, void *, s32, s32);
extern s32 func_8008cce4(s32);
extern void ovl23_801626c4(Work *);
extern void ovl23_801631c8(Work *);
extern GState D_800c76b0;
extern s32 D_800e1158;
extern void (*ovl23_D_801665d4[])(Work *, s32, s32);

void ovl23_80163264(Work *arg0) {
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (D_800c76b0.f19C2A == 0x11) {
        arg0->f26F |= 0x80;
    } else {
        arg0->f26F &= ~0x80;
    }
    if ((arg0->f2B8 & 2) && (D_800c76b0.f19A5C & 0x40000) && func_8008cce4(D_800c76b0.f19C2A & 0xFFF) != 0) {
        D_800c76b0.f19A5C &= ~0x40000;
        if (!(arg0->f1AA & 0x4000)) {
            s16 ang = (func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, arg0->x.s.lo, arg0->z.s.lo) - D_800c76b0.f19AE6) & 0xFFF;
            if (ang > 0x800) {
                ang |= 0xF000;
            }
            if (D_800c76b0.f18264 & 0x40) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < 0x12C) {
                    arg0->state.w = 0x03000000;
                    D_800c76b0.f18264 &= ~0x40;
                }
            }
        }
    }
    arg0->f276 = 0;
    ovl23_D_801665d4[arg0->state.b.b0](arg0, arg0->f1A4, arg0->f218);
    if (!(arg0->f2B8 & 4)) {
        ovl23_801626c4(arg0);
    }
    if (arg0->f2D2 != 0) {
        ovl23_801631c8(arg0);
    }
    func_80033648(arg0);
    if (arg0->f2BC != NULL) {
        arg0->f2BC(arg0);
    }
    if (arg0->f2C0 != NULL) {
        arg0->f2C0(arg0);
    }
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    if (arg0->f1F2 < 0x4E20) {
        arg0->f274 = 1;
    }
    if (arg0->f1F2 < 0x2710) {
        arg0->f1F2 = 0x2710;
    }
    if (arg0->f2C6 > 0) {
        arg0->f2C6--;
    }
    arg0->f2D0++;
}
