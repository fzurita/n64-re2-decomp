#include "common.h"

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
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x1D];
    u8 f2D5;
} Work;

extern u32 func_80033604(void);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

void ovl11_801650a0(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = 0x17000000;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000000;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->st.b.f06 = 1;
        arg0->f26F |= 0x80;
        arg0->f25C |= 1;
    case 1:
        if (!(arg0->f1AA & 0x4000)) {
            arg0->st.b.f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x08000F00;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x09000F00;
        }
        arg0->st.b.f06 = 3;
        if (arg0->f2D5 == 0) {
            func_80077d18((func_80033604() & 1) ? 0xC : ((func_80033604() & 1) ? 0xB : 0xA), arg0);
            arg0->f2D5 = 0x96;
        }
    case 3:
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->st.w = 0x01010000;
        arg0->f26F &= 0x7F;
        arg0->f00 |= 0x0C000000;
        arg0->f25C &= 0xFE;
        break;
    }
}
