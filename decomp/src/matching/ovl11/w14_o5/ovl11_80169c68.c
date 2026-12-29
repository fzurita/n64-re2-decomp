#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s8 f134;
    s8 f135;
    s16 f136;
    u8 pad138[0x40];
} Part11;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    u8 pad130[4];
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6C];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x12];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x11];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work11;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GameState;

extern u32 func_80033604(void);
extern void func_80033680(Work11 *, s32, s32);
extern void func_80035b84(Work11 *);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, Work11 *);
extern u32 func_80089d54(Work11 *, s32, s32, s32);
extern void ovl11_80167910(Work11 *);
extern void ovl11_80167abc(Work11 *);
extern void ovl11_80167ba4(Work11 *);
extern void ovl11_80167c88(Work11 *);
extern GameState D_800c76b0;

void ovl11_80169c68(Work11 *arg0, s32 arg1, s32 arg2) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    Part11 *p;

    switch (arg0->f06) {
    case 0:
        arg0->f206 = func_80033604() & 1;
        if (arg0->f2B6 & 0x2000) {
            arg0->f206 = 0;
        }
        arg0->f2B6 &= ~4;
        if (arg0->f206 != 0) {
            arg0->f2B6 |= 4;
        }
        {
            s32 side = arg0->f206;
            u32 t = tbl[side];
            arg0->f25C |= 1;
            arg0->f06 = 1;
            arg0->f26F |= 0x80;
            arg0->f1E8.w = (t << 24) + (side * 0xA0000) + 0xF00;
        }
        if ((u8)(arg0->f26E % 3) != 0) {
            p = &arg0->f234[8];
            vec.vx = p->f1E;
            vec.vy = p->f22 + 300;
            vec.vz = p->f26;
            p = arg0->f234;
            func_80037780(0x1FA0, arg0->f66, &p->f38, &vec);
        } else {
            p = &arg0->f234[1];
            vec.vx = 0;
            vec.vy = 800;
            vec.vz = 0;
            func_80037780(0x17D0, arg0->f66, &p->f38, &vec);
        }
        func_80077d18((func_80033604() & 1) ? 0xD : 0xB, arg0);
        func_80035b84(arg0);
        if (arg0->f05 == 10 && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
        }
        arg0->f207 = 0;
        if (arg0->f05 == 11) {
            ovl11_80167abc(arg0);
            if (func_80033604() & 1) {
                Part11 *base = arg0->f234;
                p = &base[8];
                base[8].f00 |= 0x10;
                p->f136 = -0x7FE2;
                p->f130 = 0;
                p->f132 = 0;
                p->f134 = 10;
                p->f135 = 10;
                p->f60 = 0x304040;
                func_80037780(0x040F0FA0, arg0->f66, &base[8].f38, NULL);
                arg0->f207 = 1;
            }
        }
        if ((arg0->f05 == 9 || arg0->f05 == 17) && !(arg0->f1AA & 0x80)) {
            ovl11_80167ba4(arg0);
        }
        if (arg0->f05 == 14) {
            ovl11_80167c88(arg0);
        }
        if (arg0->f05 == 16 && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
        }
        arg0->f1E0 = 11;
    case 1:
        if ((u8)(arg0->f26E % 3) != 0) {
            if (arg0->f1E8.b.b1 >= arg0->f206 * 10 + 4 && arg0->f1E8.b.b1 <= arg0->f206 * 10 + 16) {
                if (arg0->f1E8.b.b1 & 1) {
                    p = &arg0->f234[8];
                    vec.vx = p->f1E;
                    vec.vy = p->f22 + 500;
                    vec.vz = p->f26;
                    p = arg0->f234;
                    func_80037780(((func_80033604() & 0xFF) << 3) + 0xFD0,
                                  (func_80033604() & 0xFF) << 4,
                                  &p->f38, &vec);
                }
            }
        }
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b2 == 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 2:
        *(u32 *)&arg0->f04 = 0x07000000;
        if (!(func_80033604() & 3) && !(arg0->f2B6 & 4) && arg0->f1A8 == 0 && arg0->f207 == 0 &&
            !(D_800c76b0.f19A5C & 0x10000000)) {
            arg0->f136 = 200;
            arg0->f138 = 200;
            arg0->f12C = 200;
            arg0->f12E = 200;
            arg0->f134 = -350;
            arg0->f13A = 350;
            arg0->f1F2 = 1;
            arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
            arg0->f1AA = 0x2001;
            if (!(func_80033604() & 7)) {
                *(u32 *)&arg0->f04 = 0x01000000;
            } else {
                *(u32 *)&arg0->f04 = 0x01020000;
            }
            arg0->f26F &= 0x7F;
        }
        break;
    }
}
