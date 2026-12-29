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
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x40];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x3C];
    u16 f270;
    u16 f272;
    u8 pad274[0x40];
    u8 f2B4;
} Work;

extern u32 func_80033604(void);
extern s16 func_80032f64(void *, s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);

void ovl11_80165a48(Work *arg0) {
    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    arg0->f272 |= 0x4000;
    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = (arg0->f2B4 << 24) + ((func_80033604() & 3) << 16) + 0xF00;
        arg0->st.b.f06 = 1;
        arg0->f206 = 0;
        if (arg0->f270 & 0x4000) {
            arg0->f206 = (func_80033604() & 1) + 1;
        }
    case 1:
        func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x100);
        r = func_80032f64(arg0, arg0->f270 & 0xFFF, 0x20);
        arg0->f66 += r;
        if (r == 0) {
            arg0->st.b.f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8 = ((tbl[arg0->f206] + (func_80033604() & 1)) << 24) + ((func_80033604() & 7) << 16) + 0xF00;
        arg0->st.b.f06 = 3;
        arg0->f1F4 = (func_80033604() & 0x7F) + 0x3C;
    case 3:
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x100)) {
            arg0->f1E8 = ((tbl[arg0->f206] + (func_80033604() & 1)) << 24) + ((func_80033604() & 7) << 16) + 0xF00;
        }
        arg0->f272 &= 0x7FFF;
        if (*arg0->f214 & 0x10000) {
            arg0->f272 |= 0x8000;
        }
        if (--arg0->f1F4 == -1) {
            arg0->st.b.f06 = 4;
        }
        break;
    case 4:
        arg0->st.w = 0x01010000;
        break;
    }
}
