/* Merged Pure-C TU: ovl13/ovl13_mod_02 (25 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A7A];
    u16 f19A7A;
} S_800c76b0;
typedef struct {
    u8 pad00[0xE];
    s8 f0E;
} SubWork;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x34];
    s16 f64;
    s16 pad66;
    s16 f68;
    u8 pad6A[0x178];
    s16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } f1F4;
    s16 f1F6;
    u8 pad1F8[0x10];
    SubWork *f208;
    u8 pad20C[0x52];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x45];
    u8 f2B5;
    u8 f2B6;
} Work;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64;
    u8 pad66[0x1CE];
    u8 *f234;
} Obj_ovl13_80165bc4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0xD];
    u8 f0D;
    u8 pad0E[0x1D2];
    s16 f1E0;
    u8 pad1E2[0xAA];
    u32 f28C;
    u8 pad290[0x28];
    u8 f2B8;
    u8 pad2B9;
    u8 f2BA;
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[7];
    union {
        u32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } f2C4;
} Work_u12;
typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x19AA8 - 0x19A7A];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19C72 - 0x19AB4];
    s16 f19C72;
} GState;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[0x1828C];
    s32 *unk1828C;
} S_800c76b0_u16;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u17;
typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
} Obj_ovl13_80166100;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u19;
typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
} Obj_ovl13_801661d8;
typedef struct {
    u8 pad0[0x19A84];
    s8 unk19A84;
    s8 unk19A85;
    s8 unk19A86;
    s8 unk19A87;
    u8 pad1[0x1EA];
    s16 unk19C72;
} S_800c76b0_u22;

extern s32 ovl13_D_801666d8;
extern s32 D_800e13f0[];
extern s32 D_800e9028;
extern s32 ovl13_D_801666e8;
extern s32 D_800e1130;

extern void ovl13_80162340();
extern s32 func_80032bd8();
extern s32 func_80032dbc();
extern s32 func_800341dc();
extern void func_80040e58(void *, MATRIX *);
extern void func_800424ec(MATRIX *, void *, MATRIX *);
extern s32 func_8006a42c();
extern s32 func_80032e74(Work_u12 *, s32, s32, s32);
void ovl13_80165c58(void *arg0, s8 arg1, s8 arg2);
void ovl13_80166294(void *arg0, s16 arg1);

void ovl13_8016519c(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    ovl13_80162340();
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case 0:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) |= 0x20;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case 1:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80165c58(arg0, 1, 1);
        }
        break;
    case 2:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) &= 0xFFDF;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case 3:
        if (((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) || (D_800c76b0.f19A7A & 1)) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80165c58(arg0, 1, 1);
        }
        break;
    }
}

void ovl13_80165284(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80166294(arg0, 0x32);
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x14;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 3U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            func_80077d18(1, arg0);
            return;
        }
        return;
    case 1:
        func_80032dbc(arg0, -0x30D4, -0x3234, 0x60);
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            func_80077d18(1, arg0);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0x3CU;
            (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 5;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            return;
        }
        break;
    case 2:
        func_80032dbc(arg0, -0xF4F, -0x3000, 0x60);
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xFF;
            (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
            ovl13_80166294(arg0, 0x15E);
            ovl13_80165c58(arg0, 1, 4);
        }
        break;
    }
}

void ovl13_8016543c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x80008);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    case 1:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x12CU;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xFFF7FFFF);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            return;
        }
        return;
    case 2:
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA);
        temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v1_2;
        if (temp_v1_2 == 0xFF) {
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            ovl13_80165c58(arg0, 1, 4);
        }
        break;
    }
}

void ovl13_8016558c(void *arg0) {
    ((s32 (*)()) (&ovl13_D_801666d8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl13_801655c0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 D_800c76b0;

    s32 var_v1;
    u8 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (func_80033604() & 0x1F) + 0x19;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
        func_800341dc((*(s32 **)((s8 *)(arg0) + (0x208))), D_800c76b0);
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case 1:
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
                (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6;
            } else {
                if (func_80033604() & 1) {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0U;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xC;
                } else {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 7;
                }
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) -= 1;
            (*(u16 *)((s8 *)(temp_v1_2) + (4))) += 0xA;
            temp_v1_3 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(u16 *)((s8 *)(temp_v1_3) + (6))) += 0xA;
            return;
        }
        return;
    case 2:
        var_v1 = 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
            temp_v0_3 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) + 1;
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = temp_v0_3;
            var_v1 = ((temp_v0_3 & var_v1) == 0);
        }
        if (var_v1 != 0) {
            if (((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0) && (func_80033604() & 1)) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x5A) {
                    func_80077d18(3, arg0);
                }
            }
            func_80089d54(arg0, arg1, arg2, 0x200);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) -= 1;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0) {
            s32 r = (func_80033604() & 0xF) + 0xA;
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) += r;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x97) {
                (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
                return;
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (*(u8 *)((s8 *)(arg0) + (0x1F5)));
        }
        break;
    }
}

void ovl13_8016581c(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(s8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (0xE))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    }
}

void ovl13_80165850(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, Work *);
    extern void func_80089d54(Work *, s32, s32, s32);

    s32 y;

    switch (arg0->f06) {
    case 0:
        arg0->f26F = 0x80;
        arg0->f06 = 1;
        arg0->f00 |= 2;
        arg0->f2B5 = (func_80033604() & 0x1F) + 0x19;
        arg0->f1F4.h = arg0->f2B5;
        arg0->f208->f0E = 0;
        arg0->f1F6 = 0x3C;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            arg0->f1E8.w = 0x04000700;
            if (arg0->f1F4.h >= 0x79) {
                arg0->f2B5 = ((func_80033604() & 1) * 5) + 10;
            } else {
                arg0->f2B5 = ((func_80033604() & 7) * 5) + 5;
            }
            arg0->f06 = 2;
        }
        break;
    case 2:
        y = 1;
        if (arg0->f1F4.h >= 0x65) {
            if (++arg0->f2B6 & 1) {
                y = 0;
            }
        }
        if (y != 0) {
            func_80089d54(arg0, arg1, arg2, 0x200);
            if (arg0->f1F4.h < 0x64) {
                arg0->f1E8.b.b1++;
            }
            arg0->f2B5--;
        }
        if (arg0->f2B5 == 0) {
            s32 r = (func_80033604() & 0xF) + 10;
            arg0->f1F4.h += r;
            if (arg0->f1F4.h >= 0x97) {
                arg0->f1E2 = 0;
                arg0->f06 = 3;
            } else {
                arg0->f06 = 1;
                arg0->f2B5 = arg0->f1F4.b.b1;
            }
        }
        break;
    case 3:
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            ovl13_80166294(arg0, 0x15E);
            func_80077d18(5, arg0);
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = 0xB;
            arg0->f68 = 0;
            arg0->f64 = 0;
            arg0->f2C = y;
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = 5;
        }
        break;
    case 5:
        break;
    }
}

void ovl13_80165aa8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 D_800c76b0;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        func_800341dc((*(s32 *)((s8 *)(arg0) + (0x208))), D_800c76b0);
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xBU;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5)))--;
            func_80089d54(arg0, arg1, arg2, 0x200);
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6)))--;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) += 0xA;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) += 0xA;
        } else {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        break;
    }
}

void ovl13_80165bc4(Obj_ovl13_80165bc4 *arg0) {
    MATRIX mat;
    MATRIX *m = &arg0->f14;
    u8 *base = arg0->f234;

    func_80040e58(&arg0->f64, m);
    func_800424ec(m, base + 8, &mat);
    func_800424ec(&mat, base + 0x1030, &mat);
    *(s32 *)((u8 *)arg0 + 0x28) -= mat.t[0] - *(s32 *)(base + 0x1074);
    *(s32 *)((u8 *)arg0 + 0x30) -= mat.t[2] - *(s32 *)(base + 0x107C);
}

void ovl13_80165c58(void *arg0, s8 arg1, s8 arg2) {
    (*(s8 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void ovl13_80165c68(void *arg0, s8 arg1) {
    (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void ovl13_80165c74(void *arg0) {
    extern s32 func_80033604();

    SVECTOR sv;
    s32 temp_v1;
    s32 temp_v1_2;
    u32 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66))) & 0xFFF;
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) == 0) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0xE7) {
                sv.vx = (*(s16 *)((s8 *)(arg0) + (0x2A)));
                sv.vy = (*(s16 *)((s8 *)(arg0) + (0x2E)));
                sv.vz = (*(s16 *)((s8 *)(arg0) + (0x32)));
                temp_v1 = func_8006a42c(&sv, (*(s32 *)((s8 *)(arg0) + (0x1B0)))) & 0xFFFF;
                if (temp_v1 == 2) {
                    if ((u32) (temp_s1 - 0x80) >= 0xF01U) {
                        ovl13_80165c68(arg0, 0xA);
                    }
                } else {
                    temp_v1_2 = temp_v1 << 0xA;
                    if (((u32) ((temp_v1_2 + 0x780) & 0xFFF) < temp_s1) && (temp_s1 < (u32) ((temp_v1_2 + 0x880) & 0xFFF))) {
                        ovl13_80165c68(arg0, 0xA);
                    }
                }
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) >= 0xBU) {
            if ((func_80033604() & 0x7F) == 0) {
                ovl13_80165c68(arg0, 7);
            } else {
                ovl13_80165c68(arg0, 8);
            }
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0x65) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= 4;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2B9))) += 1;
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2B9))) = 0U;
}

void ovl13_80165da8(Work_u12 *arg0) {
    extern u32 func_80033604(void);
    extern s8 func_80065628(void);
    extern GState D_800c76b0;

    if (D_800c76b0.f19C72 < 0) {
        return;
    }
    if ((arg0->f2C4.w & 0xA) == 0xA) {
        ovl13_80165c68(arg0, 0xD);
        arg0->f2B8 = 0;
        arg0->f2C4.h.h2 &= ~0x48;
        return;
    }
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
        return;
    }
    if (arg0->f28C > 0x384U && arg0->f28C < 0x1C20U &&
        !(D_800c76b0.f19A78 & 1) && (arg0->f2C4.h.h2 & 2) &&
        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
        D_800c76b0.f19A78 |= 1;
        arg0->f2C4.h.h2 |= 4;
        if (!(func_80033604() & 0xF)) {
            ovl13_80165c68(arg0, 0xB);
        } else {
            ovl13_80165c68(arg0, 0xD);
        }
        return;
    }
    if (arg0->f0D == 0) {
        if (arg0->f2BA == 0) {
            if (arg0->f1E0 >= 0xE7 && !(D_800c76b0.f19A78 & 1) &&
                func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
                ovl13_80165c68(arg0, 0xC);
            }
        }
        if (arg0->f2BA >= 0xBU) {
            ovl13_80165c68(arg0, 8);
            arg0->f2BC = func_80033604() & 0x7F;
            arg0->f2BB = func_80065628();
        }
        if (arg0->f1E0 >= 0x65) {
            arg0->f1E0 -= 4;
        }
        arg0->f2BA++;
    } else {
        arg0->f2BA = 0;
    }
}

void ovl13_80165f80(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80065628();

    if ((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 0x10) {
        ovl13_80166294(arg0, 0x15E);
        (*(s8 *)((s8 *)(arg0) + (0x2BC))) = (s8) (func_80033604() & 0x9D);
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = func_80065628();
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = 0x1E;
        ovl13_80165c68(arg0, 4);
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 0xFFA7);
    }
}

void ovl13_80165ff0(s32 arg0) {
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x708U) {
        ovl13_80165c68(arg0, 7);
    }
}

void ovl13_8016601c(void *arg0) {
    extern S_800c76b0_u15 D_800c76b0;

    if ((*(u16 *)((u8 *)arg0 + 0x2C6) & 4) && (u32)(*(u8 *)((u8 *)arg0 + 5) - 0xB) >= 4U) {
        D_800c76b0.f19A78 &= ~1;
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~4;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C6) & 0x80) {
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~0x80;
        *(s8 *)((u8 *)arg0 + 0x2BD) = 0x78;
    }
}

void ovl13_8016608c(s32 arg0) {
    extern S_800c76b0_u16 D_800c76b0;

    s32 *var_a0;
    s32 temp_v1;
    u16 temp_a1;

    for (var_a0 = D_800e13f0; var_a0 != D_800c76b0.unk1828C; var_a0++) {
        temp_v1 = *var_a0;
        if ((*(u8 *)((s8 *)(temp_v1) + (8))) == 0x21) {
            temp_a1 = (*(u16 *)((s8 *)(temp_v1) + (0x2C6)));
            if (!(temp_a1 & 4)) {
                (*(u16 *)((s8 *)(temp_v1) + (0x2C6))) = (u16) (temp_a1 | arg0);
                (*(s8 *)((s8 *)(temp_v1) + (0x2BC))) = 0;
                (*(s8 *)((s8 *)(temp_v1) + (0x2BB))) = 0;
            }
        }
    }
}

void ovl13_80166100(Obj_ovl13_80166100 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u17 *);

    SVECTOR_u17 vec;

    vec.x = arg0->f2A + (s8)func_80033604();
    vec.y = arg0->f2E + (s8)func_80033604();
    vec.z = arg0->f32 + (s8)func_80033604();
    func_80037780(0x12800, (func_80033604() & 0xFF) * 0x10, &D_800e9028, &vec);
}

void ovl13_8016618c(void *arg0) {
    extern s32 func_80037780();

    u16 sp[3];

    sp[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
    sp[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
    sp[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
    func_80037780(0x50C00, (*(s16 *)((s8 *)(arg0) + (0x66))), &D_800e9028, sp);
}

void ovl13_801661d8(Obj_ovl13_801661d8 *arg0, s32 arg1) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u19 *);

    SVECTOR_u19 vec;
    s32 n = arg1 - 1;

    if (arg1 != 0) {
        do {
            n--;
            vec.x = arg0->f2A + ((s8)func_80033604() << 2);
            vec.y = arg0->f2E + ((s8)func_80033604() << 2);
            vec.z = arg0->f32 + ((s8)func_80033604() << 2);
            func_80037780(0x0C000800, (func_80033604() & 0xFF) * 0x10, &D_800e9028, &vec);
        } while (n != -1);
    }
}

void ovl13_80166294(void *arg0, s16 arg1) {
    (*(s16 *)((s8 *)(arg0) + (0x136))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = arg1;
}

void ovl13_801662a8(void *arg0) {
    ((s32 (*)()) (&ovl13_D_801666e8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl13_801662dc(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern S_800c76b0_u22 D_800c76b0;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 3:
        if (D_800c76b0.unk19C72 < 0) {
            D_800c76b0.unk19A84 = 3;
            D_800c76b0.unk19A85 = 0;
            D_800c76b0.unk19A86 = 0;
            D_800c76b0.unk19A87 = 0;
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            ovl13_80165c58((s32) &D_800e1130, 1, 0);
        }
        break;
    case 5:
        break;
    }
}

void ovl13_801663e8(void) {

}

void ovl13_801663f0(void) {

}
