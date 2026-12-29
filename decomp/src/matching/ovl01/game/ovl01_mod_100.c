/* Merged Pure-C TU: ovl01/game/ovl01_mod_100 (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 f08[8];
    u8 pad1[0x10];
    s32 f38[8];
    u16 pad2;
    u16 f5a;
    u16 f5c;
    u8 pad3[0xD2];
    u16 f130;
    u8 pad4[0x46];
} Part350e8;
typedef struct {
    s32 f00;
    u8 pad0[0x10];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part350e8 *f234;
    u8 pad3[0x24];
    u8 f25c;
} Arg350e8;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack350e8;
typedef struct {
    u8 pad0[0x8];
    u8 f8[0x30];
    u8 f38[0x22];
    u16 f5A;
    u16 f5C;
    u8 pad5E[0x15AA];
    u8 f1608[4];
} Sub_351e8;
typedef struct {
    u32 flags;
    u8 pad4[0x10];
    u8 f14[0x50];
    u16 f64;
    u16 f66;
    u8 pad68[0x1CC];
    Sub_351e8 *f234;
} Arg_351e8;
typedef struct {
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        } s;
    } u;
    s16 z;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} MATRIX;
typedef struct {
    u8 pad0[0x1E];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    MATRIX mat;
    SVECTOR rot;
    u8 pad60[0xD0];
    u16 f130;
    u16 f132;
} Actor352C4;
typedef struct {
    u8 pad0[0x19CB4];
    u8 *f19CB4;
} Sys352C4;
typedef struct {
    u8 pad0[0x60];
    s32 f60;
} Sub359ac;
typedef struct {
    u8 pad0[0x1827C];
    Sub359ac *f1827C;
    u8 pad1[4];
    s32 f18284;
    u8 pad2[0x17D4];
    s32 f19A5C;
    u8 pad3[0x7B98];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0;
typedef struct {
    u32 flags;
    u8 pad4[0x228];
    void *f22C;
    void *f230;
} EntObj;
typedef struct {
    u8 pad0[0x60];
    u8 *f60;
} RoomObj;
typedef struct {
    u8 pad0[0x1827C];
    RoomObj *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x24C];
    void *f19CAC;
    void *f19CB0;
    u8 pad19CB4[0x84];
    EntObj *f19D38[32];
} S_800c76b0_u6;
typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    u8 pad0[0x26A];
    u8 f26a;
} S35b84Arg;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
    u8 pad1[0x215F8 - 0x19A60];
    s16 f215f8;
} S35b84Glob;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_u13;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} Sub27c;
typedef struct {
    u8 pad0[0x1827C];
    Sub27c *f1827C;
    u8 pad18280[0x17C1];
    u8 f19A41;
    u8 pad19A42[0x1A];
    u32 f19A5C;
    u8 pad19A60[0x7B9C];
    s16 f215FC;
} S_c76b0;
typedef struct {
    u8 pad0[0x28];
    u8 f28[0x20C];
    void *f234;
    u8 pad238[8];
    void *f240;
} Obj35e3c;
typedef struct {
    s16 x, y, z, pad;
} Vec16_36008;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u8 pad06[6];
    s8 f0C;
    s8 f0D;
    s8 f0E;
    s8 f0F;
} VtxSrc36008;
typedef struct {
    VtxSrc36008 *verts;
    s32 f04;
    s32 f08;
    s32 f0C;
} Part36008;
typedef struct {
    u32 count;
    Part36008 *parts;
    s32 f08;
    s32 *morph;
} Model36008;
typedef struct {
    u8 pad0[0xC8];
    Model36008 *model;
} Obj36008;
typedef struct {
    u16 f00;
    u16 count;
    Vec16_36008 *f04;
    Vec16_36008 *f08;
    Vec16_36008 *f0C;
    Vec16_36008 *f10;
    Vec16_36008 f14;
    Vec16_36008 *f1C;
    Vec16_36008 *f20;
    Vec16_36008 *f24;
    s32 f28;
    Vec16_36008 f2C;
    u16 *f34;
} Dst36008;
typedef struct {
    s16 f00;
    s16 f02;
} Pair16_36008;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 pad4[8];
    u8 *fC;
    u8 *f10;
    u8 pad14[0x10];
    u8 *f24;
    u8 pad28[0xC];
    void *f34;
} Arg36_2;
typedef struct {
    u32 count;
    u32 *ptrs;
    u32 unk8;
    u32 *hdr;
} ModelInfo;
typedef struct {
    u8 pad0[0xC8];
    ModelInfo *info;
} Arg36_1;
typedef struct {
    u8 pad0[0x234];
    u8 *parts;
} Arg36_0;
typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat36;
typedef struct {
    u16 count;
    s16 off;
} VtxGrp;
typedef struct {
    u16 grp_idx;
    u16 weight;
} BlendEntry;
typedef struct {
    s16 x, y, z, pad;
} SVec3;
typedef struct {
    s16 x, y, z;
    u8 pad6[6];
    s8 nx, ny, nz, padF;
} VtxOut;
typedef struct {
    u32 f00;
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x78 - 0x29];
    u8 f78;
    u8 pad2[0x234 - 0x79];
    u8 *f234;
} S36694Arg;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S36694Glob;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_u17;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_u17;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
} Sub234;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 f28;            /* 0x028 */
    u8 pad2C[0x4C];
    s32 f78;            /* 0x078 */
    u8 pad7C[0x1B8];
    Sub234 *f234;       /* 0x234 */
} Arg0_36734;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x34];
    MATRIX_u17 mat;         /* 0x038 */
    u8 pad58[0x78];
    s32 fD0;            /* 0x0D0 */
    u8 padD4[0x50];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Arg1_36734;

extern MATRIX D_800e1144;
extern u16 **D_80129dc8;
extern u16 **D_80129dcc;
extern s32 D_800e8d08;
extern s32 D_800e8d28;
extern s32 D_800eb414;
extern s32 D_800eb4a8;
extern s32 D_800eb53c;
extern s32 D_800eb604;
extern s32 D_800eb684;
extern s32 D_800eb78c;
extern MATRIX_u13 D_800e9134;
extern MATRIX_u13 D_800e9154;
extern s32 D_800eb8e8;

extern void func_80034e0c(Arg350e8 *, s32, s32);
extern s32 func_80040968(s32);
extern void func_80041018(SVECTOR *, MATRIX *);
extern void func_80041454(s32, MATRIX *);
extern void func_80041588(s32, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern void func_80049ff8(void *, MATRIX *, MATRIX *);
extern s32 func_80040a14(s32);
extern s32 func_80005f4c(u16, s32);
extern void func_80083758(void *, u32);
extern void func_8004a0a8(Obj35e3c *);
extern u8 func_8004a328(void *, u32, void *);
extern void func_8004276c(void *, void *, void *);
extern void func_800411b8(void *, void *);
extern void func_80083748(void *);
extern s32 func_80083d2c(void *, s32);
extern void func_80040d2c(MATRIX_u17 *, VECTOR_u17 *);
extern void func_800416bc(MATRIX_u17 *, MATRIX_u17 *);
void func_800352c4(Actor352C4 *arg0, MATRIX *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12);
s16 func_80035874(s16 arg0, s16 arg1);
s16 func_8003590c(s16 arg0, s16 arg1);
Vec16_36008 *func_80036008(s32 arg0, Obj36008 *arg1, Dst36008 *arg2, Vec16_36008 *arg3);
void func_80036290(Arg36_0 *arg0, Arg36_1 *arg1, Arg36_2 *arg2);
void func_80036694(S36694Arg *arg0);
void func_80036734(Arg0_36734 *arg0, Arg1_36734 *arg1);

void func_800350e8(Arg350e8 *arg0) {
    extern void func_80040e58(s16 *, s32 *);
    extern void func_800424ec(s32 *, s32 *, s32 *);

    Stack350e8 st;
    Part350e8 *p1;
    Part350e8 *p2;
    s16 ang;

    p1 = arg0->f234;
    p2 = (Part350e8 *)((u8 *)p1 + (0xBC0 | (((u32)p1 << 1) & 1U)));
    if (!(arg0->f00 & 0x40000)) {
        func_80040e58(&arg0->f64, arg0->f14);
    }
    func_800424ec(arg0->f14, p1->f08, st.mat);
    do {
        func_800424ec(st.mat, p2->f08, p2->f38);
    } while (0);
    ang = p2->f5a + (arg0->f66 + p1->f5a);
    p1->f5c &= 0xFFF;
    if (!(arg0->f25c & 1)) {
        ang += p2->f130;
    }
    func_80034e0c(arg0, 0, ang);
    func_80034e0c(arg0, 1, ang);
    func_80034e0c(arg0, 2, ang);
    func_80034e0c(arg0, 3, ang);
}

void func_800351e8(Arg_351e8 *arg0) {
    extern void func_80040e58(void *, void *);
    extern void func_800424ec(void *, void *, void *);

    u8 pad[128];
    u8 *s1;
    Sub_351e8 *s2;
    u8 *s0;
    s16 ang;

    s2 = arg0->f234;
    s1 = (u8 *)s2;
    s1 += 0x1608;
    if (!(arg0->flags & 0x40000)) {
        func_80040e58(&arg0->f64, arg0->f14);
    }
    s0 = s2->f38;
    func_800424ec(arg0->f14, s2->f8, s0);
    ang = arg0->f66 + s2->f5A;
    s2->f5C &= 0xFFF;
    func_800352c4(s1, s0, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, ang);
}

void func_800352c4(Actor352C4 *arg0, MATRIX *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12) {
    extern void func_800424ec(void *, void *, void *);
    extern Sys352C4 D_800c76b0;
    extern MATRIX D_800e9028;

    MATRIX m1;
    SVECTOR sv;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;
    MATRIX m2;
    MATRIX m3;
    MATRIX *mat;
    s16 d;
    u8 *base;
    s16 ang1;
    s16 ang2;
    s32 tmp;

    sv.u.xy = (s32)((u16)arg0->rot.u.s.x + arg0->f132) << 16;
    sv.z = (u16)arg0->rot.z + arg0->f130;
    func_80041018(&sv, &m1);
    func_80041454(arg0->rot.u.s.y, &m1);
    mat = &arg0->mat;
    sv.u.xy = (u16)arg2;
    sv.z = 0;
    func_80042824(&m1, &sv, &v1);
    d = arg7 - arg2;
    v1.x += mat->tx;
    v2.x = v1.x + ((d * m1.m[0][1]) >> 12);
    v1.y += mat->ty;
    v2.y = v1.y + arg8 + ((d * m1.m[1][1]) >> 12);
    v1.y += arg3;
    v1.z += mat->tz;
    v2.z = v1.z + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = arg7;
    base = D_800c76b0.f19CB4;
    func_800424ec(&D_800e1144, base + 8, &m2);
    func_800424ec(&m2, base + 0xBC8, base + 0xBF8);
    m2 = D_800e9028;
    m2.tx = v1.x;
    m2.ty = v1.y;
    m2.tz = v1.z;
    func_80049ff8(base + 0xBF8, &m2, &m3);
    sv.u.s.x = arg0->f1E * 16;
    sv.u.s.y = arg0->f22 * 16;
    sv.z = arg0->f26 * 16;
    func_80042824(arg1, &sv, &v3);
    mat->tx = (v3.x >> 4) + arg1->tx;
    mat->ty = (v3.y >> 4) + arg1->ty;
    mat->tz = (v3.z >> 4) + arg1->tz;
    m1 = D_800e9028;
    func_80041454(-arg0->rot.u.s.y, &m1);
    sv.u.s.x = ((u16)mat->tx - (u16)v1.x) * 4;
    sv.u.s.y = ((u16)mat->ty - (u16)v1.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v1.z) * 4;
    func_80042824(&m1, &sv, &v3);
    ang1 = func_80035874(v3.x, v3.y);
    sv.u.s.x = ((u16)mat->tx - (u16)v2.x) * 4;
    sv.u.s.x = ((u16)mat->ty - (u16)v2.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v2.z) * 4;
    func_80041588(-(arg0->rot.z + (s16)arg0->f130), &m1);
    func_80042824(&m1, &sv, &v3);
    ang2 = func_8003590c(v3.z * -1, v3.y);
    {
        s32 s = func_80040968(ang1 - arg6);
        s32 q = (s16)arg0->f130 / arg5;
        s32 d1 = (arg4 * s) >> 12;
        tmp = arg0->f130 - q - d1;
    }
    arg0->f130 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f130 -= 0x1000;
    }
    tmp = (arg0->f132 - ((s16)arg0->f132 / arg10)) - ((arg9 * func_80040968(ang2 - arg11)) >> 12);
    arg0->f132 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f132 -= 0x1000;
    }
    arg0->rot.z = ang1;
    arg0->rot.u.xy = (s32)ang2 << 16;
    m1 = D_800e9028;
    func_80041018(&arg0->rot, mat);
    arg0->rot.u.s.y = arg12;
    func_80041454(arg12, mat);
}

s16 func_80035874(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 bit = x & 0x80000000;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + 0xC00;
    s32 y = -arg1;

    if (y != 0) {
        s32 v = func_80040a14((x << 12) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + 0x800;
        } else {
            if (((u32)y << 2) & 1U) {
                v = 2;
            }
            ret = v;
        }
        if (((u32)y << 3) & 1U) {
            ret += v;
        }
    }
    return ret;
}

static inline s32 sext16(s32 a) { return (s16)a; }

s16 func_8003590c(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 t = (((u32)x & (0x80000000U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | 0x400;
    s32 s0 = -arg1;
    if (s0 != 0) {
        s32 v = func_80040a14((x << 12) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}

void func_800359ac(void) {
    extern S_800c76b0 D_800c76b0;

    u16 **tbl;

    if (D_800c76b0.f19A5C < 0) {
        tbl = D_80129dcc;
    } else {
        tbl = D_80129dc8;
    }
    if (tbl[D_800c76b0.f215F8][D_800c76b0.f215FA] != 0xFFFF) {
        D_800c76b0.f1827C->f60 = D_800c76b0.f18284;
        D_800c76b0.f18284 = func_80005f4c(tbl[D_800c76b0.f215F8][D_800c76b0.f215FA], D_800c76b0.f18284);
    }
}

void func_80035a7c(void) {
    extern S_800c76b0_u6 D_800c76b0;

    u8 *base = D_800c76b0.f1827C->f60;

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = base[7];
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (D_800c76b0.f19A5C & 0x02000000) {
                if (mask & 0x80000000U) {
                    D_800c76b0.f19CAC = entry + 1;
                    D_800c76b0.f19CB0 = base + tbl->b;
                }
            } else {
                if (mask & 1) {
                    D_800c76b0.f19CAC = entry + 1;
                    D_800c76b0.f19CB0 = base + tbl->b;
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (D_800c76b0.f19D38[idx + 1]->flags & 1) {
                        D_800c76b0.f19D38[idx + 1]->f22C = entry + 1;
                        D_800c76b0.f19D38[idx + 1]->f230 = base + tbl->b;
                    }
                }
                mask >>= 1;
                idx++;
            }
            tbl++;
            idx = 0;
        } while (--cnt != 0);
    }
}

void func_80035b84(S35b84Arg *arg0) {
    extern S35b84Glob D_800c76b0;

    if (D_800c76b0.f215f8 >= 3) {
        func_80083758(&D_800e8d28, arg0->f26a);
    } else if (D_800c76b0.f19a5c & 0x02000000) {
        func_80083758(&D_800e8d28, arg0->f26a);
    } else {
        func_80083758(&D_800e8d08, arg0->f26a);
    }
}

s32 func_80035c08(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb684, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb604, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb53c, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb4a8, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb414, arg1)))));
}

void func_80035c9c(void *arg0) {
    extern s32 func_80040e58();
    extern s32 func_800424ec();

    u8 pad[32];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s3 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s3);
    temp_s1_2 = temp_s0 + 0x1B0;
    func_800424ec(temp_s3, temp_s0 + 0x180, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    func_800424ec(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    func_800424ec(temp_s3, temp_s0 + 0xD40, temp_s0 + 0xD70);
    func_800424ec(temp_s3, temp_s0 + 0x11A8, temp_s0 + 0x11D8);
    func_80036290(arg0, temp_s0, &D_800eb414);
    func_80036290(arg0, temp_s0, &D_800eb4a8);
    func_80036290(arg0, temp_s0, &D_800eb53c);
    func_80036290(arg0, temp_s0, &D_800eb604);
    func_80036290(arg0, temp_s0, &D_800eb684);
    func_80036694(arg0);
}

void func_80035dbc(s32 arg0, s32 arg1) {
    func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, (s32) &D_800eb78c, arg1);
}

void func_80035de8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
    func_80036290(arg0, temp_s0, (s32) &D_800eb78c);
    func_80036734(arg0, temp_s0);
}

s32 func_80035e34(s32 arg0, s32 arg1) {
    return arg1;
}

void func_80035e3c(Obj35e3c *arg0) {
    extern S_c76b0 D_800c76b0;

    void *p = arg0->f234;

    func_80036290(arg0, p, &D_800eb8e8);
    func_80036734(arg0, p);
    if ((D_800c76b0.f19A5C & 0x10000) &&
        (D_800c76b0.f19A41 == 2 || func_8004a328(D_800c76b0.f1827C->f24 + (D_800c76b0.f215FC << 5), D_800c76b0.f19A41, arg0->f28))) {
        MATRIX_u13 saved;
        void *old_p;

        func_8004a0a8(arg0);
        old_p = arg0->f234;
        arg0->f234 = arg0->f240;
        func_80036290(arg0, p, &D_800eb8e8);
        saved = D_800e9134;
        D_800e9134 = D_800e9154;
        func_80036734(arg0, arg0->f234);
        D_800e9134 = saved;
        arg0->f234 = old_p;
    }
}

Vec16_36008 *func_80036008(s32 arg0, Obj36008 *arg1, Dst36008 *arg2, Vec16_36008 *arg3) {
    VtxSrc36008 *sp[8];
    u32 cnt;
    Model36008 *mdl;
    Part36008 *p;
    u32 i;
    s32 *p1;
    s32 *p2;
    Vec16_36008 *dst;
    Vec16_36008 *off;
    u16 *idxp;

    cnt = arg2->count;
    arg2->f04 = arg3;
    arg3 += cnt;
    arg2->f08 = arg3;
    arg3 += cnt;
    arg2->f1C = arg3;
    arg3 += cnt;
    arg2->f20 = arg3;
    arg3 += cnt;
    mdl = arg1->model;
    if (mdl->morph != NULL) {
        p1 = mdl->morph;
        p2 = p1;
        p = mdl->parts;
        for (i = 0; i < mdl->count; i++) {
            sp[i] = p->verts;
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = arg3;
        off = &arg2->f14;
        idxp = arg2->f34;
        arg2->f0C = arg3;
        p1 = (s32 *)((u8 *)p1 + ((i * 4) + 4));
        i = cnt;
        arg3 += i;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        off = &arg2->f2C;
        arg2->f24 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        arg2->f10 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = off->x + (v->f0C * 256);
            dst->y = off->y + (v->f0D * 256);
            dst->z = off->z + (v->f0E * 256);
            dst++;
        } while (--i != 0);
    }
    return arg3;
}

void func_80036290(Arg36_0 *arg0, Arg36_1 *arg1, Arg36_2 *arg2) {
    u8 *bufs[8];
    SVec3 pos0;
    SVec3 norm0;
    SVec3 pos1;
    SVec3 norm1;
    u32 *base;
    u8 *src0;
    ModelInfo *info;
    u32 *hdr;
    u32 i;

    info = arg1->info;
    if (info->hdr != NULL) {
        u32 *src_ptrs = info->ptrs;
        base = info->hdr;
        hdr = info->hdr;
        i = 0;
        if (info->count != 0) {
            do {
                bufs[i] = (u8 *)*src_ptrs;
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        if (((u32)i << 1) & 1U) { *base = (i ^ 5) + (i ^ 7) + (i ^ 9) + (i ^ 11) + (i ^ 13) + (i ^ 15) + (i ^ 17) + (i ^ 19) + (i ^ 21) + (i ^ 23) + (i ^ 25) + (i ^ 27) + (i ^ 29) + (i ^ 31) + (i ^ 33) + (i ^ 35); }
        while (i < 8) {
            bufs[i] = NULL;
            i++;
        }
        {
            BlendEntry *ent;
            u8 *src2;
            u8 *src1;
            Mat36 *m0;
            Mat36 *m1;
            u8 *parts;
            s16 p1x;
            s16 m1tx;

            i = *hdr++;
            ent = (BlendEntry *)arg2->f34;
            src0 = arg2->fC;
            src2 = arg2->f24;
            src1 = arg2->f10;
            base = (u32 *)((u8 *)base + (i * 4 + 4));
            parts = arg0->parts;
            m0 = (Mat36 *)(parts + arg2->f0 * 0x178 + 0x38);
            m1 = (Mat36 *)(parts + arg2->f1 * 0x178 + 0x38);
            i = arg2->f2;
            do {
                u16 w = ent->weight;
                u32 w32 = w;
                if (w32 != 0) {
                    func_8004276c(m0, src0, &pos0);
                    func_8004276c(m0, src1, &norm0);
                    pos0.x += m0->tx;
                    pos0.y += m0->ty;
                    pos0.z += m0->tz;
                }
                if (w32 == 0) {
                    func_8004276c(m1, src2, &pos0);
                    func_8004276c(m1, src1, &norm0);
                    pos0.x += m1->tx;
                    pos0.y += m1->ty;
                    pos0.z += m1->tz;
                } else if (w32 < 0x1000) {
                    s32 iw;
                    func_8004276c(m1, src2, &pos1);
                    func_8004276c(m1, src1, &norm1);
                    iw = (u16)(0x1000 - w);
                    p1x = pos1.x;
                    m1tx = m1->tx;
                    pos1.x = p1x + m1tx;
                    pos1.y += m1->ty;
                    pos1.z += m1->tz;
                    pos0.x = (pos0.x * (s32)w32 + pos1.x * iw) >> 12;
                    pos0.y = (pos0.y * (s32)w32 + pos1.y * iw) >> 12;
                    pos0.z = (pos0.z * (s32)w32 + pos1.z * iw) >> 12;
                    norm0.x = (norm0.x * (s32)w32 + norm1.x * iw) >> 12;
                    norm0.y = (norm0.y * (s32)w32 + norm1.y * iw) >> 12;
                    norm0.z = (norm0.z * (s32)w32 + norm1.z * iw) >> 12;
                }
            L_apply:
                {
                    u8 **bp = bufs;
                    VtxGrp *g = (VtxGrp *)((u32)(ent->grp_idx * 4) + (u32)hdr);
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        VtxOut *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (VtxOut *)(*(u8 **)((u32)bp + ((u32)bi << 2)) + vi * 0x10);
                        vo->x = pos0.x;
                        vo->y = pos0.y;
                        vo->z = pos0.z;
                        idxp++;
                        vo->nx = (s8)((u16)norm0.x >> 8);
                        vo->ny = (s8)((u16)norm0.y >> 8);
                        vo->nz = (s8)((u16)norm0.z >> 8);
                        n--;
                        goto L_inner;
                    }
                }
                src1 += 8;
                src2 += 8;
                i--;
                ent++;
                src0 += 8;
            } while (i != 0);
            if (((u32)hdr << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = (u32)hdr + m1tx; }
        }
    }
}

void func_80036694(S36694Arg *arg0) {
    extern void func_80042454(void *, void *);
    extern void func_8008548c(void *, void *, s32);
    extern S36694Glob D_800c76b0;
    extern s32 D_800e9028;

    s32 sp10[16];
    u8 *sub = arg0->f234;

    func_80083748(sub + 0x4C);
    func_80042454(&D_800e9028, sp10);
    if (func_80083d2c(&arg0->f28, D_800c76b0.f18290) != 0) {
        if (!(arg0->f00 & 0x80000)) {
            func_800411b8(&D_800e9028, sub + 0xD0);
            func_8008548c(sub, &arg0->f78, 0);
        }
    }
}

void func_80036734(Arg0_36734 *arg0, Arg1_36734 *arg1) {
    extern void func_80042454(MATRIX_u17 *, void *);
    extern void func_800424ec(MATRIX_u17 *, MATRIX_u17 *, MATRIX_u17 *);
    extern void func_8008548c(Arg1_36734 *, void *, s32);
    extern GlobalC76B0 D_800c76b0;
    extern MATRIX_u17 D_800e9028;

    u8 m0[0x40];
    MATRIX_u17 m1;
    MATRIX_u17 m2;
    MATRIX_u17 m3;
    u8 pad_b0[0x40];
    VECTOR_u17 v;

    if (arg1->flags & 1) {
        func_80083748(&arg0->f234->f4C);
        func_80042454(&D_800e9028, m0);

        if (arg1->flags & 0x400) {
            m1 = arg1->mat;
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            func_80040d2c(&m1, &v);
            func_800416bc(&arg1->mat, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = D_800e9028;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            func_800424ec(&m2, &m3, &m2);
            func_800424ec(&m1, &m2, &m1);
            func_80042454(&m1, m0);
        }

        if (arg1->flags & 0x2000) {
            m1 = D_800e9028;
            m1.t[0] = arg1->mat.t[0];
            m1.t[1] = arg1->mat.t[1];
            m1.t[2] = arg1->mat.t[2];
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            func_80040d2c(&m1, &v);
            m2 = D_800e9028;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            func_800424ec(&m1, &m2, &m1);
            func_80042454(&m1, m0);
        }

        if (func_80083d2c(&arg0->f28, D_800c76b0.f18290) != 0) {
            if (!(arg0->flags & 0x80000)) {
                func_800411b8(m0, &arg1->fD0);
                func_8008548c(arg1, &arg0->f78, 0);
            }
        }
    }
    (void)pad_b0;
}
