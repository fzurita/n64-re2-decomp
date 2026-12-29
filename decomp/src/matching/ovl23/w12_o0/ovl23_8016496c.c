#include "common.h"

typedef struct {
    u8 pad0[0x26C];
    u16 f26C;
    s8 f26E;
    u8 pad26F[0x49];
    u16 f2B8;
    u8 pad2BA;
    s8 f2BB;
    u8 pad2BC[8];
    s8 f2C4;
    u8 pad2C5[0xB];
    s16 f2D0;
} Work;

extern s32 ovl23_80162870(s32, void *, void *);
extern void ovl23_80162a18(Work *, s32, s32, s32, s32, s32);
extern void ovl23_80162bc4(Work *);
extern void ovl23_80162dd0(Work *);
extern s32 ovl23_D_80166690;
extern s32 ovl23_D_80166694;
extern s32 ovl23_D_80166698;
extern s32 ovl23_D_8016669c;

void ovl23_8016496c(Work *arg0) {
    u32 mode = 0;

    arg0->f2D0 = 0;
    arg0->f2C4 = 0;
    switch (arg0->f2BB) {
    case 2:
    case 3:
    case 4:
        ovl23_80162a18(arg0, 1, 0, 6, 0x2000, 3);
        mode = 1;
        break;
    case 7:
        ovl23_80162a18(arg0, 4, 0, 6, 0x2400, 3);
        ovl23_80162a18(arg0, 2, 0, 6, 0x2300, 2);
        mode = 2;
        break;
    case 8:
        ovl23_80162a18(arg0, 4, 0, 6, 0x2600, 3);
        ovl23_80162a18(arg0, 4, 0, 6, 0x2500, 2);
        mode = 2;
        break;
    case 9:
        ovl23_80162a18(arg0, 3, 4, 6, 0x1100, 7);
        mode = 2;
        break;
    case 10:
        ovl23_80162a18(arg0, 5, 4, 6, 0x1100, 7);
        mode = 1;
    case 16:
        arg0->f26E = 0;
        break;
    case 11:
        ovl23_80162a18(arg0, 3, 4, 9, 0x1100, 7);
        mode = 2;
        break;
    case 12:
        mode = 1;
        break;
    case 5:
    case 6:
    case 13:
        ovl23_80162a18(arg0, 1, 0, 6, 0x2000, 3);
        break;
    case 14:
        ovl23_80162dd0(arg0);
        mode = 2;
        break;
    case 15:
        ovl23_80162bc4(arg0);
        mode = 1;
        break;
    case 18:
        ovl23_80162bc4(arg0);
        break;
    case 1:
    case 17:
    case 19:
        break;
    }

    if (arg0->f2B8 & 1) {
        arg0->f26E = 0;
        return;
    }
    switch (mode) {
    case 0:
        if (ovl23_80162870(4, &ovl23_D_80166690, &ovl23_D_80166694) == 0) {
            arg0->f26E = 0;
            return;
        }
        if (arg0->f26C & 0x20) {
            arg0->f26E = 2;
        } else {
            arg0->f26E = 1;
        }
        break;
    case 1:
        arg0->f26E = 0;
        break;
    case 2:
        if (ovl23_80162870(3, &ovl23_D_80166698, &ovl23_D_8016669c) == 0) {
            arg0->f26E = 0;
            return;
        }
        if (arg0->f26C & 0x20) {
            arg0->f26E = mode;
        } else {
            arg0->f26E = 1;
        }
        break;
    default:
        arg0->f26E = 0;
        break;
    }
}
