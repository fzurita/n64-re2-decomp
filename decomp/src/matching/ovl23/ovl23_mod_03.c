/* Merged Pure-C TU: ovl23/ovl23_mod_03 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
    u8 pad08[0x1E0];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    u8 f2C6;
    u8 pad2C7;
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[0x4];
    s16 f2D0;
} Work;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x19A60 - 0x19A40];
    u32 f19A60;
    u8 pad2[0x19AA8 - 0x19A64];
    s32 f19AA8;
    s32 pad3;
    s32 f19AB0;
    u8 pad4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
    u8 pad5[0x19C72 - 0x19BB8];
    s16 f19C72;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    s8 f1EA;
    u8 pad1EB[9];
    s16 f1F4;
    u8 pad1F6[0xC2];
    u16 f2B8;
    u8 pad2BA[0xE];
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[4];
    s16 f2D0;
} Work_u2;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
} GState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0xB0];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x2E];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    EnemyWork *f250;
    u8 pad254[0x64];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
};
typedef struct {
    u8 pad0[0x18538];
    u8 unk18538;
    u8 pad1[0x1571];
    s16 unk19AAA;
    u8 pad2[6];
    s16 unk19AB2;
} S_800c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u8;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x24];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u8;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    s16 f1F6;
} Work_u8;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x60];
    s8 f2D2;
} Work_u10;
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
} Work_u11;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u14;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x264];
        u32 f0264;
        u8 pad268[0x17F4];
        s32 f1A5C;
        s32 f1A60;
        u8 pad1A64[0x1C];
        s32 f1A80;
        u8 pad1A84[0x24];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
    u8 pad_gap[0x8000 - 0x1CB8];
    struct {
        u8 pad0[0x15FC];
        s16 f15FC;
    } s20000;
} GameState;
typedef struct {
    u8 pad[0xE];
    u8 f0E;
    u8 f0F;
} StructE9174;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u19;
typedef struct {
    u8 pad00[0x38];
    u8 f38;
} Parts;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5F];
    s16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x3C];
    Parts *f234;
} Work_u19;
typedef struct Work_u20 Work_u20;
struct Work_u20 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u20 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
};
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1D9];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Ovl23Arg;

extern s32 ovl23_D_80166660;
extern s32 ovl23_D_80166664;
extern s32 ovl23_D_80166668;
extern s32 ovl23_D_8016666c;
extern s32 ovl23_D_80166670;
extern s32 ovl23_D_80166674;
extern SVec ovl23_D_8016600c;
extern Vec32 ovl23_D_80166680;
extern SVECTOR_u8 ovl23_D_80166014;
extern s32 ovl23_D_80166690;
extern s32 ovl23_D_80166694;
extern s32 ovl23_D_80166698;
extern s32 ovl23_D_8016669c;
extern s32 ovl23_D_8016662c;
extern s32 ovl23_D_80166608;
extern s32 ovl23_D_80166638;
extern s32 D_800e1158;
extern s32 D_800e9028;
extern s32 D_800e90f8;
extern StructE9174 D_800e9174;
extern s16 ovl23_D_801666a0;
extern s16 ovl23_D_801666a2;
extern u16 ovl23_D_801666a4;
extern s16 ovl23_D_801666a6;
extern s32 ovl23_D_8016663c;

extern void ovl23_80162694(s32);
extern s32 func_80032e74(Work_u2 *, s32, s32, s32);
extern void func_800334c8(Work_u2 *, s32, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern s32 func_80040bb4(s32);
extern void func_80052c6c(s32, s32, s32);
extern void ovl23_801625b0(void *, s32);
extern void ovl23_80163068(void *, s32, s32, s32, s32);
extern s32 func_80032d14();
extern s32 func_80032ef4();
extern s32 ovl23_80162870(s32, void *, void *);
extern void ovl23_80162a18(Work_u11 *, s32, s32, s32, s32, s32);
extern void ovl23_80162bc4(Work_u11 *);
extern void ovl23_80162dd0(Work_u11 *);
extern s32 func_80004a6c();
extern s32 func_80035b84();
extern s32 func_800385a4();
extern s32 func_80038e98();
extern s32 func_80038f40();
extern s32 func_80083c14();
extern s32 ovl23_80161cf0();
extern s32 ovl23_80161e28();
extern void ovl23_80162140(void *);
extern s32 ovl23_801621e8();
extern s32 ovl23_80162f84();
extern s32 ovl23_801630b0();
extern s32 func_800331b8(void);

void ovl23_80163bec(Work *arg0) {
    extern void func_80032dbc(Work *, s32, s32, s32);
    extern s32 func_80036c68(Work *, s32, s32, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077d18(s32, Work *);
    extern s32 ovl23_801622f4(Work *, s32, s32, s32, s32, s32);
    extern void ovl23_80162cf8(Work *);
    extern void ovl23_80162d3c(Work *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    s32 hit;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E8.b.b1 = 0;
        arg0->st.b.f06++;
    case 1:
        arg0->f2C8 = ovl23_D_80166668;
        arg0->f2CA = ovl23_D_8016666c;
        hit = ovl23_801622f4(arg0, 0xA, 0xF, 0x13, 0xAA, D_800c76b0.f19BB6 * 3);
        ovl23_D_80166670 = arg0->f2C8;
        ovl23_D_80166674 = arg0->f2CA;
        arg0->f2C8 = ovl23_D_80166660;
        arg0->f2CA = ovl23_D_80166664;
        hit |= ovl23_801622f4(arg0, 0x10, 0xF, 0x13, 0xAA, D_800c76b0.f19BB6 * 3) << 1;

        if (hit != 0) {
            func_80052bd0(5, 0);
            func_80052d10(0x12, 0xC8, 0x28, 1);
            ovl23_80162694(0x19);
            func_80077d18(5, arg0);
            arg0->f2D0 = 0;
            arg0->f2C6 = 0x30;
            if (D_800c76b0.f19C72 < 0) {
                arg0->f2B8 |= 8;
                D_800c76b0.f19A3C |= 0x04000100;
                arg0->st.w = 0x01070000;
                D_800c76b0.f19A60 |= 0x01000000;
                ovl23_80162cf8(arg0);
            } else if (hit & 1) {
                ovl23_80162d3c(arg0, (s16)ovl23_D_80166668, (s16)ovl23_D_8016666c, 0xA);
            } else {
                ovl23_80162d3c(arg0, (s16)ovl23_D_80166660, (s16)ovl23_D_80166664, 0x10);
            }
        }

        ovl23_D_80166668 = ovl23_D_80166670;
        ovl23_D_8016666c = ovl23_D_80166674;
        ovl23_D_80166660 = arg0->f2C8;
        ovl23_D_80166664 = arg0->f2CA;

        if (D_800c76b0.f19C72 > 0x50 && (u32)(arg0->f1E8.b.b1 - 0xA) < 3U && arg0->f28C >= 0xB55U) {
            arg0->st.w = 0x01010000;
            break;
        }
        if (arg0->f1E8.b.b1 == 0x1E && arg0->f1F4 == 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
            arg0->st.w = 0x01010000;
            break;
        }
        arg0->st.b.f06 += func_80036c68(arg0, 4, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        break;
    }
}

void ovl23_80163f38(void) {

}

void ovl23_80163f40(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(Work_u2 *, s32, s32, s32);
    extern s32 func_80036c68(Work_u2 *, s32, s32, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077d18(s32, Work_u2 *);
    extern s32 ovl23_801622f4(Work_u2 *, s32, s32, s32, s32, s32);
    extern void ovl23_801628f0(Work_u2 *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void ovl23_80162d3c(Work_u2 *, s16, s16, s32);
    extern GState D_800c76b0;

    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->f2B8 |= 1;
        arg0->f04.b.b2++;
    case 1:
        if (arg0->f1E9 < 0x1B && func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x2BC) != 0) {
            arg0->f1E9 = 0x1B;
            arg0->f1EA = 0;
            arg0->f2B8 &= ~1;
            func_800334c8(arg0, arg1, arg2, 0);
        }
        if (arg0->f1E9 >= 0x16 && arg0->f1E9 <= 0x19) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 9, &sv);
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 0xA, &sv);
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 0xB, &sv);
        }
        if (func_80036c68(arg0, 8, 0xF, 0) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B8 &= ~1;
        }
        if (ovl23_801622f4(arg0, 0xA, 0x1B, 0x21, 0x190, D_800c76b0.f19BB6 * 2) != 0) {
            ovl23_80162d3c(arg0, arg0->f2C8, arg0->f2CA, 0xA);
            func_80077d18(5, arg0);
            arg0->f2D0 = 0;
            func_80052bd0(4, 0);
            func_80052d10(0x12, 0xDC, 0x28, 1);
            ovl23_80162694(0x1E);
        }
        if (arg0->f1E9 < 0x14) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x40);
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        }
        break;
    }
}

void ovl23_8016419c(void) {

}

void ovl23_801641a4(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(void *, s32, s32, s32);
    extern void func_8003331c(void *, s32, s32, s32);
    extern void func_80036a30(void *, Vec32 *, s32);
    extern s32 func_80036b84(void *, s32, s32, s32);
    extern void func_80036c68(void *, s32, s32, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077d18(s32, void *);
    extern void func_800837d0(s16, SVec *, SVec *);
    extern s32 ovl23_801622f4(void *, s32, s32, s32, s32, s32);
    extern void ovl23_80162cf8(void *);
    extern EnemyWork D_800e1130;

    SVec sp18 = ovl23_D_8016600c;
    EnemyWork *pl = &D_800e1130;
    s32 dx, dz;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        func_800837d0(arg0->f66, &sp18, &sp18);
        ovl23_D_80166680.x = arg0->f28 + sp18.x;
        ovl23_D_80166680.z = arg0->f30 + sp18.z;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (ovl23_801622f4(arg0, 0xA, 6, 0xA, 0xC8, pl->f136) != 0) {
            ovl23_80162cf8(arg0);
            func_80052bd0(3, 0);
            func_80052d10(0xC, 0xB4, 0x28, 0);
            func_80077d18(5, arg0);
            if (!(arg0->f2B8 & 8)) {
                ovl23_80162694(0xA);
            }
        }
        if (arg0->f1E9 == 0xF && !(arg0->f2B8 & 8)) {
            arg0->f04 = 0x01010000;
            arg0->f2C6 = 0x1E;
        }
        func_80036c68(arg0, 9, 3, 0);
        func_80032dbc(arg0, pl->f28, pl->f30, 0x20);
        if (arg0->f2B8 & 8) {
            func_80036a30(&pl->f28, &ovl23_D_80166680, 0xC8);
        }
        dx = arg0->f28 - ovl23_D_80166680.x;
        dz = arg0->f30 - ovl23_D_80166680.z;
        func_80040bb4(dx * dx + dz * dz);
        if (arg0->f1E9 == 0x29 && (arg0->f2B8 & 8)) {
            arg0->f1E9 = 0xA;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 2:
        if (arg0->f1E9 == 0xB) {
            func_80052bd0(6, 2);
            func_80052d10(0x1E, 0xF0, 0x78, 1);
            func_80052c6c(0x32, 0x78, 0x1E);
            func_80052d10(0x14, 0xFF, 0x64, 0x60);
            func_80052d10(0x11, 0xB4, 0x32, 0x74);
            pl->f250 = arg0;
            pl->f66 = arg0->f66 + 0x800;
            pl->f224 = arg0->f224;
            pl->f228 = arg0->f228;
            pl->f04 = 0x05000000;
            func_800331fc(pl, arg1, arg2, 0);
            ovl23_80163068(arg0, 8, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 9, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 0xA, 0xD0, 0x50, 0x50);
            ovl23_80163068(arg0, 0xB, 0xD0, 0x50, 0x50);
        }
        arg0->f1E8 = 3;
        if (func_80036b84(arg0, 3, 3, 0) != 0) {
            if (arg0->f2B8 & 8) {
                arg0->f04 = 0x01060000;
            } else {
                arg0->f04 = 0x01010000;
            }
        }
        if (arg0->f1E9 >= 0xCU) {
            func_8003331c(arg0, arg1, arg2, 0);
        } else {
            ovl23_801625b0(arg0, 0);
        }
        break;
    }
}

void ovl23_80164560(void) {

}

void ovl23_80164568(s32 arg0) {
    extern s32 func_80036c68();
    extern S_800c76b0 D_800c76b0;

    s32 var_v0;

    var_v0 = func_80032d14((s32) D_800c76b0.unk19AAA, (s32) D_800c76b0.unk19AB2, (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if (D_800c76b0.unk18538 != 0) {
            func_80036c68(arg0, 1, 3, 0);
        }
        func_80032ef4(arg0, (s16) var_v0, 8);
    }
}

void ovl23_80164600(void) {

}

void ovl23_80164608(Work_u8 *arg0) {
    extern void func_80032dbc(void *, s32, s32, s32);
    extern s16 func_80036a30(void *, VECTOR *, s32);
    extern void func_80036b84(Work_u8 *, s32, s32, s32);
    extern void func_800837d0(s16, SVECTOR_u8 *, SVECTOR_u8 *);
    extern GState_u8 D_800c76b0;
    extern Work_u8 D_800e1130;

    SVECTOR_u8 sv = ovl23_D_80166014;
    VECTOR pos;

    func_800837d0(arg0->f66, &sv, &sv);
    pos.vx = arg0->f28 + sv.vx;
    pos.vz = arg0->f30 + sv.vz;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f00 |= 0xA;
        D_800c76b0.f19A80 |= 0xA;
        arg0->state.b.b2++;
    case 1:
        if (++arg0->f1F4 == 7) {
            arg0->f1F4 = 0;
            arg0->state.b.b2++;
        }
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = func_80036a30(&D_800e1130.f28, &pos, 0x190);
        }
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100);
        func_80032dbc(&D_800e1130, arg0->f28, arg0->f30, 0x100);
        arg0->f1E9 = 0;
        func_80036b84(arg0, 2, 0xF, 0);
        break;
    case 2:
        if (++arg0->f1F4 == 0xF) {
            arg0->state.w = 0x01020000;
        }
        arg0->f1E9 = 0;
        func_80036b84(arg0, 2, 0xF, 0);
        break;
    }
}

void ovl23_801647e0(void) {

}

void ovl23_801647e8(Work_u10 *arg0) {
    extern void func_80036b84(void *, s32, s32, s32);
    extern s32 func_80036c68(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E9 = 0;
        arg0->f1AA |= 0x4000;
        func_80036c68(arg0, 10, 0, 0);
        arg0->f1F4 = 0;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (arg0->f270 == 1) {
            arg0->f1E9 = 1;
            arg0->f2D2 = 1;
            arg0->f1AA &= 0xBFFF;
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 2:
        arg0->f1E8 = 10;
        if (arg0->f1E9 < 16) {
            func_80036c68(arg0, 10, 0, 0);
            return;
        }
        if (arg0->f270 == 2) {
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 3:
        arg0->f1E8 = 10;
        *((u8 *)arg0 + 6) += func_80036c68(arg0, 10, 0, 0);
        break;
    case 4:
        if (++arg0->f1F4 >= 6) {
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 5:
        func_80036b84(arg0, 10, 3, 1);
        break;
    default:
        return;
    }
    if (arg0->f270 == 3) {
        arg0->f4 = 0x01010000;
    }
}

void ovl23_8016496c(Work_u11 *arg0) {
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

s32 ovl23_80164bf8(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl23_8016496c(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl23_D_8016662c)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void ovl23_80164c70(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&ovl23_D_80166608)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void ovl23_80164cc8(void *arg0) {
    extern s32 func_80032dbc();
    extern s32 func_80033604();
    extern s32 func_80036c68();
    extern S_800c76b0_u14 D_800c76b0;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s16 *)((u8 *)arg0 + 0x1F4) = func_80033604() & 1;
    case 1:
        *(u8 *)((u8 *)arg0 + 7) += func_80036c68(arg0, *(s16 *)((u8 *)arg0 + 0x1F4) + 6, 3, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

void ovl23_80164d88(void *arg0) {
    extern s32 func_80036c68();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + func_80036c68(arg0, 5, 0xF, 0));
        return;
    case 1:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void ovl23_80164dec(void) {
    ((s32 (*)()) ovl23_D_80166638)();
}

void ovl23_80164e10(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80037780();
    extern s32 func_80052bd0();
    extern s32 func_80052d10();
    extern s32 func_80077adc();
    extern s32 func_80089d54();
    extern GameState D_800c76b0;

    SVECTOR sp10;
    u8 *pl = D_800c76b0.s18000.f1CB4;
    u8 *parts = *(u8 **)(arg0 + 0x234);

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u16 ox = *(u16 *)(arg0 + 0x2A);
        u16 oz = *(u16 *)(arg0 + 0x32);
        u16 px, pz, pr;
        *(s32 *)(arg0 + 0x28) = -0x38D3;
        *(s32 *)(arg0 + 0x30) = -0x392C;
        *(s16 *)(arg0 + 0x66) = 0x598;
        *(s16 *)(arg0 + 0x1F6) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        *(u32 *)arg0 |= 0xA;
        *(s32 *)(arg0 + 0x1E8) = 0x050A0000;
        *(u16 *)(arg0 + 0x2CC) = ox;
        *(u16 *)(arg0 + 0x2CE) = oz;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u16 *)(arg0 + 0x2B8) |= 4;
        func_80089d54(arg0, arg1, arg2, 0x1000);
        D_800e90f8 = 1;
        px = (u16)D_800c76b0.s18000.f1AA8;
        pz = (u16)D_800c76b0.s18000.f1AB0;
        D_800c76b0.s18000.f1AA8 = -0x4A51;
        D_800c76b0.s18000.f1AAC = 0xC8;
        D_800c76b0.s18000.f1AB0 = -0x517D;
        pr = D_800c76b0.s18000.f1AE6;
        D_800c76b0.s18000.f1AE6 = 0x1151;
        D_800c76b0.s18000.f1A60 |= 0x80000000U;
        D_800c76b0.s18000.f1A60 |= 0x01000000U;
        D_800c76b0.s18000.f1A5C |= 0x10;
        ovl23_D_801666a0 = px;
        ovl23_D_801666a2 = pz;
        ovl23_D_801666a4 = pr;
        ovl23_D_801666a6 = D_800c76b0.s20000.f15FC;
        D_800c76b0.s18000.f1A5C |= 0x100;
        func_80083c14(0xB);
        D_800e9174.f0F = 1;
        *(s16 *)(arg0 + 0x272) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    }
    case 1:
        if (*(s16 *)(arg0 + 0x1F6) != 0) {
            D_800c76b0.s18000.f0264 |= 0x100;
        } else {
            D_800c76b0.s18000.f0264 |= 0x140;
            *(s8 *)(arg0 + 0x206) = 1;
        }
        if (*(s8 *)(arg0 + 0x206) == 8) {
            func_80038e98(2, 0xD, 0);
        }
        if (*(s8 *)(arg0 + 0x206) > 0) {
            *(s8 *)(arg0 + 0x206) += 1;
        }
        if (*(s16 *)(arg0 + 0x272) == 2) {
            *(s16 *)(arg0 + 0x1F6) = 1;
            D_800c76b0.s18000.f1A60 &= ~0x80000000U;
        }
        if (*(s16 *)(arg0 + 0x272) != 3) {
            break;
        }
        D_800c76b0.s18000.f1A60 |= 0x80000000U;
        func_80083c14(8);
        D_800e9174.f0F = 1;
        D_800c76b0.s18000.f1A80 |= 0x80400;
        ovl23_801630b0(arg0, 0x2710);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 2:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x020D1000, 0x80, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0xF) {
            D_800c76b0.s18000.f1A60 |= 0x10000000;
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0x28) {
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 3:
        D_800c76b0.s18000.f1A60 &= ~0x10000000;
        func_80038e98(3, 0xA, 0);
        func_80038f40(0x80);
        func_80083c14(9);
        D_800e9174.f0F = 1;
        ovl23_801630b0(arg0, 0x1388);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 4:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x020D1000, 0x81, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 7) {
            D_800c76b0.s18000.f1A60 |= 0x10000000;
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0x20) {
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 5:
        D_800c76b0.s18000.f1A60 &= ~0x10000000;
        func_80038e98(3, 0xA, 0);
        func_80038f40(0x81);
        func_80083c14(0xA);
        D_800e9174.f0F = 1;
        ovl23_801630b0(arg0, 0xBB8);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 6:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x270A1000, 0x82, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0xA) {
            *(u8 *)(arg0 + 6) += 1;
            func_80038f40(0x82);
            func_80052bd0(6, 3);
            func_80052d10(0x3C, 0xFA, 0, 0);
        }
        break;
    case 7:
        func_80038f40(0x82);
        D_800e9174.f0E = 5;
        D_800c76b0.s18000.f1A5C |= 4;
        *(u32 *)arg0 |= 0x400;
        sp10.vx = *(u16 *)(arg0 + 0x2A);
        sp10.vy = -0x708;
        sp10.vz = *(u16 *)(arg0 + 0x32);
        func_80037780(0x031F5000, 0, &D_800e9028, &sp10);
        func_80077adc(0x010A0001, arg0 + 0x28);
        func_80077adc(0x020F0001, arg0 + 0x28);
        func_80038f40(0x90);
        func_80038f40(0x91);
        func_80038f40(0x92);
        func_80038f40(0x93);
        func_80038f40(0x94);
        func_80038f40(0x95);
        func_80038f40(0x96);
        func_80038f40(0x97);
        func_80038f40(0x98);
        func_80038f40(0x99);
        func_80038f40(0x9A);
        func_80038f40(0x9B);
        func_80038f40(0x9C);
        func_80038f40(0x9D);
        func_80038f40(0x9E);
        func_80004a6c(0, 3);
        D_800c76b0.s18000.f1A5C |= 0x20;
        ovl23_80161cf0(arg0);
        ovl23_80162f84(arg0, 0);
        ovl23_80162f84(arg0, 3);
        ovl23_80162f84(arg0, 5);
        ovl23_80162f84(arg0, 7);
        ovl23_80162f84(arg0, 0xD);
        ovl23_80162f84(arg0, 0x14);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u16 *)(arg0 + 0x1AA) |= 0x4000;
        *(u8 *)(arg0 + 6) += 1;
    case 8:
        ovl23_80161e28(arg0);
        if ((*(s16 *)(arg0 + 0x1F4))++ < 0xE) {
            sp10.vx = *(u16 *)(arg0 + 0x2A) + ((s8)func_80033604() * 0x14);
            sp10.vy = ((s8)func_80033604() * 0x14) - 0x9C4;
            sp10.vz = *(u16 *)(arg0 + 0x32) + ((s8)func_80033604() * 0x14);
            func_80037780(0x031F5000, 0, &D_800e9028, &sp10);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x10) {
            D_800c76b0.s18000.f1A5C &= ~4;
            *(s32 *)(parts + 0) = 0;
            *(s32 *)(parts + 0x468) = 0;
            *(s32 *)(parts + 0x758) = 0;
            *(s32 *)(parts + 0xA48) = 0;
            *(s32 *)(parts + 0x1318) = 0;
            *(s32 *)(parts + 0x1D60) = 0;
            ovl23_80162140(arg0);
        }
        if (!(D_800c76b0.s18000.f1A5C & 0x20)) {
            func_80035b84(arg0);
            D_800c76b0.s18000.f1AAC = 0;
            D_800c76b0.s18000.f1AA8 = ovl23_D_801666a0;
            D_800c76b0.s18000.f1AB0 = ovl23_D_801666a2;
            D_800c76b0.s18000.f1AE6 = ovl23_D_801666a4;
            *(s8 *)(arg0 + 0x2D2) = 0;
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 9:
        if (*(s16 *)(arg0 + 0x272) == 4) {
            s32 r;
            D_800e9174.f0E = 2;
            ovl23_801621e8(arg0, *(s16 *)(arg0 + 0x2CC), *(s16 *)(arg0 + 0x2CE));
            r = ovl23_D_801666a6;
            *(s32 *)(arg0 + 0x28) = *(s16 *)(arg0 + 0x2CC);
            *(s32 *)(arg0 + 0x30) = *(s16 *)(arg0 + 0x2CE);
            func_80083c14(r);
            D_800e9174.f0F = 1;
            D_800c76b0.s18000.f1A60 &= ~0x80000000U;
            D_800c76b0.s18000.f1A60 &= ~0x01000000U;
            D_800c76b0.s18000.f1A80 &= ~0x80400;
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    }
}

void ovl23_80165758(void *arg0) {
    ((s32 (*)()) (&ovl23_D_8016663c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl23_8016578c(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void func_8003331c(Work_u19 *, s32, s32, s32);
    extern void func_80037780(s32, s32, void *, SVECTOR_u19 *);
    extern void func_80089d54(Work_u19 *, s32, s32, s32);

    Parts *parts = arg0->f234;
    SVECTOR_u19 sv;

    sv.vy = -300;
    sv.vz = 0;
    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        sv.vx = 250;
        func_80037780(0x62300, 0, &parts->f38, &sv);
        func_80037780(0x62300, 0, &parts->f38, &sv);
        sv.vx = 250;
        func_80037780(0x62300, 0x800, &parts->f38, &sv);
        func_80037780(0x62300, 0x800, &parts->f38, &sv);
        arg0->f06++;
    case 1:
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x1000);
        arg0->f66 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        arg0->f06++;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x1000);
        if (((u8 *)&arg0->f1E8)[1] == 0x6C) {
            arg0->f06++;
        }
        if (++arg0->f1F6 == 2) {
            if (arg0->f1F4 != 0) {
                sv.vx = 250;
            } else {
                sv.vx = -250;
            }
            arg0->f1F6 = 0;
            arg0->f1F4 ^= 1;
        }
        if (((u8 *)&arg0->f1E8)[1] < 0x50) {
            func_80037780(0x32000, 0, &parts->f38, &sv);
            func_80037780(0x62000, 0, &parts->f38, &sv);
        }
        arg0->f66 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        break;
    }
}

void ovl23_801659c8(Work_u20 *arg0) {
    extern void func_80032dbc(Work_u20 *, s32, s32, s32);
    extern void func_80077adc(s32, void *);
    extern s32 func_80089d54(Work_u20 *, s32, s32, s32);
    extern void ovl23_801628f0(Work_u20 *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void ovl23_80163154(Work_u20 *, s16);

    SVECTOR sv;
    Work_u20 *tgt = arg0->f250;
    s16 rot = tgt->f66;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000300;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 5;
        arg0->f1E0 = 0x2BC;
        arg0->f26F |= 0x80;
        arg0->f206 = 1;
        arg0->f1F6 = 0;
        arg0->f1E4 = 0;
        arg0->f25C |= 0x12;
    case 1:
        ovl23_80163154(arg0, rot);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            if (arg0->f1F6 == 0) {
                arg0->f1F6 = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            }
        }
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.b2++;
        }
        arg0->f1E0 -= 0x64;
        if (arg0->f1AC & 1) {
            arg0->f04.b.b2 = 5;
            arg0->f206 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        arg0->f1F4 = 0;
        arg0->f206 = 0;
        func_80077adc(0x022A0001, &arg0->f28);
        arg0->f04.b.b2 = 3;
    case 3:
        ovl23_80163154(arg0, rot);
        {
            s32 r = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            r += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            arg0->f04.b.b2 += r;
        }
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = 0x64;
        if ((u16)(arg0->f1F4++ - 5) < 8U) {
            ovl23_801628f0(arg0, 4, 0x55, 0x448, 0, 4, &sv);
            ovl23_801628f0(arg0, 4, 0x55, 0x448, 0, 7, &sv);
        }
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    case 5:
        arg0->f1E8 = 0x01000300;
        arg0->f04.b.b2++;
        func_80077adc(0x04020001, &arg0->f28);
        func_80077adc(0x02290001, &arg0->f28);
    case 6:
        {
            s32 r = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            r += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            if (r != 0) {
                arg0->f04.b.b2++;
            }
        }
        break;
    case 7:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = 0;
        arg0->f04.b.b2++;
    case 8:
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = func_800331b8() * 5 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            arg0->f04.b.b2 = 9;
        }
        break;
    case 9:
        arg0->f1E8 = 0x02000300;
        arg0->f26F = 0;
        arg0->f04.b.b2++;
    case 10:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            arg0->f04.b.b2 = 0xB;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0 ||
            func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.b.b2 = 4;
        }
        break;
    }
    if (arg0->f206 != 0) {
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x20);
    }
}

void ovl23_80165ddc(Ovl23Arg *arg0) {
    extern f32 func_80077adc();
    extern s32 func_80089d54();
    extern s32 ovl23_80163154();

    s32 r;
    u16 temp_s2;

    temp_s2 = *(u16 *)((u8 *)(*(void **)((u8 *)arg0 + 0x250)) + 0x66);
    switch (arg0->f6) {
    case 0:
        func_80077adc(0x04020001, (u8 *)arg0 + 0x28);
        arg0->f1E8 = 0x06000300;
        arg0->f6 = 1;
        arg0->f1F6 = 0xA;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        arg0->f206 = 1;
    case 1:
        ovl23_80163154(arg0, (s16)temp_s2);
        arg0->f6 += func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (--arg0->f1F6 > 0) {
            arg0->f1E0 -= 0xF;
        } else {
            arg0->f1E0 -= 0x19;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f206 = 0;
        arg0->f26F = 0;
        arg0->f6 += 1;
    case 3:
        r = func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (r != 0) {
            arg0->f1E8 = 0x06000300;
            arg0->f6 += 1;
        }
        break;
    case 4:
        if (func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0 ||
            func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
    if (arg0->f206 != 0) {
        func_80032ef4(arg0, (s16)temp_s2, 0x20);
    }
}

void ovl23_80165fe0(void) {

}
