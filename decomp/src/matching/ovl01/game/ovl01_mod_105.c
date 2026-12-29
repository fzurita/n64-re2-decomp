/* Merged Pure-C TU: ovl01/game/ovl01_mod_105 (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 b[8];
} U8x8;
typedef struct {
    u8 pad_0[2];
    u8 f_0x2;
    u8 f_0x3;
    u8 pad_4[4];
    u8 f_0x8;
    u8 f_0x9;
    u8 f_0xA;
    u8 f_0xB;
    s16 f_0xC;
    s16 f_0xE;
    s16 f_0x10;
    u8 pad_12[2];
    s32 f_0x14;
    u16 f_0x18;
    u8 pad_1A;
    s8 f_0x1B;
    u8 pad_1C[6];
    s16 f_0x22;
    s16 f_0x24;
    s16 f_0x26;
    s16 f_0x28;
    u8 pad_2A[0xA];
    s16 f_0x34;
    s16 f_0x36;
    s16 f_0x38;
} Obj3AA3C;
typedef struct {
    u8 pad_0[0x19A4C];
    s32 f_0x19A4C;
    s32 f_0x19A50;
    s32 f_0x19A54;
} SysC76B0;
typedef struct {
    u8 pad0[0x19C2A];
    u16 f_19c2a;
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
} S_70;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[9];
    u8 fB;
    u8 padC[0xC];
    u16 f18;
    u8 pad1A;
    u8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[0x44];
    S_70 *f70;
} S_ebb94;
typedef struct {
    s8 f00;
    u8 pad01[3];
    u16 f04;
    u16 f06;
    u8 pad08[0xE];
    u16 f16;
    s16 f18;
    u8 pad1A[1];
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} Struct7C;
typedef struct M2cAutoStruct_func_8003b14c_var_v0 { s8 f_0x0; u8 pad_0[0x17]; s16 f_0x18; } M2cAutoStruct_func_8003b14c_var_v0;
typedef struct GlobalStruct_D_800ebb94 { u8 pad_0[0x1]; u8 f_0x1; u8 f_0x2; u8 f_0x3; u16 f_0x4; u16 f_0x6; s8 f_0x8; s8 f_0x9; s8 f_0xA; u8 f_0xB; s16 f_0xC; s16 f_0xE; s16 f_0x10; u16 f_0x12; u8 pad_1[0x2]; u16 f_0x16; u16 f_0x18; u8 pad_2[0x1]; s8 f_0x1B; u8 pad_3[0x2]; u8 f_0x1E; u8 f_0x1F; u8 f_0x20; u8 f_0x21; s16 f_0x22; u8 pad_4[0x6]; u16 f_0x2A; u16 f_0x2C; u16 f_0x2E; u16 f_0x30; u8 pad_5[0x2]; s16 f_0x34; s16 f_0x36; s16 f_0x38; u16 f_0x3A; u8 pad_6[0x6]; s16 f_0x42; u8 pad_7[0x2]; u16 f_0x46; u16 f_0x48; s16 f_0x4A; u8 pad_8[0x14]; s32 f_0x60; s32 f_0x64; u8 pad_9[0x4]; s32 f_0x6C; s32 f_0x70; u8 pad_A[0x4]; s32 f_0x78; } GlobalStruct_D_800ebb94;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
    s32 f14;
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} Obj3b2dc;
typedef struct {
    u8 pad0[0x19A4C];
    s32 f19A4C;
    s32 f19A50;
    s32 f19A54;
} Global3b2dc;
typedef struct {
    s8 unk0;
    u8 pad1[0x17];
    s16 unk18;
    u8 pad1A[0x1A];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70_u12;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x12];
    s32 f14;
    u16 f18;
    u8 pad1A;
    s8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[8];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[8];
    s16 f42;
    u8 pad44[0x2C];
    S_70_u12 *f70;
} S_ebb94_u12;
typedef struct {
    s8 f0;
    u8 pad1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[6];
    s32 f14;
    s16 f18;
    u8 pad1A[0x1A];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94_u13;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[0x14];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} S_800ebb94_u14;
typedef struct {
    u8 pad0[0x4A];
    s16 f4A;
    u8 pad4C[0x30];
} S_800ebda8;
typedef struct {
    u8 pad0[0x1B];
    s8 f1b;
    u8 pad1[2];
    u8 f1e;
    u8 pad2[0x42 - 0x1F];
    s16 f42;
} S3ba1c;
typedef struct {
    u8 pad0[1];
    s8 f1;
    u8 pad2[0x19];
    s8 f1B;
    u8 pad1C[6];
    s16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[6];
    s16 f42;
    u8 pad44[0x28];
    s32 f6C;
    u8 pad70[0xC];
} Obj7C;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad03;
    u16 f04;
    u16 f06;
    u8 pad08[0x13];
    s8 f1B;
    u8 pad1C[2];
    u8 f1E;
    u8 pad1F[0x15];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94_u17;
typedef struct {
    u8 pad0[8];
    u8 f08;
} HitObj;
typedef struct {
    u8 pad0[0x19CEF];
    u8 f19CEF;
    u8 pad19CF0[0x44];
    s16 f19D34;
    s8 f19D36;
    u8 pad19D37[0x7C28];
    u8 f2195F;
} GlobalC76B0;
typedef struct {
    u8 pad0[3]; u8 f3; u8 pad4[0x14]; u16 f18; u8 pad1A[6]; u8 f20; u8 f21; u8 pad22[0x4E]; u8 *f70;
} S_800ebb94_u18;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} S_800ebb94_u19;
typedef struct {
    s8 f0;
    u8 pad[0x17];
    s16 f18;
} S_3bfb4;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    s16 f0E;
    s16 f10;
    u8 pad12[0x34 - 0x12];
    s32 f34;
    u16 f38;
    u16 pad3A;
    s32 f3C;
    u16 f40;
    union {
        s16 f42;
        struct {
            s8 pad42;
            s8 f43;
        } b;
    } u42;
    u8 pad44[6];
    s16 f4A;
} S_ebb94_u21;
typedef struct {
    u8 pad[2];
    u8 f2;
    u8 pad3[5];
} Elem70;
typedef struct {
    s32 f0;
    u8 pad4[4];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x4E];
    Elem70 *f70;
} S_800ebb94_u22;
typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fc;
} S_3c170;
typedef struct {
    u8 v[8];
} S8_3c1d8;
typedef struct {
    u8 pad0[0x22];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94_u25;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Sub3c3c0;
typedef struct {
    s8 f0;
    s8 f1;
    u8 pad2[0x14];
    u16 f16;
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x14];
    u16 f36;
    u8 pad38[0x38];
    Sub3c3c0 *f70;
} Unk3c3c0;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u29;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[9];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x20];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94_u29;
typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 pad3[5];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[2];
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
} S_ebb94_u31;

extern const U8x8 D_800b8738;
extern s32 D_800e9028;
extern s32 D_8011270c;
extern S8_3c1d8 D_800b8748;

extern void func_80039738(void);
extern s32 func_80074d64(s32, s32);
extern void func_80039c34(void);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern HitObj *func_80060f78(s32 *, s32, s32);
extern void func_8003d144(void);
void func_8003c1d8(void);

void func_8003aa3c(void) {
    extern void func_80038a20(u32, s32, void *, void *);
    extern void func_80039b5c(u8, u8, u8);
    extern s32 func_800609e0(s32 *, s32, void *, s32);
    extern s32 func_80069f1c(s32 *, s32, s32, s32);
    extern SysC76B0 D_800c76b0;
    extern void (*D_800eb9b0[])(s8);
    extern Obj3AA3C *D_800ebb94;

    s32 sp10[3];
    U8x8 sp20 = D_800b8738;
    s32 h;
    s32 hit;

    h = func_80074d64(D_800ebb94->f_0x34, D_800ebb94->f_0x38);
    if (h != 0) {
        do { if (h < D_800ebb94->f_0x36) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        D_800ebb94->f_0x36 += 500;
        func_80038a20(0x1A051C00, D_800ebb94->f_0x22, &D_800e9028, &D_800ebb94->f_0x34);
        D_800eb9b0[D_800ebb94->f_0x2 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    } return;
do_else:
    {
    D_800ebb94->f_0xB--;
    sp10[0] = D_800ebb94->f_0x34;
    sp10[1] = D_800ebb94->f_0x36;
    sp10[2] = D_800ebb94->f_0x38;
    func_80039b5c(0xA0, 0x82, 0x3C);
    D_800ebb94->f_0x14 = func_80069f1c(sp10, 2, 0x2000, 0) - 10;
    sp10[1] += 1000;
    hit = func_800609e0(sp10, D_800ebb94->f_0x22, &sp20, D_800ebb94->f_0x1B + 0x30009);
    sp10[1] -= 2000;
    hit += func_800609e0(sp10, D_800ebb94->f_0x22, &sp20, D_800ebb94->f_0x1B + 0x30009);
    if (hit != 0 || D_800ebb94->f_0xB == 0) {
        D_800ebb94->f_0x18 |= 0x80;
        D_800c76b0.f_0x19A4C = D_800ebb94->f_0x34;
        D_800c76b0.f_0x19A50 = D_800ebb94->f_0x36;
        D_800c76b0.f_0x19A54 = D_800ebb94->f_0x38;
        D_800eb9b0[D_800ebb94->f_0x2 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    } else if (D_8011270c != 0) {
        D_800ebb94->f_0xC -= (s8)D_800ebb94->f_0x8;
        D_800ebb94->f_0xE -= (s8)D_800ebb94->f_0x9;
        D_800ebb94->f_0x10 -= (s8)D_800ebb94->f_0xA;
        D_800ebb94->f_0x24 -= D_800ebb94->f_0xC;
        D_800ebb94->f_0x26 -= D_800ebb94->f_0xE;
        D_800ebb94->f_0x28 -= D_800ebb94->f_0x10;
        D_800ebb94->f_0xC -= (s8)D_800ebb94->f_0x8;
        D_800ebb94->f_0xE -= (s8)D_800ebb94->f_0x9;
        D_800ebb94->f_0x10 -= (s8)D_800ebb94->f_0xA;
        D_800ebb94->f_0x24 -= D_800ebb94->f_0xC / 3;
        D_800ebb94->f_0x26 -= D_800ebb94->f_0xE / 3;
        D_800ebb94->f_0x28 -= D_800ebb94->f_0x10 / 3;
        func_80039738();
        D_800eb9b0[D_800ebb94->f_0x3 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    }
    }
}

void func_8003ad94(void) {
    extern s32 func_80069f1c();
    extern s32 D_800ebb94;

    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x38)));
    (*(s32 *)((s8 *)(D_800ebb94) + (0x14))) = func_80069f1c(sp10, 2, 0x2000, 0);
    (*(u8 *)(D_800ebb94)) = (u8) (*(u8 *)((s8 *)(D_800ebb94) + (0xB)));
    (*(s8 *)((s8 *)(D_800ebb94) + (1))) = 5;
}

void func_8003ae00(void) {
    extern u8 func_80033604(void);
    extern S_800c76b0 D_800c76b0;
    extern S_ebb94 *D_800ebb94;

    s32 pad[6];

    D_800ebb94->f1B = (u8)D_800c76b0.f_19c2a - 9;
    D_800ebb94->f0 = 0x16;
    D_800ebb94->f1 = 0xF;
    D_800ebb94->f18 = 0xB403;
    D_800ebb94->f2A |= 0x20;
    D_800ebb94->f21 = 0x12;
    D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    if ((D_800c76b0.f_19c2a & 0x1F) == 9) {
        D_800ebb94->fB = (func_80033604() % 3U) + 10;
    } else {
        S_ebb94 *p0 = D_800ebb94;
        p0->fB = 0xF;
        if (((u32)p0 << 1) & 1U) {
            D_800ebb94->fB = (u8)D_800c76b0.f_19c2a;
        }
    }
    func_8003aa3c();
}

void func_8003aef8(void) {
    extern s32 D_800ebb94;

    (*(u16 *)((s8 *)(D_800ebb94) + (4))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (4))) + 0x100);
}

void func_8003af10(void) {
    extern u32 func_80033604(void);
    extern Struct7C *D_800ebb94;

    if (D_800ebb94->f4A != 0) {
        if (D_800ebb94->f16 >= 16 && D_800ebb94->f04 > 0x1000) {
            func_8003c1d8();
        }
        D_800ebb94->f16++;
    }
    switch (D_800ebb94->f1B) {
    case 0:
        {
            Struct7C *p = D_800ebb94;
            p->f00 = 0;
            p->f18 = 0;
        }
        return;
    case 1:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f04 = (D_800ebb94->f04 * 990) / 1000;
            D_800ebb94->f06 = (D_800ebb94->f06 * 980) / 1000;
            return;
        }
        D_800ebb94->f1B = 0;
        return;
    case 2:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f04 = (D_800ebb94->f04 * 1009) / 1000;
            D_800ebb94->f06 = (D_800ebb94->f06 * 1002) / 1000;
            return;
        }
        D_800ebb94->f1B = 1;
        D_800ebb94->f42 = (u8)((u8)func_80033604() % 11U) + 90;
        return;
    case 3:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            return;
        }
        D_800ebb94->f1B = 2;
        D_800ebb94->f42 = (func_80033604() & 7) + 30;
        return;
    }
}

s32 func_8003b14c(void) {
    extern s32 func_80069f1c();
    extern GlobalStruct_D_800ebb94 *D_800ebb94;

    s32 sp10[3];
    M2cAutoStruct_func_8003b14c_var_v0 *var_v0;
    sp10[0] = (s32) D_800ebb94->f_0x34;
    sp10[1] = (s32) D_800ebb94->f_0x36;
    sp10[2] = (s32) D_800ebb94->f_0x38;
    func_80069f1c((s32) sp10, 2, 0x2000, 0);
    var_v0 = D_8011270c;
    if (var_v0 != 0) {
        var_v0 = (s32) D_800ebb94;
        var_v0->f_0x0 = 0;
        var_v0->f_0x18 = 0;
    }
    return var_v0;
}

void func_8003b1b8(void) {
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_800ebb94) + (2)));
    if (temp_v0 != 0) {
        if (!(temp_v0 & 1)) {
            if (((*(s16 *)((s8 *)(D_800ebb94) + (0x34))) + (*(s16 *)((s8 *)(D_800ebb94) + (0x36))) + (*(s16 *)((s8 *)(D_800ebb94) + (0x38)))) != 0) {
                func_80038a20(((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) + 0xB00) | 0x03090000, 0, &D_800e9028, D_800ebb94 + 0x34);
            }
        }
        (*(u8 *)((s8 *)(D_800ebb94) + (2))) = (u8) ((*(u8 *)((s8 *)(D_800ebb94) + (2))) - 1);
    }
}

void func_8003b238(void) {
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    func_80038a20((((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) * 0x96) / 100) | 0x030B0000, 0, &D_800e9028, D_800ebb94 + 0x34);
}

void func_8003b2a4(void) {
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    func_80038a20(0x030A1800, 0, &D_800e9028, D_800ebb94 + 0x34);
}

void func_8003b2dc(void) {
    extern void func_80039b5c(s32, s32, s32);
    extern s32 func_800609e0(s32 *, s32, s16 *, s32);
    extern s32 func_80069f1c(s32 *, s32, s32, s32);
    extern Global3b2dc D_800c76b0;
    extern void (*D_800eb9b0[])(void);
    extern Obj3b2dc *D_800ebb94;

    s32 sp10[3];
    s16 sp20[4] = { -800, 0, 400, 200 };
    s32 temp_v0;

    {
        Obj3b2dc *p = D_800ebb94;
        if (p->f34 > 32000 || p->f38 > 32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    {
        Obj3b2dc *p = D_800ebb94;
        if (p->f34 < -32000 || p->f38 < -32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    func_80039b5c(0xA0, 0x82, 0x3C);
    if (func_800609e0(sp10, D_800ebb94->f22, sp20, 0x30011) != 0) {
        D_800c76b0.f19A4C = D_800ebb94->f34;
        D_800c76b0.f19A50 = D_800ebb94->f36;
        D_800c76b0.f19A54 = D_800ebb94->f38;
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    temp_v0 = func_80069f1c(sp10, 2, 0x2000, 0);
    sp10[1] = temp_v0;
    D_800ebb94->f14 = temp_v0 - 10;
    if (func_800609e0(sp10, D_800ebb94->f22, sp20, 0x20011) != 0) {
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    if (D_8011270c != 0) {
        Obj3b2dc *p = D_800ebb94;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= p->f0C;
        p->f26 -= p->f0E;
        p->f28 -= p->f10;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= (s16)p->f0C / 3;
        p->f26 -= (s16)p->f0E / 3;
        p->f28 -= (s16)p->f10 / 3;
        func_80039738();
        D_800eb9b0[D_800ebb94->f03]();
    }
}

void func_8003b5e4(void) {
    extern S_800ebb94 *D_800ebb94;

    s32 temp_v0;
    S_800ebb94 *p;

    temp_v0 = func_80074d64(D_800ebb94->unk34, D_800ebb94->unk38);
    if (temp_v0 != 0) {
        p = D_800ebb94;
        if (temp_v0 < p->unk36) {
            p->unk0 = 0;
            p->unk18 = 0;
        }
    }
}

void func_8003b640(void) {
    extern s32 D_800ebb94;

    (*(u16 *)((s8 *)(D_800ebb94) + (4))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (4))) + (*(u16 *)((s8 *)(D_800ebb94) + (0x12))));
    (*(u16 *)((s8 *)(D_800ebb94) + (6))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (6))) + (*(u16 *)((s8 *)(D_800ebb94) + (0x14))));
}

void func_8003b66c(void) {
    extern u8 func_80033604(void);
    extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
    extern S_ebb94_u12 *D_800ebb94;

    VECTOR vec;

    D_800ebb94->f18 = 0xB003;
    D_800ebb94->f2A |= 0x20;
    D_800ebb94->f21 = func_80033604() % 3U;
    D_800ebb94->f20 = ((S_70_u12 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    vec.vx = D_800ebb94->f34;
    vec.vy = D_800ebb94->f36;
    vec.vz = D_800ebb94->f38;
    D_800ebb94->f14 = func_80069f1c(&vec, 2, 0x2000, 0);
    D_800ebb94->f0 = 0x3A;
    D_800ebb94->f1 = 0x1C;
    D_800ebb94->f1B = 2;
    D_800ebb94->f42 = (u8)(func_80033604() % 3U) + 8;
}

void func_8003b780(void) {
    extern s32 func_80069f1c(s32 *, s32, s32, s32);
    extern void (*D_800eb9b0[])(void);
    extern S_ebb94_u13 *D_800ebb94;

    s32 vec[3];
    s32 h;

    h = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    if (h != 0 && h < D_800ebb94->f36) {
        D_800ebb94->f18 = D_800ebb94->f0 = 0;
    }
    if (D_800ebb94->fC < 0) {
        D_800ebb94->fC = D_800ebb94->f8 = 0;
    }
    vec[0] = D_800ebb94->f34;
    vec[1] = D_800ebb94->f36 - 900;
    vec[2] = D_800ebb94->f38;
    h = func_80069f1c(vec, 2, 0x2000, 0);
    vec[1] += 900;
    if (h < vec[1]) {
        D_800eb9b0[D_800ebb94->f2]();
        return;
    }
    if (D_8011270c != 0) {
        if (h != D_800ebb94->f14) {
            D_800eb9b0[D_800ebb94->f2]();
        } else {
            D_800eb9b0[D_800ebb94->f3]();
        }
    }
    D_800ebb94->f14 = h;
}

void func_8003b8c8(void) {
    extern u8 func_80038a20(s32, s32, void *, void *);
    extern void func_80069f1c(VECTOR *, s32, s32, s32);
    extern void (*D_800eb9b0[])(void);
    extern S_800ebb94_u14 *D_800ebb94;
    extern S_800ebda8 D_800ebda8[];

    VECTOR vec;
    s16 v;
    u8 idx;

    v = D_800ebb94->fC;
    if (v <= 0) {
        D_800ebb94->fC = D_800ebb94->f8 = 0;
    } else if (v >= 0x3D) {
        if ((u8)(D_800ebb94->f2 % 15U) == 0) {
            idx = func_80038a20((((s32)(D_800ebb94->f3A * 4)) / 5) | 0x05040000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
            if (idx < 0xFF) {
                D_800ebda8[idx].f4A = 1;
            }
        }
    }
    D_800ebb94->f2++;
    vec.vx = D_800ebb94->f34;
    vec.vy = D_800ebb94->f36 - 100;
    vec.vz = D_800ebb94->f38;
    func_80069f1c(&vec, 2, 0x2000, 0);
    if (D_8011270c != 0) {
        D_800eb9b0[D_800ebb94->f3]();
    }
}

void func_8003ba1c(void) {
    extern u32 func_80033604(void);
    extern S3ba1c *D_800ebb94;

    func_80039c34();
    if (D_800ebb94->f1e == 4) {
        D_800ebb94->f1b = 2;
        D_800ebb94->f42 = (func_80033604() & 7) + 2;
    } else {
        D_800ebb94->f1b = 3;
        D_800ebb94->f42 = ((u8)(func_80033604() & 0xFF) % 6U) * 50 + 700;
    }
}

void func_8003bac8(void) {
    extern u8 func_80038a20(u32, s16, s32, void *);
    extern Obj7C *D_800ebb94;
    extern Obj7C D_800ebda8[];

    if (D_800ebb94->f42 >= 4) {
        if (D_800ebb94->f1B != 0) {
            if (D_800ebb94->f1B < 3) {
                u8 id = func_80038a20(D_800ebb94->f3A | 0x0A000000, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
                if (id < 0xFFU) {
                    D_800ebda8[id].f1B = D_800ebb94->f1B + 1;
                }
            }
        } else {
            u8 id = func_80038a20(D_800ebb94->f3A | 0x0A000000, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
            if (id < 0xFFU) {
                D_800ebda8[id].f1B = 1;
                D_800ebda8[id].f42 = 1;
            }
        }
        func_8003ad94();
        D_800ebb94->f1 = 0x35;
    } else {
        D_800ebb94->f42++;
    }
}

void func_8003bbd4(void) {
    extern GlobalC76B0 D_800c76b0;
    extern void (*D_800eb9b0[])(void);
    extern S_ebb94_u17 *D_800ebb94;

    s32 sp10[3];
    s32 pad[1];
    HitObj *hit;
    (void)&pad;

    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    hit = func_80060f78(sp10, 0x320, 0x14);
    if (hit != NULL) {
        if (hit->f08 < 0x10U) {
            if (D_800ebb94->f1E & 8) {
                D_800c76b0.f19D34 = 0x1518;
                D_800c76b0.f19D36 = 0x1E;
                D_800c76b0.f19CEF |= 0x80;
            }
            func_80052bd0(8, 0);
            func_80052d10(0xE, 0xB4, 0x3C, 0);
        } else if (D_800ebb94->f1E & 8) {
            D_800c76b0.f2195F |= 1;
        }
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    if (D_800ebb94->f1B < 20) {
        S_ebb94_u17 *p = D_800ebb94;
        s32 v4 = p->f04;
        p->f04 = v4 + (v4 * 38) / 1000;
        p->f1B++;
    } else {
        D_800ebb94->f04 += 0;
    }
    {
        S_ebb94_u17 *p = D_800ebb94;
        s32 v6 = p->f06;
        p->f06 = v6 + v6 / 200;
    }
}

void func_8003bd84(void) {
    extern u32 func_80033604(void);
    extern S_800ebb94_u18 *D_800ebb94;

    if (D_800ebb94->f3 != 0) {
        S_800ebb94_u18 *p;
        D_800ebb94->f3--;
        p = D_800ebb94;
        if (p->f21 == 0x12) {
            u32 off;
            p->f21 = 0xB;
            p->f18 = 0x8000;
            off = D_800ebb94->f21 * 8;
            D_800ebb94->f20 = *(u8 *)(D_800ebb94->f70 + off + 2);
        }
    } else {
        D_800ebb94->f18 = 0xB803;
        D_800ebb94->f3 = ((func_80033604() & 0xFF) % 30U) + 0x3C;
    }
}

void func_8003be38(void) {
    extern u8 func_80033604(void);
    extern S_800ebb94_u19 *D_800ebb94;

    s16 tmp;
    if (D_800ebb94->f12 != 0) {
        if (D_800ebb94->fE < D_800ebb94->f4A) {
            D_800ebb94->fC = (s8)D_800ebb94->f42 * ((u8)(func_80033604() % 70) + 50);
            D_800ebb94->f10 = (s8)D_800ebb94->f42 * (u8)(func_80033604() % 50);
            tmp = (u8)(func_80033604() % 20) + 40;
            D_800ebb94->f12 = 0;
            D_800ebb94->fE = tmp;
            D_800ebb94->f4A = -(tmp * 3) / 10;
            D_800ebb94->f42 = (s8)((s8)D_800ebb94->f42 * -1);
        }
    } else if (D_800ebb94->fE <= 0) {
        D_800ebb94->f12 = 1;
    }
}

void func_8003bfb4(void) {
    extern S_3bfb4 *D_800ebb94;

    S_3bfb4 *p = D_800ebb94;
    p->f0 = 0;
    p->f18 = 0;
}

void func_8003bfc8(void) {
    extern u32 func_80033604(void);
    extern S_ebb94_u21 *D_800ebb94;

    S_ebb94_u21 *p;
    s32 v;

    D_800ebb94->f0C = D_800ebb94->u42.b.f43 * ((u8)((func_80033604() & 0xFF) % 70U) + 50);
    D_800ebb94->f10 = D_800ebb94->u42.b.f43 * (u8)((func_80033604() & 0xFF) % 50U);
    v = (u8)((func_80033604() & 0xFF) % 20U) + 40;
    p = D_800ebb94;
    p->u42.f42 = (s8)(p->u42.b.f43 * -1);
    p->f34 = p->f3C;
    p->f38 = p->f40;
    p->f0E = v;
    p->f4A = -(v * 3) / 10;
}

void func_8003c114(void) {
    extern S_800ebb94_u22 *D_800ebb94;

    S_800ebb94_u22 *p1;
    S_800ebb94_u22 *p2;

    *(s32 *)D_800ebb94 = 0;
    p1 = D_800ebb94;
    p1->f9 = 0;
    p1->f8 = 0;
    p2 = D_800ebb94;
    p2->f21 = 6;
    p2->fE = 0;
    p2->fC = 0;
    D_800ebb94->f20 = ((Elem70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    D_800ebb94->f18 &= 0xA001;
}

void func_8003c170(void) {
    extern S_3c170 *D_800ebb94;

    S_3c170 *p = D_800ebb94;
    p->f8 = 0;
    p->fc = 0;
    p->f3 = 0;
}

void func_8003c188(void) {
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    (*(s8 *)(D_800ebb94)) = 0x54;
    (*(s8 *)((s8 *)(D_800ebb94) + (1))) = 0;
    func_80038a20((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) | 0x14000000, 0, &D_800e9028, D_800ebb94 + 0x34);
}

void func_8003c1d8(void) {
    extern s32 func_800609e0(s32 *, s32, S8_3c1d8 *, s32);
    extern S_800ebb94_u25 *D_800ebb94;

    s32 sp10[3];
    S8_3c1d8 sp20;
    S_800ebb94_u25 *p = D_800ebb94;

    sp20 = D_800b8748;
    sp10[0] = p->f34;
    sp10[1] = p->f36 - 0x64;
    sp10[2] = p->f38;
    if (func_800609e0(sp10, p->f22, &sp20, 0x2002000A) != 0) {
        func_8003d144();
    }
}

void func_8003c260(void) {
    extern s32 func_80033604();
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    func_80038a20(((*(u8 *)((s8 *)(D_800ebb94) + (2))) << 0x10) | 0x09000800, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 1) << 0x10) | 0x09001000, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 2) << 0x10) | 0x09000C00, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    (*(s8 *)(D_800ebb94)) = 0x2A;
}

void func_8003c32c(void) {
    extern s32 func_80033604();
    extern s32 func_80038a20();
    extern s32 D_800ebb94;

    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 3) << 0x10) | 0x09000C00, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 4) << 0x10) | 0x09000A00, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    (*(s8 *)(D_800ebb94)) = 0;
}

void func_8003c3c0(void) {
    extern Unk3c3c0 *D_800ebb94;

    Sub3c3c0 *p;

    D_800ebb94->f0 = 0;
    D_800ebb94->f1 = 0;
    D_800ebb94->f36 = D_800ebb94->f16;
    D_800ebb94->f21 = 0x1E;
    p = D_800ebb94->f70;
    p += D_800ebb94->f21;
    D_800ebb94->f20 = p->f2;
    D_800ebb94->f18 &= ~2;
}

void func_8003c418(void) {
    extern s32 func_80033604(void);
    extern void func_80077adc(s32, VECTOR_u29 *);
    extern S_800ebb94_u29 *D_800ebb94;

    VECTOR_u29 v;
    u32 id;

    D_800ebb94->f2 = 35;
    D_800ebb94->fC = (D_800ebb94->fC * 60) / 100;
    D_800ebb94->fE = -(D_800ebb94->fE * 40) / 100;
    D_800ebb94->f10 = (func_80033604() & 3) * 3;
    id = (D_800ebb94->f12 << 16) | 1;
    v.vx = D_800ebb94->f34;
    v.vy = D_800ebb94->f36;
    v.vz = D_800ebb94->f38;
    func_80077adc(id, &v);
}

void func_8003c4e8(void) {
    extern s32 func_80033604(void);
    extern void func_80077adc(u32, s32 *);
    extern GlobalStruct_D_800ebb94 *D_800ebb94;

    s32 sp10[3];
    GlobalStruct_D_800ebb94 *p;
    u32 tmp;

    D_800ebb94->f_0x3 = 0x23;
    D_800ebb94->f_0xC *= -1;
    D_800ebb94->f_0x10 = (func_80033604() & 3) * 3;
    p = D_800ebb94;
    tmp = (p->f_0x12 << 16) | 1;
    sp10[0] = p->f_0x34;
    sp10[1] = p->f_0x36;
    sp10[2] = p->f_0x38;
    func_80077adc(tmp, sp10);
}

void func_8003c568(void) {
    extern u32 func_80033604(void);
    extern S_ebb94_u31 *D_800ebb94;

    D_800ebb94->fE = D_800ebb94->f2 = D_800ebb94->f9 = 0;
    D_800ebb94->f0 = 0x13;
    D_800ebb94->f1 = 0x1D;
    D_800ebb94->fC = 0xB4;
    D_800ebb94->f8 = 0xF6 - ((func_80033604() & 0xFF) % 11U);
    D_800ebb94->f42 = (func_80033604() & 7) + 0x26;
    D_800ebb94->f12 &= ~1;
}
