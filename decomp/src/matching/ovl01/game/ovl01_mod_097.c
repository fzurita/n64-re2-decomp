/* Merged Pure-C TU: ovl01/game/ovl01_mod_097 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x14];
    s32 x;
    s32 y;
    s32 z;
} S3307cObj;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} S3307cVec;
typedef struct {
    s32 f00;
    s16 f04;
} S3307cOff;
typedef struct {
    u8 pad[0x18268];
    s32 unk18268;
} S_800c76b0;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x198];
    u16 f200;
    u16 f202;
    u16 f204;
} Obj331fc;
typedef struct {
    u8 pad0[0x18288];
    Obj331fc *f18288;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u7;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    s16 ry;
    u8 pad68[0x198];
    s16 ox;
    s16 oy;
    s16 oz;
} S_arg0;
typedef struct { u16 f0; u16 f2; u16 f4; } Out_33404;
typedef struct { u16 f0; u16 f2; u16 f4; } In_33404;
typedef struct { u8 pad0[4]; u16 f4; u8 pad6[2]; u16 f8; u16 fA; } Frame_33404;
typedef struct { u8 pad0[0x1E8]; u8 f1E8; u8 f1E9; } Sub_18288;
typedef struct { u8 pad0[0x18288]; Sub_18288 *f18288; } S_800c76b0_u8;
typedef struct {
    u8 pad0[0x1E0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xBE];
    s16 f2A8;
    s16 f2AA;
    s16 f2AC;
} Obj334c8;
typedef struct {
    u32 off : 16;
    u32 cnt : 16;
} Hdr334c8;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Frame334c8;
typedef struct {
    u8 pad[0x18270];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } f18270;
} S_800c76b0_u10;
typedef struct {
    u8 pad0[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part376;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x176];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part376 *f234;
} WorkObj;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 *f14;
    u8 *f18;
} Hdr337c4;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 padF[9];
    u32 f18;
    u8 pad1C[0x24];
    u8 f40[0x28];
} Entry337c4;
typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx337c4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u15;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
} S_sp30;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_f14;
typedef struct {
    s16 f0;
    u16 f2;
    u8 pad4[4];
    s16 f8;
    s16 fA;
    s16 fC;
    u8 fE;
    u8 padF;
    s16 f10;
    u16 pad12;
    S_f14 *f14;
} S_arg0_u15;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18204];
    Gfx *gdl;
    u8 pad18208[0x88];
    s32 f18290;
    u8 pad18294[0x17A8];
    s32 f19A3C;
    u8 pad19A40[0x40];
    s32 f19A80;
} Sys33B7C;
typedef struct {
    u32 f00;
    u32 w;
    s32 h;
    u32 f0C;
    u32 f10;
    u32 img;
} Tex33B7C;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;
typedef struct {
    s32 m[5];
    Vec4i t;
} Mat33B7C;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 tc0;
    s16 tc1;
    u32 col;
} Vtx33B7C;
typedef struct {
    s32 f00;
    u16 w;
    u16 h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 pad0F;
    s16 ry;
    u8 pad12[6];
    u8 r;
    u8 g;
    u8 b;
    u8 mode;
    u8 pad1C[0x4C];
} Eff33B7C;
typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[4];
} Vtx341f4;
typedef struct {
    u8 pad0[8];
    s32 f8;
} Mat341f4;
typedef struct {
    Vtx341f4 *f0;
    s32 f4;
    Mat341f4 *f8;
    s16 fC;
    s16 fE;
} Ent341f4;
typedef struct {
    s32 f0;
    Ent341f4 *f4;
} Sub341f4;
typedef struct {
    u8 pad0[0xC8];
    Sub341f4 *fC8;
} Arg341f4;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u20;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad00[0x08];
    u8 f08[0x44];
    union {
        VECTOR v;
        struct {
            s32 vx, vy, vz;
            SVECTOR_u20 rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 f13C;
    u8 f13D;
    u8 pad13E[0x3A];
} Part;
typedef struct Obj {
    u8 pad00[0x20C];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x22];
    Part *f234;
    u8 pad238[0x1C];
    struct Obj *f254;
    u8 pad258[4];
    u8 f25C;
    u8 f25D;
} Obj;
typedef struct {
    u8 pad00[0x19D38];
    Obj *f19D38[32];
} GlobalC76B0_u20;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    s32 w[4];
} S16B;
typedef struct {
    u8 pad00[0x08];
    u8 f08[0x44];
    s32 f4C[4];
    u8 pad5C[0xD4];
    u16 f130;
    u8 pad132[2];
    u16 f134;
    u8 pad136[2];
    u16 f138;
    u8 pad13A[2];
    u8 f13C;
    u8 pad13D[0x3B];
} Part_u21;
typedef struct Obj_u21 Obj_u21;
struct Obj_u21 {
    u8 pad00[0x234];
    Part_u21 *f234;
    u8 pad238[0x18];
    Obj_u21 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 f25D;
};
typedef struct {
    u8 pad00[0x4C];
    s32 f4C[4];
    u8 pad5C[0xD4];
    u16 f130;
    u8 pad132[2];
    u16 f134;
    u8 pad136[2];
    u16 f138;
    u8 pad13A[2];
    u8 f13C;
    u8 pad13D[0x3B];
} Part_u22;
typedef struct Obj_u22_2 Obj_u22_2;
struct Obj_u22_2 {
    u8 pad00[0x234];
    Part_u22 *f234;
    u8 pad238[0x18];
    Obj_u22_2 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 f25D;
};

extern s32 D_8010c274;
extern s32 D_800b86ac;
extern Entry337c4 D_800efc14[50];
extern Hdr337c4 D_801386a0;
extern s32 D_800eb294;
extern s32 D_800eb298;
extern s32 D_800eb29c;
extern u8 D_80136d90[50][0x40];

extern s16 func_80032d14();
extern void func_80042824(S3307cObj *, S3307cOff *, S3307cVec *);
extern s32 func_80077d18();
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern void func_80004cfc(s32, void *, s32, void *);
extern void func_80082474(void *, void *, s32);
extern void func_800411b8(Mat33B7C *, void *);
extern void func_80041320(s32, Mat33B7C *);
extern void func_80041588(s32, Mat33B7C *);
extern Gfx *func_80042af4(Gfx *);
extern s32 func_80083d2c(Vec4i *, s32);
void func_80033404(Out_33404 *arg0, s32 arg1, In_33404 *arg2, u32 *arg3);

s32 func_80032fac(void *arg0, void *arg1, s16 arg2, s16 arg3) {
    return (u32) (((func_80032d14((*(s16 *)((s8 *)(arg0) + (2))), (*(s16 *)((s8 *)(arg0) + (0xA))), (*(s16 *)((s8 *)(arg1) + (2))), (*(s16 *)((s8 *)(arg1) + (0xA)))) - arg2) + arg3) & 0xFFF) >= (u32) (arg3 * 2);
}

s32 func_80033024(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80040bb4();

    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = (*(s32 *)(arg0)) - (*(s32 *)(arg1));
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (8))) - (*(s32 *)((s8 *)(arg1) + (8)));
    return func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < (u32) arg2;
}

s32 func_8003307c(S3307cObj *arg0, S3307cVec *arg1, u32 arg2, S3307cOff *arg3) {
    extern u32 func_80040bb4(s32);

    S3307cOff off;
    S3307cVec pos;
    s32 dx;
    s32 dz;

    if (arg3 == NULL) {
        off.f00 = 0;
        off.f04 = 0;
    } else {
        s32 t0 = arg3->f00;
        u16 t1 = arg3->f04;
        off.f00 = t0;
        off.f04 = t1;
    }
    func_80042824(arg0, &off, &pos);
    pos.x += arg0->x;
    pos.y += arg0->y;
    pos.z += arg0->z;
    dx = pos.x - arg1->x;
    dz = pos.z - arg1->z;
    return func_80040bb4(dx * dx + dz * dz) < arg2;
}

s32 func_80033144(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - (*(s16 *)((s8 *)(arg0) + (0x66)))) + 0x400) & 0xFFF) < 0x800;
}

s32 func_80033160(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg1) + (0x2A))), (*(s16 *)((s8 *)(arg1) + (0x32))))) + 0x400) & 0xFFF) < 0x800;
}

s32 func_800331b8(void) {
    extern S_800c76b0 D_800c76b0;

    if ((D_800c76b0.unk18268 & 0x34F) || (D_8010c274 & 0xF000)) {
        return 1;
    }
    return 0;
}

void func_800331fc(Obj331fc *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void func_80041454(s32, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
    extern GlobalC76B0 D_800c76b0;
    extern MATRIX D_800e9028;

    MATRIX mat;
    SVECTOR sv;
    Obj331fc *p = D_800c76b0.f18288;

    func_80033404(&sv, arg3, arg1, arg2);
    mat = D_800e9028;
    func_80041454(p->f66, &mat);
    func_8004276c(&mat, &sv, &sv);
    p->f200 = p->f2A - sv.vx;
    p->f202 = p->f2E - sv.vy;
    p->f204 = p->f32 - sv.vz;
    arg0->f200 = p->f200;
    arg0->f202 = p->f202;
    arg0->f204 = p->f204;
}

void func_8003331c(S_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void func_80041454(s32, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR_u7 *, SVECTOR_u7 *);
    extern MATRIX D_800e9028;

    MATRIX mat;
    SVECTOR_u7 vec;

    func_80033404(&vec, arg3, arg1, arg2);
    mat = D_800e9028;
    func_80041454(arg0->ry, &mat);
    func_8004276c(&mat, &vec, &vec);
    arg0->x = arg0->ox + vec.vx;
    arg0->y = arg0->oy + vec.vy;
    arg0->z = arg0->oz + vec.vz;
}

void func_80033404(Out_33404 *arg0, s32 arg1, In_33404 *arg2, u32 *arg3) {
    extern S_800c76b0_u8 D_800c76b0;

    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 f4;
    u32 off;
    p = &arg3[D_800c76b0.f18288->f1E8];
    entry = *p;
    cnt = entry & 0xFFFF;
    if (arg1 != 0) {
        off = entry >> 16;
        idx = cnt - D_800c76b0.f18288->f1E9 - 1;
        base = (u8 *)arg3 + off;
    } else {
        off = entry >> 16;
        idx = D_800c76b0.f18288->f1E9;
        base = (u8 *)arg3 + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)arg2 + arg2->f0;
    f4 = arg2->f4;
    if (*p & 0x8000) {
        do {
            p++;
        } while (*p & 0x8000);
    }
    fr_base += (f4 >> 2) * (*p & 0xFFF) * 4;
    arg0->f0 = ((Frame_33404 *)fr_base)->f4;
    arg0->f2 = ((Frame_33404 *)fr_base)->fA;
    arg0->f4 = ((Frame_33404 *)fr_base)->f8;
    if (((u32)arg0 << 1) & 1U) {
        do { do { do { arg0->f0 = *(u16 *)((u8 *)arg3 + (u32)arg0); } while (0); } while (0); } while (0);
    }
}

void func_800334c8(Obj334c8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    u32 off0 = arg0->f1E8 * 4;
    Hdr334c8 hdr = *(Hdr334c8 *)(arg2 + off0);
    u8 *base;
    u32 cnt;
    u32 off;
    u32 idx;
    u32 stride;
    u32 mul;
    Frame334c8 *frame;
    u32 x, z;
    u16 y;
    s16 vx, vz;
    s16 old0, old1, old2;

    cnt = hdr.cnt;
    if (arg3 != 0) {
        off = hdr.off;
        idx = cnt - arg0->f1E9 - 1;
        base = arg2 + off;
    } else {
        off = hdr.off;
        idx = arg0->f1E9;
        base = arg2 + off;
    }
    stride = *(u32 *)(arg1 + 4) >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & 0xFFF);
        frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
        frame = (Frame334c8 *)((u8 *)frame + mul * 4);
    }
    x = frame->f4;
    z = frame->f8;
    y = frame->fA;
    vx = x;
    vz = z;
    if (arg0->f1E9 == 0) {
        *(s32 *)&arg0->f2A8 = 0;
        arg0->f2AC = 0;
        if (arg3 != 0) {
            u32 off2;
            arg0->f2A8 = x;
            arg0->f2AA = y;
            arg0->f2AC = z;
            off2 = arg0->f1E8 * 4;
            mul = stride * (*(u32 *)(arg2 + ((Hdr334c8 *)(arg2 + off2))->off) & 0xFFF);
            frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
            frame = (Frame334c8 *)((u8 *)frame + mul * 4);
            arg0->f2A8 += frame->f4;
            arg0->f2AA += frame->fA;
            arg0->f2AC += frame->f8;
        }
    }
    old0 = arg0->f2A8;
    old1 = arg0->f2AA;
    old2 = arg0->f2AC;
    arg0->f2A8 = vx;
    arg0->f2AA = y;
    arg0->f2AC = vz;
    arg0->f1E0 = vx - old0;
    arg0->f1E2 = y - old1;
    arg0->f1E4 = vz - old2;
}

s32 func_80033604(void) {
    extern S_800c76b0_u10 D_800c76b0;

    u8 pad[4];
    u32 v0 = D_800c76b0.f18270.h.lo;
    u32 v1 = (v0 >> 7) & 0xFF;

    (void)pad;
    do {
        v0 = ((v0 + v1) & 0xFF) | (v1 << 8);
    } while (0);
    D_800c76b0.f18270.w = v0;
    return v0 & 0xFF;
}

void func_80033648(void *arg0) {
    u32 temp_a0;

    temp_a0 = *(*(u32 **)((s8 *)(arg0) + (0x214)));
    if (temp_a0 & 0x08000000) {
        func_80077d18(temp_a0 >> 0x1C, arg0);
    }
}

void func_80033680(WorkObj *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80040bb4(s32);
    extern void func_80040e58(s16 *, MATRIX *);

    MATRIX mat;
    Part376 *parts = arg0->f234;

    func_80040e58(arg0->f64, &arg0->f14);
    func_800424ec(&arg0->f14, &parts[0].mat, &mat);
    func_800424ec(&mat, &parts[1].mat, &mat);
    parts = &parts[arg2 * 3 + 4];
    func_800424ec(&mat, &parts[-2].mat, &mat);
    func_800424ec(&mat, &parts[-1].mat, &mat);
    func_800424ec(&mat, &parts[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= mat.t[0] - parts->f4C;
        arg0->f14.t[2] -= mat.t[2] - parts->f54;
    } else {
        s32 dx = mat.t[0] - parts->f4C;
        s32 dz = mat.t[2] - parts->f54;
        arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
    }
}

void func_800337c4(void) {
    extern Hdr337c4 D_800eb960;
    extern Vtx337c4 D_80137a10[50][4];

    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    func_80004cfc(0x1EC2, &D_801386a0, 1, &D_800b86ac);
    D_800eb960 = D_801386a0;
    {
        u32 p1 = D_800eb960.f4 * D_800eb960.f8;
        u32 p2 = D_800eb960.fC * D_800eb960.f10;
        dst1 = (u8 *)(((u32)&D_801386a0 + 27) & ~7);
        src1 = (u8 *)&D_801386a0 + 20;
        D_800eb960.f14 = dst1;
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src1 + n - 1);
        }
    }
    src2 = D_800eb960.f14 + sz1;
    dst1 = (u8 *)(((u32)src2 + 7) & ~7);
    D_800eb960.f18 = dst1;
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src2 + n - 1);
        }
    }
    {
        Entry337c4 *ep = D_800efc14;
        Vtx337c4 *vp = D_80137a10[0];
        i = 50;
        do {
            ep->fE = 0;
            ep->f18 = 0x80808000;
            vp[0].tc[0] = (D_800eb960.f4 - 1) << 6;
            vp[0].tc[1] = (D_800eb960.f8 - 1) << 6;
            vp[1].tc[0] = 0;
            vp[1].tc[1] = (D_800eb960.f8 - 1) << 6;
            vp[2].tc[0] = 0;
            vp[2].tc[1] = 0;
            vp[3].tc[0] = (D_800eb960.f4 - 1) << 6;
            vp[3].tc[1] = 0;
            vp[0].ob[1] = 0;
            vp[1].ob[1] = 0;
            vp[2].ob[1] = 0;
            vp[3].ob[1] = 0;
            func_80082474(ep->f40, &ep->f18, 40);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}

void func_800339dc(s32 **arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern s32 D_800dfc14;

    s32 *var_v1;
    s32 var_t0;
    s32 var_v0;

    var_v1 = &D_800dfc14;
    var_t0 = 0x32;
    if ((*(u8 *)((s8 *)(&D_800dfc14) + (0xE))) != 0) {
        do {
            var_t0 -= 1;
            var_v1 += 0x1A;
            if (var_t0 == 0) {
                
                *arg0 = NULL;
                return;
            }
        } while ((*(u8 *)((s8 *)(var_v1) + (0xE))) != 0);
    }
    if (var_t0 == 0) {
        *arg0 = NULL;
        return;
    }
    *arg0 = var_v1;
    (*(s8 *)((s8 *)(var_v1) + (0xE))) = 5;
    (*(s32 *)((s8 *)(var_v1) + (0x14))) = arg4;
    if (arg3 != 0) {
        var_v0 = (*(u8 *)((s8 *)(var_v1) + (0x1B))) | arg3;
    } else {
        var_v0 = 0x80808000;
    }
    (*(s32 *)((s8 *)(var_v1) + (0x18))) = var_v0;
    (*(s16 *)((s8 *)(var_v1) + (2))) = (s16) (arg1 >> 0x10);
    (*(u16 *)(var_v1)) = arg1;
    (*(u16 *)((s8 *)(var_v1) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_v1) + (6))) = (s16) (arg2 >> 0x10);
}

void func_80033a60(S_arg0_u15 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    extern void func_80041454(s32, MATRIX *);
    extern void func_8004276c(MATRIX *, S_sp30 *, SVECTOR_u15 *);
    extern MATRIX D_800e9028;

    MATRIX mtx;
    S_sp30 v1;
    SVECTOR_u15 v2;

    if (arg0 != NULL && arg0->fE != 0) {
        mtx = D_800e9028;
        func_80041454(arg2, &mtx);
        {
            s32 x = arg0->f0;
            u16 y = arg0->f2;
            v1.f0 = x;
            v1.f4 = y;
        }
        func_8004276c(&mtx, &v1, &v2);
        arg0->f10 = arg2;
        arg0->f8 = v2.vx + arg0->f14->f2;
        arg0->fA = arg1;
        arg0->fC = v2.vz + arg0->f14->fA;
        arg0->fE |= 4;
        if (arg3 != 0) {
            arg0->fE &= ~4;
        }
    }
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
void func_80033b7c(void) {
    extern void func_80041454(s32, Mat33B7C *);
    extern Sys33B7C D_800c76b0;
    extern Eff33B7C D_800dfc14[50];
    extern Mat32 D_800e9028;
    extern Tex33B7C D_800eb960;
    extern Vtx33B7C D_80137a10[50][4];

    Mat33B7C mat;
    s32 pad_stack[5];
    Vec4i pos;
    s32 sp60;
    s32 i;
    Eff33B7C *e;
    u8 (*mtx)[0x40];
    Vtx33B7C (*vtx)[4];

    if (!(D_800c76b0.f19A80 & 0x80000) || (D_800c76b0.f19A3C & 0x100)) {
        mtx = D_80136d90;
        vtx = D_80137a10;
        sp60 = D_800c76b0.f18290;
        GBI(D_800c76b0.gdl++, 0xE7000000, 0);
        e = D_800dfc14;
        D_800c76b0.gdl = func_80042af4(D_800c76b0.gdl);
        GBI(D_800c76b0.gdl++, 0xD9FDFFFF, 0);
        GBI(D_800c76b0.gdl++, 0xE2001D00, 0);
        GBI(D_800c76b0.gdl++, 0xD7000002, 0x80008000);
        GBI(D_800c76b0.gdl++, 0xE200001C, 0x504A50);
        GBI(D_800c76b0.gdl++, 0xFC119623, 0xFF2FFFFF);
        GBI(D_800c76b0.gdl++, 0xE3001001, 0);
        GBI(D_800c76b0.gdl++, 0xFD900000, D_800eb960.img);
        GBI(D_800c76b0.gdl++, 0xF5900000, 0x07080200);
        GBI(D_800c76b0.gdl++, 0xE6000000, 0);
        {
            Gfx *_g = D_800c76b0.gdl++;
            u32 _l;
            u32 _n;
            u32 _t;
            i = 50;
            _g->w0 = 0xF3000000;
            _l = D_800eb960.w >> 3;
            _n = _l ? (_l + 0x7FF) : 0x800;
            _t = ((D_800eb960.w * D_800eb960.h + 1) >> 1) - 1;
            if (_t >= 0x800) {
                _t = 0x7FF;
            }
            {
                u32 _w1 = 0x07000000 | ((_t & 0xFFF) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & 0xFFF)) : (_w1 | (_n & 0xFFF));
                _g->w1 = _w2;
            }
        }
        GBI(D_800c76b0.gdl++, 0xE7000000, 0);
        GBI(D_800c76b0.gdl++, 0xF5880000 | ((((D_800eb960.w + 7) >> 3) & 0x1FF) << 9), 0x80200);
        GBI(D_800c76b0.gdl++, 0xF2000000, ((((D_800eb960.w - 1) * 4) & 0xFFF) << 12) | (((D_800eb960.h - 1) * 4) & 0xFFF));

        do {
            u8 fl = e->flags;
            if (!(fl & 4)) {
                goto skip;
            }
            if (fl & 8) {
            skip:
                do { mtx++; } while (0);
                do { vtx++; } while (0);
                e++;
            } else {
                s32 r, b, gv;
                u32 col, col2;
                u16 hw;
                *(Mat32 *)&mat = D_800e9028;
                func_80041320(D_800eb294, &mat);
                func_80041454(D_800eb298, &mat);
                func_80041588(D_800eb29c, &mat);
                func_80041454(e->ry, &mat);
                mat.t.x = e->x;
                mat.t.y = e->y - 6;
                mat.t.z = e->z;
                hw = e->w;
                do { (*vtx)[0].x = -hw; } while (0);
                (*vtx)[1].x = hw;
                (*vtx)[2].x = hw;
                (*vtx)[3].x = -hw;
                (*vtx)[0].z = -e->h;
                (*vtx)[1].z = -e->h;
                (*vtx)[2].z = e->h;
                (*vtx)[3].z = e->h;
                if (e->mode == 0) {
                    s32 c;
                    c = e->r;
                    if ((u8)c > 0xC0) {
                        r = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        r = 0xC0 - c;
                    } else {
                        r = 0x80 - c;
                    }
                    c = e->g;
                    if ((u8)c > 0xC0) {
                        gv = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        gv = 0xC0 - c;
                    } else {
                        gv = 0x80 - c;
                    }
                    c = e->b;
                    if ((u8)c > 0xC0) {
                        b = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        b = 0xC0 - c;
                    } else {
                        b = 0x80 - c;
                    }
                } else {
                    r = 0xC8 - e->r;
                    gv = 0xC8 - e->g;
                    b = 0xC8 - e->b;
                }
                col = (r << 24) | ((gv & 0xFF) << 16) | ((b & 0xFF) << 8);
                col2 = col | 0xFF;
                if (e->mode == 0) {
                    GBI(D_800c76b0.gdl++, 0xFA000000, col | 0x80);
                } else {
                    GBI(D_800c76b0.gdl++, 0xFA000000, col | e->r);
                }
                (*vtx)[0].col = col2;
                (*vtx)[1].col = col2;
                (*vtx)[2].col = col2;
                (*vtx)[3].col = col2;
                pos = mat.t;
                if (func_80083d2c(&pos, sp60) != 0) {
                    func_800411b8(&mat, mtx);
                    GBI(D_800c76b0.gdl++, 0xDA380003, (u32)mtx);
                    GBI(D_800c76b0.gdl++, 0x01004008, (u32)vtx);
                    GBI(D_800c76b0.gdl++, 0x07000204, 0x406);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}

void func_800341dc(void *arg0, s32 arg1) {
    (*(s32 *)((s8 *)(arg0) + (0x18))) = (s32) ((*(u8 *)((s8 *)(arg0) + (0x1B))) | arg1);
}

void func_800341ec(void) {

}

void func_800341f4(Arg341f4 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 >= 0) {
        Sub341f4 *s = arg0->fC8;
        Ent341f4 *e = s->f4;
        s32 cnt = s->f0;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (e->f8->f8 == arg3) {
                s32 n = e->fE;
                Vtx341f4 *v = e->f0;
                while (--n != -1) {
                    v->f8 += arg1 << 8;
                    v->fA += arg2 << 8;
                    v++;
                }
            }
            e++;
        }
    }
}

void func_80034280(Obj *arg0, s16 arg1) {
    extern GlobalC76B0_u20 D_800c76b0;
    extern void func_80034bdc(VECTOR *, VECTOR *, SVECTOR_u20 *, s16);
    extern void func_80040e58(SVECTOR_u20 *, void *);

    SVECTOR_u20 sp10;
    VECTOR sp18;
    Obj *target;
    Part *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (arg0->f25C & 1) {
        return;
    }

    target = arg0->f254;
    {
        Part *tp;
        p = &arg0->f234[arg0->f25D];
        s2 = arg0->f234[0].u4C.s.rot.vy;
        tp = &target->f234[target->f25D];
        sp18 = tp->u4C.v;
    }

    if (arg0->f25C & 4) {
        s32 vx, vy;
        vy = arg0->f20E;
        sp18.vy = vy;
        vx = arg0->f20C;
        sp18.vx = vx;
        sp18.vz = arg0->f210;
        if ((u16)vy == 0x8000) {
            Obj *o = D_800c76b0.f19D38[vx];
            Part *tp = &o->f234[o->f25D];
            if (vx == 0x15) {
                tp = &arg0->f234[arg0->f25D];
            }
            sp18 = tp->u4C.v;
        }
    }

    func_80034bdc(&p->u4C.v, &sp18, &sp10, arg1 + s2);

    if (arg0->f25C & 8) {
        sp10.vx = 0;
        sp10.vy = s2 + (arg0->f20E + arg1);
        sp10.vz = arg0->f210;
    }

    if (arg0->f25C & 0x40) {
        if (arg0->f210 == 0) {
            s16 tmp = arg1 - 0x80;
            arg0->f210 = 1;
            arg0->f20E = s2 + (p->f138 + tmp);
        }
        sp10.vy = arg0->f20E;
    }

    if (arg0->f25C & 2) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
    }

    if (arg0->f25C & 0x10) {
        sp10.vz = p->u4C.s.rot.vz;
    }

    if (arg0 == target && !(arg0->f25C & 0x80)) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
        sp10.vz = p->u4C.s.rot.vz;
    }

    step = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        step = p->f13C;
    }

    {
        s32 diff = sp10.vy - arg1 - s2;
        if (((diff + lim) & 0xFFF) > (lim * 2)) {
            if (diff & 0x800) {
                sp10.vy = (arg1 + s2) - lim;
            } else {
                sp10.vy = lim + (arg1 + s2);
            }
        }
    }

    cur = &p->f130;
    {
        s16 d = ((sp10.vy - (p->f130 + (s2 + (arg1 + p->u4C.s.rot.vy)))) + step) & 0xFFF;
        p->f130 -= step;
        if (!(d & 0x800)) {
            p->f130 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f130 = sp10.vy - (s2 + (arg1 + p->u4C.s.rot.vy));
            if (arg0->f25C & 0x40) {
                s32 t, u, r;
                arg0->f20C--;
                if (arg0->f20C == 0) {
                    arg0->f25C = 0x12;
                }
                t = arg1 + 0x80;
                u = arg0->f20E - t;
                r = s2 - u;
                arg0->f20E = s2 + (arg1 + r);
            }
        }
    }
    p->u4C.s.rot.vy += *cur;

    if (arg0->f25C & 0x20) {
        if (arg0->f210 == 0) {
            arg0->f210 = 1;
            arg0->f20E = p->f13A;
        }
        sp10.vz = arg0->f20E;
    }

    step = p->f136;
    lim = p->f13A;
    if (arg0->f25C & 0x80) {
        step = p->f13D;
    }

    if (((sp10.vz + lim) & 0xFFF) > (lim * 2)) {
        if (sp10.vz & 0x800) {
            sp10.vz = -lim;
        } else {
            sp10.vz = lim;
        }
    }

    cur = &p->f132;
    {
        s16 d = ((sp10.vz - (p->u4C.s.rot.vz + p->f132)) + step) & 0xFFF;
        p->f132 -= step;
        if (!(d & 0x800)) {
            p->f132 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f132 = sp10.vz - p->u4C.s.rot.vz;
            if (arg0->f25C & 0x20) {
                if (sp10.vz != 0) {
                    arg0->f20C--;
                    if (arg0->f20C == 0) {
                        arg0->f25C = 0x12;
                    }
                    arg0->f20E = 0;
                }
                if ((arg0->f25C & 0x20) && sp10.vz == 0) {
                    arg0->f20E = p->f13A;
                }
            }
        }
    }

    p->u4C.s.rot.vz += *cur;
    func_80040e58(&p->u4C.s.rot, p->f08);
    p->u4C.s.rot.vy -= p->f130;
    p->u4C.s.rot.vz -= *cur;
}

#define PART_F5A(p) (*(u16 *)((u8 *)(p) + 0x5A))
#define PART_F58(p) ((void *)((u8 *)(p) + 0x58))
#define PART_S16B(p) (*(S16B *)((u8 *)(p) + 0x4C))
void func_800347b0(Obj_u21 *arg0, s16 arg1) {
    extern void func_80034bdc(void *, S16B *, SVEC *, s16);
    extern void func_80040e58(void *, void *);

    SVEC sp10;
    S16B sp18;
    Obj_u21 *other;
    Part_u21 *base;
    Part_u21 *p;
    Part_u21 *op;
    s16 base_y;
    s16 sum_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;

    if (arg0->f25C & 1) {
        return;
    }
    base = arg0->f234;
    p = &base[arg0->f25D];
    other = arg0->f250;
    base_y = PART_F5A(base);
    sum_y = arg1 + base_y;
    op = &other->f234[other->f25D];
    sp18 = PART_S16B(op);
    func_80034bdc(&p->f4C, &sp18, &sp10, sum_y);
    if (arg0->f25C & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        spd = p->f13C;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = sum_y - lim;
        } else {
            sp10.y = lim + sum_y;
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->f130;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->f130 = next_cur;
        if (!(delta & 0x800)) {
            p->f130 = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->f130 = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    PART_F5A(p) += p->f130;
    func_80040e58(PART_F58(p), p->f08);
    PART_F5A(p) -= p->f130;
}

void func_800349d0(Obj_u22_2 *arg0, s16 arg1, u16 *arg2) {
    extern void func_80034bdc(void *, S16B *, SVEC *, s16);

    SVEC sp10;
    S16B sp18;
    Obj_u22_2 *other;
    Part_u22 *base;
    Part_u22 *p;
    Part_u22 *op;
    s16 base_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;
    u32 idx;

    if (arg0->f25C & 1) {
        return;
    }
    other = arg0->f250;
    idx = arg0->f25D;
    base = arg0->f234;
    base_y = PART_F5A(base);
    op = &other->f234[other->f25D];
    p = &base[idx];
    sp18 = PART_S16B(op);
    func_80034bdc(&p->f4C, &sp18, &sp10, (s16)(arg1 + base_y));
    if (arg0->f25C & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        spd = p->f13C;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = (arg1 + base_y) - lim;
        } else {
            sp10.y = lim + (arg1 + base_y);
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->f130;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->f130 = next_cur;
        if (!(delta & 0x800)) {
            p->f130 = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->f130 = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    *arg2 = p->f130;
}
