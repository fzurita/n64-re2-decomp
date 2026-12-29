/* Merged Pure-C TU: ovl01/game/ovl01_mod_166 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x, y, z;
} S16x3;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Parts57220;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 f1E8;
            u8 f1E9;
            s8 f1EA;
            u8 f1EB;
        } b;
    } u1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x18];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    s32 *f214;
    u8 pad218[0x1C];
    Parts57220 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Obj57220;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} Global57220;
typedef struct {
    u8 pad0[0x4C];
    u8 f4C[0x12C];
} Part57554;
typedef struct {
    u32 f0;
    u8 pad4[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part57554 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[9];
    u8 f25D;
} Ent57554;
typedef struct {
    u8 pad0[0x1828C];
    Ent57554 **end;
    u8 pad18290[0x17E6];
    u8 f19A76;
} S_c76b0;
typedef struct {
    u8 pad0[0x4C];
    u8 f4C[0x178 - 0x4C];
} Part178;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 f1AA;
    u8 pad1AC[0x234 - 0x1AC];
    Part178 *f234;
    u8 pad238[0x254 - 0x238];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 f25D;
    u8 pad25E[0x28C - 0x25E];
    u32 f28C;
} Obj57718;
typedef struct {
    u8 pad0[0x1828C];
    Obj57718 **f1828C;
    u8 pad18290[0x19A5C - 0x18290];
    u32 f19A5C;
    u8 pad19A60[0x19A76 - 0x19A60];
    u8 f19A76;
} GlobalC76B0;

extern u8 D_8010dcac[];
extern Ent57554 *D_800e13f0[];
extern Obj57718 *D_800e13ec[];
extern u8 D_8010dc00;

extern void func_80032b5c(Obj57220 *, s32);
extern void func_800334c8(Obj57220 *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80037780(u32, s32, void *, S16x3 *);
extern void func_80077f30(s32, s32, Obj57220 *);
extern void func_80089d54(Obj57220 *, s32, s32, s32);
extern u8 func_80033144(Ent57554 *, Ent57554 *);
extern u32 func_80040bb4(s32);
extern s32 func_8006ab40(void *, void *, s32, s32);
s32 func_80057554(Ent57554 *arg0, u32 arg1, s16 arg2);

void func_80057220(Obj57220 *arg0, s32 arg1, s32 arg2) {
    extern Global57220 D_800c76b0;

    u8 s0;
    s32 v1;

    switch (arg0->f06) {
    case 0:
        arg0->u1E8.word = (D_8010dcac[arg0->f1ED] << 24) + 0x700;
        arg0->f06 = 1;
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        arg0->f206 = 0;
        arg0->f207 = 0;
        D_800c76b0.f19A7A |= 2;
    case 1:
        if (arg0->f207 == 0) {
            if (arg0->f1ED == 0) {
                if (func_80057554(arg0, 0x1388, 0x320) != 0) {
                    if (arg0->f206 == 0) {
                        s0 = arg0->u1E8.b.f1E9;
                        arg0->u1E8.b.f1E8 = 1;
                        arg0->f206 = 1;
                        arg0->u1E8.b.f1EA = 7;
                        arg0->u1E8.b.f1E9 = 0;
                        func_800334c8(arg0, arg1, arg2, 0);
                        arg0->u1E8.b.f1E9 = s0;
                        func_800334c8(arg0, arg1, arg2, 0);
                    }
                } else if (arg0->f206 != 0) {
                    arg0->u1E8.b.f1E8 = 0;
                    arg0->f206 = 0;
                    arg0->u1E8.b.f1E9 /= 7;
                    s0 = arg0->u1E8.b.f1E9 * 7;
                    arg0->u1E8.b.f1EA = 7;
                    arg0->u1E8.b.f1E9 = 0;
                    func_800334c8(arg0, arg1, arg2, 0);
                    arg0->u1E8.b.f1E9 = s0;
                    func_800334c8(arg0, arg1, arg2, 0);
                }
                arg0->f207 = 0xF;
            }
        }
        arg0->f207--;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        v1 = *arg0->f214;
        if (v1 & 0x4000) {
            func_80077f30(0, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        if ((arg0->f1A8 != 0) && (arg0->u1E8.b.f1E9 & 1)) {
            S16x3 sv;
            Parts57220 *p;
            p = arg0->f234;
            sv.x = 0;
            sv.y = 0x12C;
            sv.z = 0;
            if (arg0->f1A8 < p->f1078 + 0x12C) {
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p->f14E0 + 0x12C) {
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sv);
            }
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 0x1F4) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}

s32 func_80057554(Ent57554 *arg0, u32 arg1, s16 arg2) {
    extern s32 func_80032e74(Ent57554 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    Ent57554 *best = NULL;

    if (D_800c76b0.f19A76 != 0) {
        u32 min_dist = arg1;
        Ent57554 **pp = D_800e13f0;
        do {
            Ent57554 *ent = *pp;
            if ((ent->f0 & 1) && !(ent->f1AA & 0xE000)) {
                s32 dx = arg0->x - ent->x;
                s32 dz = arg0->z - ent->z;
                u32 dist = func_80040bb4(dx * dx + dz * dz);
                s32 ok = 0;
                if (ent->f1F2 >= 0) {
                    if (func_8006ab40(arg0->f234[arg0->f25D].f4C, ent->f234[ent->f25D].f4C, 0x2080, 1) == 0 &&
                        func_80032e74(arg0, ent->x, ent->z, arg2) == 0) {
                        ok = (func_80033144(arg0, ent) == 0);
                    }
                }
                if (ok != 0 && dist < min_dist) {
                    min_dist = dist;
                    best = ent;
                }
            }
            pp++;
            if (((u32)pp << 1) & 1U) { *pp = ent; }
        } while (pp != D_800c76b0.end);
        if (best != NULL) {
            goto L_found;
        }
    }
    arg0->f250 = arg0;
    return 0;
L_found:
    arg0->f250 = best;
    return 1;
}

void func_80057718(Obj57718 *arg0, u32 arg1, s16 arg2) {
    extern s32 func_80032e74(Obj57718 *, s32, s32, s16);
    extern GlobalC76B0 D_800c76b0;

    GlobalC76B0 *g = &D_800c76b0;
    Obj57718 *best1 = NULL;
    u32 best2_dist = 0x7FFFFFFF;
    Obj57718 *best2 = NULL;
    Obj57718 **ep;
    u32 best1_dist;

    if (arg0->f25C & 1) {
        return;
    }
    if (--D_8010dc00 != 0xFF) {
        return;
    }
    D_8010dc00 = 45;
    if (g->f19A76 == 0 && !(g->f19A5C & 0x10000000)) {
        arg0->f254 = arg0;
        return;
    }
    best1_dist = arg1;
    ep = D_800e13ec;
    do {
        Obj57718 *e = *ep;
        if (!(e->f00 & 1)) {
            ep++;
            continue;
        }
        if (!(e->f1AA & 0xC000)) {
            s32 ok = 0;
            u32 d = e->f28C;
            if (func_8006ab40(arg0->f234[arg0->f25D].f4C, e->f234[e->f25D].f4C, 0x2080, 1) == 0) {
                ok = (func_80032e74(arg0, e->x, e->z, arg2) == 0);
            }
            if (ok != 0) {
                if (!(e->f1AA & 0x2000)) {
                    if (d < best1_dist) {
                        best1_dist = d;
                        best1 = e;
                    }
                } else {
                    if (d < best2_dist) {
                        best2_dist = d;
                        best2 = e;
                    }
                }
            }
        }
        ep++;
    } while (ep != g->f1828C);

    if (best1 != NULL) {
        arg0->f254 = best1;
        return;
    }
    if (best2 != NULL) {
        arg0->f254 = best2;
        return;
    }
    arg0->f254 = arg0;
}
