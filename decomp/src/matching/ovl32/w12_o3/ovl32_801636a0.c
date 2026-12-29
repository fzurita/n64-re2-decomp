#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0xC];
    s16 f0C;
} SubObj;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0xE8];
    SubObj *f120;
    u8 pad124[0x54];
} Part;

typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 pad07[0x5F];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    s8 f2B4;
    s8 f2B5;
} Work;

typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x1F2];
    s16 f19C76;
    u8 pad19C78[0x2C];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState;

extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1134;

void ovl32_801636a0(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        D_800c76b0.f19CD0 = arg0;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1134 = 0x06000000;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f26F |= 0x80;
        arg0->f00 |= 0x1000;
        D_800c76b0.f19A80 |= 0x1002;
        D_800c76b0.f19C76 = arg0->f66 + 0x800;
        func_80077d18(6, arg0);
    case 1:
        if (arg0->f1E8.b.b1 == 0xA) {
            func_80077d18(7, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f1E8.b.b1 < 0x1E) {
            Part *p = arg0->f234;
            u32 r;
            sp10.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vy = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            r = func_80033604();
            func_80037780(((r & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x17D0), arg0->f66, &p[4].f38, &sp10);
        }
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8.w = 0x02000700;
        arg0->f06 = 3;
        func_80077d18(0xA, arg0);
        arg0->f1F6 = 0x96;
    case 3:
        {
            Part *p;
            func_80089d54(arg0, arg1, arg2, 0x200);
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
            }
            p = &arg0->f234[2];
            if (arg0->f1F6 == 0 && p->f120->f0C < 0x1770) {
                arg0->f2B4 = 0;
                arg0->f2B5 = 0;
            }
        }
        break;
    }
}
