/* Merged Pure-C TU: ovl17/ovl17_mod_07 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 pad[0x21962]; u8 f21962; } S_c76b0;
typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 pad13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Part178;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Part178 *f234;
    u8 pad238[0x24];
    u8 f25C;
} Work17;
typedef struct { s32 f0; u8 pad[0x174]; } Entry178;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} Part;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *parts;
    u8 pad238[0x88];
    u8 f2C0;
} Work;
typedef struct {
    u8 pad00[0x1962];
    u8 f1962;
} GStateE7;
typedef struct M2cAutoStruct_ovl17_801666c8_arg0 {
    s32 f_0x0;
    u8 pad_0[0x1];
    u8 f_0x5;
    u8 f_0x6;
    u8 pad_1[0x25];
    s32 f_0x2C;
    u8 pad_2[0x1B8];
    s32 f_0x1E8;
    u8 pad_3[0xA];
    s16 f_0x1F6;
    u8 pad_4[0xE];
    u8 f_0x206;
    u8 pad_5[0xBA];
    s8 f_0x2C1;
    u8 pad_6[0x14];
    s8 f_0x2D6;
} M2cAutoStruct_ovl17_801666c8_arg0;
typedef struct {
    u8 pad[0x19AAC];
    s32 unk19AAC;
} S_800c76b0;
typedef struct {
    u8 pad00[4];
    u16 f04;
    u16 f06;
} SubWork;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1D3];
    s8 f207;
    SubWork *f208;
    u8 pad20C[0xB5];
    u8 f2C1;
} Work_u8;
typedef struct {
    u8 pad0[0x22];
    s8 f22;
    u8 pad23[3];
    u8 f26;
    s8 f27;
    u8 pad28[4];
    s16 f2C;
} SubWork_u9;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x178];
    s16 f1A8;
    u8 pad1AA[0x38];
    s16 f1E2;
    u8 pad1E4[0x12];
    u16 f1F6;
    u8 pad1F8[0x66];
    s16 f25E;
    u8 pad260[0x54];
    SubWork_u9 sub;
} Work_u9;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x26];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u10;
typedef struct {
    u8 pad00[0x14];
    MATRIX mat;
    u8 pad34[0x30];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part_u10 *parts;
    u8 pad238[0x84];
    u8 f2BC;
} Work_u10;
typedef struct {
    u8 pad0[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u11;
typedef struct {
    u8 pad00[0x0C];
    u32 f0C;
} Obj;
typedef struct {
    u8 pad00[0x0E];
    s16 f0E;
    Obj *f10;
} Sub;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x24C];
    Sub sub;
} Work_u12;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad[0x19D3C];
    void *f19D3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
} PosObj;
typedef struct {
    u8 pad0[0x2D3];
    u8 f2D3;
} Obj_ovl17_80166e18;
typedef struct {
    u8 pad0[0x64];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[0x262];
    u8 f2CC;
    u8 pad2CD[6];
    u8 f2D3;
} Obj_ovl17_80166f84;

extern GStateE7 D_800e76b0;
extern u8 ovl17_D_80167fec[];

extern s32 func_80033604(void);
extern s32 func_80089d54();
extern s32 ovl17_80167688();
extern s32 ovl17_80165ec8();
extern void func_800341dc(SubWork *, u32);
extern s32 func_80074d64(s32, s32);
extern s32 func_80040bb4(s32);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern s32 func_8006a42c(void *, Obj *);
extern s32 func_8004276c();
extern s32 func_800667d4();
void ovl17_80166248(Work17 *arg0);
void ovl17_801668b4(Work_u9 *arg0);

s32 ovl17_801661b8(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 6);
    ovl17_8016703c(arg0, 0x13, 1);
    ovl17_80166248(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}

void ovl17_80166248(Work17 *arg0) {
    extern S_c76b0 D_800c76b0;
    extern void ovl17_8016703c(void *, u8, u8);

    Part178 *p;
    u32 flags;
    u32 i;
    arg0->f25C |= 1;
    p = &arg0->f234[0x13];
    flags = *(u32 *)p;
    if (D_800c76b0.f21962 & 8) {
        flags |= 0x4A;
    }
    *(u32 *)p = flags;
    p->f130 = arg0->f66 + 0x800;
    p->f132 = -0xF0;
    p->f138 = 0;
    p->f134 = 0;
    p->f136 = 0xF;
    p->f13C = 0;
    p->f60 = 0x2F2F2F;
    ovl17_8016703c(arg0, 0x13, 1);
    for (i = 0; i < 4U; i++) {
        ovl17_8016703c(arg0, 0x13, 2);
    }
}

void ovl17_80166314(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s3;
    u32 var_s1;
    Entry178 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
            var_s3 = 4;
            if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
                var_s3 = 5;
            }
            ovl17_8016703c(arg0, 0, var_s3);
            var_s1 = 0;
            do {
                temp_s0 = (func_80033604() & 0xF) + 3;
                p = *(Entry178 **)((s8 *)(arg0) + (0x234));
                p += temp_s0;
                if ((p->f0 & 0x4B) == 1) {
                    temp_s0_2 = temp_s0 & 0xFF;
                    ovl17_8016703c(arg0, temp_s0_2, var_s3 & 0xFF);
                    ovl17_8016703c(arg0, temp_s0_2, 5);
                }
                var_s1 += 1;
            } while (var_s1 < 3U);
        }
    }
    ovl17_80165ec8(arg0, arg1, arg2);
}

void ovl17_80166428(Work *arg0, s32 arg1, s32 arg2) {
    extern void ovl17_8016577c(Work *, s32, s32);
    extern void ovl17_8016703c(Work *, u8, u8);
    extern void ovl17_801679c8(Work *, s32);

    u32 i;
    s32 id;
    s32 kind;
    Part *p;
    u32 flags;

    if (arg0->f06 == 0) {
        if (arg0->f2C0 == 0) {
            kind = 4;
            if (arg0->f1A8 != 0) {
                kind = 5;
            }
            ovl17_8016703c(arg0, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (func_80033604() & 0xF) + 3;
                p = arg0->parts;
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(D_800e76b0.f1962 & 8) || !(flags & 0x4A))) {
                    ovl17_8016703c(arg0, id, kind);
                    ovl17_8016703c(arg0, id, 5);
                }
            }
            ovl17_801679c8(arg0, 0x202F2F);
        }
    }
    ovl17_8016577c(arg0, arg1, arg2);
}

s32 ovl17_80166564(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016577c();
    extern s32 ovl17_8016703c();
    extern s32 ovl17_801679c8();

    void *temp_v1;
    void *temp_v1_2;

    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0)) {
        temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1) + (0x1BE8))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x1BE8))) | 0x10);
        temp_v1_2 = (unsigned char *)(temp_v1) + 0x1BE8;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x136))) = 0x5A;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x130))) = 0;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x132))) = 0;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x134))) = 0x64;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x135))) = 0x64;
        ovl17_801679c8(arg0, 0x101F3F);
        ovl17_8016703c(arg0, 0x13, 7);
        ovl17_8016703c(arg0, 0, 6);
        ovl17_8016703c(arg0, 1, 6);
        (*(s8 *)((s8 *)(arg0) + (0x2D5))) = 1;
    }
    return ovl17_8016577c(arg0, arg1, arg2);
}

s32 ovl17_80166634(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016577c();
    extern s32 ovl17_8016703c();
    extern s32 ovl17_801679c8();

    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ovl17_801679c8(arg0, 0x3F3F3F);
        (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x1E;
        ovl17_8016703c(arg0, 0x13, 0xA);
        ovl17_8016703c(arg0, 0, 0xA);
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    return ovl17_8016577c(arg0, arg1, arg2);
}

void ovl17_801666c0(void) {

}

void ovl17_801666c8(M2cAutoStruct_ovl17_801666c8_arg0 *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    u8 temp_v0;

    if (arg0->f_0x5 == 0) {
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f_0x5 = 1U;
            arg0->f_0x206 = (u8) ((func_80033604() & 0x1F) + 0x1E);
        }
    } else {
        temp_v0 = arg0->f_0x206 - 1;
        arg0->f_0x206 = temp_v0;
        if ((temp_v0 << 0x18) == 0) {
            arg0->f_0x1E8 = 0x0D000700;
            arg0->f_0x5 = 0U;
        }
    }
    if (arg0->f_0x6 == 0) {
        arg0->f_0x6 = 1U;
        arg0->f_0x2C1 = 2;
        arg0->f_0x1F6 = 0;
    }
    if (arg0->f_0x2D6 < 0) {
        ovl17_801668b4(arg0);
    }
    arg0->f_0x0 |= 0x04000000;
    if (arg0->f_0x2C < D_800c76b0.unk19AAC) {
        arg0->f_0x0 |= 0x08000000;
    }
}

void ovl17_801667b0(Work_u8 *arg0) {
    SubWork *sub = arg0->f208;

    switch (arg0->f2C1) {
    case 0:
        if (func_80074d64(arg0->f28, arg0->f30) == 0) {
            arg0->f00 &= ~0x400;
            break;
        }
    case 1:
        arg0->f00 |= 0x400;
        break;
    case 2:
        if (func_80074d64(arg0->f28, arg0->f30) != 0) {
            break;
        }
        arg0->f2C1 = 3;
        func_800341dc(sub, 0xBF10BF00);
        arg0->f207 = 0x5A;
        arg0->f00 &= ~0x400;
    case 3:
        sub->f04 += 8;
        sub->f06 += 8;
        if (--arg0->f207 == 0) {
            arg0->f2C1 = 4;
        }
        break;
    case 4:
        break;
    }
}

void ovl17_801668b4(Work_u9 *arg0) {
    SubWork_u9 *sub = &arg0->sub;
    s16 h;

    if (sub->f26 != 0) {
        h = arg0->f1A8;
        if (h == 0) {
            sub->f22 = 1;
            sub->f27 = 0;
            arg0->f2C = arg0->f25E;
            return;
        }
        switch (sub->f26) {
        case 1:
            sub->f26 = 2;
            arg0->f1E2 = 140;
            sub->f2C = 0;
        case 2:
            sub->f2C += arg0->f1E2;
            {
                s32 y = sub->f2C + 70;
                arg0->f2C = arg0->f1A8 + y;
            }
            arg0->f1E2 -= 15;
            if (arg0->f1E2 <= 0) {
                if (arg0->f1E2 < -70) {
                    arg0->f1E2 = -70;
                }
                if (arg0->f2C <= arg0->f1A8) {
                    arg0->f2C = arg0->f1A8;
                    sub->f26 = 3;
                }
            } else {
                if (arg0->f2C >= arg0->f25E) {
                    arg0->f2C = arg0->f25E;
                    arg0->f1E2 = 0;
                }
            }
            break;
        case 3:
            {
                s32 y = ovl17_D_80167fec[(arg0->f1F6++ & 0x3F) >> 3] + 70;
                arg0->f2C = h + y;
            }
            break;
        }
    }
}

void ovl17_801669f8(Work_u10 *arg0, s8 arg1) {
    extern void func_80040e58(void *, MATRIX *);

    MATRIX m;
    MATRIX *m0;
    Part_u10 *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = &arg0->mat;
    p = arg0->parts;
    func_80040e58(&arg0->f64, m0);
    func_800424ec(m0, &p->mat, &m);
    a = arg1;
    p = &p[(a << 3) + 4];
    if ((arg0->f2BC >> (u8)(arg1 << 2)) & 1) {
        arg0->f1E0 = 0;
        return;
    }
    func_800424ec(&m, &(p - 1)->mat, &m);
    func_800424ec(&m, &p->mat, &m);
    dx = (s16)m.t[0] - p->f4E;
    dz = (s16)m.t[2] - p->f56;
    arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
}

void ovl17_80166b04(void *arg0, s16 arg1) {
    extern s32 func_80032e74();
    extern S_800c76b0_u11 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_a2 = D_800c76b0.unk19D3C;
    } else {
        var_a2 = &D_800e1130;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
        func_80032e74(arg0,
            (*(s32 *)((s8 *)(arg0) + (0x28))) - ((*(s32 *)((s8 *)(var_a2) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)))),
            (*(s32 *)((s8 *)(arg0) + (0x30))) - ((*(s32 *)((s8 *)(var_a2) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)))),
            arg1);
    } else {
        func_80032e74(arg0,
            (*(s32 *)((s8 *)(var_a2) + (0x28))),
            (*(s32 *)((s8 *)(var_a2) + (0x30))),
            arg1);
    }
}

s32 ovl17_80166b94(Work_u12 *arg0) {
    extern Obj *D_800e1068[];

    Obj **p;
    Sub *s;
    s32 r;
    s32 ry;

    p = D_800e1068;
    s = &arg0->sub;
    while (*p != NULL) {
        r = func_8006a42c(&arg0->f28, *p);
        s->f10 = *p++;
        s->f0E = r << 10;
        ry = (arg0->rot_y + 0x200) & 0xC00;
        if (s->f0E == ry && s->f10->f0C >= (u32)(-arg0->f2C / 1800)) {
            return (u16)r + 1;
        }
    }
    return 0;
}

void ovl17_80166c70(s32 arg0, s32 arg1) {
    s16 var_a2 = arg1;
    void *temp_a3 = (void *)(arg0 + 0x2B4);
    u8 temp_v1 = (*(u8 *)((s8 *)(temp_a3) + (0x18)));
    if (temp_v1 & 1) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += arg1;
    } else {
        if (!(temp_v1 & 2)) {
            var_a2 = -arg1;
        }
        (*(u16 *)((s8 *)(arg0) + (0x64))) += var_a2;
    }
    (*(u16 *)((s8 *)(temp_a3) + (0xE))) += var_a2;
}

void ovl17_80166cbc(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80040e58();

    SVECTOR sv;
    MATRIX mat;

    sv.vx = *(u16 *)((s8 *)arg0 + 0x64) + arg1;
    sv.vy = *(u16 *)((s8 *)arg0 + 0x66) + arg2;
    sv.vz = *(u16 *)((s8 *)arg0 + 0x68) + arg3;
    func_80040e58(&sv, &mat);
    func_8004276c(&mat, (s8 *)arg0 + 0x1E0, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) += sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) += sv.vz;
}

s32 ovl17_80166d58(void *arg0, s16 arg1) {
    extern s32 func_8006a880();

    s32 temp_a2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2CC)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x2C4)));
    if (temp_v1 & 1) {
        arg1 -= 0x400;
        if ((s16) (arg1 + (temp_v1 << 0xA)) == 0x400) {
            return func_8006a880(2, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x28)));
        } else {
            return func_8006a880(0, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x28)));
        }
    } else {
        if (arg1 == 0x400) {
            return func_8006a880(3, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x30)));
        } else {
            return func_8006a880(1, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x30)));
        }
    }
}

s32 ovl17_80166e18(Obj_ovl17_80166e18 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8006a880(s32);
    extern GlobalC76B0 D_800c76b0;
    extern PosObj D_800e1130;

    PosObj *target;
    s32 val;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    val = func_8006a880((s16)arg2);
    if (arg2 & 1) {
        s32 d = target->f30 - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    } else {
        s32 d = target->f28 - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    }
    return 0;
}

s32 ovl17_80166ed0(void *arg0, s16 arg1) {
    extern u8 *D_800e1068[];

    u8 **p;
    if (func_800667d4((u8 *)arg0 + 0x28, arg1, 1 << (*(u8 *)((u8 *)arg0 + 0x1A2)), 0x400) != 0) {
        for (p = D_800e1068; *p != NULL; p++) {
            if (*p != *(u8 **)((u8 *)arg0 + 0x2C4)) {
                if (*(u32 *)(*p + 0xC) >= (u32)(-(*(s32 *)((u8 *)arg0 + 0x2C)) / 1800)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s16 ovl17_80166f84(Obj_ovl17_80166f84 *arg0, s16 arg1) {
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;
    extern PosObj D_800e1130;

    PosObj *target;
    u16 s64, s66, s68;
    s16 ret;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    s64 = arg0->f64;
    s68 = arg0->f68;
    s66 = arg0->f66;
    arg0->f64 = 0;
    arg0->f68 = 0;
    arg0->f66 = (arg0->f2CC << 10) & 0xFFF;
    ret = func_80032e74(arg0, target->f28, target->f30, arg1);
    arg0->f64 = s64;
    arg0->f66 = s66;
    arg0->f68 = s68;
    return ret;
}
