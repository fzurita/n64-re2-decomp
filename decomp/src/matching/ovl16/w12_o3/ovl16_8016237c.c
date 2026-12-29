#include "common.h"

typedef struct {
    u8 pad0[0x4];
    struct {
        s16 f00;
        s16 f02;
    } arr[11];
} SubObj;

typedef struct {
    s32 f00;
    u8 pad04[0x11C];
    SubObj *f120;
    u8 pad124[0x54];
} Part;

typedef struct {
    u8 pad0[0x234];
    Part *f234;
    u8 pad238[0x7E];
    u8 f2B6;
    u8 pad2B7[0x25];
    u8 f2DC;
} Work;

extern void func_80066288(Work *, Part *);
extern s32 ovl16_D_80167540;

s32 ovl16_8016237c(Work *arg0) {
    Part *p = &arg0->f234[22];

    switch (arg0->f2B6) {
    case 0:
        break;
    case 1:
        arg0->f2DC = 0;
        arg0->f2B6++;
    case 2:
        if (++arg0->f2DC == 0x11) {
            arg0->f2B6++;
        }
        break;
    case 3:
        p->f00 = 1;
        p->f120->arr[2].f00 += 0x800;
        func_80066288(arg0, p);
        if (p->f120->arr[2].f00 >= 0x1000) {
            arg0->f2B6++;
        }
        break;
    case 4:
        p->f120->arr[3].f00 += 0x400;
        func_80066288(arg0, p);
        if (p->f120->arr[3].f00 >= 0x1000) {
            arg0->f2DC = 4;
            arg0->f2B6++;
        }
        break;
    case 5:
        ((SubObj *)((u32)(arg0->f2DC * 4) + (u32)(p->f120)))->arr[0].f00 += 0x1000;
        func_80066288(arg0, p);
        if (((SubObj *)((u32)(arg0->f2DC * 4) + (u32)(p->f120)))->arr[0].f00 >= 0x1000) {
            if (++arg0->f2DC == 0xB) {
                arg0->f2B6++;
                p->f120->arr[2].f00 = 0;
                p->f120->arr[3].f00 = 0;
                p->f120->arr[4].f00 = 0;
                p->f120->arr[5].f00 = 0;
                p->f120->arr[6].f00 = 0;
                p->f120->arr[7].f00 = 0;
                p->f120->arr[8].f00 = 0;
                p->f120->arr[9].f00 = 0;
            }
        }
        break;
    case 6:
        p->f120->arr[10].f00 -= 0x1000;
        func_80066288(arg0, p);
        if (p->f120->arr[10].f00 <= 0) {
            arg0->f2B6 = 0;
            ovl16_D_80167540 = 0;
            p->f00 = 0;
        }
        break;
    }
    return 0;
}
