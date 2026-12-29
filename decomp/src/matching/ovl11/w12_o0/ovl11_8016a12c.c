#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u32 f00;
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x48];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work;

extern s32 func_80033604(void);
extern void func_80035b84(Work *);
extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl11_80167910(Work *);
extern void ovl11_80167abc(Work *);
extern void ovl11_80167ba4(Work *);
extern void ovl11_80167c88(Work *);

void ovl11_8016a12c(Work *arg0, s32 arg1, s32 arg2) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR sp18;

    switch (arg0->f04.b.b2) {
    case 0:
        {
            u8 *p234;
            arg0->f1E8 = 0x07000F00;
            arg0->f04.b.b2 = 1;
            arg0->f2B6 &= ~4;
            p234 = arg0->f234;
            arg0->f25C |= 1;
            arg0->f26F |= 0x80;
            sp18.vx = 0;
            sp18.vy = 0x12C;
            sp18.vz = 0;
            func_80037780(0x1FA0, arg0->f66, p234 + 0x38, &sp18);
        }
        func_80077d18((func_80033604() & 1) ? 0xD : 0xB, arg0);
        func_80035b84(arg0);
        if (arg0->f04.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
        }
        if (arg0->f04.b.b1 == 0xB && !(arg0->f2B6 & 0x1000)) {
            ovl11_80167abc(arg0);
        }
        if ((arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 0x11) && !(arg0->f1AA & 0x80)) {
            ovl11_80167ba4(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            ovl11_80167c88(arg0);
        }
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->f04.w = 0x07000000;
        break;
    }
}
