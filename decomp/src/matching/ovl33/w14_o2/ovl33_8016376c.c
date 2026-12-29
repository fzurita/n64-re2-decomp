#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0x8];
    u8 f2BE;
} Work;

extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);

typedef struct {
    u8 b[4];
} Arr4;

extern Arr4 ovl33_D_80166f84;

void ovl33_8016376c(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Arr4 tbl = ovl33_D_80166f84;
    Part *p = arg0->f234;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = tbl.b[arg0->f2B4] << 24;
        p->f00 |= 1;
        if (arg0->f2B4 == 1) {
            p->f00 |= 0x4000;
            arg0->f2B5 = 2;
        }
        arg0->f64 = 0;
        arg0->f66 = 0;
        arg0->f68 = 0;
        p->f124 = 0;
        break;
    case 1:
        arg0->st.b.f06 = 2;
        arg0->f2B5 = 1;
        func_80077d18(0, arg0);
    case 2:
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        p->f124 += 0x100;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
        }
        break;
    case 3:
        arg0->f1E8 = 0x700;
        arg0->f1F4 = 0;
        arg0->st.b.f06 = 4;
        func_80077d18(2, arg0);
        arg0->f2BE = 7;
    case 4:
        if (arg0->f1F4 < 5) {
            arg0->f28 -= arg0->f1F4 * 10;
        }
        if ((u16)(arg0->f1F4 - 6) < 0x1DU) {
            arg0->f28 += 10;
        }
        if (arg0->f1F4 == 0x24) {
            arg0->st.b.f06 = 5;
        }
        arg0->f1F4++;
        break;
    case 5:
        arg0->f1F4 = 0;
        break;
    case 6:
        if (arg0->f1F4 < 20) {
            arg0->f28 -= arg0->f1F4;
        }
        if ((u16)(arg0->f1F4 - 16) < 0xA4U) {
            arg0->f28 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f2C += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f30 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
        }
        if (arg0->f1F4 > 160) {
            arg0->f28 += 5;
        }
        if (arg0->f1F4 == 180) {
            arg0->st.b.f06 = 7;
        }
        arg0->f1F4++;
        break;
    case 7:
        break;
    case 8:
        func_80089d54(arg0, arg1, arg2, 0x200);
        p->f124 -= 0x40;
        if (arg0->f2B4 >= 2) {
            arg0->f66 += 0x10;
        } else {
            arg0->f66 -= 0x10;
        }
        if (p->f124 < 0x800) {
            p->f124 = 0;
            arg0->st.b.f06 = 9;
            func_80077d18(0, arg0);
        }
        break;
    case 9:
        break;
    }
}
