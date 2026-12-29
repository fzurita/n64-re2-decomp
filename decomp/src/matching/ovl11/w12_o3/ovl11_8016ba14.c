#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GState;

typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[0x2];
    u16 f22;
    u8 pad24[0x2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    union {
        struct { s32 w0, w1; } w;
        struct { s16 s0, s2, s4, s6, s8, sA, sC; } s;
    } f130;
    u8 pad140[0x38];
} Part;

typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x5E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x2D];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work;

extern void func_80033680(Work *, s32, s32);
extern void func_80035b84(Work *);
extern void func_80037780(u32, s16, void *, SVECTOR *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl11_8016ba14(Work *arg0, s32 arg1, s32 arg2) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR sp18;
    Part *p;
    SVECTOR *sp_ptr;
    Part *base;
    u32 flags;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1E8.w = 0x020A0300;
        arg0->f206 = 1;
        arg0->state.b.b2 = 1;
        p = &arg0->f234[8];
        arg0->f2B6 |= 4;
        arg0->f26F |= 0x80;
        sp18.vx = p->f1E;
        sp18.vy = p->f22 + 0x12C;
        sp18.vz = p->f26;
        p = arg0->f234;
        sp_ptr = &sp18;
        func_80037780(0x1F40, arg0->f66, p->f38, sp_ptr);
        sp18.vy -= 0x190;
        func_80037780(0x08001B58, arg0->f66, p->f38, sp_ptr);
        func_80037780(0x21F40, arg0->f66, p->f38, sp_ptr);
        arg0->f25C = 1;
        base = arg0->f234;
        flags = base[8].f00;
        p = &base[8];
        if (D_800c76b0.f21962 & 8) {
            flags |= 0x4A;
        }
        base[8].f00 = flags;
        p->f130.s.s2 = -0x64;
        p->f130.s.s0 = 0;
        p->f130.s.s8 = 0;
        p->f130.s.s4 = 0;
        p->f130.s.s6 = 0xA;
        p->f130.s.sC = 0;
        p->f60 = 0x101040;
        p = arg0->f234;
        p->f130.w.w0 = 0x40;
        p->f130.w.w1 = 0x101010;
        p->f00 |= 0x80;
        func_80077d18(2, arg0);
        func_80035b84(arg0);
    case 1:
        arg0->state.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b2 == 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 2:
        if (((u32)arg0 << 1) & 1U) {
            sp_ptr = (SVECTOR *)arg0;
            sp_ptr->vx = 0;
        }
        arg0->state.w = 0x07000000;
        break;
    }
}
