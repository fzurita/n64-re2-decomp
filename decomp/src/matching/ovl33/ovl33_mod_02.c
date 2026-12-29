/* Merged Pure-C TU: ovl33/ovl33_mod_02 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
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
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0x8];
    u8 f2BE;
} Work;
typedef struct {
    u8 b[4];
} Arr4;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[6];
    u16 f06;
    u16 f08;
    u16 f0A;
} InitRot;
typedef struct {
    u32 f00;
    u8 pad04[0x4A];
    u16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[4];
    s16 f5C;
    u8 pad5E[0xC6];
    s16 f124;
    u8 pad126[0x52];
} Part_u2;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x2D];
    Part_u2 *f234;
    u8 pad238[0x4C];
    s32 f284;
    u8 pad288[0x2C];
    u8 f2B4;
    s8 f2B5;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u8 pad2BC[2];
    s8 f2BE;
} Work_u2;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5D];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    s8 f2B5;
} EnemyWork;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 pad[3];
} PosEntry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CA4];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        u8 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState;
typedef struct {
    u32 f0;
    u8 pad4[0x120];
    s16 f124;
} SubWork;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5C];
    s16 f64;
    s16 f66;
    u16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    SubWork *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
} Work_u8;
typedef struct {
    u8 pad0[6];
    u8 f6;
} Work6;
typedef struct {
    u8 pad0[0x19D40];
    Work_u8 *f19D40;
} GlobalC76B0;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
} Table6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 pad1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState_u10;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u12;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1D38];
        u32 *f1D38[16];
    } s18000;
} GameState_u12;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    void *f234;
    u8 pad238[0x38];
    u16 f270;
    u8 pad272[0x42];
    u8 f2B4;
    s8 f2B5;
} Work_u14;
typedef struct {
    u8 pad00[0x124];
    s16 f124;
} SubWork_u14;
typedef struct {
    u8 pad00[0x19D38];
    u32 *f19D38[32];
} GState;

extern Arr4 ovl33_D_80166f84;
extern s32 D_800e1130;
extern s32 D_800e1134;
extern SVECTOR_u6 ovl33_D_801671f8[];
extern u16 ovl33_D_801671c0[];
extern Table6 ovl33_D_80167278[];

extern u32 func_80033604(void);
extern s32 func_80033144(void *, void *);
extern s32 func_80032dbc();
extern void func_80037780(s32, s32, void *, void *);
extern u32 func_800844e4(s32);

void ovl33_8016376c(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, Work *);
    extern s32 func_80089d54(Work *, s32, s32, s32);

    s32 pad[2];
    Arr4 tbl = ovl33_D_80166f84;
    Part *p = arg0->f234;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = tbl.b[arg0->f2B4] << 24;
        p->f00 |= 1;
        if (arg0->f2B4 == 1) {
            p->f00 |= 0x4000;
            arg0->f2B5 = 2;
        }
        arg0->f64 = 0;
        arg0->f66 = 0;
        arg0->f68 = 0;
        p->f124 = 0;
        break;
    case 1:
        arg0->st.b.f06 = 2;
        arg0->f2B5 = 1;
        func_80077d18(0, arg0);
    case 2:
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        p->f124 += 0x100;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
        }
        break;
    case 3:
        arg0->f1E8 = 0x700;
        arg0->f1F4 = 0;
        arg0->st.b.f06 = 4;
        func_80077d18(2, arg0);
        arg0->f2BE = 7;
    case 4:
        if (arg0->f1F4 < 5) {
            arg0->f28 -= arg0->f1F4 * 10;
        }
        if ((u16)(arg0->f1F4 - 6) < 0x1DU) {
            arg0->f28 += 10;
        }
        if (arg0->f1F4 == 0x24) {
            arg0->st.b.f06 = 5;
        }
        arg0->f1F4++;
        break;
    case 5:
        arg0->f1F4 = 0;
        break;
    case 6:
        if (arg0->f1F4 < 20) {
            arg0->f28 -= arg0->f1F4;
        }
        if ((u16)(arg0->f1F4 - 16) < 0xA4U) {
            arg0->f28 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f2C += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f30 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
        }
        if (arg0->f1F4 > 160) {
            arg0->f28 += 5;
        }
        if (arg0->f1F4 == 180) {
            arg0->st.b.f06 = 7;
        }
        arg0->f1F4++;
        break;
    case 7:
        break;
    case 8:
        func_80089d54(arg0, arg1, arg2, 0x200);
        p->f124 -= 0x40;
        if (arg0->f2B4 >= 2) {
            arg0->f66 += 0x10;
        } else {
            arg0->f66 -= 0x10;
        }
        if (p->f124 < 0x800) {
            p->f124 = 0;
            arg0->st.b.f06 = 9;
            func_80077d18(0, arg0);
        }
        break;
    case 9:
        break;
    }
}

void ovl33_80163a98(void) {

}

void ovl33_80163aa0(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
    extern void func_80077d18(s32, Work_u2 *);
    extern void func_80089d54(Work_u2 *, s32, s32, s32);
    extern void ovl33_80166510(Work_u2 *, Part_u2 *);
    extern void ovl33_80166598(Work_u2 *, Part_u2 *);
    extern InitRot ovl33_D_801671c8[];

    SVECTOR sv;
    Part_u2 *parts;

    parts = arg0->f234;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0;
        arg0->f64 = ovl33_D_801671c8[arg0->f2B4].f06;
        arg0->f66 = ovl33_D_801671c8[arg0->f2B4].f08;
        arg0->f68 = ovl33_D_801671c8[arg0->f2B4].f0A;
        arg0->f1F6 = 0x40;
        arg0->f2B5 = 2;
        arg0->f206 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 1;
        parts->f124 = 0;
        parts->f00 |= 1;
        arg0->f284 = 4;
        func_80077d18(0, arg0);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 8;
        if (parts->f124 >= 0xC01) {
            arg0->f06 = 2;
            arg0->f1E8 = 0x02001F00;
        }
        arg0->f68 -= arg0->f1F6;
        arg0->f1F6 -= 4;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 0x10;
        if (parts->f124 >= 0x1001) {
            parts->f124 = 0x1000;
            arg0->f06 = 3;
            func_80077d18(0xF, arg0);
        }
    case 3:
        arg0->f68 -= arg0->f1F6;
        if (arg0->f06 == 3) {
            arg0->f1F6 -= 4;
        }
        ovl33_80166510(arg0, arg0->f234);
        parts = &arg0->f234[3];
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        func_8004276c((u8 *)parts + 0x38, &sv, &sv);
        sv.vy += parts->f52;
        sv.vz += parts->f56;
        if (sv.vy > 0 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vy < -0x1388 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz < -0x6978 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz >= -0x4D57 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        arg0->f1F6 = 0x40;
        arg0->f1F4 = 0x3C;
        arg0->f06 = 5;
        arg0->f206 = 1;
        arg0->f2B5 = 1;
        func_80077d18(2, arg0);
        arg0->f2BE = 7;
    case 5:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 6;
            arg0->f1E8 = 0x3F00;
            arg0->f1F4 = 8;
            arg0->f2B6 = parts[3].f4E - parts[0].f4E;
            arg0->f2B8 = parts[0].f124;
            arg0->f2BA = parts[0].f4E;
        }
        parts[0].f5C += arg0->f1F6;
        parts[1].f5C -= arg0->f1F6;
        parts[2].f5C -= arg0->f1F6;
        parts[3].f5C -= arg0->f1F6 >> 1;
        arg0->f1F6 -= arg0->f206 * 2;
        if (arg0->f1F6 == 0) {
            arg0->f1F4 = 0;
        }
        ovl33_80166598(arg0, arg0->f234);
        parts = arg0->f234;
        if ((u32)(((arg0->f68 + parts[0].f5C + parts[1].f5C + parts[2].f5C + parts[3].f5C) & 0xFFF) - 0x801) < 0x7FFU) {
            parts[0].f5C -= arg0->f1F6;
            parts[1].f5C += arg0->f1F6;
            parts[2].f5C += arg0->f1F6;
            parts[3].f5C += arg0->f1F6 >> 1;
            ovl33_80166598(arg0, arg0->f234);
            arg0->f1F6 = 0;
            arg0->f206 = 0;
        }
        break;
    case 6:
        arg0->f1F4 = 0;
        break;
    case 7:
        if (arg0->f1F4 < 0xA) {
            parts[0].f5C -= arg0->f1F4 * 2;
            parts[1].f5C += arg0->f1F4 * 2;
            parts[2].f5C += arg0->f1F4 * 2;
            parts[3].f5C += arg0->f1F4;
            ovl33_80166598(arg0, arg0->f234);
        }
        if ((u32)((u16)arg0->f1F4 - 8) < 0xA7U) {
            arg0->f28 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f2C += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f30 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
        }
        if (arg0->f1F4 >= 0xA6) {
            parts[0].f5C += 4;
            parts[1].f5C -= 4;
            parts[2].f5C -= 4;
            parts[3].f5C -= 2;
            ovl33_80166598(arg0, arg0->f234);
        }
        if (arg0->f1F4 == 0xB4) {
            arg0->f06 = 8;
        }
        arg0->f1F4++;
        break;
    case 9:
        func_80089d54(arg0, arg1, arg2, 0x40);
        parts->f124 -= arg0->f1F4;
        arg0->f1F4 += 4;
        arg0->f68 += 8;
        if (parts->f124 < 0) {
            parts->f124 = 0;
            arg0->f06 = 0xA;
            func_80077d18(0, arg0);
        }
        break;
    }
}

void ovl33_801640d8(void) {

}

void ovl33_801640e0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, EnemyWork *);
    extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
    extern PosEntry ovl33_D_801671c8[];

    Part *p;
    u8 r1;
    u8 r2;

    p = arg0->f234;
    switch (arg0->f06) {
        case 0:
            p = arg0->f234;
            arg0->f1E8 = 0;
            arg0->f06 = 1;
            p->f00 |= 1;
            arg0->f64 = ovl33_D_801671c8[arg0->f2B4].f0;
            arg0->f66 = ovl33_D_801671c8[arg0->f2B4].f2;
            arg0->f68 = ovl33_D_801671c8[arg0->f2B4].f4;
            arg0->f2B5 = 0;
            func_80077d18(0, arg0);
        case 1:
            func_80089d54(arg0, arg1, arg2, 0x40);
            p->f124 += 0x40;
            if (p->f124 > 0x800) {
                arg0->f06 = 2;
                arg0->f1E8 = (((u8)(arg0->f2B4 % 3) + 9) << 24) + 0x1F00;
            }
            break;
        case 2:
            func_80089d54(arg0, arg1, arg2, 0x80);
            p->f124 += 0x40;
            if (p->f124 > 0x1000) {
                p->f124 = 0x1000;
                arg0->f06 = 3;
                arg0->f1F4 = (func_80033604() & 0xF) + 30;
            }
            break;
        case 3:
            func_80089d54(arg0, arg1, arg2, 0x40);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                r1 = func_80033604();
                r2 = func_80033604();
                arg0->f1E8 = (((u8)(r1 % 3) + 9) << 24) + ((u8)(r2 % 90) << 16) + 0x3F00;
                arg0->f1F4 = (func_80033604() & 0xF) + 60;
            }
            break;
        case 4:
            arg0->f06 = 5;
            arg0->f1E8 = (((func_80033604() & 1) + 7) << 24) + 0x1F00;
        case 5:
            if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
                arg0->f06 = 3;
                arg0->f1E8 = (((u8)((u8)func_80033604() % 3) + 9) << 24) + 0x3F00;
                arg0->f1F4 = (func_80033604() & 0xF) + 30;
            }
            break;
    }
}

void ovl33_801643e4(void) {

}

void ovl33_801643ec(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8004276c();
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern s32 func_80059e00(s32, s32);
    extern s32 func_80077d18();
    extern s32 func_80089d54();
    extern void ovl33_80166510(void *, void *);
    extern void ovl33_80166598(void *, void *);
    extern GameState D_800c76b0;

    SVECTOR_u6 sp10;
    u8 *p = *(u8 **)(arg0 + 0x234);
    s32 val;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 r;
        *(s32 *)(arg0 + 0x1E8) = 0;
        r = (func_80033604() & 3) * 4;
        *(u16 *)(arg0 + 0x64) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vx;
        *(u16 *)(arg0 + 0x66) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vy;
        *(u16 *)(arg0 + 0x68) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vz;
        *(u16 *)(arg0 + 0x1F6) = 0x40;
        *(s8 *)(arg0 + 0x206) = 0;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x2B5) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(p + 0x124) = 0;
        *(u32 *)p |= 1;
        func_80077d18(0, arg0);
        *(u8 *)(D_800c76b0.s18000.f1D40 + 0x2C4) &= ~(1 << (*(u8 *)(arg0 + 0x2B4) + 4));
    }
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(u16 *)(p + 0x124) += *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 8;
        if (*(s16 *)(p + 0x124) >= 0xC01) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        }
        *(u16 *)(arg0 + 0x68) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(arg0 + 0x1F6) -= 4;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        *(u16 *)(p + 0x124) += *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 0x10;
        if (*(s16 *)(p + 0x124) >= 0x1001) {
            *(u16 *)(p + 0x124) = 0x1000;
            *(u8 *)(arg0 + 6) = 3;
            func_80077d18(0xF, arg0);
        }
    case 3:
        *(u16 *)(arg0 + 0x68) -= *(u16 *)(arg0 + 0x1F6);
        if (*(u8 *)(arg0 + 6) == 3) {
            *(u16 *)(arg0 + 0x1F6) -= 4;
        }
        ovl33_80166510(arg0, *(u8 **)(arg0 + 0x234));
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0x468;
            sp10.vx = 0x5DC;
            sp10.vy = 0;
            sp10.vz = 0;
            func_8004276c(base + 0x4A0, &sp10, &sp10);
        }
        sp10.vy += *(u16 *)(p + 0x52);
        sp10.vz += *(u16 *)(p + 0x56);
        if (sp10.vy > 0 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vy < -0x1388 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vz < -0x6978 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vz >= -0x4D57 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if ((*(u16 *)(arg0 + 0x2BC) & 2) && D_800c76b0.s18000.f1CEF == 0) {
            s32 side;
            func_80059e00(0xF, 1);
            side = func_80033144(arg0, &D_800e1130);
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CEF |= 0x80;
            D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
            D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
            D_800e1134 = ((~side & 1) << 16) + 0x05000000;
            func_80052bd0(3, 0);
            func_80052c6c(5, 0xFA, 0);
        }
        break;
    case 4:
        *(u16 *)(arg0 + 0x1F6) = 0x40;
        *(u16 *)(arg0 + 0x1F4) = 0x3C;
        *(u8 *)(arg0 + 6) = 5;
        *(s8 *)(arg0 + 0x206) = 1;
        func_80077d18(2, arg0);
        *(s8 *)(arg0 + 0x2BE) = 7;
        *(s8 *)(arg0 + 0x2BF) = 1;
    case 5:
        *(u16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 6;
            *(s32 *)(arg0 + 0x1E8) = 0x3F00;
            *(u16 *)(arg0 + 0x1F4) = 8;
            *(s16 *)(arg0 + 0x2B6) = *(u16 *)(arg0 + 0x2A) + 0x2000;
            *(u16 *)(arg0 + 0x2B8) = *(u16 *)(p + 0x124);
        }
        *(u16 *)(p + 0x5C) += *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x1D4) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x34C) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x4C4) -= *(s16 *)(arg0 + 0x1F6) >> 1;
        *(u16 *)(arg0 + 0x1F6) -= *(s8 *)(arg0 + 0x206) * 2;
        if (*(s16 *)(arg0 + 0x1F6) == 0) {
            *(u16 *)(arg0 + 0x1F4) = 0;
        }
        ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        p = *(u8 **)(arg0 + 0x234);
        if ((u32)(((*(s16 *)(arg0 + 0x68) + *(s16 *)(p + 0x5C) + *(s16 *)(p + 0x1D4) + *(s16 *)(p + 0x34C) + *(s16 *)(p + 0x4C4)) & 0xFFF) - 0x801) < 0x7FFU) {
            *(s16 *)(p + 0x5C) -= *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x1D4) += *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x34C) += *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x4C4) += *(s16 *)(arg0 + 0x1F6) >> 1;
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
            *(u16 *)(arg0 + 0x1F6) = 0;
            *(s8 *)(arg0 + 0x206) = 0;
        }
        break;
    case 6:
        *(u16 *)(arg0 + 0x2BC) |= 1;
        *(u32 *)p = (*(u32 *)p & ~0x400) | 0x2000;
        *(u32 *)(p + 0x178) &= ~0x800;
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        *(u16 *)(arg0 + 0x1F4) = 0;
        break;
    case 7:
        if (*(s16 *)(arg0 + 0x1F4) < 0xA) {
            *(u16 *)(p + 0x5C) -= *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x1D4) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x34C) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x4C4) += *(u16 *)(arg0 + 0x1F4);
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        }
        if ((u32)(*(u16 *)(arg0 + 0x1F4) - 6) < 0x4AU) {
            *(s32 *)(arg0 + 0x28) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            *(s32 *)(arg0 + 0x2C) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            *(s32 *)(arg0 + 0x30) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
        }
        if (*(s16 *)(arg0 + 0x1F4) >= 0x51) {
            *(u16 *)(p + 0x5C) += 4;
            *(u16 *)(p + 0x1D4) -= 4;
            *(u16 *)(p + 0x34C) -= 4;
            *(u16 *)(p + 0x4C4) -= 2;
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x5A) {
            *(u8 *)(arg0 + 6) = 8;
        }
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        *(u16 *)(arg0 + 0x1F4) += 1;
    case 8:
        *(s8 *)(arg0 + 0x206) = 0;
        *(s32 *)(arg0 + 0x1E8) = 0x3F00;
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        break;
    case 9:
        *(u16 *)(arg0 + 0x68) -= 1;
        *(u16 *)(p + 0x124) += 0x80;
        if (*(s16 *)(arg0 + 0x2B8) < *(s16 *)(p + 0x124)) {
            *(u16 *)(p + 0x124) = *(u16 *)(arg0 + 0x2B8);
            *(u32 *)p = (*(u32 *)p | 0x400) & ~0x2000;
            *(u32 *)(p + 0x178) |= 0x800;
            *(u8 *)(arg0 + 6) = 0xA;
            *(u16 *)(arg0 + 0x2BC) &= ~1;
            func_80077d18(0, arg0);
        }
        func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    case 10:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(u16 *)(p + 0x124) -= *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 1;
        *(u16 *)(arg0 + 0x68) -= 1;
        if (*(s16 *)(p + 0x124) < 0) {
            *(u16 *)(p + 0x124) = 0;
            *(s32 *)(arg0 + 4) = 0x01000000;
        }
        break;
    }
}

void ovl33_80164c3c(void) {

}

void ovl33_80164c44(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    SubWork *s1 = arg0->f234;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        s1 = arg0->f234;
        arg0->f1E8 = 0;
        *((u8 *)arg0 + 6) = 1;
        s1->f0 |= 1;
        arg0->f68 = 0x40;
        arg0->f66 = 0;
        arg0->f64 = ovl33_D_801671c0[arg0->f2B4] - 0x400;
        D_800c76b0.f19D40->f2C4 |= (1 << (arg0->f2B4 + 4));
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        s1->f124 += 0x40;
        if (s1->f124 > 0x1000) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x16001F00;
            s1->f124 = 0x1000;
        }
        break;
    case 2:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        arg0->f68 += 8;
        break;
    case 3:
        *((u8 *)arg0 + 6) = 4;
        arg0->f1E8 = 0x3F00;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x40);
        s1->f124 -= 0x80;
        if (s1->f124 < 0) {
            s1->f124 = 0;
            arg0->f4 = 0x01000000;
            D_800c76b0.f19D40->f2C4 &= ~(1 << (arg0->f2B4 + 4));
        }
        arg0->f68 -= 4;
        break;
    }
}

void ovl33_80164e14(void) {

}

void ovl33_80164e1c(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80059e00();
    extern s32 func_80077d18();
    extern s32 func_80089d54();
    extern GameState_u10 D_800c76b0;

    u8 *p = *(u8 **)(arg0 + 0x234);
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u32 *)p |= 1;
        *(u16 *)(arg0 + 0x68) = ovl33_D_80167278[*(u8 *)(arg0 + 0x2B4)].f2;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        *(s16 *)(arg0 + 0x64) = 0;
        {
            s32 bit = *(u8 *)(arg0 + 0x2B4) + 4;
            u8 *q = D_800c76b0.s18000.f1D40;
            *(q + 0x2C4) |= 1 << bit;
            func_80077d18(0, arg0, bit, q);
        }
        *(u32 *)arg0 |= 0x100000;
    case 1:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += 0x40;
        if (*(s16 *)(p + 0x124) >= 0xDF5) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = (ovl33_D_80167278[*(u8 *)(arg0 + 0x2B4)].f0 << 0x18) + 0x1F00;
            *(u16 *)(arg0 + 0x1F6) = 0;
        }
        *(u16 *)(arg0 + 0x68) -= 8;
        break;
    case 2:
        *(s16 *)(p + 0x124) += 0x40;
        if (*(s16 *)(p + 0x124) >= 0x1001) {
            *(u8 *)(arg0 + 6) = 3;
            *(u16 *)(p + 0x124) = 0x1000;
        }
        *(s8 *)(arg0 + 0x207) = 0;
    case 3:
        if (*(u8 *)(arg0 + 0x1E9) >= 0x15) {
            *(s16 *)(arg0 + 0x68) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) += 8;
            if (*(s16 *)(arg0 + 0x68) > 0) {
                *(s16 *)(arg0 + 0x68) = 0;
            }
        }
        if ((u32)(*(u8 *)(arg0 + 0x1E9) - 0x1A) < 7U && (*(u16 *)(arg0 + 0x2BC) & 4)) {
            if (D_800c76b0.s18000.f1CEF == 0) {
                func_80059e00(0xF, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
                D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
                D_800e1134 = 0x05030000;
                func_80077d18(3, arg0, D_800c76b0.s18000.f1CA8);
                *(s8 *)(arg0 + 0x207) = 1;
                func_80052bd0(3, 0);
                func_80052c6c(0xA, 0xFA, 0);
            }
            if ((*(u16 *)(arg0 + 0x2BC) & 4) && D_800c76b0.s18000.f1CEF != 0 && *(s8 *)(arg0 + 0x207) == 0 && D_800c76b0.s18000.f1C72 >= 0) {
                func_80059e00(0xA, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
                D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
                D_800e1134 = 0x05040000;
                func_80077d18(3, arg0, D_800c76b0.s18000.f1CA8);
                *(s8 *)(arg0 + 0x207) = 1;
                func_80052bd0(3, 0);
                func_80052c6c(0xA, 0xFA, 0);
            }
        }
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 4:
        *(u8 *)(arg0 + 6) = 5;
        *(s32 *)(arg0 + 0x1E8) = 0x3F00;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) -= 0x80;
        if (*(s16 *)(p + 0x124) < 0) {
            *(u16 *)(p + 0x124) = 0;
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(D_800c76b0.s18000.f1D40 + 0x2C4) &= ~(1 << (*(u8 *)(arg0 + 0x2B4) + 4));
            *(u32 *)arg0 &= ~0x100000;
        }
        break;
    }
}

void ovl33_80165234(void) {

}

void ovl33_8016523c(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GameState_u12 D_800c76b0;

    SVECTOR_u12 sv;
    u8 *p;

    p = *(u8 **)(arg0 + 0x234);
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u32 *)(p) |= 1;
        *(s16 *)(arg0 + 0x68) = 0;
        *(s16 *)(arg0 + 0x66) = 0;
        *(s16 *)(arg0 + 0x64) = 0;
        *(u8 *)((u8 *)D_800c76b0.s18000.f1D38[2] + 0x2C4) |= 1 << (*(u8 *)(arg0 + 0x2B4) + 4);
        *(u32 *)(arg0) |= 2;
        *D_800c76b0.s18000.f1D38[*(u8 *)(arg0 + 0x2B4) + 7] |= 2;
        /* fallthrough */
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += 0x100;
        if (*(s16 *)(p + 0x124) > 0x800) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 3) + 0x11) << 24) + 0x1F00;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x2770), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 2:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        *(s16 *)(p + 0x124) += 0x100;
        if (*(s16 *)(p + 0x124) > 0x1000) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x11) << 24) + 0x1F00;
            *(s8 *)(arg0 + 0x2B5) = 1;
            *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0x64;
            *(s16 *)(arg0 + 0x1F6) = 0;
            *(u8 *)(arg0 + 0x206) = 3;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x11) << 24) + 0x1F00;
        }
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 4;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x13) << 24) + 0x3F00;
            *(u8 *)(arg0 + 0x206) = 3;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 7)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F4);
        *(s16 *)(arg0 + 0x1F4) += 2;
        if (*(s16 *)(arg0 + 0x1F4) > 0x3C) {
            *(s16 *)(arg0 + 0x1F4) += 0x1E;
        } else {
            if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, NULL);
            }
            if (!(*(u8 *)(arg0 + 0x1E9) & 7)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            }
        }
        if (*(s32 *)(arg0 + 0x2C) >= -0x31) {
            *(s32 *)(arg0 + 0x2C) -= *(s16 *)(arg0 + 0x1F4);
            *(s16 *)(arg0 + 0x1F4) = (s16)(*(s16 *)(arg0 + 0x1F4) * -1) >> 4;
            if (--(*(s8 *)(arg0 + 0x206)) == -1) {
                *(u8 *)(arg0 + 6) = 5;
                *(s16 *)(arg0 + 0x1F4) = 0x96;
            }
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, NULL);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x1B0, NULL);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x328, NULL);
            func_80077d18(1, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(0xA, 0xFA, 0);
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x13) << 24) + 0x3F00;
        }
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            s32 r = (s32)(func_80033604() & 0xFF) + (s32)(func_80033604() & 0xFF);
            *(u8 *)(arg0 + 6) = 6;
            *(s32 *)(arg0 + 0x1E8) = (((r % 3) + 9) << 24) + 0x7F00;
        }
        if (!(*(u16 *)(arg0 + 0x1F4) & 3)) {
            *(s32 *)(p + 0x60) -= 0x010101;
            *(u32 *)(p + 0xCC) = func_800844e4(*(s32 *)(p + 0x60)) | 0xFF;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 6:
        func_80089d54(arg0, arg1, arg2, 0x20);
        *(s16 *)(p + 0x124) -= 6;
        *(s16 *)(p + 0x126) -= 0x20;
        *(s16 *)(p + 0x128) += 0x10;
        if ((*(s32 *)(p + 0x60) & 0xFF) != 0x20) {
            *(s32 *)(p + 0x60) -= 1;
        }
        if (*(s32 *)(p + 0x60) & 0xFF00) {
            *(s32 *)(p + 0x60) -= 0x100;
        }
        if ((*(s32 *)(p + 0x60) & 0xFF0000) != 0x300000) {
            *(s32 *)(p + 0x60) -= 0x10000;
        }
        *(u32 *)(p + 0xCC) = func_800844e4(*(s32 *)(p + 0x60)) | 0xFF;
        if (*(u8 *)(arg0 + 0x1EA) == 0x40) {
            *(u8 *)(arg0 + 6) = 7;
        }
        break;
    case 7:
        break;
    }
}

void ovl33_80165998(void) {

}

void ovl33_801659a0(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(Work_u14 *, s32, s32, s32);
    extern GState D_800c76b0;

    SubWork_u14 *sub = (SubWork_u14 *)arg0->f234;

    switch (((u8 *)arg0)[6]) {
    case 0:
        arg0->f1E8 = 0x0D000000;
        arg0->f68 = 0;
        arg0->f66 = 0;
        arg0->f64 = 0;
        arg0->f00 |= 2;
        *D_800c76b0.f19D38[arg0->f2B4 + 7] |= 2;
        sub->f124 = 0x1000;
        if (arg0->f270 & 1) {
            ((u8 *)arg0)[6] = 1;
        }
        break;
    case 1:
        ((u8 *)arg0)[6] += func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    case 2:
        arg0->f04 = 0x01080000;
        arg0->f2B5 = 0;
        sub->f124 = 0;
        arg0->f00 &= ~2;
        *D_800c76b0.f19D38[arg0->f2B4 + 7] &= ~2;
        break;
    }
}
