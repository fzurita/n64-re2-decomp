/* Merged Pure-C TU: ovl01/game/ovl01_mod_231 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0xC];
    void *f70;
    u8 pad74[4];
    u8 f78[0x12B];
    u8 f1A3;
    u8 pad1A4[0x6E];
    s16 f212;
} Obj88990;
typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38[0x14];
    u8 f4C[0x12C];
} Part88990;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S_c76b0;
typedef union {
    MATRIX m;
    s32 w[8];
} MatUnion;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u1;
typedef struct {
    s32 a, b, c, d;
} Vec4;
typedef struct Obj88B5C {
    s32 f_0x0;
    u8 pad_04[4];
    MatUnion mat;
    u8 pad_28[0x24];
    u8 f_0x4C[0x18];
    s32 f_0x64;
    u8 pad_68[0x68];
    u8 f_0xD0[0x54];
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_12A[2];
    struct Obj88B5C *parent;
} Obj88B5C;
typedef struct {
    u8 pad_0[0x18290];
    s32 f_0x18290;
} SysC76B0;
typedef struct {
    s32 f0;
    u8 pad4[4];
    u8 f8[0x5C];
    s32 f64;
    u8 pad68[0xC4];
    s32 *f12C;
} Arg88e34;
typedef struct { u8 pad[7]; u8 f7; } Sub;
typedef struct { u8 pad0[0xC4]; Sub *fc4; u8 pad1[0x1A3 - 0xC8]; u8 f1a3; u8 pad2[0x234 - 0x1A4]; s32 f234; } Obj;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    s16 f_0x2C;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 f_0x14;
        } u;
    } m38;
    s32 f_0x58;
    s16 f_0x5C;
    u8 pad_0x5E[2];
    s32 f_0x60;
    void *f_0x64;
    u8 pad_0x68[0x40];
    s32 f_0xA8;
    s32 f_0xAC;
    s32 f_0xB0;
    void *f_0xB4;
    u8 pad_0xB8[4];
    s32 f_0xBC;
    u8 pad_0xC0[4];
    u16 f_0xC4;
    u16 f_0xC6;
    s32 f_0xC8;
    s32 f_0xCC;
    u8 pad_0xD0[0x40];
    s8 f_0x110;
    u8 pad_0x111[0x1B];
    void *f_0x12C;
    s16 f_0x130;
    s16 f_0x132;
    s16 f_0x134;
    s16 f_0x136;
    s16 f_0x138;
    s16 f_0x13A;
    u8 pad_0x13C[0x3C];
} Part88F1C;
typedef struct {
    u8 pad_0[0x14];
    MATRIX f_0x14;
    u8 pad_0x34[0x3C];
    MATRIX *f_0x70;
    u8 pad_0x74[0x44];
    s32 f_0xB8;
    s32 f_0xBC;
    s32 f_0xC0;
    s32 *f_0xC4;
    u8 pad_0xC8[0xC];
    u16 f_0xD4;
    u16 f_0xD6;
    u8 pad_0xD8[4];
    s32 f_0xDC;
    u8 pad_0xE0[0xC3];
    u8 f_0x1A3;
    u8 pad_0x1A4[0x14];
    MATRIX f_0x1B8;
    s32 f_0x1D8;
    s16 f_0x1DC;
    u8 pad_0x1DE[0x56];
    Part88F1C *f_0x234;
} Obj88F1C;
typedef struct {
    u16 f_0x0;
    u16 f_0x2;
    u16 f_0x4;
    u16 f_0x6;
} Hdr88F1C;
typedef struct {
    s32 w[8];
} Mat32;
typedef struct {
    s16 m[3][3];
} Mat3x3;
typedef struct {
    s32 f00;
    s32 f04;
    s16 m[3][3];
    s16 f1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    Mat32 f38;
    s32 f58;
    s16 f5C;
    s16 f5E;
    s32 f60;
    s32 f64;
    u8 pad68[0xC4];
    s32 f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u8 pad00[0x14];
    s32 f14;
    u8 pad18[0x58];
    Mat32 *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 *f1A4;
    u8 pad1A8[0x10];
    Mat32 f1B8;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part *f234;
} Obj_u5;
typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    s16 pad1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    MATRIX mat;
    s32 f58;
    s16 f5C;
    s16 pad5E;
    s32 f60;
    void *f64;
    u8 pad68[0xA8];
    s8 f110;
    u8 pad111[0x1B];
    void *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part8940c;
typedef struct {
    u8 pad0[0x14];
    u8 f14[0x5C];
    void *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 pad1A4[0x14];
    MATRIX mat;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part8940c *f234;
} Obj8940c;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    s16 f08[1];
} Arg1_8940c;
typedef struct {
    u8 pad[0x14];
    s32 f14;
} Sub896c0;
typedef struct {
    u8 pad0[0xB4];
    Sub896c0 *fB4;
    u8 padB8[4];
    Sub896c0 *fBC;
    u8 padC0[0xB8];
} Elem896c0;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1[0x90];
    Elem896c0 *f234;
} Arg896c0;
typedef struct M2cAutoStruct_func_80089730_arg0 { s32 f_0x0; u8 pad_0[0x19F]; u8 f_0x1A3; u8 pad_1[0x6E]; s16 f_0x212; u8 pad_2[0x20]; s32 *f_0x234; } M2cAutoStruct_func_80089730_arg0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18288];
    u32 *f18288;
} GlobalC76B0;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s16 vx;             /* 0x028 */
    s16 vy;             /* 0x02A */
    s16 vz;             /* 0x02C */
    s16 rx;             /* 0x02E */
    s16 ry;             /* 0x030 */
    s16 rz;             /* 0x032 */
    u8 pad34[4];
    MATRIX mat;         /* 0x038 */
    u8 pad58[0xB9];
    s8 f111;            /* 0x111 */
    s8 f112;            /* 0x112 */
    u8 pad113[0xB];
    s16 state;          /* 0x11E */
    u8 pad120[4];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Obj897d4;
typedef struct {
    u32 f0;
    u8 pad4[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0xD8];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    u16 pad13A;
    s16 f13C;
} Arg_89a98;
typedef struct {
    u8 pad[0x66];
    u16 f66;
} Sub89b7c;
typedef struct {
    u8 pad0[0x18288];
    Sub89b7c *f18288;
    u8 pad1[0x96D6];
    u8 f21962;
} G800c76b0;
typedef struct {
    s32 f00;
    u8 pad0[0x24];
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
    u16 f30;
    s16 f32;
    u8 pad1[0xDD];
    s8 f111;
    u8 pad2[0xC];
    s16 f11e;
    u8 pad3[0x10];
    u16 f130;
    u16 f132;
    s8 f134;
    s8 f135;
    u16 f136;
} Arg89b7c;
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S89d54;

extern void func_80083200(void *, void *);
extern void func_800411b8(MATRIX *, void *);
extern void func_8004a5bc(s32, Obj88B5C *);
extern void func_8008548c(Obj88B5C *, s32, s32);
extern u8 func_80033604(void);
extern void func_80037780(u32, s32, MATRIX *, s32);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_800667d4(s32 *, s32, s32, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern void func_80041d50();
extern void func_80089dc8(s32, u8 *, void *);
void func_80088b5c(s32 arg0, Obj88B5C *arg1, s32 arg2, MATRIX *arg3);
void func_80088e34(s32 arg0, Arg88e34 *arg1, s32 arg2, s32 arg3);
void func_800897d4(Obj897d4 *arg0, MATRIX *arg1);
void func_80089a98(Arg_89a98 *arg0);
void func_80089b7c(Arg89b7c *arg0);
void func_80089c3c(void *arg0, void *arg1, void *arg2, s32 arg3);

void func_80088990(Obj88990 *arg0, Part88990 *arg1, u32 arg2, s32 arg3) {
    extern void func_80040d2c(MATRIX *, VECTOR *);
    extern void func_80040e58(void *, MATRIX *);
    extern void func_8004226c(void *, MATRIX *, MATRIX *);
    extern void func_800424ec(void *, MATRIX *, MATRIX *);
    extern s32 func_80083d2c(s32, s32);
    extern S_c76b0 D_800c76b0;

    VECTOR vec;
    MATRIX mat;
    u8 cnt;

    if (arg2 & 0x02000000) {
        func_80040e58(arg0->f64, &mat);
        if (arg2 & 0x01000000) {
            mat.t[0] = arg0->f14.t[0];
            mat.t[1] = arg0->f14.t[1];
            mat.t[2] = arg0->f14.t[2];
            func_800424ec(arg0->f70, &mat, &arg0->f14);
        } else {
            func_8004226c(arg0->f70, &mat, &arg0->f14);
        }
    } else {
        func_80040e58(arg0->f64, &arg0->f14);
    }
    if (arg2 & 0x800) {
        vec.vx = arg0->f212;
        vec.vy = arg0->f212;
        vec.vz = arg0->f212;
        func_80040d2c(&arg0->f14, &vec);
    }
    func_80083200(arg0->f78, arg1->f4C);
    cnt = arg0->f1A3;
    if (func_80083d2c(arg3, D_800c76b0.f18290) != 0 && !(arg2 & 0x80000)) {
        do {
            if (arg1->f0 & 1) {
                func_80088b5c(arg0, arg1, arg1->f0, arg1->f38);
            }
            arg1++;
        } while (--cnt != 0);
    } else {
        do {
            if (arg1->f0 & 0x9000) {
                if (arg1->f0 & 1) {
                    func_80088b5c(arg0, arg1, arg1->f0, arg1->f38);
                }
            } else {
                if (arg1->f0 & 1) {
                    func_80088e34(arg0, arg1, arg1->f0, arg1->f38);
                }
            }
            arg1++;
        } while (--cnt != 0);
    }
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1A3 = (u8)(arg0->f78[0] + arg0->f78[1] + arg0->f78[2] + arg0->f78[3] + arg0->f78[4] + arg0->f78[5] + arg0->f78[6]);
    }
}

void func_80088b5c(s32 arg0, Obj88B5C *arg1, s32 arg2, MATRIX *arg3) {
    extern void func_80040d2c(MATRIX *, VECTOR_u1 *);
    extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);
    extern void func_80042454(MATRIX *, MATRIX *);
    extern void func_800424ec(s32, MATRIX *, MATRIX *);
    extern s32 func_80083d2c(void *, s32);
    extern SysC76B0 D_800c76b0;
    extern MATRIX D_800e9048;

    MatUnion mat;
    VECTOR_u1 vec;
    s32 f64;
    MATRIX *am;

    f64 = arg1->f_0x64;
    am = &arg1->mat.m;
    if (arg1->parent != 0) {
        if (!(arg1->parent->f_0x0 & 1)) {
            if (arg1->parent->f_0x0 & 0x20) {
                arg1->f_0x0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        func_800424ec(f64, am, arg3);
    }
    if (arg2 & 0x800) {
        s32 w4, t0;
        mat.w[0] = arg1->mat.w[0];
        mat.w[1] = arg1->mat.w[1];
        {
            s32 sx = arg1->parent->sx;
            s32 w2 = arg1->mat.w[2];
            s32 tx = arg1->mat.m.t[0];
            mat.w[2] = w2;
            t0 = (tx * sx) >> 12;
        }
        mat.w[3] = arg1->mat.w[3];
        w4 = arg1->mat.w[4];
        mat.m.t[0] = t0;
        mat.m.t[1] = (arg1->mat.m.t[1] * arg1->parent->sy) >> 12;
        mat.m.t[2] = (arg1->mat.m.t[2] * arg1->parent->sz) >> 12;
        mat.w[4] = w4;
        func_800424ec(f64, &mat.m, arg3);
    }
    if (arg2 & 0x20) {
        func_800897d4(arg1, arg3);
    }
    func_80042454(arg3, &mat.m);
    if (arg2 & 0x400) {
        vec.vx = arg1->sx;
        vec.vy = arg1->sy;
        vec.vz = arg1->sz;
        func_80040d2c(&mat.m, &vec);
    }
    if (arg2 & 0x2000) {
        s16 *drow;
        s32 i, j;
        s16 *srow;
        drow = mat.m.m[0];
        vec.vx = arg1->sx;
        i = 2;
        srow = D_800e9048.m[0];
        vec.vy = arg1->sy;
        vec.vz = arg1->sz;
        do {
            s16 *dp = drow;
            j = 2;
            {
                s16 *sp = srow;
                do {
                    *dp++ = *sp++;
                } while (--j != -1);
            }
            drow += 3;
            srow += 3;
        } while (--i != -1);
        func_80040d2c(&mat.m, &vec);
        func_8004226c(&mat.m, arg3, &mat.m);
        *(Vec4 *)&mat.m.t[0] = *(Vec4 *)&arg3->t[0];
    }
    if (func_80083d2c(arg1->f_0x4C, D_800c76b0.f_0x18290) == 0) {
        arg2 |= 0x4000;
    }
    if (!(arg2 & 0x4000)) {
        if (!(arg2 & 0x18)) {
            func_800411b8(&mat.m, arg1->f_0xD0);
            func_8008548c(arg1, arg0 + 0x78, arg0);
            return;
        }
        if (arg2 & 8) {
            func_8004a5bc(arg0 + 0x78, arg1);
        }
        func_800411b8(&mat.m, arg1->f_0xD0);
        func_8008548c(arg1, arg0 + 0x78, arg0);
    }
    if (arg2 & 8) {
        func_80089a98(arg1);
    } else if (arg2 & 0x10) {
        func_80089b7c(arg1);
    }
}

void func_80088e34(s32 arg0, Arg88e34 *arg1, s32 arg2, s32 arg3) {
    extern void func_80042454(s32, void *);
    extern void func_800424ec(s32, void *, s32);

    s32 sp10[12];
    s32 *p = arg1->f12C;
    s32 f64 = arg1->f64;
    void *f8 = arg1->f8;
    if (p != NULL) {
        if (!(*p & 1)) {
            if (*p & 0x20) {
                arg1->f0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        func_800424ec(f64, f8, arg3);
    }
    func_80042454(arg3, sp10);
    if (arg2 & 8) {
        func_80089a98(arg1);
        return;
    }
    if (arg2 & 0x10) {
        func_80089b7c(arg1);
    }
}

s32 func_80088eec(Obj *arg0, s32 arg1) {
    arg0->f1a3 = arg0->fc4->f7;
    arg0->f234 = arg1;
    return arg1 + arg0->f1a3 * 0x178;
}

s32 func_80088f1c(Obj88F1C *arg0, s32 arg1, Hdr88F1C *arg2) {
    extern MATRIX D_800e9028;
    extern s16 D_800e9048[3][3];

    u8 unused[0x110];
    Part88F1C *p;
    Part88F1C *base;
    s16 *pos_tbl;
    u32 *hier_tbl;
    u32 *hier_base;
    s32 i, j, k;
    s32 count;
    s32 pos_idx;
    s32 model_off;
    s32 hier_cnt;
    s32 part_no;

    pos_idx = part_no = 0;
    count = arg0->f_0x1A3;
    base = p = arg0->f_0x234;
    hier_base = hier_tbl = (u32 *)((u8 *)arg2 + (arg2->f_0x2 & 0xFFFC));
    hier_cnt = arg2->f_0x6;
    pos_tbl = (s16 *)((u8 *)arg2 + 8);
    model_off = arg0->f_0xC4[2];

    p->f_0x64 = &arg0->f_0x14;
    p->f_0x12C = arg0;
    arg0->f_0x1D8 = 0;
    arg0->f_0x1DC = 0;
    arg0->f_0x1B8 = D_800e9028;
    arg0->f_0x70 = &arg0->f_0x1B8;

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->m38.m = D_800e9028;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &D_800e9048[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->f_0x60 = 0x808080;
        p->f_0x4 = 0;
        p->f_0x58 = 0;
        p->f_0x5C = 0;
        p->f_0x130 = 0;
        p->f_0x132 = 0;
        p->f_0x134 = 0;
        p->f_0x136 = 0;
        p->f_0x138 = 0;
        p->f_0x13A = 0;
        p->f_0x0 = 1;
        p->m38.u.f_0x14 = 0;
        p->f_0x110 = part_no;
        p->f_0xA8 = arg0->f_0xB8;
        p->f_0xAC = arg0->f_0xBC;
        p->f_0xB0 = arg0->f_0xC0;
        p->f_0xB4 = arg0->f_0xC4;
        p->f_0xC4 = arg0->f_0xD4;
        p->f_0xC6 = arg0->f_0xD6;
        p->f_0xCC = arg0->f_0xDC;
        p->f_0xC8 = model_off;
        p->f_0xB4 = NULL;
        p->f_0xBC = 0;

        p->f_0x28 = p->f_0x1C = pos_tbl[pos_idx ^ 1];
        p->f_0x2A = p->f_0x20 = pos_tbl[(pos_idx + 1) ^ 1];
        p->f_0x2C = p->f_0x24 = pos_tbl[(pos_idx + 2) ^ 1];
        model_off += 0x10;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *cp = (u8 *)((u32)child_ptr ^ 3);
                child_ptr++;
                base[*cp].f_0x64 = &p->m38;
                base[*cp].f_0x12C = p;
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            p->f_0x64 = &D_800e9028;
            p->f_0x12C = NULL;
        }
        p++;
        part_no++;
    }
    return arg1;
}

void func_80089230(Obj_u5 *arg0) {
    extern Mat32 D_800e9028;
    extern Mat3x3 D_800e9048;

    u8 stack_pad[272];
    s32 cnt;
    Part *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = arg0->f1A3;
    p = arg0->f234;
    tbl = (s16 *)(arg0->f1A4 + 8);
    p->f64 = (s32)&arg0->f14;
    p->f12C = (s32)arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f1B8 = D_800e9028;
    arg0->f70 = &arg0->f1B8;

    while (--cnt != -1) {
        s16 *dst;
        s16 *src;
        p->f38 = D_800e9028;
        dst = &p->m[0][0];
        i = 2;
        src = &D_800e9048.m[0][0];
        do {
            s16 *d = dst;
            s16 *s;
            j = 2;
            s = src;
            do {
                *d++ = *s++;
            } while (--j != -1);
            dst += 3;
            src += 3;
        } while (--i != -1);
        p->f60 = 0x00808080;
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        *(s16 *)((u8 *)p + 0x4C) = 0;
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0;
        p->f136 = 0;
        p->f138 = 0;
        p->f13A = 0;
        p->f28 = p->f1C = tbl[k ^ 1];
        p->f2A = p->f20 = tbl[(k + 1) ^ 1];
        p->f2C = p->f24 = tbl[(k + 2) ^ 1];
        k += 3;
        p++;
    }
}

void func_8008940c(Obj8940c *arg0, Arg1_8940c *arg1) {
    extern MATRIX D_800e9028;
    extern u16 D_800e9048[3][3];

    u8 pad_stack[0x110];
    s32 i, j, k;
    s32 idx;
    Part8940c *part;
    Part8940c *base_part;
    u32 *tree;
    u32 *tree_base;
    s32 n_parts;
    u32 n_tree;
    s16 *pos;
    s32 part_id;

    idx = part_id = 0;
    n_parts = arg0->f1A3;
    part = arg0->f234;
    n_tree = arg1->f06;
    tree = (u32 *)((u8 *)arg1 + (arg1->f02 & 0xFFFC));
    part->f64 = arg0->f14;
    base_part = part;
    pos = arg1->f08;
    part->f12C = arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->mat = D_800e9028;
    arg0->f70 = &arg0->mat;
    tree_base = tree;
    while (--n_parts != -1) {
        u16 *dst_row;
        u16 *src_row;
        part->mat = D_800e9028;
        dst_row = &part->m[0][0];
        i = 2;
        src_row = &D_800e9048[0][0];
        do {
            u16 *dst_p = dst_row;
            u16 *src_p;
            j = 2;
            src_p = src_row;
            do {
                *dst_p++ = *src_p++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        part->f60 = 0x808080;
        part->f04 = 0;
        part->f58 = 0;
        part->f5C = 0;
        part->f130 = 0;
        part->f132 = 0;
        part->f134 = 0;
        part->f136 = 0;
        part->f138 = 0;
        part->f13A = 0;
        part->f00 = 1;
        *(s16 *)&part->mat.t[0] = 0;
        part->f110 = part_id;
        part->f28 = part->f1C = pos[idx ^ 1];
        part->f2A = part->f20 = pos[(idx + 1) ^ 1];
        part->f2C = part->f24 = pos[(idx + 2) ^ 1];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *p = (u8 *)((u32)ch ^ 3);
                ch++;
                base_part[*p].f64 = &part->mat;
                base_part[*p].f12C = part;
            }
            tree++;
            n_tree--;
        } else {
            part->f64 = &D_800e9028;
            part->f12C = 0;
        }
        part++;
        part_id++;
    }
}

s32 func_800896c0(Arg896c0 *arg0) {
    s32 count = arg0->f1A3;
    Elem896c0 *p = arg0->f234;
    s32 total = 0;

    while (--count != -1) {
        total += 0xC;
        total += p->fB4->f14 * 0x14;
        total += p->fBC->f14 * 0x1A;
        p++;
    }
    return total;
}

void func_80089730(M2cAutoStruct_func_80089730_arg0 *arg0) {
    extern s32 func_80040d2c();
    extern s32 func_80040e58();

    s32 sp10[3];
    s32 *temp_a1;
    s32 *var_s0;
    s32 temp_a2;
    s32 temp_s1;
    u8 temp_v0;
    u8 var_s1;
    void *temp_a3;
    temp_s1 = (unsigned char *)(arg0) + 0x14;
    var_s0 = arg0->f_0x234;
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    if (arg0->f_0x0 & 0x800) {
        sp10[0] = (s32) arg0->f_0x212;
        sp10[1] = (s32) arg0->f_0x212;
        sp10[2] = (s32) arg0->f_0x212;
        func_80040d2c(temp_s1, sp10);
    }
    var_s1 = arg0->f_0x1A3;
    do {
        func_80088e34(arg0, var_s0, *var_s0, var_s0 + 0xE);
        var_s0 += 0x5E;
        temp_v0 = var_s1 - 1;
        var_s1 = temp_v0;
    } while (temp_v0);
}

void func_800897d4(Obj897d4 *arg0, MATRIX *arg1) {
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern GlobalC76B0 D_800c76b0;

    MATRIX m1;
    SVECTOR sv;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    u32 *gptr = D_800c76b0.f18288;
    s32 floor_y;

    if (arg0->state == 0) {
        sv.vy = arg0->vx;
        sv.vz = 0;
        sv.vx = 0;
        func_80040e58(&sv, &m1);
        sv.vx = arg0->vz;
        sv.vy = arg0->vy;
        func_8004276c(&m1, &sv, (SVECTOR *)&arg0->vx);
        arg0->state = 3;
        arg0->f112 = 15;
    }

    if (arg0->state >= 2) {
        floor_y = func_80069f1c(&arg0->mat.t[0], 100, 0x2000, 1);
        arg1->t[0] += arg0->vx;
        arg0->vy += arg0->f111;
        arg1->t[1] += arg0->vy;
        arg1->t[2] += arg0->vz;

        if (floor_y < arg1->t[1]) {
            arg0->state--;
            arg1->t[1] = floor_y;
            arg0->vy = (s16)(arg0->vy * -1) >> 2;
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            func_80037780((((*gptr >> 19) & 0x18) << 16) | 0x7D0, func_80033604() * 16, &arg0->mat, 0);
            if (arg0->flags & 0x10) {
                arg0->flags |= 0x2000;
                arg0->f124 = 7000;
                arg0->f128 = 7000;
                arg0->f126 = 0;
                arg0->state = 1;
            }
            if (arg0->state == 1) {
                arg1->t[1] = floor_y;
                arg0->flags &= ~1;
            }
        }

        if (func_800667d4(&arg0->mat.t[0], 100, 1 << (arg0->mat.t[1] / -1800), 0x2000) != 0) {
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            arg0->vx *= -1;
            arg0->vz *= -1;
        }
    }

    if (arg0->f112 >= 0) {
        sv.vx = arg0->rx;
        sv.vy = arg0->ry;
        sv.vz = arg0->rz;
        func_80040e58(&sv, &m2);
        func_80089c3c(&arg0->mat, &m2, &arg0->mat, 0x1000 - (arg0->f112 << 8));
        arg0->f112--;
    }
    (void)m3;
    (void)m4;
}

void func_80089a98(Arg_89a98 *arg0) {
    extern void func_80040e58(SVECTOR *, MATRIX *);

    MATRIX mat;
    SVECTOR sv;
    SVECTOR out;

    if ((arg0->f138 & 0x7FFF) >= 29) {
        arg0->f0 = 0;
    } else {
        arg0->f138++;
    }
    arg0->f132 += arg0->f136;
    arg0->f50 += arg0->f132;
    sv.vy = arg0->f130;
    sv.vz = 0;
    sv.vx = 0;
    func_80040e58(&sv, &mat);
    arg0->f134 += arg0->f13C;
    if (arg0->f134 < 0) {
        arg0->f134 = 0;
    }
    sv.vx = arg0->f134;
    sv.vy = 0;
    func_8004276c(&mat, &sv, &out);
    arg0->f4C += out.vx;
    arg0->f54 += out.vz;
}

void func_80089b7c(Arg89b7c *arg0) {
    extern G800c76b0 D_800c76b0;

    if (arg0->f136 & 0x7FFF) {
        arg0->f136--;
        arg0->f130 += arg0->f134;
        arg0->f132 += arg0->f135;
        if (arg0->f136 == 0x8000) {
            s32 flags = arg0->f00;
            if (D_800c76b0.f21962 & 8) {
                flags |= 0x1062;
            }
            arg0->f00 = flags;
            arg0->f28 = 0;
            arg0->f11e = 0;
            arg0->f2c = 0;
            arg0->f2a = 0;
            arg0->f111 = 0x1E;
            arg0->f2e = 0;
            arg0->f30 = D_800c76b0.f18288->f66;
            arg0->f32 = 0x400;
        }
    }
}

void func_80089c3c(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 temp_v1;

    temp_v1 = 0x1000 - arg3;
    (*(s16 *)(arg2)) = (s16) ((u32) (((*(s16 *)(arg0)) * temp_v1) + ((*(s16 *)(arg1)) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (2))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (2))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (2))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (4))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (4))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (4))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (6))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (6))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (6))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (8))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (8))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (8))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (0xA))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (0xA))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (0xA))) * arg3)) >> 0xC);
    func_80041d50(arg2, arg2);
}

void func_80089d54(S89d54 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u8 *ptr = arg2 + (arg0->f1e8 << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & 0xFFFF;
    s32 idx;
    if (arg3 & 0xFFFF0000) {
        v = (u32)(arg2 + (v >> 16));
        idx = cnt - arg0->f1e9 - 1;
        if (((u32)arg3 << 1) & 1U) {
            ptr = arg2 + arg3; cnt = arg3 ^ 1; { u32 p0 = arg2[0]; u32 p1 = arg2[1]; arg2[9] = p0 + p1 + *ptr + cnt; arg2[8] = *ptr ^ cnt; }
            return;
        }
    } else {
        u8 *b;
        v >>= 16;
        idx = arg0->f1e9;
        b = arg2 + v;
        v = (u32)b;
    }
    idx <<= 2;
    arg0->f214 = (void *)(v + idx);
    func_80089dc8(arg1, arg2, arg0->f214);
}
