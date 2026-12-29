/* Merged Pure-C TU: ovl12/ovl12_mod_06 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad19A7C[0x1F6];
    s16 f19C72;
} GState;
typedef struct {
    u8 pad0[0x4];
    u32 f04;
} Player;
typedef struct {
    u8 pad0[0x6];
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x1E];
    s32 *f214;
    u8 pad218[0x74];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0x5];
    s8 f2BB;
    u8 pad2BC[0xD];
    s8 f2C9;
} Work;

extern GState D_800c76b0;
extern Player D_800e1130;
extern u8 ovl12_D_80166c90[];

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033648(Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl12_80166980(Work *, s32, s32);
extern s32 ovl12_801643d0();
extern s32 ovl12_80164530();
extern s32 ovl12_801664d8();

void ovl12_80164140(Work *arg0, s32 arg1, s32 arg2) {
    Player *pl = &D_800e1130;
    s32 flags;
    u32 dist;

    switch (arg0->f06.b.b1) {
    case 0:
        arg0->f06.b.b1 = 1;
        arg0->f2B5 = 0;
        arg0->f2C9 = 0;
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x0E001F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 1:
        if (D_800c76b0.f19C72 >= 0) {
            dist = 0xDAC;
            if ((pl->f04 & 0xFFFF0000) == 0x01020000) {
                dist = 0x1388;
            }
            if (arg0->f28C > dist) {
                if (D_800c76b0.f19A7A & 1) {
                    if (!(D_800c76b0.f19A78 & 0x80)) {
                        arg0->f06.s = 0x100;
                        D_800c76b0.f19A78 |= 0x80;
                    } else {
                        arg0->f06.b.b1 = 2;
                        arg0->f1F4 = ovl12_D_80166c90[func_80033604() & 7];
                    }
                }
            } else {
                arg0->f06.s = 0x100;
            }
        }
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f06.s = 0x100;
        }
        break;
    }
    flags = *arg0->f214;
    if (flags & 0x30000) {
        arg0->f2BB = 1;
        ovl12_80166980(arg0, 4, 0);
        if ((flags & 0x20000) && !(func_80033604() & 3)) {
            arg0->f2BB = 1;
            ovl12_80166980(arg0, 4, (func_80033604() & 1) + 1);
        }
    }
    func_80033648(arg0);
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x80);
    func_80032b5c(arg0, 0);
}

void ovl12_80164384(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_801643d0();
    } else {
        ovl12_80164530(arg0);
    }
    ovl12_801664d8(arg0);
}
