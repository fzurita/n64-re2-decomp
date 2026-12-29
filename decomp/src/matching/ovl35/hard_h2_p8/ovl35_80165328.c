#include "common.h"

typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GState;

typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    u32 f60;
    u8 pad64[0xC0];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x6];
    u16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Part;

typedef struct {
    u8 pad0[0x5];
    u8 f05;
    u8 f06;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x1CC];
    Part *f234;
    u8 pad238[0x36];
    u8 f26E;
} Work;

extern void ovl35_801651c0(Work *, s32, s32);
extern void ovl35_80166270(Work *, s32, s32);
extern void ovl35_801663a4(Work *, s32, s32);
extern GState D_800c76b0;
extern void (*ovl35_D_80166830[])(Work *, s32, s32);

void ovl35_80165328(Work *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u32 id = arg0->f05;
    Part *base;
    Part *p;

    if (arg0->f06 == 0) {
        if (id == 9) {
            ovl35_80166270(arg0, 0, 4);
        }
        ovl35_80166270(arg0, 2, 1);
        if (arg0->f26E < 3 || id != 9) {
            if (id == 9 || id == 0x11 || id == 0x13) {
                for (i = 0; i < 13; i++) {
                    p = &arg0->f234[i];
                    p->f60 = 0x502040;
                }
                ovl35_80166270(arg0, 0, 13);
            }
            base = arg0->f234;
            p = &base[2];
            if (D_800c76b0.f21962 & 8) {
                u16 rot_y;
                base[2].f00 |= 0x44A;
                rot_y = arg0->f66;
                p->f134 = -0x1E;
                p->f132 = -0x14;
                p->f136 = 2;
                p->f13C = -5;
                p->f138 = 0;
                p->f60 = 0x101010;
                p->f124 = 0xC00;
                p->f126 = 0xC00;
                p->f128 = 0xC00;
                p->f130 = rot_y;
            }
            for (i = 14; i < 18; i++) {
                ovl35_801663a4(arg0, 1, i);
                ovl35_801663a4(arg0, 12, i);
            }
        }
        ovl35_801651c0(arg0, arg1, arg2);
        return;
    }
    ovl35_D_80166830[arg0->f06](arg0, arg1, arg2);
}
