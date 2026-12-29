/* Merged Pure-C TU: ovl17/ovl17_mod_05 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 w[8];
} S32B;
typedef struct {
    s32 f0;
    u8 pad0[2];
    s8 f6;
    u8 pad1[0x25];
    s32 f2C;
    u8 pad2[0x34];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad3[0xB6];
    S32B f120;
    u8 pad4[0xA0];
    u16 f1E0;
    u8 pad5[6];
    s32 f1E8;
    u8 pad6[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad7[0x66];
    s16 f25E;
    u8 pad8[0x61];
    s8 f2C1;
    u16 f2C2;
    u8 pad9[8];
    u8 f2CC;
    u8 padA[9];
    s8 f2D6;
} Work17;
typedef struct { s32 f0; u8 pad[0x174]; } Entry178;
typedef struct {
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0;
typedef struct {
    s32 f0;
    u8 pad0[0x24];
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    u16 f30;
    s16 f32;
    u8 pad1[0x2C];
    s32 f60;
    u8 pad2[0xAD];
    s8 f111;
    u8 pad3[0xC];
    s16 f11E;
    u8 pad4[0x58];
} Sub17;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 pad1[0x60];
    u16 f66;
    u8 pad2[0x1CC];
    Sub17 *f234;
    u8 pad3[0x7C];
    u8 f2B4[8];
    u8 f2BC;
    u8 f2BD;
} Work17_u5;
typedef struct {
    u8 pad0[0x19A78];
    u16 f_19A78;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 x;
    s16 pad0;
    s16 z;
    s16 pad1;
} OffTbl;
typedef struct {
    s32 w[8];
} Copy32;

extern u8 ovl17_D_80167f18[];
extern void (*ovl17_D_80167f1c[])(void *, s32, s32);
extern s32 ovl17_D_80167f68;
extern s32 ovl17_D_80167f78;
extern s32 D_800e9028;
extern OffTbl ovl17_D_80167f84[];
extern s32 ovl17_D_80167fc4;

extern s32 func_80089d54();
extern s32 ovl17_80164c34();
extern s32 ovl17_80166cbc();
extern s32 func_80033604(void);
extern void ovl17_8016753c();
extern s32 ovl17_80164a78();
extern s32 ovl17_80162148();
extern s32 func_80035b84();
extern s32 func_80074d64();
extern s32 ovl17_801668b4();
extern s32 ovl17_80165e40();
extern s32 func_80032bd8();
extern s32 ovl17_801679f4();
extern void func_80037780();
void ovl17_80165a88(void *arg0);

void ovl17_80164f8c(void *arg0, s32 arg1, s32 arg2) {
    ovl17_80164c34();
    func_80089d54(arg0, arg1, arg2, 0x400);
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) - (*(u16 *)((s8 *)(arg0) + (0x66))));
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) -(s16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    }
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
}

void ovl17_80165038(Work17 *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern S32B ovl17_D_80167d10;

    s32 var_a0;
    s16 temp_v1;
    s32 temp_t0;

    ovl17_80166cbc(arg0, arg0->f1F4, arg0->f1F6, 0);
    arg0->f1E0 += 0x28;
    if ((arg0->f2C + 0x190) >= arg0->f25E) {
        temp_t0 = arg0->f2CC;
        arg0->f66 = (s16) -(arg0->f2C2 + ((temp_t0 << 0xA) * (temp_t0 & 1)));
        arg0->f2C = arg0->f25E;
        arg0->f0 = (arg0->f0 & 0xEFFFFFFF) | 0x0C000000;
        arg0->f64 = 0;
        arg0->f68 = 0;
        arg0->f6 = 2;
        arg0->f1E8 = 0x09000300;
        func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f120 = ovl17_D_80167d10;
        var_a0 = 5;
        arg0->f2C1 = 0;
        if (arg0->f2D6 < 0) {
            var_a0 = 6;
        }
        func_80077d18(var_a0, arg0);
    }
}

void ovl17_80165178(void *arg0, s32 arg1, s32 arg2) {
    extern void ovl17_801647c8();
    extern void ovl17_8016703c();

    s32 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_8016703c(arg0, ovl17_D_80167f18[func_80033604() & 3], 3);
        temp_v0 = func_80033604() & 7;
        if (!(((s32) (*(u8 *)((s8 *)(arg0) + (0x2BC))) >> temp_v0) & 1)) {
            ovl17_8016703c(arg0, (temp_v0 * 2) + 3, 3);
        }
        if (((*(s8 *)((s8 *)(arg0) + (0x1ED))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EE))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EF))) < 0)) {
            ovl17_8016753c(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EE))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EF))) = 6;
        }
    }
    ovl17_801647c8(arg0, arg1, arg2);
}

void ovl17_80165260(void *arg0) {
    extern s32 ovl17_8016703c();

    s32 temp_a1;
    u32 var_s0;

    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    ovl17_80164a78();
    for (var_s0 = 0; var_s0 < (u32)(2 - (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF)); var_s0++) {
        temp_a1 = (func_80033604() & 0xF) + 3;
        { u8 *p = *(u8 **)((s8 *)(arg0) + (0x234)); p += temp_a1 * 0x178; if (((*(s32 *)p) & 0x4B) == 1) { ovl17_8016703c(arg0, temp_a1, 5); } }
    }
}

void ovl17_8016534c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_801647c8();
    extern s32 ovl17_8016703c();

    s32 temp_a1;
    u32 var_s0;
    Entry178 *p;

    var_s0 = 0;
    do {
        temp_a1 = (func_80033604() & 0xF) + 3;
        p = *(Entry178 **)((s8 *)(arg0) + (0x234));
        p += temp_a1;
        if ((p->f0 & 0x4B) == 1) {
            ovl17_8016703c(arg0, temp_a1, 5);
        }
        var_s0 += 1;
    } while (var_s0 < 5U);
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    ovl17_801647c8(arg0, arg1, arg2);
}

void ovl17_80165408(Work17_u5 *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_801647c8();
    extern s32 ovl17_8016703c();
    extern S_800c76b0 D_800c76b0;

    s32 temp_a0;
    s32 temp_s1;
    s32 var_v1;
    u8 temp_a1;
    Sub17 *temp_a0_2;
    Sub17 *temp_t0;
    u8 *temp_s0;

    temp_s0 = arg0->f2B4;
    temp_a0 = func_80033604() & 7;
    temp_s1 = (temp_a0 * 2) + 3;
    if (temp_s0[9] >= 3U) {
        temp_a1 = temp_s0[8];
        if (!(((s32) temp_a1 >> temp_a0) & 1)) {
            s32 ang;
            temp_s0[8] = temp_a1 | (1 << temp_a0);
            temp_s0[9] = temp_s0[9] - 1;
            temp_a0_2 = &arg0->f234[temp_s1];
            var_v1 = temp_a0_2[1].f0;
            temp_t0 = temp_a0_2 + 1;
            if (D_800c76b0.unk21962 & 8) {
                var_v1 |= 0x1062;
            }
            temp_a0_2[1].f0 = var_v1;
            temp_t0->f60 = 0x101F3F;
            ang = arg0->f66;
            temp_t0->f2C = 0x64;
            temp_t0->f11E = 0;
            temp_t0->f2A = 0;
            temp_t0->f111 = 0x1E;
            temp_t0->f2E = 0;
            ang += 0x800;
            temp_t0->f28 = ang;
            ang = arg0->f66;
            temp_t0->f32 = 0x400;
            temp_t0->f30 = ang;
        }
    }
    ovl17_8016703c(arg0, temp_s1, 7);
    temp_t0 = &arg0->f234[temp_s1];
    temp_t0->f60 = 0x102F4F;
    arg0->f5 = 2;
    ovl17_801647c8(arg0, arg1, arg2);
}

void ovl17_8016557c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x14;
    ovl17_8016703c(arg0, 0, 0xA);
    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    ovl17_80164a78(arg0, arg1, arg2);
}

void ovl17_801655e0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    s32 temp_a1;
    u32 var_s0;
    u8 temp_a3;
    void *temp_s1;
    u8 *p;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s1) + (0x25))) == 0) {
        var_s0 = 0;
        do {
            temp_a1 = (func_80033604() & 0xF) + 3;
            p = (*(u8 **)((s8 *)(arg0) + (0x234)));
            p += temp_a1 * 0x178;
            if ((*(s32 *)p & 0x4B) == 1) {
                ovl17_8016703c(arg0, temp_a1, 5);
            }
            var_s0 += 1;
        } while (var_s0 < 5U);
        (*(u8 *)((s8 *)(temp_s1) + (0x25))) = 0x1EU;
    }
    temp_a3 = (*(u8 *)((s8 *)(temp_s1) + (0x1D)));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s1) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s1) + (0x1C))) << 8) + temp_a3 + 0x01000000);
    ovl17_80162148(arg0, arg1, arg2, temp_a3);
}

void ovl17_801656d8(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    ovl17_D_80167f1c[(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    ovl17_801668b4(arg0);
    func_80035b84(arg0);
}

void ovl17_8016577c(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)()) (&ovl17_D_80167f68)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])();
        return;
    }
    ovl17_80165e40();
}

void ovl17_801657c8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    s32 temp_v1;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            ovl17_8016703c(arg0, 0, 0);
        }
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x80000) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if (((s32) temp_v1 >= 9) && (((s32) temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                ovl17_8016703c(arg0, 0, 7);
            }
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2DA))) == 0) {
                (*(u8 *)((s8 *)(arg0) + (0x2DA))) = 3U;
                (*(s8 *)((s8 *)(arg0) + (0x2DB))) = 1;
            }
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        if ((*(u8 *)((s8 *)(temp_s2) + (0x21))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 1;
            (*(s8 *)((s8 *)(temp_s2) + (0xC))) = 1;
        }
    }
}

void ovl17_801658fc(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167f78)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl17_80165930(void *arg0) {
    extern s32 ovl17_8016703c();

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C090000;
    (*(s32 *)((s8 *)(arg0) + (0x2C))) += 0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) { ovl17_8016703c(arg0, 0, 0); }
}

void ovl17_8016598c(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 ovl17_8016703c();

    s32 var_a1;
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    func_80089d54(arg0, arg1, arg2, 0x200);
    func_80032bd8(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if (ovl17_801679f4(arg0, 0, 0, 0) != 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
        var_a1 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a1 = 6;
        }
        func_80077d18(var_a1, arg0);
        ovl17_80165a88(arg0);
        if ((*(s8 *)((s8 *)(temp_s1) + (0x22))) < 0) {
            switch ((*(u8 *)((s8 *)(temp_s1) + (0x24)))) {
            case 9:
            case 10:
            case 16:
                ovl17_8016703c(arg0, 0, 7);
                break;
            }
        }
    }
}

void ovl17_80165a88(void *arg0) {
    extern GlobalC76B0 D_800c76b0;

    SVECTOR sv;
    u32 i;
    u8 *p;

    if (*(u8 *)((u8 *)arg0 + 0x2D2) != 0) {
        D_800c76b0.f_19A78 &= ~0x20;
    }
    if (*(s8 *)((u8 *)arg0 + 0x2D6) <= 0) {
        p = *(u8 **)((u8 *)arg0 + 0x234);
        for (i = 0; i < 8; i++) {
            sv.vx = *(s16 *)(p + 0x4E) + ovl17_D_80167f84[i].x;
            sv.vy = *(s16 *)((u8 *)arg0 + 0x1A8);
            sv.vz = *(s16 *)(p + 0x56) + ovl17_D_80167f84[i].z;
            func_80037780(0x1A002000, *(s16 *)((u8 *)arg0 + 0x66), &D_800e9028, &sv);
        }
        *(s8 *)((u8 *)arg0 + 0x2DA) = 1;
        *(s8 *)((u8 *)arg0 + 0x2DB) = 1;
    }
}

void ovl17_80165b6c(void *arg0, s32 arg1, s32 arg2) {
    func_80089d54(arg0, arg1, arg2, 0x400);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x80000) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D5))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 1;
            (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
        }
    }
}

void ovl17_80165bd8(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167fc4)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl17_80165c0c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl17_8016703c();

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01090000;
    func_80089d54(arg0, arg1, arg2, 0x400);
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2B6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) - (*(u16 *)((s8 *)(arg0) + (0x66))));
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) -(s16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
        ovl17_8016703c(arg0, 0, 0);
    }
}

void ovl17_80165cc0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80077d18();
    extern s32 ovl17_8016703c();
    extern Copy32 ovl17_D_80167d10;

    u8 *s1;
    s32 v0;
    s32 v1;

    s1 = (u8 *)arg0 + 0x2B4;
    ovl17_80166cbc(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x1F6), 0);
    *(u16 *)((s8 *)arg0 + 0x1E0) += 0x28;
    if (ovl17_801679f4(arg0, 0x190, 0, 0) != 0) {
        v0 = *(u8 *)((s8 *)arg0 + 0x2CC);
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s16 *)((s8 *)arg0 + 0x68) = 0;
        *(s8 *)((s8 *)arg0 + 6) = 2;
        *(s16 *)((s8 *)arg0 + 0x66) = -(*(u16 *)((s8 *)arg0 + 0x2C2) + ((v0 << 10) * (v0 & 1)));
        s1[0xA] = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0C090000;
        *(s32 *)arg0 |= 0x42;
        func_80089d54(arg0, arg1, arg2, 0x200);
        *(Copy32 *)((s8 *)arg0 + 0x120) = ovl17_D_80167d10;
        s1[0xD] = 0;
        func_80077d18((*(s8 *)((s8 *)arg0 + 0x2D6) < 0) ? 6 : 5, arg0);
        ovl17_80165a88(arg0);
        if ((s8)s1[0x22] < 0) {
            v1 = s1[0x24];
            if (v1 >= 9 && (v1 < 0xB || v1 == 0x10)) {
                ovl17_8016703c(arg0, 0, 7);
            }
        }
    }
}
