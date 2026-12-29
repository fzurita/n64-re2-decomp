#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 m[8];
} MATRIX;

typedef struct {
    u8 pad00[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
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
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part *f234;
    u8 pad238[0x7E];
    u8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
    u8 pad2[0x19CA4 - 0x19AB4];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad3[0x19CB4 - 0x19CAC];
    u8 *f19CB4;
    u8 pad4[0x19CD0 - 0x19CB8];
    Work *f19CD0;
    u8 pad5[0x19CEF - 0x19CD4];
    u8 f19CEF;
} S_c76b0;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl29_80166c64(Work *);
extern void ovl29_80169528(Work *, MATRIX *);

extern S_c76b0 D_800c76b0;
extern u32 D_800e1134;
extern s32 D_800e1158;

void ovl29_80164618(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mtx;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = (((func_80033604() & 1) + 0xC) << 24) + 0xF00;
        arg0->st.b.f06 = 1;
        arg0->f206 = 0;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100)) {
            arg0->st.w = 0x01010000;
            arg0->f2B6 = 0x14;
            arg0->f2B8 &= ~0x80;
        }
        func_80032b5c(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            MATRIX *pm;
            arg0->f2B8 |= 0x80;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
            hit = 0;
            v1.vx = 0;
            v1.vy = 0;
            v1.vz = 0;
            v2.vx = 0;
            v2.vy = 0x1F4;
            v2.vz = 0;
            pm = &arg0->f234[6].mtx;
            if (func_8003307c(pm, &D_800e1158, 0x320, &v1)) {
                hit = 1;
            } else if (func_8003307c(pm, &D_800e1158, 0x320, &v2)) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.f19CEF == 0) {
                func_80059e00(5, 0);
                if (func_80059e00(5, 0) == 2) {
                    D_800e1134 = 0x03000000;
                } else {
                    D_800e1134 = 0x02000000;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                D_800c76b0.f19CA4 = arg0->f224;
                D_800c76b0.f19CA8 = arg0->f228;
                arg0->f206 = 2;
                func_80077d18(6, arg0);
                ovl29_80166c64(arg0);
                func_80052bd0(6, 0);
                func_80052c6c(8, 0x96, 4);
            }
        }
        if (arg0->f206 != 0) {
            MATRIX *pm;
            u8 *p;
            arg0->f206--;
            ovl29_80169528(arg0, &mtx);
            v1.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
            v1.vy = 0x274 - (func_80033604() & 0xFF);
            v1.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            pm = &arg0->f234[6].mtx;
            *pm = mtx;
            func_80037780(((func_80033604() & 0xFF) << 2) + 0xC18, arg0->f66, pm, &v1);
            p = D_800c76b0.f19CB4;
            v1.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
            v1.vy = 0;
            v1.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780(((func_80033604() & 0xFF) << 2) | 0x1000, 0, p + 0x38, &v1);
        }
        break;
    }
}
