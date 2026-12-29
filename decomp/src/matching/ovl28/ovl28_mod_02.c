/* Merged Pure-C TU: ovl28/ovl28_mod_02 (35 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    s16 pad0E;
    s16 f10;
} Sub120;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xD9];
    s8 f111;
    s8 f112;
    u8 pad113[0x9];
    s16 f11C;
    s16 f11E;
    Sub120 *f120;
    s16 f124;
} Part;
typedef struct {
    u8 pad00[0x2B5];
    u8 f2B5;
} Work;
typedef struct {
    u8 pad0[0x120];
    s16 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work28;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} USVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u17;
typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GlobalC76B0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u18;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u18;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x13];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x42];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x48];
    u16 f2B8;
    u8 pad2BA[2];
    s8 f2BC;
    s8 f2BD;
    u8 pad2BE[5];
    s8 f2C3;
} Work_u18;
typedef struct { u8 pad[0x19A5C]; s32 f19A5C; } S_c76b0;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u24;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part_u26;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[0x48];
    Part_u26 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x212];
    s16 f19C72;
} GState;
typedef struct {
    u8 raw[7];
} Chunk7;
typedef struct {
    u8 raw[15];
} Chunk15;
typedef union {
    s16 s;
    struct {
        s8 hi;
        s8 lo;
    } b;
} S16Split;
typedef struct { u8 b[5]; } S5;
typedef struct { u8 b[3]; } S3;
typedef struct { u8 b[6]; } S6;

extern void (*ovl28_D_80169040[])(void *);
extern s8 ovl28_D_80168fe8[];
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;
extern s32 D_800e9028;
extern u8 ovl28_D_8016904c[];
extern s32 D_800e1130;
extern s32 D_800e1134;
extern s32 D_800e1158;
extern s32 ovl28_D_80169060;
extern s32 ovl28_D_80169068;
extern s32 D_800eb290;
extern Chunk7 ovl28_D_80168e7c;
extern Chunk15 ovl28_D_80168d60;
extern s8 ovl28_D_80168f44;
extern s8 ovl28_D_80168f45;
extern S16Split ovl28_D_80168f46;
extern S16Split ovl28_D_80168f48;
extern s16 ovl28_D_80168f4a;
extern s16 ovl28_D_80168f4c;
extern S5 ovl28_D_80168e84;
extern S3 ovl28_D_80168e8c;
extern S6 ovl28_D_80168e90;
extern void (*ovl28_D_8016906c[])(void *);

extern void ovl28_80162624(void *, s32, s32);
extern s32 ovl28_8016435c();
extern void func_80032dbc(Work_u18 *, s32, s32, s32);
extern s32 func_80032e74(Work_u18 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, u32, SVECTOR_u18 *);
extern void func_80035b84(Work_u18 *);
extern void func_80059e00(s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800341f4(s32, s16, s16, s32);
extern s32 func_800424ec();
void ovl28_8016665c(void *arg0, s32 arg1, s32 arg2);
void ovl28_8016676c(void *arg0);
void ovl28_8016684c(void *arg0);
void ovl28_801669dc(void *arg0);
void ovl28_80166b14(void *arg0);
void ovl28_80166ca4(Work28 *arg0);
void ovl28_80167990(Work_u18 *arg0, s32 arg1, s32 arg2);
void ovl28_80168cb4(void *arg0, s32 arg1);

void ovl28_801658dc(void *arg0) {
    ovl28_D_80169040[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0);
}

void ovl28_80165910(s32 arg0, s32 *arg1) {
    *arg1 |= 0x4000;
}

void ovl28_80165920(Work *arg0, Part *arg1) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR *);
    extern void func_80066288(Work *, Part *);

    SVECTOR vec;

    switch (arg0->f2B5) {
    case 0:
        arg1->f11C = 0x1000;
        arg0->f2B5 = 1;
        arg1->f112 = 1;
        arg1->f11E = (func_80033604() & 3) + 1;
        arg1->f111 = 0x1E;
        arg1->f00 &= ~0x4000;
    case 1:
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 2;
            arg1->f111 = 0x3C;
        }
        break;
    case 2:
        arg1->f124 -= 0x14;
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 3;
        }
        break;
    case 3:
        arg1->f124 -= 0x200;
        if (arg1->f124 < 0) {
            arg0->f2B5 = 4;
            arg1->f00 |= 0x4000;
        }
        break;
    case 4:
        break;
    }

    arg1->f120->f0C = 0x1000 - arg1->f11C;
    arg1->f120->f10 = arg1->f11C;
    func_80066288(arg0, arg1);
    arg1->f11C += arg1->f112 * 0x400;

    vec.vx = 0x10;
    vec.vy = 0x70;
    vec.vz = 0;

    if (arg0->f2B5 < 4) {
        if (--arg1->f11E == -1) {
            arg1->f112 *= -1;
            arg1->f11E = (func_80033604() & 3) + 1;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C < 0) {
            arg1->f112 = 1;
            arg1->f11E = (func_80033604() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C > 0x1000) {
            arg1->f112 = -1;
            arg1->f11E = (func_80033604() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
    }
}

void ovl28_80165bc0(void) {

}

void ovl28_80165bc8(void) {

}

void ovl28_80165bd0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80066288();
    extern s32 func_80089d54();

    s32 temp_s0;
    s32 temp_s1;
    u8 temp_v1;
    Part178 *p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        func_800334c8(arg0, temp_s0, temp_s1, 0);
        func_80089d54(arg0, temp_s0, temp_s1, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;

    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        break;
    }
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 1;
    p->f120[6] = 0x1000 - ovl28_D_80168fe8[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    func_80066288(arg0, p);
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 2;
    p->f120[6] = 0x1000 - ovl28_D_80168fe8[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    func_80066288(arg0, p);
}

void ovl28_80165dcc(void) {

}

void ovl28_80165dd4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80066288();
    extern s32 func_80089d54();

    u8 *p;
    s32 i;
    s32 temp_s0;
    s32 temp_s1;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        i = 0x10;
        p = (*(u8 **)((s8 *)(arg0) + (0x234)));
        do {
            i -= 1;
            *(s32 *)p |= 0x4000;
            p += 0x178;
        } while (i != 0);
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x758)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x8D0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0xEB0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1028)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x11A0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1318)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1490)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1608)) &= ~0x4000;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = 0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10)) = 0x1000;
        func_80066288(arg0, p);
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        func_800334c8(arg0, temp_s0, temp_s1, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, temp_s0, temp_s1, 0x80));
        func_80032b5c(arg0, 0);
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        }
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            func_80089d54(arg0, arg1, arg2, 0x80);
        }
        break;
    case 6:
        break;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
        u8 *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = *(u8 **)(p + 0x120);
        *(u16 *)(m + 0x10) = (u16)(*(u16 *)(m + 0x10) - ((*(s8 *)((s8 *)(arg0) + (0x207))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x207))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) + 1);
        }
        if (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10) < 0) {
            *(s16 *)((*(u8 **)(p + 0x120)) + 0x10) = 0;
        }
        func_80066288(arg0, p);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x20) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = 0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x40) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = -0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x80) {
        ovl28_D_80168f4e = 0;
        ovl28_D_80168f4f = 0;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x100) {
        u8 *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = *(u8 **)(p + 0x120);
        *(u16 *)(m + 0x10) = (u16)(*(u16 *)(m + 0x10) + ((*(s8 *)((s8 *)(arg0) + (0x206))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x206))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) + 1);
        }
        if (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10) >= 0x1001) {
            *(s16 *)((*(u8 **)(p + 0x120)) + 0x10) = 0x1000;
        }
        func_80066288(arg0, p);
    }
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (ovl28_D_80168fe8[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    func_80066288(arg0, p);
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x2F0;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (ovl28_D_80168fe8[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    func_80066288(arg0, p);
}

void ovl28_8016623c(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s16, s16, s16, s16);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, void *);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
    extern void func_80077d18(s32, void *);
    extern GameState D_800c76b0;

    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    u8 *p;

    if (*(u8 *)(arg0 + 6) == 0) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        func_80040e58(&sv, &mat);

        sv.vx = 100;
        sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
        sv.vz = 0x80 - (func_80033604() & 0xFF);
        if ((*(u8 *)(arg0 + 0x26E) % 3) == 0) {
            sv.vx = 100;
            sv.vy = 0x3BC - ((func_80033604() & 0xFF) * 2);
        }
        func_8004276c(&mat, &sv, &sv);

        sv.vx += *(s16 *)(p + 0x4E);
        sv.vy += *(s16 *)(p + 0x52);
        sv.vz += *(s16 *)(p + 0x56);

        if (*(u8 *)(arg0 + 5) != 0x10) {
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sv);
            sv.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }

        *(s8 *)(arg0 + 0x2BC) = 1;
        *(s8 *)(arg0 + 0x2BD) = 0;

        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl28_801669dc(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0x10 && *(u8 *)(arg0 + 0x2C8) == 0) {
            ovl28_8016676c(arg0);
            *(u8 *)(arg0 + 0x2C8) = 0x2D;
        }
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C3) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 4) && *(s16 *)(arg0 + 0x1F2) < 200) {
            *(u8 *)(arg0 + 0x2B5) = 50;
            *(u16 *)(arg0 + 0x2B8) |= 4;
        }
        if (*(u16 *)(arg0 + 0x2B8) & 0x80) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl28_8016665c(arg0, arg1, arg2);
            return;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 1)) {
            if (*(u8 *)(arg0 + 5) == 9) {
                *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1] >> 1;
                if (*(u8 *)(arg0 + 0x26E) < 3) {
                    *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1] >> 1;
                }
            } else {
                *(u8 *)(arg0 + 0x2B5) += ovl28_D_8016904c[*(u8 *)(arg0 + 5) - 1];
            }
            if (!(*(u16 *)(arg0 + 0x2B8) & 2)) {
                *(u16 *)(arg0 + 0x2B8) |= 2;
                *(s8 *)(arg0 + 0x2B4) = 0xF;
            }
        }
        if (*(u8 *)(arg0 + 0x2B5) < 12) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl28_80162624(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x2B5) = 0;
        *(s8 *)(arg0 + 0x2B4) = 0;
        *(u16 *)(arg0 + 0x2B8) &= 0xFFFD;
    }
    ovl28_8016665c(arg0, arg1, arg2);
}

void ovl28_8016665c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033144();
    extern s32 func_800334c8();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((0xA - (func_80033144(arg0, &D_800e1130) & 0xFF)) << 0x18) + 0x300);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) | 0x80);
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0xB) {
            func_80077d18(0, arg0);
        }
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01080000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0xFF7F);
            func_80077d18(7, arg0);
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl28_8016676c(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
}

void ovl28_8016684c(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0xEE8, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x4A0, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x4A0, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0xA80, 0);
}

void ovl28_801669dc(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x13E8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x830) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x328, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x38, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1640, 0);
}

void ovl28_80166b14(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1B0, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x4A0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x790, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xBF8, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x328, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x38, 0);
}

void ovl28_80166ca4(Work28 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR *);

    SVECTOR sv;
    u8 *p;
    u8 *q;

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0xFE28 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x38, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x1350, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0xA80, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x618, &sv);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x1B0, (SVECTOR *)0);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0xEE8, (SVECTOR *)0);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x618, (SVECTOR *)0);
}

void ovl28_80166fec(u8 *arg0) {
    extern s32 func_80032d14(s16, s16, s16, s16);
    extern u32 func_80033604(void);
    extern s32 func_80037780();
    extern void func_80040e58(void *, void *);
    extern s32 func_8004276c();
    extern GameState D_800c76b0;

    SVECTOR sp10;
    SVECTOR sp18;
    USVECTOR sp20;
    MATRIX sp28;
    u16 ang;

    switch (*(u8 *)(arg0 + 0x2C3)) {
    case 0:
        break;
    case 1:
        *(u8 *)(arg0 + 0x2C3) = 2;
        *(s8 *)(arg0 + 0x2C4) = 0;
        *(u16 *)(arg0 + 0x2C6) = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
    case 2:
        sp10.vx = 0;
        ang = *(u16 *)(arg0 + 0x2C6);
        sp10.vz = 0;
        sp10.vy = ang;
        func_80040e58(&sp10, &sp28);
        sp10.vx = -(*(s8 *)(arg0 + 0x2C4) * 0x64);
        sp10.vy = 0xC8;
        func_8004276c(&sp28, &sp10, &sp18);
        sp10.vx = -0x64;
        sp10.vy = -0x1F4;
        sp10.vz = 0;
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
            sp10.vy = 0x1F4;
        }
        func_8004276c(&sp28, &sp10, &sp20);
        {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx;
            sp10.vy = *(u16 *)(p + 0x342) + sp18.vy;
            sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz;
        }
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(sp20.vx + (*(s16 *)(arg0 + 0x2A) + sp18.vx)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(sp20.vz + (*(s16 *)(arg0 + 0x32) + sp18.vz)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        if (*(s8 *)(arg0 + 0x2C4) == 1) {
            s16 ang2 = ang + 0x800;
            func_80037780(0x217D0, ang2, &D_800e9028, &sp10);
            func_80037780(0x20C18, ang2, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + (sp20.vx * 2);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + (sp20.vz * 2);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 3)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 3)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + (sp20.vx * 4);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + (sp20.vz * 4);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 5)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 5)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 6);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 6);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 7)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 7)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x1E)), (s16)ang, &D_800e9028, &sp10);
        }
        if ((*(s8 *)(arg0 + 0x2C4))++ >= 0x11) {
            *(u8 *)(arg0 + 0x2C3) = 0;
        }
        break;
    }
}

void ovl28_80167678(void) {

}

void ovl28_80167680(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14();
    extern u32 func_80033604(void);
    extern s32 func_80037780();
    extern s32 func_80040e58();
    extern s32 func_8004276c();
    extern s32 func_80077d18();
    extern GlobalC76B0 D_800c76b0;

    SVECTOR_u17 sp10;
    MATRIX sp18;
    u16 ang;
    u8 *p;

    if ((*(u16 *)(arg0 + 0x2B8) & 0x10) && (*(u8 *)(arg0 + 6) == 0)) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AAA, D_800c76b0.f19AB2);
        sp10.vx = 0;
        sp10.vy = ang;
        sp10.vz = 0;
        func_80040e58(&sp10, &sp18);
        sp10.vx = 0x64;
        sp10.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp10.vz = 0x80 - (func_80033604() & 0xFF);
        if (!((*(u8 *)(arg0 + 0x26E) % 3U) & 0xFF)) {
            sp10.vx = 0x64;
            sp10.vy = 0x3BC - ((func_80033604() & 0xFF) * 2);
        }
        func_8004276c(&sp18, &sp10, &sp10);
        sp10.vx += *(s16 *)(p + 0x4E);
        sp10.vy += *(s16 *)(p + 0x52);
        sp10.vz += *(s16 *)(p + 0x56);
        if (*(u8 *)(arg0 + 5) != 0x10) {
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sp10);
            sp10.vy -= ((u8)(func_80033604() & 0x3F)) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sp10);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl28_801669dc(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C3) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 0x10) {
            ovl28_8016676c(arg0);
        }
        *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
        if (*(u16 *)(arg0 + 4) == 0x109) {
            ovl28_8016435c(arg0, arg1, arg2);
            return;
        }
    }
    ovl28_80167990(arg0, arg1, arg2);
}

void ovl28_80167990(Work_u18 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u18 *, s32);
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern u32 func_80033144(Work_u18 *, void *);
    extern void func_800334c8(Work_u18 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u18 *);
    extern s32 func_80089d54(Work_u18 *, s32, s32, s32);
    extern GameState_u18 D_800c76b0;

    SVECTOR_u18 sv1;
    SVECTOR_u18 sv2;
    MATRIX mat;

    arg0->f1F2 = 0;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = ((0xA - (func_80033144(arg0, &D_800e1130) & 0xFF)) << 0x18) + 0x300;
        arg0->f2BC = 2;
        arg0->f06 = 1;
        arg0->f2BD = 0;
        arg0->f26F |= 0x80;
        arg0->f2B8 |= 0x11;
        func_80035b84(arg0);
        if (arg0->f26E < 3) {
            if (arg0->f05 == 9) {
                ovl28_801669dc(arg0);
            }
            if (arg0->f05 == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (arg0->f05 == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (arg0->f05 == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (arg0->f05 == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if ((u32)(arg0->f05 - 5) < 2U) {
            arg0->f2C3 = 1;
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8.w = 0x11000700;
            arg0->f06 = 2;
            arg0->f26F &= 0x7F;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032b5c(arg0, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x04210300;
            arg0->f06 = 3;
            func_800334c8(arg0, arg1, arg2, 0);
            arg0->f207 = 0;
            func_80077d18(3, arg0);
        }
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)&arg0->f04 = 0x01090000;
        }
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 == 0x2E && arg0->f207 == 0) {
            arg0->f1E8.w = 0x08000300;
            arg0->f207 = 1;
        }
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
            if (arg0->f207 != 0) {
                if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400) != 0) {
                    arg0->f66 += 0x80;
                }
            }
            sv1.vx = 0x1F4;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 0x44C;
            sv2.vy = 0x183;
            sv2.vz = 0;
            ovl28_80168cb4(arg0, &mat);
            hit = 0;
            if (func_8003307c(&mat, &D_800e1158, 0x384U, &sv1) != 0 ||
                func_8003307c(&mat, &D_800e1158, 0x384U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.s18000.f1CEF == 0) {
                s32 ang = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
                s16 dir = ang - 0x400;
                s32 diff = ((D_800c76b0.s18000.f1AE6 - dir) + 0x400) & 0xFFF;
                u8 back = diff < 0x800;
                if (arg0->f207 != 0) {
                    back = diff >= 0x800;
                    dir = ang - 0xC00;
                }
                func_80059e00(0x1E, 1);
                D_800e1134 = ((back + 4) << 0x10) + 0x02000000;
                if (back == 0) {
                    D_800c76b0.s18000.f1AE6 = dir + 0x800;
                }
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = arg0->f224;
                D_800c76b0.s18000.f1CA8 = arg0->f228;
                func_80077d18(6, arg0);
            }
        }
        break;
    }
}

void ovl28_80167e24(void *arg0) {
    ((s32 (*)()) (&ovl28_D_80169060)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl28_80167e58(void) {

}

void ovl28_80167e60(void) {

}

void ovl28_80167e68(void *arg0) {
    ((s32 (*)()) (&ovl28_D_80169060)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl28_80167e9c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern f32 func_80077adc();
    extern s32 func_80089d54();
    extern S_c76b0 D_800c76b0;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 5) << 0x18) + 0x300;
        D_800c76b0.f19A5C |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        if (*(u8 *)((s8 *)arg0 + 5) == 0) {
            func_80077adc(0x04000001, (s8 *)arg0 + 0x28);
        } else {
            func_80077adc(0x04010001, (s8 *)arg0 + 0x28);
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
            *(s8 *)((s8 *)arg0 + 0x25C) = 0;
            *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl28_80167fc8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80077adc();
    extern s32 func_80089d54();
    extern GlobalC76B0_u24 D_800c76b0;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0: {
        s32 v = 1 | (s32)(((u32)arg0 << 1) & 1U);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01060300;
        *(u8 *)((s8 *)arg0 + 6) = v;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x320;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        D_800c76b0.unk_19A5C |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = v;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        func_80077adc(0x04010001, (s8 *)arg0 + 0x28, v);
    }
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x96;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        }
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((s8 *)arg0 + 6) = 3;
    case 3:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x14;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
        D_800c76b0.unk_19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}

void ovl28_8016816c(void *arg0) {
    ((s32 (*)()) (&ovl28_D_80169068)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl28_801681a0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, s32);
    extern void func_80077adc(s32, void *);
    extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
    extern GState D_800c76b0;

    Part_u26 *p;

    switch (arg0->f06) {
        case 0:
            arg0->f1E8.word = 0x07000300;
            arg0->f06 = 1;
            D_800c76b0.f19A5C |= 0x40;
            arg0->f25C = 1;
            arg0->f26F |= 0x80;
            D_800c76b0.f19C72 = -1;
            func_80037780(0x21000, arg0->f66, arg0->f234[8].f38, 0);
            func_80077adc(0x04020001, arg0->f28);
            func_80052bd0(2, 0);
            func_80052c6c(10, 250, 0);
            func_80052d10(30, 250, 80, 10);
            func_80052bd0(2, 55);
            func_80052bd0(3, 60);
            func_80052bd0(3, 66);
            func_80052bd0(8, 75);
            func_80052c6c(30, 120, 45);
            func_80052d10(30, 120, 0, 75);
            func_80052c6c(5, 250, 170);
            func_80052d10(60, 250, 0, 175);
        case 1:
            if (arg0->f1E8.bytes.b1 == 0x17) {
                func_80077adc(0x04030001, arg0->f28);
            }
            if (arg0->f1E8.bytes.b1 < 10) {
                p = &arg0->f234[0];
                func_80037780(((func_80033604() & 1) << 16) | 0x1000, arg0->f66, p->f38, 0);
                p = &arg0->f234[0];
                func_80037780(((func_80033604() & 1) << 16) | 0x1000, arg0->f66, p[8].f38, 0);
            }
            if (arg0->f1E8.bytes.b1 == 5) {
                p = &arg0->f234[8];
                p->f00 |= 0x80;
                p->f130 = 0x40;
                p->f134 = 0x202030;
                p = &arg0->f234[0];
                p->f130 = 0x80;
                p->f134 = 0x101030;
                p->f00 |= 0x80;
            }
            if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f06 = 2;
                arg0->f00 |= 2;
            }
            break;
        case 2:
            break;
    }
}

void ovl28_8016841c(s32 arg0, s32 arg1) {
    s16 old_x = ovl28_D_80168f4a;
    s16 old_y = ovl28_D_80168f4c;
    Chunk7 c7 = ovl28_D_80168e7c;
    Chunk15 c15 = ovl28_D_80168d60;
    s32 v;
    s16 dx, dy;

    if (ovl28_D_80168f44 > ovl28_D_80168f4e) {
        ovl28_D_80168f4a = -1;
    }
    if (ovl28_D_80168f44 < ovl28_D_80168f4e) {
        ovl28_D_80168f4a = 1;
    }
    if (ovl28_D_80168f45 > ovl28_D_80168f4f) {
        ovl28_D_80168f4c = -1;
    }
    if (ovl28_D_80168f45 < ovl28_D_80168f4f) {
        ovl28_D_80168f4c = 1;
    }
    if (-ovl28_D_80168f4a == old_x) {
        ovl28_D_80168f46.s = (ovl28_D_80168f46.s * 2) / 3;
    }
    if (-ovl28_D_80168f4c == old_y) {
        ovl28_D_80168f48.s = (ovl28_D_80168f48.s * 2) / 3;
    }
    if (ovl28_D_80168f44 == ovl28_D_80168f4e) {
        v = ovl28_D_80168f46.s;
        if (v < 0) v = -v;
        if (v < 3) {
            ovl28_D_80168f44 = ovl28_D_80168f4e;
            ovl28_D_80168f4a = 0;
            ovl28_D_80168f46.s = 0;
        }
    }
    if (ovl28_D_80168f45 == ovl28_D_80168f4f) {
        v = ovl28_D_80168f48.s;
        if (v < 0) v = -v;
        if (v < 3) {
            ovl28_D_80168f45 = ovl28_D_80168f4f;
            ovl28_D_80168f4c = 0;
            ovl28_D_80168f48.s = 0;
        }
    }
    old_x = ovl28_D_80168f44;
    old_y = ovl28_D_80168f45;
    ovl28_D_80168f46.s += ovl28_D_80168f4a;
    ovl28_D_80168f48.s += ovl28_D_80168f4c;
    ovl28_D_80168f44 += ovl28_D_80168f46.b.lo;
    ovl28_D_80168f45 += ovl28_D_80168f48.b.lo;
    if (ovl28_D_80168f44 > 20) {
        ovl28_D_80168f44 = 20;
    }
    if (ovl28_D_80168f44 < -17) {
        ovl28_D_80168f44 = -17;
    }
    if (ovl28_D_80168f45 > 20) {
        ovl28_D_80168f45 = 20;
    }
    if (ovl28_D_80168f45 < -17) {
        ovl28_D_80168f45 = -17;
    }
    dx = ovl28_D_80168f44 - old_x;
    dy = ovl28_D_80168f45 - old_y;
    func_800341f4(arg1, dy, dx, D_800eb290);
}

void ovl28_80168720(void *arg0, s32 arg1, s32 arg2) {
    S5 sp0 = ovl28_D_80168e84;
    S3 sp8 = ovl28_D_80168e8c;
    S6 sp10 = ovl28_D_80168e90;
    u8 temp_a2;
    u8 temp_v1;
    u8 *var_v0;

    var_v0 = (u8 *)(((*(u8 *)((s8 *)(arg0) + (0x2C1))) * 2) + arg2);
    temp_a2 = var_v0[0];
    if (temp_a2 != 0xFF) {
        temp_v1 = var_v0[1];
        if (temp_v1 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
            return;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) -= 1;
            return;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2C0))) = temp_v1;
        (*(u8 *)((s8 *)(arg0) + (0x2C2))) = temp_a2;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) += 1;
    }
}

void ovl28_801687f0(void *arg0) {
    ovl28_D_8016906c[(*(u8 *)((s8 *)(arg0) + (0x2BC)))](arg0);
}

void ovl28_80168824(void) {

}

void ovl28_8016882c(void *arg0, void *arg1) {
    extern s32 func_80033604(void);
    extern s32 func_80066288();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case 0:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0x1001) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0x1000;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            ovl28_D_80168f4f = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
            ovl28_D_80168f4e = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
        }
        break;
    case 1:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= *(u16 *)((s8 *)arg0 + 0x2BE);
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) < 0) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0;
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
            ovl28_D_80168f4f = 0;
            ovl28_D_80168f4e = 0;
        }
        break;
    }
    func_80066288(arg0, arg1);
}

void ovl28_80168984(void *arg0, void *arg1) {
    extern s32 func_80033604(void);
    extern s32 func_80066288();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case 0:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0xC01) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0xC00;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
        }
        break;
    case 1:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 2;
        }
        break;
    case 2:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) += 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) -= 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
        }
        break;
    }
    ovl28_D_80168f4f = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
    ovl28_D_80168f4e = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
    func_80066288(arg0, arg1);
}

s32 ovl28_80168b3c(void *arg0, void *arg1) {
    extern s32 func_80066288();

    switch (*(u8 *)((u8 *)arg0 + 5)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0x200;
        *(u8 *)((u8 *)arg0 + 5) = 1;
    case 1:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) += *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) > 0x624) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0xC0) {
                *(u8 *)((u8 *)arg0 + 5) = 2;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0xC0;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x180) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x180;
            }
        }
        break;
    case 2:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) += *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) < 0x200) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0x90) {
                *(u8 *)((u8 *)arg0 + 5) = 1;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x100) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        }
        break;
    }
    return func_80066288(arg0, arg1);
}

void ovl28_80168cb4(void *arg0, s32 arg1) {
    extern s32 func_80040e58();

    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    func_800424ec(temp_s1, temp_s2 + 8, arg1);
    func_800424ec(arg1, temp_s2 + 0x180, arg1);
    func_800424ec(arg1, temp_s2 + 0x2F8, arg1);
    func_800424ec(arg1, temp_s2 + 0x5E8, arg1);
    func_800424ec(arg1, temp_s2 + 0x760, arg1);
    func_800424ec(arg1, temp_s2 + 0x8D8, arg1);
}
