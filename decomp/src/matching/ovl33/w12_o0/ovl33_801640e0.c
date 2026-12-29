#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5D];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    s8 f2B5;
} EnemyWork;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 pad[3];
} PosEntry; /* size 0xC */

extern u32 func_80033604(void);
extern void func_80077d18(s32, EnemyWork *);
extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
extern PosEntry ovl33_D_801671c8[];

void ovl33_801640e0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    Part *p;
    u8 r1;
    u8 r2;

    p = arg0->f234;
    switch (arg0->f06) {
        case 0:
            p = arg0->f234;
            arg0->f1E8 = 0;
            arg0->f06 = 1;
            p->f00 |= 1;
            arg0->f64 = ovl33_D_801671c8[arg0->f2B4].f0;
            arg0->f66 = ovl33_D_801671c8[arg0->f2B4].f2;
            arg0->f68 = ovl33_D_801671c8[arg0->f2B4].f4;
            arg0->f2B5 = 0;
            func_80077d18(0, arg0);
        case 1:
            func_80089d54(arg0, arg1, arg2, 0x40);
            p->f124 += 0x40;
            if (p->f124 > 0x800) {
                arg0->f06 = 2;
                arg0->f1E8 = (((u8)(arg0->f2B4 % 3) + 9) << 24) + 0x1F00;
            }
            break;
        case 2:
            func_80089d54(arg0, arg1, arg2, 0x80);
            p->f124 += 0x40;
            if (p->f124 > 0x1000) {
                p->f124 = 0x1000;
                arg0->f06 = 3;
                arg0->f1F4 = (func_80033604() & 0xF) + 30;
            }
            break;
        case 3:
            func_80089d54(arg0, arg1, arg2, 0x40);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                r1 = func_80033604();
                r2 = func_80033604();
                arg0->f1E8 = (((u8)(r1 % 3) + 9) << 24) + ((u8)(r2 % 90) << 16) + 0x3F00;
                arg0->f1F4 = (func_80033604() & 0xF) + 60;
            }
            break;
        case 4:
            arg0->f06 = 5;
            arg0->f1E8 = (((func_80033604() & 1) + 7) << 24) + 0x1F00;
        case 5:
            if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
                arg0->f06 = 3;
                arg0->f1E8 = (((u8)((u8)func_80033604() % 3) + 9) << 24) + 0x3F00;
                arg0->f1F4 = (func_80033604() & 0xF) + 30;
            }
            break;
    }
}
