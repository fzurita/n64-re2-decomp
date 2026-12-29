/* Merged Pure-C TU: ovl15/ovl15_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    SVECTOR v[6];
} Vec6;
typedef struct {
    u8 pad00[0x44];
    u8 f44[4];
} Work;
typedef struct {
    u8 pad[0x19CB4];
    s8 *f19CB4;
} S_c76b0;
typedef struct {
    s16 a, b, c;
    s16 rot;
    s32 part;
} Entry12;
typedef struct {
    s32 w[27];
} Tbl108;
typedef struct {
    s16 x, y, z;
} SVECTOR_u2;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad00[0x1C];
    union {
        VECTOR v;
        struct {
            s16 x_hi, x_lo;
            s16 y_hi, y_lo;
            s16 z_hi, z_lo;
        } h;
    } f1C;
    u8 pad28[0x10];
    u8 f38[0x14];
    VECTOR f4C;
    u8 f58[4];
    s16 f5C;
    u8 pad5E[6];
    void *f64;
} Part;
typedef struct {
    u8 pad00[0x234];
    u8 *f234;
    u8 pad238[0x91];
    u8 f2C9;
} Work_u2;
typedef struct {
    u8 pad00[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GState;
typedef struct {
    u8 pad[0x19A86];
    s8 f19A86;
} S_800c76b0;
typedef struct {
    u8 pad00[0x2CC];
    u8 f2CC;
    u8 f2CD;
} Work_u7;
typedef struct { u8 pad[6]; s16 f6; s32 f8; } Ovl15Tbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u9;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 f6;
    s32 f8;
} Entry15;
typedef struct {
    s16 x, y, z;
} SVECTOR_u10;
typedef struct Work_u10 Work_u10;
struct Work_u10 {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x299];
    u8 f2CD;
    u8 pad2CE[2];
    void (*f2D0)(Work_u10 *);
};
typedef struct {
    u8 pad00[0x19AAA];
    u16 f19AAA;
    u16 pad19AAC;
    u16 f19AAE;
    u16 pad19AB0;
    u16 f19AB2;
} GState_u10;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u11;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_u11;
typedef struct Work_u11 {
    u8 pad0[0x234];
    Part_u11 *f234;
    u8 pad238[0x95];
    u8 f2CD;
    u8 pad2CE[0x2];
    void (*f2D0)(struct Work_u11 *);
} Work_u11;
typedef struct {
    s16 x, y, z;
} SVECTOR_u12;
typedef struct {
    u8 pad00[0x234];
    u8 *f234;
} Work_u12;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
} Obj_ovl15_80165c54;
typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    s16 pad13A;
    s16 f13C;
} Elem178;
typedef struct {
    u8 pad[8];
    u16 unk8;
    u16 unkA;
} Ovl15Item;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u1;
typedef struct {
    u8 pad0[0x38];
    u8 mat[0x16];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
    u8 pad58[0x120];
} Part_u1;
typedef struct {
    u8 pad0[0x234];
    Part_u1 *f234;
} Work_u1;

extern Work D_800e1c60;
extern Vec6 ovl15_D_80165f8c;
extern Tbl108 ovl15_D_80165fbc;
extern s32 D_800e9028;
extern s16 ovl15_D_80166356;
extern s16 ovl15_D_80166358;
extern s16 ovl15_D_8016635a;
extern s16 ovl15_D_8016635c;
extern s16 ovl15_D_8016635e;
extern s16 D_800f9e40[];
extern s32 D_800e1134;
extern s32 ovl15_D_80166364;
extern Work_u10 D_800e1130;
extern s32 ovl15_D_80166368;
extern Ovl15Item ovl15_D_80166254[];
extern Ovl15Item *ovl15_D_8016636c;

extern void func_800837d0(s16, SVECTOR_u2 *, SVECTOR_u2 *);
extern void func_800838c0(void *, void *, void *, SVECTOR_u2 *);
extern s32 func_80052bd0();
extern s32 func_80052d10();
extern s32 func_80059e00();
extern void func_8004276c(void *, void *, SVECTOR_u1 *);
void ovl15_801654d0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void ovl15_801655f4(void *arg0);
void ovl15_80165a44(Work_u12 *arg0, s32 arg1, s32 arg2);
void ovl15_80165b98(void *arg0, s32 arg1);
void ovl15_80165cb8(void *arg0);
void ovl15_80165dc4(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);
void ovl15_80165e14(Work_u1 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6);

void ovl15_80164d08(void *arg0, s32 arg1) {
    extern void func_80037780(s32, s32, void *, SVECTOR *);

    Work *w = &D_800e1c60;
    Vec6 vecs = ovl15_D_80165f8c;

    func_80037780(0x030F2000, 0, w->f44, &vecs.v[0]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[1]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[2]);
    func_80037780(0x030F2000, 0, w->f44, &vecs.v[3]);
    func_80037780(0x030F2000, 0, w->f44, &vecs.v[4]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[5]);
}

void ovl15_80164e5c(s32 arg0) {
    extern s32 func_80037780();
    extern S_c76b0 D_800c76b0;

    Tbl108 tbl = ovl15_D_80165fbc;
    s32 off = arg0 * 0x24;
    s8 *p_tbl = (s8 *)&tbl;
    Entry12 *e0 = (Entry12 *)(p_tbl + off);
    Entry12 *e1;
    Entry12 *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = D_800c76b0.f19CB4 + (e0->part * 0x178);
    p0 = base + 0x38;
    func_80037780(0x11800, e0->rot, p0, e0);
    p1 = base + 0x1B0;
    e1 = (Entry12 *)(p_tbl + (off + 0xC));
    func_80037780(0x21000, e0->rot, p1, e1);
    p2 = base + 0x328;
    e2 = (Entry12 *)(p_tbl + (off + 0x18));
    func_80037780(0x11800, e0->rot, p2, e2);
    func_80037780(0x22000, (s16)(e0->rot + 0x400), p0, e0);
    func_80037780(0x1800, (s16)(e0->rot + 0x400), p1, e1);
    func_80037780(0x1000, (s16)(e0->rot + 0x400), p2, e2);
}

void ovl15_80165010(Work_u2 *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern GState D_800c76b0;

    SVECTOR_u2 vec;
    Part *p;

    p = (Part *)(arg0->f234 + 0xA48);
    switch (arg0->f2C9) {
    case 0:
        break;
    case 1:
        p->f64 = &D_800e9028;
        p->f1C.v.x = p->f4C.x;
        p->f1C.v.y = p->f4C.y;
        p->f1C.v.z = p->f4C.z;
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        func_800838c0(&p->f1C, p->f58, p->f38, &vec);
        ovl15_D_80166356 = -0x2BC;
        ovl15_D_80166358 = -0x1F4;
        ovl15_D_8016635a = 0x46;
        ovl15_D_8016635c = -0xD2;
        ovl15_D_8016635e = 0xA;
        arg0->f2C9++;
    case 2:
        {
            s16 ang = func_80032d14(p->f1C.h.x_lo, p->f1C.h.z_lo, D_800c76b0.f19AAA, D_800c76b0.f19AB2);
            vec.z = 0;
            vec.x = ovl15_D_80166356;
            func_800837d0(ang, &vec, &vec);
            p->f1C.v.x += vec.x;
            p->f1C.v.z += vec.z;
            p->f1C.v.y += ovl15_D_80166358;
            p->f5C += ovl15_D_8016635c;
            ovl15_D_80166358 += ovl15_D_8016635a;
            if (p->f1C.v.y >= 0) {
                p->f1C.v.y = 0;
                arg0->f2C9 = 0;
            }
            ovl15_D_8016635c += ovl15_D_8016635e;
            if (ovl15_D_8016635c >= 0) {
                ovl15_D_8016635c = 0;
                ovl15_D_8016635e = 0;
            }
        }
        break;
    }
}

void ovl15_801651d8(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        D_800f9e40[i] *= 6;
    }
}

void ovl15_80165210(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        D_800f9e40[i] /= 6;
    }
}

void ovl15_8016525c(s32 arg0) {
    extern S_800c76b0 D_800c76b0;

    s32 res;

    func_80052bd0(3, 0);
    func_80052d10(0xE, 0xD2, 0x28, 2);
    res = func_80059e00(arg0, 0);
    if (res & 1) {
        D_800c76b0.f19A86 = 4;
    }
    if (res & 2) {
        D_800e1134 = 0x03000000;
    }
}

u32 ovl15_801652e4(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 func_80033604();

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (func_80033604() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

void ovl15_80165364(Work_u7 *arg0) {
    arg0->f2CD = 0;
    switch (arg0->f2CC) {
    case 1:
        break;
    case 2:
    case 3:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 4:
        ovl15_801655f4(arg0);
        break;
    case 5:
    case 6:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 7:
        ovl15_80165b98(arg0, 4);
        break;
    case 8:
        ovl15_80165b98(arg0, 6);
        break;
    case 11:
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        ovl15_80165a44(arg0, 4, 9);
        break;
    case 12:
        break;
    case 13:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 14:
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        ovl15_80165cb8(arg0);
        break;
    case 15:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 18:
        ovl15_801654d0(arg0, 4, 0, 6, 0x2800, 0);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        ovl15_80165a44(arg0, 5, 4);
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        break;
    }
}

void ovl15_801654d0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 func_80033604();
    extern Ovl15Tbl ovl15_D_80166134[];

    s32 i;
    Ovl15Tbl *tbl;
    u32 off;
    for (i = arg1 - 1; i != -1; i--) {
        u32 idx;
        if (arg5 != 0) idx = (u8)((u32)(func_80033604() & 0xFF) % 24U);
        else idx = func_80033604() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (Ovl15Tbl *)((u8 *)ovl15_D_80166134 + off);
        } while (0);
        ovl15_80165e14(arg0, arg2, arg3, arg4, tbl->f6 + ((s8)func_80033604() << 4), tbl->f8, tbl);
    }
    if (((u32)i << 1) & 1U) {
        s32 t;
        off = i;
        t = ovl15_D_80166134[0].f8;
        tbl = (Ovl15Tbl *)((u8 *)ovl15_D_80166134 + off);
        tbl->f8 = t;
    }
}

void ovl15_801655f4(void *arg0) {
    extern s32 func_80033604();
    extern Entry15 ovl15_D_80166134[];

    SVECTOR_u9 sv;
    Entry15 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        ovl15_D_80166364 = func_80033604() & 7;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = 4U;
    p = &ovl15_D_80166134[ovl15_D_80166364];
    sv.vx = p->x + ((func_80033604() & 0xFF) * 2 - 0x7F);
    sv.vy = p->y + ((func_80033604() & 0xFF) * 2 - 0x7F);
    sv.vz = p->z + ((func_80033604() & 0xFF) * 2 - 0x7F);
    ovl15_80165e14(arg0, 0, 6, 0x2800, p->f6, p->f8, &sv);
}

void ovl15_801656e4(Work_u10 *arg0) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern s8 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u10 *);
    extern GState_u10 D_800c76b0;

    Work_u10 *pl;
    SVECTOR_u10 vec;
    s32 ang;

    pl = &D_800e1130;
    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = ovl15_801656e4;
        arg0->f2CD++;
        break;
    case 1:
    case 2:
    case 3:
        ang = func_80032d14(pl->f2A, pl->f32, arg0->f2A, arg0->f32);
        vec.x = D_800c76b0.f19AAA + func_80033604();
        {
            s32 r = func_80033604() - 0x320;
            vec.y = D_800c76b0.f19AAE + r;
        }
        vec.z = D_800c76b0.f19AB2 + func_80033604();
        func_80037780(0x12000, (s16)(ang + (func_80033604() << 4)), &D_800e9028, &vec);
        if (arg0->f2CD == 3) {
            arg0->f2D0 = NULL;
        }
        arg0->f2CD++;
        break;
    }
}

void ovl15_80165814(Work_u11 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u11 *);

    SVECTOR_u11 sp10;
    Part_u11 *parts = arg0->f234;

    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = ovl15_80165814;
        arg0->f2CD++;
        return;
    case 1:
        sp10.vx = ((s8)func_80033604()) * 2 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 4 + 0xC8;
        func_80037780(0x26032000, 0, &parts[6].f38, &sp10);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        sp10.vx = ((s8)func_80033604()) * 4 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 2 + 0xC8;
        func_80037780(0x64000, ((s8)func_80033604()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)func_80033604()) * 4 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 2 + 0xC8;
        func_80037780(0x34000, ((s8)func_80033604()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)func_80033604()) * 2 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 4 + 0xC8;
        func_80037780(0x08024000, ((s8)func_80033604()) * 16, &parts[6].f38, &sp10);
        func_80037780(0x08024000, ((s8)func_80033604()) * 16, &parts[6].f38, &sp10);
        break;
    }
    if (arg0->f2CD == 0x40) {
        arg0->f2D0 = NULL;
    }
    arg0->f2CD++;
}

void ovl15_80165a44(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s8 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u12 *);

    SVECTOR_u12 vec;
    u8 *p;
    s32 base;
    s32 id;

    p = arg0->f234;
    vec.x = func_80033604() << 1;
    vec.y = -0x190;
    vec.z = 0;
    p += 0xA80;
    {
        s32 r = func_80033604() << 4;
        base = (arg1 << 24) | (arg2 << 16);
        id = base | 0x2000;
        func_80037780(id, r, p, &vec);
    }

    vec.x = (func_80033604() << 1) + 0x12C;
    vec.y = -0x12C;
    vec.z = 0x384;
    func_80037780(id, func_80033604() << 4, p, &vec);

    vec.x = (func_80033604() << 1) - 0x258;
    vec.y = -0xC8;
    vec.z = -0x3E8;
    func_80037780(id, func_80033604() << 4, p, &vec);

    vec.x = (func_80033604() << 1) - 0x190;
    vec.y = -0x190;
    vec.z = 0xC8;
    func_80037780(base | 0x2800, func_80033604() << 4, p, &vec);
}

void ovl15_80165b98(void *arg0, s32 arg1) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = ovl15_80165b98;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        ovl15_D_80166368 = arg1;
        return;
    }
    ovl15_801654d0(arg0, 1, 0, 6, 0x3000, 1);
    ovl15_801654d0(arg0, 1, 0, 6, 0x3000, 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == ovl15_D_80166368) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}

void ovl15_80165c54(Obj_ovl15_80165c54 *arg0, Elem178 *arg1) {
    extern GlobalC76B0 D_800c76b0;

    s32 flags = arg1->f0;
    u16 rot;

    if (D_800c76b0.f21962 & 8) {
        flags |= 0x4A;
    }
    arg1->f0 = flags;
    rot = arg0->f66;
    arg1->f138 = 0x8000;
    arg1->f134 = 0;
    arg1->f132 = -10;
    arg1->f136 = 0;
    arg1->f13C = 0;
    arg1->f60 = 0x202038;
    arg1->f130 = rot + 0x800;
}

void ovl15_80165cb8(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        ovl15_D_8016636c = ovl15_D_80166254;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = ovl15_80165cb8;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        return;
    }
    do {
        if (!(ovl15_D_8016636c->unkA & 2)) {
            temp_s0 = temp_s3 + (ovl15_D_8016636c->unk8 * 0x178) + 0x38;
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x1800) | 0x06000000, 0, temp_s0, ovl15_D_8016636c);
        }
    } while ((ovl15_D_8016636c++)->unkA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}

void ovl15_80165dc4(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *base = *(u8 **)((s8 *)arg0 + 0x234);
    u32 i;

    for (i = 0; i < arg1; i++) {
        u8 *p = base + i * 0x178;
        *(u32 *)(p + 0x60) = (*(u32 *)(p + 0x60) & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}

void ovl15_80165e14(Work_u1 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u1 *);

    SVECTOR_u1 sp10;
    Part_u1 *p;

    p = &arg0->f234[arg5];
    func_8004276c(&p->mat, arg6, &sp10);
    sp10.vx += p->f4E;
    sp10.vy += p->f52;
    sp10.vz += p->f56;
    func_80037780((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &D_800e9028, &sp10);
}
