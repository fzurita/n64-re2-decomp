/* Merged Pure-C TU: ovl19/ovl19_mod_02 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 pad[5]; u8 unk5; } Work19;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0x2C];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0xC];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xA];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
} Work;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad1[0x19CEF - 0x19AB4];
    u8 f_19CEF;
} GlobalC76B0;
typedef struct {
    u8 raw[8];
} Table8;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    MATRIX f38;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad00[4];
    s8 f04;
    s8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x10];
    u16 f270;
    s16 f272;
    u8 pad274[0x40];
    s16 f2B4;
} Work_u8;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x28C];
        Work_u8 *f1D40;
    } s18000;
} GameState_u8;

extern s32 ovl19_D_801654c0;
extern s32 ovl19_D_801654e0;
extern Table8 ovl19_D_80165390;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_800334c8(Work_u8 *, s32, s32, s32);

void ovl19_801621c4(Work19 *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work19 *)) (&ovl19_D_801654c0)[arg0->unk5])(arg0);
    ((s32 (*)(Work19 *, s32, s32)) (&ovl19_D_801654e0)[arg0->unk5])(arg0, arg1, arg2);
}

void ovl19_80162240(void) {

}

void ovl19_80162248(void) {

}

void ovl19_80162250(void *arg0) {
    extern s32 func_80032e74();
    extern S_c76b0 D_800c76b0;

    u32 temp_s0 = (*(u32 *)((u8 *)arg0 + 0x28C));
    s16 r = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80);
    if ((temp_s0 < 0xBB8U) && (r == 0)) {
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
    }
}

void ovl19_801622b8(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(Work *, s32, s32, s32);
    extern s32 func_80032e74(Work *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, s32);
    extern void func_80089d54(Work *, s32, s32, s32);
    extern GameState D_800c76b0;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s16 dir;

    if (arg0->f28C < 0x190U && (D_800c76b0.s18000.f1A7A & 6)) {
        *(s32 *)&arg0->f04 = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        func_80037780(0x81FA0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        arg0->f1E8 = ((func_80033604() & 7) << 0x10) + 0x09000000;
        arg0->f1F4 = 0;
        func_80052bd0(1, 0);
        func_80052c6c(5, 0x50, 0);
        return;
    }

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0xF00;
        arg0->f06 = 1;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
    case 1:
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0x1E) {
            arg0->f1E0 = 0x1E;
        }
        if (arg0->f1E0 >= 0x79) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = (func_80033604() & 0xF) + 0xA;
            arg0->f207 = (u8)arg0->f206 >> 1;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 3;
        } else {
            arg0->f1E0 -= 0x14;
        }
        dir = func_80032e74(arg0, arg0->f260, arg0->f262, 0x10);
        if (!(func_80033604() & 3)) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, (s16)((func_80033604() & 1) * -0x20));
        }
        if (dir > 0) {
            arg0->f1F6 += 4;
            if (arg0->f1F6 < -0x40) {
                arg0->f1F6 += 8;
            }
            if (arg0->f1F6 < -0x80) {
                arg0->f1F6 += 0x10;
            }
            if (arg0->f1F6 < -0x100) {
                arg0->f1F6 += 0x10;
            }
        }
        if (dir < 0) {
            arg0->f1F6 -= 4;
            if (arg0->f1F6 >= -0x3F) {
                arg0->f1F6 -= 8;
            }
            if (arg0->f1F6 >= 0x81) {
                arg0->f1F6 -= 0x10;
            }
            if (arg0->f1F6 >= 0x101) {
                arg0->f1F6 -= 0x10;
            }
        }
        arg0->f66 += arg0->f1F6;
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        func_8004276c(&mat, &sv1, &sv2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            if (func_80033604() & 1) {
                *(s32 *)&arg0->f04 = 0x01050000;
                if (func_80033604() & 1) {
                    *(s32 *)&arg0->f04 = 0x01070000;
                }
            }
            arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
        }
        break;
    }
}

void ovl19_801626f4(void) {

}

void ovl19_801626fc(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8();
    extern void func_80032dbc();
    extern s32 func_80033604();
    extern void func_80089d54();
    extern GlobalC76B0 D_800c76b0;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E2) = -0xB4;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xC8;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x12C;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x28);
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032bd8(arg0, 0, 0);
        *(s16 *)((u8 *)arg0 + 0x1E2) += *(s16 *)((u8 *)arg0 + 0x1F4) * 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E2) > 0 && *(s16 *)((u8 *)arg0 + 0x1F6) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 1;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
        if (*(s16 *)((u8 *)arg0 + 0x25E) < *(s32 *)((u8 *)arg0 + 0x2C)) {
            *(s32 *)((u8 *)arg0 + 0x2C) = *(s16 *)((u8 *)arg0 + 0x25E);
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s16 *)((u8 *)arg0 + 0x1E0) -= 0x96;
            if (func_80033604() & 1) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01070000;
            }
        }
        if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x2BCU && D_800c76b0.f_19CEF == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        }
        break;
    }
}

void ovl19_801628a0(void) {

}

void ovl19_801628a8(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u8 *, s32, s32);
    extern void func_80032dbc(Work_u8 *, s32, s32, s32);
    extern void func_80032e74(Work_u8 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, s32);
    extern s32 func_80089d54(Work_u8 *, s32, s32, s32);
    extern GameState_u8 D_800c76b0;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    Table8 tbl;
    MATRIX mat;
    s32 i;
    Part *p;

    tbl = ovl19_D_80165390;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x04000700;
        arg0->f06 = 1;
        arg0->f1F4 = 5;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f270 & 1) {
            D_800c76b0.s18000.f1D40->f04 = 8;
            D_800c76b0.s18000.f1D40->f05 = 0;
            D_800c76b0.s18000.f1D40->f06 = 0;
            arg0->f06 = 2;
            arg0->f234[5].f00 &= ~0x4000;
            arg0->f234[6].f00 &= ~0x4000;
            arg0->f234[7].f00 &= ~0x4000;
            arg0->f234[8].f00 &= ~0x4000;
            arg0->f234[9].f00 &= ~0x4000;
        }
        break;
    case 2:
        if (--arg0->f1F4 == -1) {
            u8 b = tbl.raw[func_80033604() & 7];
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b0 = b;
            arg0->f1F4 = (func_80033604() & 7) | 8;
            func_80037780(0x107D0, arg0->f66, &arg0->f234[4].f38, 0);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        sv0.vx = 0;
        sv0.vy = -0x190;
        sv0.vz = -0xC8;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 3:
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        arg0->f234[9].f00 |= 0x4000;
        arg0->f06 = 4;
        arg0->f1E8.w = 0;
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        p = arg0->f234;
        arg0->f06 = 6;
        arg0->f1E8.w = 0x06000700;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        for (i = 10; i != 0; i--) {
            p->f00 &= ~0x4000;
            p++;
        }
        p = arg0->f234; func_80037780(0x20FA0, arg0->f66, &p->f38, 0);
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x0E000700;
            arg0->f06 = 8;
        }
        arg0->f1F4 += arg0->f1E0;
        arg0->f1F6 += arg0->f1E2;
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 7:
        func_80089d54(arg0, arg1, arg2, 0x200);
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        func_8004276c(&D_800c76b0.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + D_800c76b0.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + D_800c76b0.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + D_800c76b0.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = D_800c76b0.s18000.f1D40->f66;
        break;
    case 8:
        arg0->f1E2 = 0x64;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 9;
        arg0->f1E8.w = 0x03000700;
        p = arg0->f234;
        func_80037780(0x10FA0, arg0->f66, &p->f38, 0);
        func_80037780(0x1388, arg0->f66, &p->f38, 0);
    case 9:
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += arg0->f1F4 * 0xF;
        arg0->f1F4++;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f06 = 0xA;
        }
        break;
    case 10:
        arg0->f1E8.w = 0xF00;
        arg0->f06 = 0xB;
        arg0->f1E0 = 0x50;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
    case 11:
        func_80032dbc(arg0, (s16)arg0->f270, arg0->f272, 0x10);
        if (arg0->f1E0 < 0x3C) {
            arg0->f1E0 = 0x3C;
        }
        if (arg0->f1E0 >= 0x97) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = 0xA;
            arg0->f207 = 5;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 4;
        } else {
            arg0->f1E0 -= 0x28;
        }
        func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        func_8004276c(&mat, &sv1, &sv2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        break;
    }
}

void ovl19_80162f0c(void) {

}
