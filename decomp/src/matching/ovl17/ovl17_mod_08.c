/* Merged Pure-C TU: ovl17/ovl17_mod_08 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    u8 pad0[0x38];
    MATRIX mat;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x174];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *f234;
    u8 pad238[0x86];
    u8 f2BE;
} Work;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u1;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
} Part_u1;
typedef struct {
    u8 pad00[0x28];
    u8 f28[0x3C];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[0x1CA];
    Part_u1 *f234;
} Work_u1;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19AAC - 0x19A60];
    s32 f19AAC;
    u8 pad2[0x19D3C - 0x19AB0];
    s8 *f19D3C;
} S_c76b0;
typedef struct {
    u8 pad[0x1962];
    u8 unk1962;
} S_800e76b0;
typedef struct {
    s32 f0;
    u8 pad0[0x5C];
    s32 f60;
    u8 pad1[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    s16 f13C;
    u8 pad2[0x3A];
} Sub17;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad1[0x1CC];
    Sub17 *f234;
    u8 pad2[0x7C];
    u8 f2B4[0x30];
} Work17;
typedef struct {
    s32 w[8];
} Copy32;
typedef struct {
    u8 pad0[0x60];
    Copy32 f60;
} S_80167d10;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    Copy32 f120;
    u8 pad140[0x68];
    s16 f1A8;
    s16 f1AA;
    u8 pad1AC[0xD8];
    s32 f284;
    u8 pad288[0x36];
    u8 f2BE;
    u8 pad2BF[0xD];
    u8 f2CC;
    u8 pad2CD[0xB];
    u8 f2D8;
} Work_u5;
typedef struct {
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_c76b0_u6;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *f19D3C;
} S_800c76b0_u8;

extern s32 D_800e9028;
extern Entry6 ovl17_D_80167ff4[];
extern S_800e76b0 D_800e76b0;
extern S_80167d10 ovl17_D_80167d10;
extern u8 ovl17_D_80168038[];
extern u8 ovl17_D_8016803c[];

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80069f1c(void *, s32, s32, s32);
extern s32 func_80033144();
extern s32 func_80059e00();
extern s32 func_80080e00();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern f32 func_80077d18();
extern s32 func_80033604(void);
extern Work_u5 *func_80031ff0(s32);
extern u32 func_80036ed8(void *, s32, s32, s32);
void ovl17_80167830(s32 arg0, s32 arg1);
void ovl17_80167884(s32 arg0);

void ovl17_8016703c(Work *arg0, u8 arg1, u8 arg2) {
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    s32 dir;
    s32 tmp;
    Part *p;
    Entry6 *e;
    s32 id;

    e = &ovl17_D_80167ff4[arg2 & 0x7F];
    tmp = func_80032d14(arg0->f2A, arg0->f32, arg0->f2A, arg0->f32);
    p = arg0->f234;
    p += arg1;
    dir = (s16)tmp;
    id = e->f0 & 0x7F;
    if (e->f0 & 0x80) {
        sp10.vx = 0;
        sp10.vy = -100;
        sp10.vz = 0;
        func_80037780((id << 24) | (e->f1 << 16) | e->f4, dir, &p->mat, &sp10);
    } else {
        sp10.vx = 0;
        sp10.vy = dir;
        sp10.vz = 0;
        func_80040e58(&sp10, &sp20);
        sp18.vz = 0;
        sp18.vy = 0;
        sp18.vx = 0;
        switch ((s32)arg0->f2BE) {
        case 1:
            sp18.vy = 0x320;
            break;
        case 2:
        case 3:
            sp18.vx = 0x190;
            break;
        }
        func_8004276c(&sp20, &sp18, &sp10);
        sp10.vx += *((u16 *)((u8 *)p + 0x4E));
        sp10.vy += *((u16 *)((u8 *)p + 0x52));
        sp10.vz += *((u16 *)((u8 *)p + 0x56));
        if (arg2 & 0x80) {
            sp10.vy = arg0->f1A8;
        }
        func_80037780((id << 24) | (e->f1 << 16) | e->f4, dir, &D_800e9028, &sp10);
    }
}

void ovl17_801671ec(Work_u1 *arg0, s32 arg1, s16 arg2) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u1 *);
    extern void func_80040e58(SVECTOR_u1 *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR_u1 *, SVECTOR_u1 *);

    SVECTOR_u1 v1;
    SVECTOR_u1 v2;
    MATRIX mat;
    Part_u1 *p;

    p = arg0->f234;
    func_80069f1c(arg0->f28, 0x64, 0x400, 0);
    if (!(arg1 & 0x80)) {
        v1.x = 0x3E8;
        v1.y = 0;
        v1.z = -0x64;
        func_80037780((arg1 << 16) | 0x1D001000, arg2, p->f38, &v1);
    } else {
        v1.x = arg0->f64;
        v1.y = arg0->f66;
        v1.z = arg0->f68;
        func_80040e58(&v1, &mat);
        v2.x = 0x3E8;
        v2.y = 0;
        v2.z = -0x64;
        func_8004276c(&mat, &v2, &v1);
        v1.x += p->f4E;
        v1.y += p->f52;
        v1.z += p->f56;
        func_80037780(((arg1 & 0x7F) << 16) | 0x1D001000, arg2, &D_800e9028, &v1);
    }
}

s32 ovl17_80167330(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;

    if (arg1 != 0) {
        var_s0 = D_800c76b0.unk19D3C;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s0 = &D_800e1130;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    var_v0 = 0;
    if (var_v0_2 < arg2) {
        var_v0 = 0;
        if (!((*(u8 *)((s8 *)(var_s0) + (0x26F))) & 0x80)) {
            if (arg1 != 0) {
                var_v1 = func_80080e00(arg0, 0x14, 0);
            } else {
                var_v1 = func_80059e00(0x14, 0);
            }
            if (var_v1 != 2) {
                ovl17_80167830(arg1, func_80033144(arg0, var_s0) & 0xFF);
                return 1;
            }
            ovl17_80167884(arg1);
            return 1;
        }
    }
    return var_v0;
}

s32 ovl17_8016741c(void *arg0, s32 arg1, s32 arg2) {
    extern S_c76b0 D_800c76b0;

    s32 var_v0;
    s32 var_v0_2;

    var_v0 = *(s32 *)((s8 *)arg0 + 0x2C) - D_800c76b0.f19AAC;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    if ((var_v0 < arg2) && (ovl17_80167330(arg0, 0, arg1) != 0)) {
        func_80077d18(1, arg0);
        func_80052bd0(2, 0);
        func_80052c6c(8, 0xC8, 0);
        return 1;
    }
    if (D_800c76b0.f19A5C & 0x10000000) {
        var_v0_2 = *(s32 *)((s8 *)arg0 + 0x2C) - *(s32 *)(D_800c76b0.f19D3C + 0x2C);
        if (var_v0_2 < 0) {
            var_v0_2 = -var_v0_2;
        }
        if ((var_v0_2 < arg2) && (ovl17_80167330(arg0, 1, arg1) != 0)) {
            func_80077d18(1, arg0);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 ovl17_8016753c(Work17 *arg0) {
    s32 temp_a0;
    s32 temp_a2;
    s32 var_a2;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 var_t0;
    u8 b8;
    u8 *temp_s0;
    Sub17 *temp_v1;

    temp_s0 = arg0->f2B4;
    if (temp_s0[0x24] != 0xE) {
        temp_a2 = func_80033604() & 7;
        if (temp_s0[9] >= 3U) {
            b8 = temp_s0[8];
            if (!(((s32) b8 >> temp_a2) & 1)) {
                temp_a0 = temp_a2 * 2;
                temp_a1 = temp_a0 + 3;
                temp_a0_2 = temp_a0 + 4;
                temp_s0[8] = b8 | (1 << temp_a2);
                temp_s0[9] -= 1;
                for (var_t0 = temp_a1; var_t0 <= temp_a0_2; ) {
                    u16 ang;
                    temp_v1 = &arg0->f234[var_t0];
                    var_a2 = temp_v1->f0;
                    if (D_800e76b0.unk1962 & 8) {
                        var_a2 |= 0x4A;
                    }
                    temp_v1->f0 = var_a2;
                    ang = arg0->f66;
                    var_t0++;
                    temp_v1->f138 = 0;
                    temp_v1->f134 = 0x258;
                    temp_v1->f132 = -0x78;
                    temp_v1->f136 = 0xA;
                    temp_v1->f13C = -0x64;
                    temp_v1->f60 = 0x2F2F2F;
                    temp_v1->f130 = ang + 0x800;
                }
                ovl17_8016703c(arg0, temp_a1, 1);
                return 0;
            }
        }
        ovl17_8016703c(arg0, 0x13U, 1);
        return 1;
    }
    return 1;
}

void ovl17_80167688(Work_u5 *arg0, u16 arg1, u8 arg2) {
    Work_u5 *em;
    u32 n;

    if (arg0->f2D8 == 14) {
        return;
    }
    n = func_80036ed8(arg0, 0, 38, 0);
    if (n + arg2 >= 18) {
        if ((arg2 = 17 - n) == 0) {
            return;
        }
    }
    while (arg2--) {
        em = func_80031ff0(38);
        if (em == NULL) {
            break;
        }
        em->f1AA = arg1 | (arg0->f1A8 != 0);
        em->f28 = arg0->f28;
        em->f2C = arg0->f2C;
        em->f30 = arg0->f30;
        if (arg0->f2BE < 2) {
            em->f66 = (func_80033604() & 0xFF) << 4;
        } else {
            s32 r = (func_80033604() & 0xFF) << 2;
            s32 base = (arg0->f2CC << 10) - 0x200;
            em->f66 = base + r;
        }
        em->f284 = 1;
        em->f120 = ovl17_D_80167d10.f60;
    }
}

void ovl17_80167830(s32 arg0, s32 arg1) {
    extern S_c76b0_u6 D_800c76b0;
    extern u8 D_800e1130[];

    u8 *p;
    if (arg0 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = D_800e1130;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}

void ovl17_80167884(s32 arg0) {
    extern S_800c76b0 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_v1;

    if (arg0 != 0) {
        var_v1 = D_800c76b0.unk19D3C;
    } else {
        var_v1 = &D_800e1130;
    }
    (*(s8 *)((s8 *)(var_v1) + (4))) = 3;
    (*(s8 *)((s8 *)(var_v1) + (5))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (6))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (7))) = 0;
}

s32 *ovl17_801678c8(void *arg0) {
    extern S_800c76b0_u8 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &D_800e1130;
    (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 0;
    if (D_800c76b0.f19A5C & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = D_800c76b0.f19D3C;
            (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 1;
        }
    }
    return var_a2;
}

void ovl17_80167938(void *arg0) {
    s32 var_a0;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x100000) {
        var_a0 = 0xA;
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
            var_a0 = ovl17_D_80168038[(*(u8 *)((s8 *)(arg0) + (0x2D4)))];
        }
        func_80077d18(var_a0, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2D4))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2D4))) + 1) % 3);
    }
}

void ovl17_801679c8(void *arg0, s32 arg1) {
    s32 var_v1;
    u32 var_a2;

    var_a2 = 0;
    var_v1 = 0;
    do {
        var_a2 += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = arg1;
        var_v1 += 0x178;
    } while (var_a2 < 0x14U);
}

s32 ovl17_801679f4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_t0 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    s16 temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
    if (temp_t0 < temp_v1) {
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + arg1) >= temp_t0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_t0 + arg3;
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            return -1;
        }
    } else {
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + arg1) >= temp_v1) {
            goto ret1;
        }
    }
    return 0;
ret1:
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v1 + arg2;
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    return 1;
}

void ovl17_80167a60(void *arg0) {
    u32 var_s0;
    u8 temp_a1;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) != 0) {
        if ((--(*(u8 *)((s8 *)(arg0) + (0x2D7)))) & 1) {
            for (var_s0 = 0; var_s0 < 3U; var_s0++) {
                temp_a1 = ovl17_D_8016803c[func_80033604() & 7];
                p = (*(u8 **)((s8 *)(arg0) + (0x234)));
                p += temp_a1 * 0x178;
                if ((*(s32 *)p & 0x4B) == 1) {
                    ovl17_8016703c(arg0, temp_a1, 9);
                }
            }
        }
    }
}

void ovl17_80167b1c(void *arg0) {
    extern s32 D_800e1130;

    void *p = &D_800e1130;
    s32 diff;

    *(s32 *)arg0 &= 0xE3FFFFFF;
    switch (*(u8 *)((s8 *)arg0 + 0x2BE)) {
    case 0:
        *(s32 *)arg0 |= 0x0C000000;
        break;
    case 1:
        *(s32 *)arg0 |= 0x10000000;
        break;
    case 2:
    case 3:
        diff = *(s32 *)((s8 *)p + 0x2C) - *(s32 *)((s8 *)arg0 + 0x2C);
        if (diff > 0x1068) {
            *(s32 *)arg0 |= 0x10000000;
        } else {
            *(s32 *)arg0 |= 0x18000000;
            if (diff < 0x834) {
                *(s32 *)arg0 |= 0x04000000;
            }
        }
        break;
    }
}
