/* Merged Pure-C TU: ovl11/ovl11_mod_02 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x1C];
    s32 f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x18];
    u8 f2D0;
    u8 pad2D1[4];
    u8 f2D5;
} Work11;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;
typedef struct {
    u8 a[8];
} Tbl8;
typedef struct {
    u8 b[6];
} Arr6;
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
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x2];
    s16 f1E4;
    u8 pad1E6[0x2];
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
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x6];
    u8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work;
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
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x40];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x3C];
    u16 f270;
    u16 f272;
    u8 pad274[0x40];
    u8 f2B4;
} Work_u4;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x19A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work_u6;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19C22 - 0x19AB4];
    u8 f19C22;
    u8 pad19C23[0x19CEF - 0x19C23];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x46];
    u8 f1E9;
    u8 pad1EA[0xA2];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
} Work_u7;
typedef struct {
    u8 pad00[0x19A88];
    u8 f19A88;
    u8 pad19A89[0x199];
    u8 f19C22;
    u8 pad19C23[0xCC];
    u8 f19CEF;
} GState_u7;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0xDF];
    u8 f2D5;
} Work_u8;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState_u8;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    u8 pad1A[0x38 - 0x1A];
    Chunk32 mat;
    s32 f58;
    s16 f5C;
    u8 pad5E[2];
    s32 f60;
    u8 pad64[0x130 - 0x64];
    s16 f130[6];
    u8 pad13C[0x178 - 0x13C];
} Part178;

extern const Tbl8 ovl11_D_8016dda4;
extern Arr6 ovl11_D_8016dd40;
extern s32 D_800e1158;
extern Chunk32 D_800e9028;
extern u16 D_800e9048[3][3];
extern Chunk8 ovl11_D_8016ddf4;
extern u16 ovl11_D_8016df90[];

extern u32 func_80033604(void);
extern void func_80033680(Work11 *, s32, s32);
extern s16 func_80032f64(void *, s32, s32);
extern s32 func_80032fac(void *, void *, s16, s32);
extern void func_8008794c(void *, void *, s32);
extern void func_8008940c(void *, s32);

void ovl11_8016544c(Work11 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(Work11 *, s32, s32, s32);
    extern void func_80037780(s32, s32, s32, SVECTOR6 *);
    extern void func_80077d18(s32, Work11 *);
    extern s32 func_80089d54(Work11 *, s32, s32, s32);
    extern GameState D_800c76b0;

    Tbl8 tbl = ovl11_D_8016dda4;
    SVECTOR6 vec;

    switch (arg0->rno.b.b2) {
    case 0:
        arg0->rno.b.b2 = 1;
        arg0->f1E8.w = (tbl.a[func_80033604() & 7] << 24) + 0x700;
        arg0->f26F |= 0x80;
    case 1:
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b2 == 0) {
            func_80033680(arg0, 0, 1);
        }
        if (*arg0->f214 & 0x10000) {
            s32 p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0;
            vec.vz = 0;
            func_80037780(0x13D0, (func_80033604() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (!(arg0->f1AA & 0x4000)) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case 2:
        arg0->f1E8.w = (tbl.a[func_80033604() & 7] << 24) + 0x30000;
        arg0->rno.b.b2 = 1;
        break;
    case 3:
        arg0->rno.b.b2 = 4;
        arg0->f1E8.w = 0x15000F00;
        arg0->f2D0 = 2;
        arg0->f26F &= 0x7F;
        arg0->f2B6 |= 0x10;
        if (arg0->f2D5 == 0) {
            if (!(func_80033604() & 1)) {
                if (func_80033604() & 1) {
                    func_80077d18(11, arg0);
                } else if (func_80033604() & 1) {
                    func_80077d18(10, arg0);
                }
            }
            arg0->f2D5 = 150;
        }
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->rno.b.b2 = 5;
            arg0->f2B6 &= ~0x10;
        }
        break;
    case 5:
        arg0->rno.w = 0x01010000;
        arg0->f26F &= 0x7F;
        arg0->f2B6 &= ~0x10;
        break;
    case 6:
        arg0->rno.b.b2 = 7;
        arg0->f1E8.w = ((func_80033604() & 7) << 16) + 0x15000F00;
    case 7:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x10100);
        break;
    case 8:
        arg0->rno.b.b2 = 0;
        break;
    }
}

void ovl11_8016571c(void) {

}

void ovl11_80165724(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work *, s32);
    extern void func_80077d18(s32, Work *);
    extern s32 func_80089d54(Work *, s32, s32, s32);

    u8 tbl1[2][2] = { { 3, 3 }, { 4, 13 } };
    Arr6 tbl2 = ovl11_D_8016dd40;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f206 = func_80033604() & 1;
        arg0->f1E8.w = (tbl1[arg0->f207][arg0->f206] << 24) + ((func_80033604() & 3) << 16);
        if (arg0->f207 != 0 && arg0->f206 != 0) {
            arg0->f1E8.b.b1 = (func_80033604() & 3) + 0x14;
        }
        arg0->st.b.f06 = 1;
        arg0->f1E0 = 0x190;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f1F4 = arg0->f207 * 0x800;
        arg0->f2B6 &= ~0x10;
        arg0->f2B6 |= 8;
        if (arg0->f2D5 == 0 && (func_80033604() & 1)) {
            func_80077d18(0xC, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        func_80032b5c(arg0, arg0->f1F4);
        arg0->f1E0 -= 0x1E;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
            arg0->f1F6++;
        }
        if (arg0->f1F6 == 1) {
            if (((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7) {
                arg0->st.w = 0x01050000;
                arg0->f2BF = (func_80033604() & 0xF) + 0x10;
                arg0->f2B6 &= ~8;
                arg0->f206 = arg0->f207;
                arg0->f2B6 &= ~4;
                if (arg0->f206 != 0) {
                    arg0->f2B6 |= 4;
                }
                arg0->f1E8.w = (tbl2.b[arg0->f206] << 24) + ((arg0->f206 * 5 + 10) << 16) + 0xF00;
                arg0->st.b.f06 = 1;
                arg0->f2BE = 0;
                arg0->f207 = 0;
                arg0->f2B6 |= 0x202;
                arg0->f00 = (arg0->f00 & ~0x0C000000) | 0x04000000;
                arg0->f26F |= 0x80;
                arg0->f1AA |= 0x2000;
                if (arg0->f2D5 == 0) {
                    func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
                    arg0->f2D5 = 0x96;
                }
                arg0->f1F4 = 0;
                break;
            }
        }
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        arg0->f2B6 &= ~8;
        break;
    }
}

void ovl11_80165a40(void) {

}

void ovl11_80165a48(Work_u4 *arg0) {
    extern s32 func_80089d54(void *, s32, s32, s32);

    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    arg0->f272 |= 0x4000;
    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = (arg0->f2B4 << 24) + ((func_80033604() & 3) << 16) + 0xF00;
        arg0->st.b.f06 = 1;
        arg0->f206 = 0;
        if (arg0->f270 & 0x4000) {
            arg0->f206 = (func_80033604() & 1) + 1;
        }
    case 1:
        func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x100);
        r = func_80032f64(arg0, arg0->f270 & 0xFFF, 0x20);
        arg0->f66 += r;
        if (r == 0) {
            arg0->st.b.f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8 = ((tbl[arg0->f206] + (func_80033604() & 1)) << 24) + ((func_80033604() & 7) << 16) + 0xF00;
        arg0->st.b.f06 = 3;
        arg0->f1F4 = (func_80033604() & 0x7F) + 0x3C;
    case 3:
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x100)) {
            arg0->f1E8 = ((tbl[arg0->f206] + (func_80033604() & 1)) << 24) + ((func_80033604() & 7) << 16) + 0xF00;
        }
        arg0->f272 &= 0x7FFF;
        if (*arg0->f214 & 0x10000) {
            arg0->f272 |= 0x8000;
        }
        if (--arg0->f1F4 == -1) {
            arg0->st.b.f06 = 4;
        }
        break;
    case 4:
        arg0->st.w = 0x01010000;
        break;
    }
}

void ovl11_80165c60(void) {

}

void ovl11_80165c68(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u6 *, s32);
    extern void func_80032dbc(Work_u6 *, s32, s32, s32);
    extern s16 func_80032e74(Work_u6 *, s32, s32, s32);
    extern void func_800334c8(Work_u6 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u6 *);
    extern s32 func_80089d54(Work_u6 *, s32, s32, s32);
    extern GState D_800c76b0;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x0A000F00;
        arg0->f04.b.b2 = 1;
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x80);
        arg0->f1F4 = 0;
        arg0->f2BE = 0;
        arg0->f207 = 0;
        arg0->f2B6 = (arg0->f2B6 & ~4) | 2;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f26F |= 0x80;
        arg0->f1AA |= 0x2000;
        if (arg0->f2D5 == 0) {
            func_80077d18((func_80033604() & 1) ? 0xA : 0xB, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        if (++arg0->f1F4 & 1) {
            func_800334c8(arg0, arg1, arg2, 0);
        } else {
            arg0->f1E0 >>= 2;
        }
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 >= 0x12) {
            if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0 &&
                arg0->f28C < 0x708U &&
                !(D_800c76b0.f19CEF & 0x80) &&
                arg0->f1A2 == D_800c76b0.f19C22) {
                arg0->f04.w = 0x01010000;
                arg0->f1AA = (arg0->f1AA & 0xFFC0) | 1;
                D_800c76b0.f19CEF |= 0x80;
            }
        } else {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x10);
        }
        break;
    case 2:
        arg0->f04.w = 0x01050200;
        arg0->f2BF = (func_80033604() & 0xF) + 0x10;
        arg0->f206 = 0;
        break;
    }
}

void ovl11_80165ea8(Work_u7 *arg0) {
    extern GState_u7 D_800c76b0;

    u32 d = arg0->f28C;

    if (arg0->f04.b.b2 == 3 &&
        d < 0x514U &&
        !(D_800c76b0.f19CEF & 0x80) &&
        arg0->f1E9 < 0xBU &&
        arg0->f1A2 == D_800c76b0.f19C22 &&
        D_800c76b0.f19A88 != 0xF) {
        if (!(arg0->f2B6 & 0x20) &&
            func_80032fac(arg0->f28, &D_800e1158, (s16)(arg0->f66 + 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            D_800c76b0.f19CEF |= 0x80;
        }
        if (!(arg0->f2B6 & 0x40) &&
            func_80032fac(arg0->f28, &D_800e1158, (s16)(arg0->f66 - 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            D_800c76b0.f19CEF |= 0x80;
        }
    }
}

void ovl11_80165fdc(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u8 *, s32);
    extern void func_80032dbc(Work_u8 *, s32, s32, s32);
    extern s32 func_80032e74(Work_u8 *, s32, s32, s32);
    extern void func_800334c8(Work_u8 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u8 *);
    extern s32 func_80089d54(Work_u8 *, s32, s32, s32);
    extern GState_u8 D_800c76b0;

    switch (*((u8 *)&arg0->f04 + 2)) {
    case 0:
        arg0->f1E8 = 0x19000700;
        *((u8 *)&arg0->f04 + 2) = 1;
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        arg0->f1F4 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0xBE);
        if (arg0->f2D5 == 0) {
            func_80077d18(0xA, arg0);
            arg0->f2D5 = 0x96;
        }
        arg0->f1E0 = 0xB;
    case 1:
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x140) == 0) {
            arg0->f1F4 = 0;
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        arg0->f66 += arg0->f1F4;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        break;
    case 2:
        arg0->f1E8 = 0x1B000700;
        *((u8 *)&arg0->f04 + 2) = 3;
    case 3:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04 = 0x01010000;
        }
        func_80032b5c(arg0, 0);
        if (*((u8 *)&arg0->f1E8 + 1) == 0x19) {
            arg0->f04 = 0x01010000;
        }
        break;
    }
}

void ovl11_801661c8(void) {

}

void ovl11_801661d0(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(void *, s32, s32, s32);

    s32 pad[2];
    Chunk8 sp18;
    s32 var_s1;
    Part178 *p;
    s32 cnt;
    s32 i, j;
    u32 f0;

    sp18 = ovl11_D_8016ddf4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    func_8008940c(arg0, *(s32 *)(arg0 + 0x1A4));
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(u16 *)(arg0 + 0x1F2) = ovl11_D_8016df90[func_80033604() & 0xF];
    *(s8 *)(arg0 + 0x1ED) = 0xD;
    *(s8 *)(arg0 + 0x1EE) = 0xD;
    *(s8 *)(arg0 + 0x1EF) = 0xD;
    *(u8 *)(arg0 + 0x2B4) = sp18.b[func_80033604() & 7];
    *(s16 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s8 *)(arg0 + 0x2BE) = 0;
    {
        u32 r;
        r = func_80033604();
        f0 = 0x0C000001 | ((arg1 << 1) & 1);
        do { r &= 0xF; } while (0);
        *(s16 *)(arg0 + 0x136) = 0x1F4;
        *(s16 *)(arg0 + 0x138) = 0x1F4;
        *(s16 *)(arg0 + 0x12C) = 0x1F4;
        *(s16 *)(arg0 + 0x12E) = 0x1F4;
        *(s8 *)(arg0 + 0x2BF) = r + 0x10;
    }
    *(s32 *)(arg0 + 0x284) = 1;
    *(s16 *)(arg0 + 0x134) = -0x5DC;
    *(s16 *)(arg0 + 0x13A) = 0x5DC;
    *(s8 *)(arg0 + 0x2CC) = 0;
    *(s8 *)(arg0 + 0x2CD) = 0;
    *(s16 *)(arg0 + 0x130) = 0;
    *(s16 *)(arg0 + 0x132) = 0;
    *(s32 *)(arg0) = f0;
    if (*(u8 *)(arg0 + 8) == 0x13) {
        *(s16 *)(arg0 + 0x27A) = 0xE66;
    }
    if (*(u8 *)(arg0 + 8) == 0x1E) {
        *(s16 *)(arg0 + 0x27A) = 0xE66;
    }
    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    if ((*(u16 *)(arg0 + 0x1AA) & 0x3F) == 6) {
        *(s32 *)(arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)(arg0 + 8) == 0x1F) {
        if (!(*(u8 *)(arg0 + 0x26B) & 0xC0)) {
            var_s1 = (u8)((func_80033604() & 0xFF) % 3U);
        }
        if (*(u8 *)(arg0 + 0x26B) & 0x3F) {
            var_s1 = (*(u8 *)(arg0 + 0x26B) & 0x3F) - 1;
        }
        p = *(Part178 **)(arg0 + 0x234);
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 1;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 2;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 3;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 4;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 5;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 6;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 7;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 9;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 10;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 12;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 13;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 16;
        func_8008794c(arg0, p, var_s1);
    }
    p = *(Part178 **)(arg0 + 0x234);
    cnt = *(u8 *)(arg0 + 0x1A3);
    do {
        u16 *d;
        u16 *s;
        p->mat = D_800e9028;
        d = &p->m[0][0];
        i = 2;
        s = &D_800e9048[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        p->f60 = 0x808080;
        p->f130[0] = 0;
        p->f130[1] = 0;
        p->f130[2] = 0;
        p->f130[3] = 0;
        p->f130[4] = 0;
        p->f130[5] = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    (*(Part178 **)(arg0 + 0x234))[15].f00 = 0;
    (*(Part178 **)(arg0 + 0x234))[16].f00 = 0;
}

void ovl11_801665c8(void) {

}

void ovl11_801665d0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80037780();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x11000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xB;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xA) {
            func_80037780(0x0A001000, (*(s16 *)((s8 *)(arg0) + (0x66))), (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBF8, 0);
            func_80077d18(5, arg0);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x2DA))) = 0x3C;
        }
        return;
    }
}

void ovl11_801666a0(void) {

}

void ovl11_801666a8(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            return;
        }
        return;
    case 1:
        func_800334c8(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0);
        if (func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050600;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
