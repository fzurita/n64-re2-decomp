/* Merged Pure-C TU: ovl17/ovl17_mod_02 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A7A];
    u16 unk_19A7A;
} GlobalC76B0;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s16 f8;
    u16 fA;
} Entry12;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x94];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
} Entry8;
typedef struct {
    Entry8 e[2];
} Table16;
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
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
} Work_u3;
typedef struct Work_u4 Work_u4;
struct Work_u4 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[5];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s16 f2B4;
    s16 f2B6;
    u8 pad2B8[0x1B];
    u8 f2D3;
};
typedef struct {
    u8 pad00[0x19D3C];
    Work_u4 *f19D3C;
} GState;
typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x74];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    u16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work_u6;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0_u7;

extern Entry12 ovl17_D_80167de8[];
extern Table16 ovl17_D_80167c00;
extern s32 ovl17_D_80167e0c;

extern void ovl17_8016224c();
extern void ovl17_801669f8(void *, s32);
extern void func_80032dbc(Work_u4 *, s32, s32, s32);
extern s32 func_80032e74(Work_u4 *, s32, s32, s32);
extern s32 ovl17_8016741c(Work_u4 *, s32, s32);
extern s32 func_80033648();
extern void func_80077d18(s32, void *);
extern s16 ovl17_801645e8(void *);
extern s32 func_80032d14();
extern s32 func_80040e58();
extern s32 func_8004276c();
s32 ovl17_80162c2c(Work_u6 *arg0, s32 arg1, s32 arg2);

void ovl17_80162310(void *arg0) {
    extern s32 func_80033604(void);
    extern s16 ovl17_80166b04();
    extern GlobalC76B0 D_800c76b0;

    s16 s2;
    u16 s1;

    ovl17_8016224c(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = ovl17_80166b04(arg0, 0x80);
    ovl17_80166b04(arg0, 0x100);
    if (ovl17_80166b04(arg0, 0x400) != 0 && s1 < 0x1F40U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
    }
    if (D_800c76b0.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (func_80033604() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 < 0x1D4CU && s2 == 0 && s1 > 0xBB8U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
        }
        if (s1 < 0x1770U && s2 == 0 && s1 > 0x3E8U) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}

void ovl17_80162454(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);
    extern s32 ovl17_80166b04(void *, s32);
    extern void ovl17_80167938(void *);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        {
            s32 mot = ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f0;
            *((u8 *)arg0 + 6) = 1;
            arg0->f1E4 = 0;
            arg0->f1E8 = (mot << 24) + 0x300;
        }
        arg0->f1F4 = func_80033604() & 0x2E;
    case 1:
        arg0->f66 += ovl17_80166b04(arg0, ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f6);
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        ovl17_801669f8(arg0, 1);
        arg0->f1F6 = arg0->f1E0;
        arg0->f1E0 += ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].fA;
        if (--arg0->f1F4 == -1 || (arg0->f2BE == 0 && (arg0->f2D3 ? (arg0->f290 & 0x3FFFFFFF) < 1500 : arg0->f28C < 1500))) {
            arg0->f4 = 0x01000000;
        }
        break;
    }
    func_80032b5c(arg0, arg0->f2B6);
}

void ovl17_80162600(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern s32 ovl17_80167938();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((func_80033604() & 0xFF) + 0xA) & 0x3F);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x18U;
        if (func_80033604() & 1) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = -0x18U;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void ovl17_801626fc(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80089d54(Work_u3 *, s32, s32, s32);
    extern s16 ovl17_80166b04(Work_u3 *, s16);
    extern void ovl17_80167938(Work_u3 *);

    Table16 tbl = ovl17_D_80167c00;
    s16 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = (tbl.e[arg0->f04.b.b1 - 5].f00 << 24) + 0x300;
        arg0->f04.b.b2 = 1;
        arg0->f1F6 = (func_80033604() & 0x1F) + 0x3C;
    case 1:
        d = ovl17_80166b04(arg0, tbl.e[arg0->f04.b.b1 - 5].f06);
        arg0->f66 += d;
        arg0->f1F6--;
        if (arg0->f1F6 == -1 || d == 0) {
            arg0->f04.b.b2 = 2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        break;
    case 2:
        arg0->f04.w = 0x01000000;
        break;
    }
}

void ovl17_8016285c(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u4 *, s32);
    extern u32 func_80033604(void);
    extern s32 func_80089d54(Work_u4 *, s32, s32, s32);
    extern void ovl17_80167938(Work_u4 *);
    extern GState D_800c76b0;
    extern Work_u4 D_800e1130;

    Work_u4 *target;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x04000300;
        arg0->f04.b.b2 = 1;
        arg0->f1E4 = 0;
    case 1:
        {
            s32 r = func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f1E0 = 0x64;
            arg0->f04.b.b2 += r;
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
        arg0->f04.b.b2 = 3;
    case 3:
        {
            s16 d = func_80032e74(arg0, target->f28, target->f30, 0x40);
            arg0->f66 += d;
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (d == 0) {
                arg0->f04.b.b2 = 4;
            }
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 4:
        arg0->f1E8 = 0x05000300;
        arg0->f04.b.b2 = 5;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0xA;
        arg0->f1E0 = 0x12C;
    case 5:
        {
            s32 flag = 0;
            func_80032dbc(arg0, target->f28, target->f30, 0x10);
            func_80032b5c(arg0, arg0->f2B6);
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (--arg0->f1F4 == -1 || arg0->f0D != 0xFF || (arg0->f1AC & 1) ||
                func_80032e74(arg0, target->f28, target->f30, 0x200) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                arg0->f04.b.b2 = 6;
            }
            if (ovl17_8016741c(arg0, 0x5DC, 0x10CC) != 0) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 6:
        arg0->f1E8 = 0x07000300;
        arg0->f1E0 = 0x64;
        arg0->f04.b.b2 = 7;
    case 7:
        func_80032b5c(arg0, arg0->f2B6);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 8:
        arg0->f04.w = 0x01000000;
        arg0->f2B4 = 0xF;
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_80162b2c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl17_801671ec();
    extern s32 ovl17_80167938();

    u8 pad[4];
    u8 temp_v1;
    (void)pad;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000300;
        ovl17_801671ec(arg0, (*(u8 *)((s8 *)(arg0) + (0x2BE))) + 8, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x2B6)))));
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
block_10:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0xF;
        }
        break;
    case 2:
        goto block_10;
    }
    ovl17_80167938(arg0);
    func_80033648(arg0);
}

s32 ovl17_80162c2c(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl17_801671ec(void *, s32, s32);

    s32 id;

    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x0A000300;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (*arg0->f214 & 0x10000) {
            arg0->f7 = 2;
            func_80077d18(3, arg0);
            if (arg0->f2BE < 2) {
                ovl17_801671ec(arg0, arg0->f2BE + 8, (s16)(arg0->f66 + arg0->f2B6));
            } else {
                if ((arg0->f2D3 != 0) ? ((arg0->f290 & 0x3FFFFFFF) < 3000) : (arg0->f28C < 3000)) {
                    id = 0x89;
                } else {
                    id = 0x88;
                }
                ovl17_801671ec(arg0, id, ovl17_801645e8(arg0));
            }
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f7 = 3;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

void ovl17_80162d9c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033604(void);
    extern s32 func_80089d54();
    extern s32 ovl17_80166b04();
    extern GlobalC76B0_u7 D_800c76b0;
    extern s32 D_800e1130;

    MATRIX sp10;
    SVECTOR sp30;
    void *a3;
    s32 s0;

    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        a3 = D_800c76b0.unk_19D3C;
    } else {
        a3 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x08000300;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        sp30.vy = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32));
        sp30.vx = 0;
        { s32 r1 = func_80033604(); s32 r2 = func_80033604(); s32 t = (r1 & 0xFF) + 0x380; sp30.vy += t + ((r2 & 1) << 0xB); }
        sp30.vz = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = sp30.vy;
        func_80040e58(&sp30, &sp10);
        sp30.vx = (func_80033604() & 0x3F) + 0x190;
        sp30.vy = 0;
        sp30.vz = 0;
        func_8004276c(&sp10, &sp30, (s8 *)arg0 + 0x1E0);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += ovl17_80166b04(arg0, 0x60);
        func_80032b5c(arg0, *(s16 *)((s8 *)arg0 + 0x2B6) + *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x2B6));
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s16 *)((s8 *)arg0 + 0x2BA) = 0;
        break;
    }
}

void ovl17_80162f40(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e0c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80162f74(void *arg0) {
    extern s32 func_80033604(void);
    extern s16 ovl17_80166b04();
    extern GlobalC76B0 D_800c76b0;

    s16 s2;
    u16 s1;

    ovl17_8016224c(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = ovl17_80166b04(arg0, 0x80);
    ovl17_80166b04(arg0, 0x100);
    ovl17_80166b04(arg0, 0x400);
    if (D_800c76b0.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (func_80033604() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 > 0xBB8U && s1 < 0x1D4CU) {
            if (s2 != 0) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            } else if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            }
        }
        if (s1 < 0xBB8U && s2 == 0) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}
