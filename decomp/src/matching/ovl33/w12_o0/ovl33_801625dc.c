#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part;

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
} SubObj;

typedef struct {
    u8 pad0[0x19CB4];
    SubObj *f19CB4;
} GState;

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
} Work;

extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80033604(void);
extern s32 func_80040a14(s32);
extern s32 func_80040bb4(s32);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_801625dc(Work *arg0, s32 arg1, s32 arg2) {
    Part *p = arg0->f234;
    SubObj *sub;
    s32 dy, dz;

    switch (*((u8 *)&arg0->f04 + 2)) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0x09000000;
        *((u8 *)&arg0->f04 + 2) = 1;
        arg0->f25C &= ~2;
        p->f00 |= 1;
        sub = D_800c76b0.f19CB4;
        dy = sub->f50 - arg0->f2C;
        dz = sub->f54 - arg0->f30;
        arg0->f68 = func_80040a14((func_80040bb4((dy * dy) + (dz * dz)) << 12) / (sub->f4C - arg0->f28));
        sub = D_800c76b0.f19CB4;
        arg0->f64 = func_80032d14(
            *((s16 *)&arg0->f2C + 1),
            (s16)(-*((s16 *)&arg0->f30 + 1)),
            *((s16 *)&sub->f50 + 1),
            (s16)(-*((s16 *)&sub->f54 + 1))
        );
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        p->f124 += 0x100;
        if (p->f124 > 0x800) {
            *((u8 *)&arg0->f04 + 2) = 2;
            arg0->f1E8 = 0xF00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x100);
        p->f124 += 0x100;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
            *((u8 *)&arg0->f04 + 2) = 3;
            arg0->f1F4 = (func_80033604() & 0xF) + 0xA;
        }
        break;
    case 3:
        if (--arg0->f1F4 == -1) {
            *((u8 *)&arg0->f04 + 2) = 4;
            arg0->f1E8 = 0xF00;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x7D);
        p->f124 -= 0x200;
        if (p->f124 < 0) {
            p->f124 = 0;
            arg0->f04 = 0x01000000;
        }
        break;
    }
}
