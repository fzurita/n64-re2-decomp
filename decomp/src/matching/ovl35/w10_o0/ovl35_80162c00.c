#include "common.h"

typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} U32Parts;

typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x24];
    /* 0x02C */ s32 f2C;
    /* 0x030 */ u8 pad30[0x36];
    /* 0x066 */ s16 f66;
    /* 0x068 */ u8 pad68[0x178];
    /* 0x1E0 */ s16 f1E0;
    /* 0x1E2 */ s16 f1E2;
    /* 0x1E4 */ u8 pad1E4[0x4];
    /* 0x1E8 */ u32 f1E8;
    /* 0x1EC */ u8 pad1EC[0x8];
    /* 0x1F4 */ s16 f1F4;
    /* 0x1F6 */ u8 pad1F6[0x10];
    /* 0x206 */ s8 f206;
    /* 0x207 */ u8 pad207[0x57];
    /* 0x25E */ s16 f25E;
    /* 0x260 */ u8 pad260[0xF];
    /* 0x26F */ u8 f26F;
    /* 0x270 */ u8 pad270[0x4C];
    /* 0x2BC */ u8 f2BC;
    /* 0x2BD */ u8 f2BD;
    /* 0x2BE */ u8 pad2BE[0xA];
    /* 0x2C8 */ u8 f2C8;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;

extern GState D_800c76b0;

extern void func_80032bd8(Work *, s32, s32);
extern s32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);

void ovl35_80162c00(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.f3) {
    case 0:
        arg0->f1E0 = -0x64;
        arg0->f1E2 = 0x28;
        arg0->f04.b.f3 = 1;
        arg0->f26F &= 0x7F;
        arg0->f1F4 = arg0->f66;
        arg0->f206 = (func_80033604() & 1) ? 0x80 : -0x80;
        arg0->f1E8 = 0x04000F00;
    case 1:
        if (arg0->f1E2 < 0x1F4) {
            arg0->f1E2 += 0x28;
        }
        arg0->f66 += (s8)arg0->f206;
        func_80032bd8(arg0, arg0->f1F4 - arg0->f66, 0);
        if (arg0->f1E2 >= 0) {
            if (arg0->f2C + 0x30F >= arg0->f25E) {
                arg0->f2C = arg0->f25E;
                arg0->f2BC = 0;
                arg0->f00 &= ~2;
                func_80077d18(7, arg0);
                D_800c76b0.f19A78 &= ~0x20;
                if (arg0->f2BD & 1) {
                    arg0->f04.b.f1 = 1;
                    arg0->f2C8 = 0x78;
                    arg0->f04.h.h1 = 0;
                    arg0->f1E8 = 0x04000000;
                } else {
                    arg0->f04.b.f3 = 2;
                    arg0->f1F4 = 0x1E;
                    arg0->f1E8 = 0;
                }
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.f1 = 1;
            arg0->f04.h.h1 = 0;
            arg0->f2C8 = 0x3C;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    }
}
