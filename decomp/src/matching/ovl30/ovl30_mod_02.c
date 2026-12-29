/* Merged Pure-C TU: ovl30/ovl30_mod_02 (24 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x126];
    s16 f126;
    u8 pad128[0x50];
} Part;
typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x1E0];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u32 *f214;
    u8 pad218[0x1C];
    Part *f234;
    u8 pad238[0x38];
    s16 f270;
    s16 f272;
    u8 pad274[0x50];
    s8 f2C4;
    s8 f2C5;
    u8 pad2C6[3];
    s8 f2C9;
} Work;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad1[0x1F2 - 0x2C];
    s16 f1F2;
} S_800e1130;
typedef struct {
    u8 f0;
    u8 pad1[3];
    u8 f4[2];
} Sub2B4;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u16 f6;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    Sub2B4 f2B4;
} Work_u4;
typedef struct {
    u8 f0;
    u8 pad1[1];
    s16 f2;
    u8 pad4[8];
    s8 fC;
    u8 padD[0xB];
    s8 f18;
    u8 f19;
} Sub2B4_u5;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x57];
    Sub2B4_u5 f2B4;
} Work_u5;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
    u8 pad1[0x1BE];
    s16 unk19C72;
} S_800c76b0;
typedef struct {
    u8 pad00[2];
    s16 f02;
    u8 pad04[0x15];
    s8 f19;
} Sub;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x0A];
    s16 f1F6;
    u8 pad1F8[0x0E];
    s8 f206;
    s8 f207;
    u8 pad208[0x54];
    u8 f25C;
    u8 pad25D[0x57];
    Sub sub;
} Work_u8;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState;
typedef struct {
    s16 f00;
    s16 f02;
} Entry4;
typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04[8];
    u8 f0C;
    u8 pad0D[6];
    s8 f13;
} Sub2B4_u9;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x9C];
    Sub2B4_u9 f2B4;
} Work_u9;
typedef union {
    s16 s[2];
    u8 b[4];
} Entry30;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u14;
typedef struct {
    u8 pad0[0x5];
    u8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    s32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x57];
    s8 f2B4;
    u8 pad2B5[0x1];
    u16 f2B6;
    s8 f2B8;
    u8 pad2B9[0x14];
    s8 f2CD;
} Work_u14;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s8 f2B4;
    u8 pad2B5[3];
    s8 f2B8;
} Work_u16;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GlobalC76B0;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x1BC];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerE1130;
typedef struct {
    u8 pad0[0x60];
    u32 f60;
    u8 pad64[0x114];
} Part178;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1B];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    s16 f2B6;
    u8 pad2B8[5];
    s8 f2BD;
    u8 pad2BE[0xF];
    s8 f2CD;
    s8 f2CE;
    s8 f2CF;
} Work_u22;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0_u23;

extern u8 ovl30_D_80167dbc[];
extern u16 ovl30_D_80167d80[];
extern void (*ovl30_D_80167e1c[])();
extern s32 ovl30_D_80167e28;
extern s32 ovl30_D_80167e34;
extern s32 ovl30_D_80167e40;

extern s32 ovl30_80162390(Work *, s32, s32, s32);
extern void ovl30_801623e4(Work *, s32, s32);
extern s32 func_800653d0();
extern s32 func_8006568c();
extern void func_80032dbc(Work_u9 *, s32, s32, s32);
extern s32 ovl30_801676cc(Work_u9 *, s32);
extern s32 ovl30_80167894();
extern s32 func_80059e00(s32, s32);
extern void ovl30_80167598(s32);
extern void ovl30_801675ec(void);
extern s32 ovl30_8016760c(void *, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_80032bd8(Work_u22 *, s32, s32);
extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80052c6c(s32, s32, s32);
s32 ovl30_80162ea8(Work_u4 *arg0);
void ovl30_801631d4(void *arg0);
void ovl30_80163824(void *arg0);

void ovl30_80162444(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80033648(Work *);
    extern void func_80077d18(s32, Work *);
    extern s32 func_80089d54(Work *, s32, s32, s32);
    extern void ovl30_80167bd8(Work *, s32, s32, s32);

    u32 i;
    s32 val;

    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f270 == 3) {
            arg0->f06.b.b1 = 1;
        }
        break;
    case 1:
        arg0->f06.b.b1 = 2;
        arg0->f2C4 = 1;
        arg0->f2C5 = 1;
        arg0->f1E8.w = 0x05000F00;
        arg0->f1F4 = 0x1F;
        arg0->f206 = 0;
    case 2:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x11, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xF00);
            ovl30_80167bd8(arg0, 0x11, 0, 0xF00);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f1E8.b.b1 = 0;
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b1 = 3;
        }
        break;
    case 3:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x11, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xF00);
            ovl30_80167bd8(arg0, 0x11, 0, 0xF00);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*arg0->f214 & 0x10000) {
            arg0->f06.b.b1 = 4;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 4:
        val = ovl30_80162390(arg0, arg1, arg2, 0x180);
        ovl30_80167bd8(arg0, 0x11, 0, arg0->f1F4);
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xE00);
        }
        if (val == 2) {
            arg0->f06.b.b1 = 5;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 5:
        val = ovl30_80162390(arg0, arg1, arg2, 0x100);
        ovl30_80167bd8(arg0, 0xA, 0, arg0->f1F4);
        if (val == 3) {
            arg0->f06.b.b1 = 6;
            arg0->f1F4 = 0xFFF;
            arg0->f1F6 = 0xFFF;
        }
        break;
    case 6:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 9, 0, 0xFFF);
            ovl30_80167bd8(arg0, 6, 0, 0xFFF);
            ovl30_80167bd8(arg0, 2, 0, 0xFFF);
            ovl30_80167bd8(arg0, 3, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x12, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x13, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 9, 0, 0xD00);
            ovl30_80167bd8(arg0, 6, 0, 0xD00);
            ovl30_80167bd8(arg0, 2, 0, 0xD00);
            ovl30_80167bd8(arg0, 3, 0, 0xD00);
            ovl30_80167bd8(arg0, 0x12, 0, 0xD00);
            ovl30_80167bd8(arg0, 0x13, 0, 0xD00);
        }
        arg0->f1F6 -= 0x100;
        if (arg0->f1F6 < 0) {
            arg0->f06.b.b1 = 7;
            arg0->f1F6 = 0xFFF;
            arg0->f1F4 = 0xFFF;
            arg0->f207 = 4;
            ovl30_80167bd8(arg0, 0xB, 0, 0);
        } else {
            ovl30_80167bd8(arg0, 0xB, 0, arg0->f1F6);
        }
        break;
    case 7:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        arg0->f1F6 -= 0x400;
        if (arg0->f1F6 < 0) {
            arg0->f1F6 = 0;
        }
        ovl30_80167bd8(arg0, 2, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 3, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 0x12, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 0x13, 0, arg0->f1F6);
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--arg0->f207 == 0) {
            arg0->f06.b.b1 = 8;
        }
        break;
    case 8:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x40000) {
            arg0->f06.b.b1 = 9;
        }
        break;
    case 9:
        arg0->f212 += 0x1F4;
        if (arg0->f212 >= 0x1180) {
            arg0->f212 = 0x11FF;
            arg0->f06.b.b1 = 0xA;
        }
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 10:
        arg0->f212 -= 5;
        if (arg0->f212 < 0xFFF) {
            arg0->f212 = 0xFFF;
        }
        ovl30_801623e4(arg0, arg1, arg2);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xB;
            arg0->f2C9 = 0;
            arg0->f1E8.w = 0x06000F00;
            func_80077d18(0xB, arg0);
        }
        break;
    case 11:
        for (i = 0x14; i < 0x17; i++) {
            Part *p = &arg0->f234[i];
            if ((p->f126 += 0x100) >= 0x1000) {
                p->f126 = 0xFFF;
            }
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xC;
            arg0->f1F4 = 0x1E;
        }
        break;
    case 12:
        if (--arg0->f1F4 == 0) {
            arg0->f272 = 1;
            arg0->f06.h = 0x300;
        }
        break;
    }
    func_80033648(arg0);
}

void ovl30_80162af8(void *arg0) {
    extern s32 ovl30_80167bd8();

    u32 i;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        return;
    }
    *(s16 *)((u8 *)arg0 + 0x1AA) = *(u8 *)((u8 *)arg0 + 0x1AB);
    *(s32 *)arg0 &= ~0x800;
    *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFE;
    for (i = 0; i < 8; i++) {
        ovl30_80167bd8(arg0, ovl30_D_80167dbc[i], 0, 0);
    }
    for (i = 0x14; i < 0x17; i++) {
        u8 *p = *(u8 **)((u8 *)arg0 + 0x234) + i * 0x178;
        *(s32 *)p &= ~0x400;
    }
    *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
    *(s8 *)((u8 *)arg0 + 0x2C5) = 1;
    *(s8 *)((u8 *)arg0 + 5) = 1;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(u8 *)((u8 *)arg0 + 0x26F) &= 0x7F;
}

void ovl30_80162be4(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        func_80077d18(0xA, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl30_80162c88(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800334c8();
    extern s32 func_80033648();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl30_80164d9c();
    extern s32 ovl30_80165e14();
    extern S_800e1130 D_800e1130;

    S_800e1130 *p = &D_800e1130;
    s32 var_a3;
    s32 var_s1;
    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2B4))) + 1) << 0x18) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
    case 1:
        func_800653d0(arg0, &p->f28, 0, 0);
        var_a3 = 0x18;
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0x1389U) {
            var_a3 = 0x20;
        }
        if (p->f1F2 >= 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) += func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), var_a3);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x2C1))) >= 0x15U) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        {
            u8 idx = func_8006568c((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))));
            temp_v1_2 = ovl30_D_80167d80[idx];
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x2DU;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = temp_v1_2;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        var_s1 = 0;
        if ((ovl30_80165e14(arg0, 0x10) != 0) || (temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1, (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0, ((temp_v0 << 0x10) == 0))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if (ovl30_80162ea8(arg0) == -1) {
        func_80077d18(0xA, arg0);
    }
    ovl30_801631d4(arg0);
    ovl30_80164d9c(arg0);
}

s32 ovl30_80162ea8(Work_u4 *arg0) {
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern u32 func_80033144(void *, void *);
    extern u32 func_80033604(void);
    extern Work_u4 D_800e1130;

    Sub2B4 *s0 = &arg0->f2B4;
    Work_u4 *p = &D_800e1130;
    s16 dir;
    u32 range;
    u8 flg;

    dir = func_80032e74(arg0, p->f28, p->f30, 0x300);
    if (p->f1F2 < 0) {
        return 0;
    }
    if (p->f1F2 < 20 && (func_80033144(arg0, p) & 0xFF) == 0) {
        if (s0->f4[0] == 0 && dir == 0) {
            if (arg0->f28C < 3500) {
                arg0->f5 = 6;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f0 == 0) {
        if (s0->f4[0] != 0 && s0->f4[1] != 0) {
            s0->f4[func_80033604() & 1] = 0;
            return -1;
        }
        if (func_80032e74(arg0, p->f28, p->f30, 1) >= 0) {
            range = 4000;
            flg = s0->f4[0];
        } else {
            range = 3000;
            flg = s0->f4[1];
        }
        if (flg == 0 && dir == 0) {
            if (arg0->f28C < range) {
                arg0->f5 = 4;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f4[0] == 0 && dir == 0) {
        if (arg0->f28C < 3000) {
            arg0->f5 = 5;
            arg0->f6 = 0;
            return 1;
        }
    }
    return 0;
}

void ovl30_80163038(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern void func_80033648(void *);
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl30_80164d9c(void *);
    extern Work_u5 D_800e1130;

    Work_u5 *p = &D_800e1130;
    Sub2B4_u5 *s0 = &arg0->f2B4;
    s16 dir;
    s16 r;

    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1E8 = ((arg0->f2B4.f0 + 1) << 24) + 0xF00;
        s0->f2 = func_80032e74(arg0, p->f28, p->f30, 0x40);
        dir = (s0->f2 > 0) ? 1 : -1;
        if (s0->f18 == dir) {
            if (++s0->f19 >= 3) {
                s0->f19 = 0;
                s0->f2 = -s0->f2;
            }
        }
        s0->f18 = dir;
        arg0->f1F4 = 32;
        s0->fC = 0;
        arg0->f25C &= ~1;
    }
    arg0->f66 += s0->f2;
    r = func_80032e74(arg0, p->f28, p->f30, 0x40);
    if (--arg0->f1F4 == 0 || r == 0 || arg0->f2B4.f2 == 0) {
        arg0->f5 = 2;
        *(u16 *)&arg0->f6 = 0;
        ovl30_80162ea8(arg0);
        ovl30_80164d9c(arg0);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl30_801631d4(void *arg0) {
    extern s32 func_80032e74();
    extern s32 func_80033604();
    extern S_800c76b0 D_800c76b0;

    if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1194U) && (D_800c76b0.unk19C72 >= 0) && (func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400) != 0) && (((0x1558 >> (func_80033604() & 0xF)) & 1) || ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl30_8016326c(void *arg0) {
    extern void ovl30_80167374();
    extern s16 ovl30_D_80167d6c[][2];

    s32 temp_s1;

    ovl30_D_80167e1c[(*(u8 *)((s8 *)(arg0) + (6)))](arg0);
    do {
        temp_s1 = ovl30_D_80167d6c[(*(s16 *)((s8 *)(arg0) + (0x2B6)))][0];
    } while (0);
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        u8 a = temp_s1 + 1;
        ovl30_80167374(arg0, a, 1);
        ovl30_80167374(arg0, (temp_s1 + 3) & 0xFF, 1);
        do {
            do {
                do {
                    do {
                        (*(s8 *)((s8 *)(arg0) + (0x207)))--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}

void ovl30_80163308(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74(Work_u8 *, s32, s32, s32);
    extern void func_800334c8(Work_u8 *, s32, s32, s32);
    extern s32 func_80033604(void);
    extern void func_80089d54(Work_u8 *, s32, s32, s32);
    extern GState D_800c76b0;

    Sub *s;

    arg0->f06 = 1;
    s = &arg0->sub;
    if (arg0->f07 == 0) {
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1) >= 0) {
            s->f02 = 0;
        } else {
            s->f02 = 1;
        }
        arg0->f1F6 = (1 << (func_80033604() & 0xF)) & 0x5A0;
    }
    arg0->f1E8 = ((s->f02 + 7) << 24) + 0xF00;
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f206 = 0;
    arg0->f207 = 0;
    arg0->f25C |= 1;
    s->f19 = 0;
}

void ovl30_80163404(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u9 *, s32);
    extern s32 func_80032e74(Work_u9 *, s32, s32, s32);
    extern void func_800334c8(Work_u9 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80033648(Work_u9 *);
    extern void func_80077d18(s32, Work_u9 *);
    extern s32 func_80089d54(Work_u9 *, s32, s32, s32);
    extern void ovl30_80163620(Work_u9 *, u32);
    extern void ovl30_80167374(Work_u9 *, s32, s32);
    extern Work_u9 D_800e1130;
    extern Entry4 ovl30_D_80167d6c[];

    Sub2B4_u9 *sub = &arg0->f2B4;
    Work_u9 *player = &D_800e1130;
    u32 flags;
    s32 flg;

    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        flags = *arg0->f214;
        arg0->f05 = 2;
        arg0->f06.h = 0;
        if (sub->f0C == 0) {
            sub->f04[sub->f02] = (u8)arg0->f206 + 0xA + (func_80033604() & 7);
        }
        ovl30_801631d4(arg0);
        ovl30_80163824(arg0);
        sub->f0C = 0;
        sub->f13 = ((u8)arg0->f206 * 4) + 0x3C;
    } else {
        flags = *arg0->f214;
        if (arg0->f06.b.b1 == 0 && arg0->f1F6 != 0) {
            flg = 0;
            if (flags & 0x20000) {
                if (func_80032e74(arg0, player->f28, player->f30, 0x440) != 0) {
                    if (((0x5A0 >> (func_80033604() & 0xF)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    arg0->f06.b.b1 = 1;
                    sub->f0C = 1;
                } else {
                    func_80032dbc(arg0, player->f28, player->f30, 0x40);
                    arg0->f06.h = 1;
                    sub->f02 ^= 1;
                }
            }
        }
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((flags & 0x10000) && arg0->f206 == 0) {
        if (ovl30_801676cc(arg0, sub->f02) != 0) {
            func_80077d18(3, arg0);
            arg0->f206 = 0xF;
            arg0->f207 = 3;
            ovl30_80167374(&D_800e1130, 8, 0);
        }
    }
    ovl30_80163620(arg0, (ovl30_D_80167d6c[sub->f02].f00 + 1) & 0xFF);
}

s32 ovl30_80163620(arg0, arg1)
    void *arg0;

u8 arg1;

{
    u16 temp_v1_2;
    u8 *temp_v1;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x01000000) {
        if (ovl30_80167894(arg0, (u8) arg1, 0x64) != 0) {
            temp_v1 = *(u8 **)((s8 *)(arg0) + (0x234)) + (((u8) arg1) * 0x178);
            temp_v1_2 = (*(u16 *)(temp_v1 + 0x56));
            if ((u32) (((*(u16 *)(temp_v1 + 0x4E)) + 0xE73) & 0xFFFF) < 0x4A9BU) {
                if ((s16) temp_v1_2 >= -0x55EF) {
                    if ((s16) temp_v1_2 < -0x2AF8) {
                        func_80077d18(5, arg0);
                        ovl30_80167374(arg0, (u8) (arg1 - 1), 6);
                        ovl30_80167374(arg0, (u8) arg1, 6);
                        ovl30_80167374(arg0, (u8) (arg1 + 1), 6);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
    }
    return 0;
}

void ovl30_80163720(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl30_80167374();
    extern Entry30 ovl30_D_80167d6c[];

    s32 temp_a1;
    s16 temp_s0;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        temp_a1 = (*(s16 *)((s8 *)(temp_s2) + (2)));
        if (temp_a1 == 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x072E0F00;
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08260F00;
        }
        temp_s0 = ovl30_D_80167d6c[temp_a1].s[0];
        ovl30_80167374(arg0, (temp_s0 + 1) & 0xFF, 6);
        ovl30_80167374(arg0, (temp_s0 + 2) & 0xFF, 6);
        ovl30_80167374(arg0, (temp_s0 + 3) & 0xFF, 6);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(((unsigned char *)(temp_s2) + (*(s16 *)((s8 *)(temp_s2) + (2))))) + (4))) = 0x1E;
        ovl30_801631d4(arg0);
        (*(s8 *)((s8 *)(temp_s2) + (0xC))) = 0;
    }
}

void ovl30_80163824(void *arg0) {
    extern S_800c76b0_u12 D_800c76b0;

    if (D_800c76b0.f19C72 < 0) {
        *(s8 *)((u8 *)arg0 + 5) = 1;
        *(s16 *)((u8 *)arg0 + 6) = 0;
        *(s32 *)arg0 |= 0x4A;
    }
}

void ovl30_80163860(void *arg0) {
    ((s32 (*)()) (&ovl30_D_80167e28)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl30_80163894(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u14 *, s32);
    extern u16 func_80032e74(Work_u14 *, s32, s32, s32);
    extern void func_800334c8(Work_u14 *, s32, s32, s32);
    extern void func_80033648(Work_u14 *);
    extern void func_80077d18(s32, Work_u14 *);
    extern s32 func_80089d54(Work_u14 *, s32, s32, s32);
    extern s32 ovl30_801677b0(Work_u14 *, s32);
    extern GState_u14 D_800c76b0;

    switch (arg0->f06.b.b1) {
    case 0:
        arg0->f06.b.b1 = 1;
        arg0->f1E8 = 0x09000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f2B6 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        arg0->f66 += arg0->f2B6;
        if ((*arg0->f214 & 0x70000) && ovl30_801677b0(arg0, 3) != 0) {
            func_80077d18(0xD, arg0);
            arg0->f06.s = 0x100;
        } else if (*arg0->f214 & 0x80000) {
            arg0->f06.b.b1 = 2;
            arg0->f1E8 = 0x0C000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.s = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 0x1E;
            func_80077d18(0xA, arg0);
        }
        func_80032b5c(arg0, 0);
        break;
    }
    func_80033648(arg0);
}

void ovl30_80163ab4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80033648();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl30_80163620();
    extern s32 ovl30_80167374();
    extern s32 ovl30_801677b0();
    extern Entry30 ovl30_D_80167d6c[];

    s32 var_a0;
    s32 temp_s0_2;
    s32 var_a1;
    s8 temp_a0;
    u32 temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 4;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    temp_s0 = *(*(u16 **)((s8 *)(arg0) + (0x214))) & 7;
    if ((temp_s0 != 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) != temp_s0) && (ovl30_801677b0(arg0, temp_s0 - 1) != 0)) {
        var_a0 = 0xD;
        if (temp_s0 < 3U) {
            var_a0 = 3;
        }
        func_80077d18(var_a0, arg0);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) temp_s0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
        temp_s0_2 = ovl30_D_80167d6c[temp_a0 - 1].s[0];
        if (temp_a0 < 3) {
            ovl30_80167374(arg0, (temp_s0_2 + 1) & 0xFF, 1);
            ovl30_80167374(arg0, (temp_s0_2 + 3) & 0xFF, 1);
        } else {
            ovl30_80167374(arg0, temp_s0_2 & 0xFF, 1);
        }
        (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) - 1);
    }
    ovl30_80163620(arg0, (ovl30_D_80167d6c[(*(s8 *)((s8 *)(arg0) + (0x206)))].b[1] + 1) & 0xFF);
}

void ovl30_80163c30(Work_u16 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);

    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(11, arg0);
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f7 = 2;
            arg0->f1F4 = 31;
            arg0->f1E8 = 0x3F00;
            func_80089d54(arg0, arg1, arg2, 0x40);
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F4 == 0) {
            arg0->f5 = 2;
            *(u16 *)&arg0->f6 = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 60;
            ovl30_80163824(arg0);
        }
        break;
    }
}

void ovl30_80163d9c(void *arg0) {
    ((s32 (*)()) (&ovl30_D_80167e34)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl30_80163dd0(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern s32 func_80033144(void *, void *);
    extern s32 func_800334c8();
    extern s32 func_80077d18();
    extern s32 func_80089d54();
    extern void ovl30_80167374(void *, s32, u8);
    extern s32 D_800e1130;

    u8 *pl = (u8 *)&D_800e1130;

    switch (*(u8 *)(arg0 + 7)) {
    case 0:
        *(u8 *)(arg0 + 7) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        *(u8 *)(arg0 + 0x25C) |= 1;
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (*(*(u32 **)(arg0 + 0x214)) & 0x10000) {
            *(u8 *)(arg0 + 7) = 2;
            *(u16 *)(arg0 + 0x2B6) = 0;
            if (func_80032e74(arg0, *(s32 *)(pl + 0x28), *(s32 *)(pl + 0x30), 0x40) != 0) {
                *(u16 *)(arg0 + 0x2B6) = func_80032e74(arg0, *(s32 *)(pl + 0x28), *(s32 *)(pl + 0x30), 0x10);
            }
        }
        break;
    case 2:
        *(u8 *)(arg0 + 7) = 3;
        *(s32 *)(arg0 + 0x1E8) = 0x0B000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x2B6);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if ((*(*(u32 **)(arg0 + 0x214)) & 0x10000) && (ovl30_8016760c(arg0, 4) != 0)) {
            if (*(s16 *)(pl + 0x1F2) < 0x14) {
                if (!(func_80033144(arg0, pl) & 0xFF)) {
                    *(s16 *)(arg0 + 6) = 0x100;
                    func_80077d18(4, arg0);
                    return;
                }
            }
            if (func_80059e00(0xA, 0) != 2) {
                ovl30_80167598(func_80033144(arg0, &D_800e1130) & 0xFF);
            } else {
                ovl30_801675ec();
            }
            func_80077d18(0xD, arg0);
            ovl30_80167374(arg0, 6, 1);
        }
        if (*(*(u32 **)(arg0 + 0x214)) & 0x20000) {
            *(u8 *)(arg0 + 7) = 4;
        }
        break;
    case 4:
        *(u8 *)(arg0 + 7) = 5;
        *(s32 *)(arg0 + 0x1E8) = 0x0C000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)(arg0 + 5) = 2;
            *(s16 *)(arg0 + 6) = 0;
            *(s8 *)(arg0 + 0x2B4) = 0;
            *(s8 *)(arg0 + 0x2B8) = 0x3C;
            func_80077d18(0xA, arg0);
            ovl30_80163824(arg0);
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

void ovl30_8016410c(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_800334c8();
    extern u32 func_80033604(void);
    extern void func_80033648(void *);
    extern s32 func_80089d54();
    extern void ovl30_80167374(void *, s32, u8);
    extern GlobalC76B0 D_800c76b0;
    extern PlayerE1130 D_800e1130;

    u32 flags;
    u32 i;

    if (*(u8 *)(arg0 + 7) == 0) {
        *(u32 *)arg0 |= 2;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u8 *)(arg0 + 7) = 1;
        D_800e1130.f250 = arg0;
        D_800e1130.f224 = *(u32 *)(arg0 + 0x224);
        D_800e1130.f04 = 0x06000000;
        D_800e1130.f228 = *(u32 *)(arg0 + 0x228);
        D_800e1130.f26F |= 0x80;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1130.f66 = *(u16 *)(arg0 + 0x66) + 0x800;
        D_800e1130.f00 |= 0x4A;
        *(s8 *)(arg0 + 0x2C4) = 1;
        *(s8 *)(arg0 + 0x2C5) = 1;
        *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x930) = 0xF0F3F;
        D_800c76b0.f19A3C |= 0x04000100;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        *(s16 *)(arg0 + 6) = 0x200;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    flags = *(*(u32 **)(arg0 + 0x214));
    if (flags & 0x100000) {
        if ((0x5FFA >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 6, func_80033604() & 1);
        }
        if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 6, 9);
        }
    }
    if (flags & 0x400000) {
        for (i = 0xE; i < 0x11; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
        for (i = 0x14; i < 0x17; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
    }
    if (flags & 0x200000) {
        ovl30_80167374(arg0, 0xF, 1);
        ovl30_80167374(arg0, 0x15, 1);
        if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 0xE, 0);
            ovl30_80167374(arg0, 0x10, 0);
            ovl30_80167374(arg0, 0x14, 0);
            ovl30_80167374(arg0, 0x16, 0);
        }
    }
}

void ovl30_801643cc(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(0xA, arg0);
        return;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xFF00;
        }
        func_80032b5c(arg0, 0);
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0xF);
        return;
    }
}

void ovl30_801644e4(void *arg0) {
    ((s32 (*)()) (&ovl30_D_80167e40)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl30_80164518(Work_u22 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80040bb4(s32);
    extern void func_80077d18(s32, Work_u22 *);
    extern s32 func_80089d54(Work_u22 *, s32, s32, s32);
    extern void ovl30_80165e14(Work_u22 *, s32);

    s32 dx, dz;

    switch (arg0->f04.b.b3) {
    case 0:
        dx = 0x1388 - arg0->f28;
        dz = -0x40D8 - arg0->f30;
        {
            s32 dist2 = dx * dx + dz * dz;
            arg0->f04.b.b3 = 1;
            arg0->f1E8 = 0x0D000F00;
            arg0->f1E0 = func_80040bb4(dist2) / 17;
        }
        arg0->f1E2 = -0x54A;
        arg0->f1E4 = 0;
        arg0->f2B6 = func_80032d14(arg0->f28, arg0->f30, 0x1388, -0x40D8);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
    case 1:
        ovl30_80165e14(arg0, 0x80);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x10000) {
            arg0->f04.b.b3 = 2;
            arg0->f2BD = 1;
            arg0->f207 = 0;
            arg0->f00 |= 8;
            arg0->f26F |= 0x80;
            func_80077d18(6, arg0);
            func_80052c6c(8, 0x64, 0);
        }
        break;
    case 2:
        func_80032bd8(arg0, 0, 0);
        if (arg0->f207 == 0 && func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f207 = 1;
            arg0->f00 |= 0x400;
        }
        arg0->f1E2 += 0x50;
        if (arg0->f1E2 >= 0 && arg0->f2C >= -0x1770) {
            arg0->f04.h.h2 = 0x100;
            arg0->f28 = 0x1388;
            arg0->f2C = -0x1770;
            arg0->f30 = -0x40D8;
            func_80077d18(7, arg0);
            arg0->f2CF = 0x1C;
            arg0->f2CE = 7;
            func_80052c6c(8, 0x64, 0);
        }
        break;
    }
    arg0->f1A2 = arg0->f2C / 1800;
}

void ovl30_80164784(void *arg0, s32 arg1, s32 arg2) {
    extern void func_800334c8();
    extern s32 func_80040bb4();
    extern s32 func_80089d54();
    extern GlobalC76B0_u23 D_800c76b0;

    s32 dx;
    s32 dz;
    s32 v;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        dx = 0x1388 - D_800c76b0.f_19AA8;
        dz = -0x40D8 - D_800c76b0.f_19AB0;
        *(u16 *)((u8 *)arg0 + 0x1F4) = func_80040bb4(dx * dx + dz * dz) >> 4;
        *(u16 *)((u8 *)arg0 + 0x1AA) |= 0x4400;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    v = *(s16 *)((u8 *)arg0 + 0x1E0);
    if (v < 0) {
        v = -v;
    }
    *(s16 *)((u8 *)arg0 + 0x1F4) -= v;
    if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}
