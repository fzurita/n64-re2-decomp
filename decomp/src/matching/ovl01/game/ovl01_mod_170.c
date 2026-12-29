/* Merged Pure-C TU: ovl01/game/ovl01_mod_170 (16 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28[3];
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
} Obj58e18;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
} Obj58e18_b;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x66 - 8];
    u16 f66;
    u8 pad68[0x1E8 - 0x68];
    u32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s16 f1F4;
    u8 pad1F6[0x214 - 0x1F6];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x26F - 0x224];
    u8 f26F;
} Obj5909c;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19A7A - 0x19A60];
    u16 f19A7A;
} GlobalC76B0_u2;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad1[0x19E];
    s32 f1A4;
    u8 pad2[0x70];
    s32 f218;
} Arg0;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x6A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj593d0;
typedef struct {
    s32 f00;
    u8 pad04;
    u8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1E9[0];
} _Unused;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    s32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj59868;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
    u8 f1EA;
} Obj59868_b;
typedef struct {
    u8 pad0[0x19C6A];
    u8 f19C6A;
} GlobalC76B0_u7;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} S59b04;
typedef struct S59c7cObj S59c7cObj;
typedef void (*Fn59c7c)(S59c7cObj *, s32, s32);
typedef struct {
    u8 pad0[8];
    u8 f08;
} S59c7cSub;
struct S59c7cObj {
    u32 f00;
    u8 pad0[0x224 - 4];
    s32 f224;
    s32 f228;
    u8 pad1[0x250 - 0x22C];
    S59c7cSub *f250;
};
typedef struct {
    u8 pad0[0x18298];
    Fn59c7c f18298[64];
    u8 pad1[0x19A5C - 0x18298 - 64 * 4];
    u32 f19a5c;
} S59c7cGlob;
typedef struct S59cecArg {
    s32 f0;
    u8 pad0[0x220];
    s32 f224;
    s32 f228;
    u8 pad1[0x24];
    u8 *f250;
} S59cecArg;
typedef struct {
    u8 pad0[0x18398];
    void (*f18398[64])(S59cecArg *, s32, s32);
    u8 pad1[0x19A5C - 0x18398 - 64 * 4];
    s32 f19a5c;
} S59cec;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19a3c;
} S59e00C76b0;
typedef struct {
    u8 pad0[0x1F0];
    u16 f1f0;
    s16 f1f2;
    u8 pad1[0x26F - 0x1F4];
    u8 f26f;
} S59e00E1130;
typedef struct {
    u8 pad0[0x1F0];
    u16 f1f0;
    u16 f1f2;
    u8 pad1[0xA];
    s16 f1fe;
} Unk59ed8;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[4];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f04;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f08;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
} CamEntry;
typedef struct {
    u8 pad0[0x24];
    CamEntry *f24;
} StageInfo;
typedef struct {
    u8 pad0[0x1827C];
    StageInfo *f1827C;
    u8 pad18280[0x17F6];
    u8 f19A76;
    u8 pad19A77[0x7B85];
    s16 f215FC;
} GlobalC76B0_u15;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
} Player59F1C;
typedef struct {
    u8 pad0[0x38];
    MATRIX f38;
} WeaponMat;
typedef struct {
    u8 pad0[2];
    s16 f02;
    s16 f04;
    u8 pad6[2];
} WpnOff;

extern s16 D_8010dca0[];
extern void (*D_8010dce8[])(void *, s32, s32);
extern void (*D_8010dd00[])(void *, s32, s32);
extern MATRIX D_800e9028;
extern u8 D_8010dd04[];
extern WpnOff D_8010dd18[];

extern void func_800334c8(Obj5909c *, s32, s32, s32);
extern void func_80082200(void *, s32, s32);
extern s32 func_800331b8(void);
extern s32 func_800341dc();
extern u8 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_80040aa8(VECTOR *, VECTOR *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);

void func_80058e18(Obj58e18 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_80033680(void *, s32, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_800551e0(void);
    extern void func_80077adc(u32, void *);
    extern void func_80077f30(s32, s32, void *);
    extern u32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    u32 flags;

    switch (((Obj58e18_b *)arg0)->f06) {
    case 0:
        ((Obj58e18_b *)arg0)->f06 = 1;
        arg0->f1E8 = (D_8010dca0[arg0->f1ED] << 24) + 0x700;
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(1, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 4;
        }
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            ((Obj58e18_b *)arg0)->f06 = 2;
        }
        break;
    case 2:
        ((Obj58e18_b *)arg0)->f06 = 3;
        arg0->f1E8 = 0x07000700;
    case 3:
        ((Obj58e18_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 4:
        ((Obj58e18_b *)arg0)->f06 = 5;
        arg0->f1E8 = 0x08000700;
    case 5:
        if (((Obj58e18_b *)arg0)->f1E9 == 1) {
            func_80077adc(0x02040001, arg0->f28);
            func_80052bd0(2, 0);
            func_80052c6c(3, 150, 0);
            func_80052d10(20, 150, 0, 3);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f08 == 15) {
            arg0->f1E0 = 5;
        }
        if (*arg0->f214 & 0x2000) {
            if (arg0->f08 != 15) {
                func_80033680(arg0, 1, 0);
            } else {
                func_80033680(arg0, 1, 1);
            }
        }
        arg0->f1E4 = 0;
        func_80032b5c(arg0, 0);
        break;
    case 6:
        ((Obj58e18_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        func_800551e0();
        arg0->f04 = 0x01000000;
        break;
    }
}

void func_80059094(void) {

}

void func_8005909c(Obj5909c *arg0) {
    extern void func_80032b5c(Obj5909c *, s32);
    extern void func_800551e0(void);
    extern void func_80077f30(s32, s32, Obj5909c *);
    extern void func_80089d54(Obj5909c *, s32, s32, s32);
    extern GlobalC76B0_u2 D_800c76b0;

    u8 sp10[2] = { 0, 3 };
    u8 sp18[8];
    u32 flg;

    func_80082200(sp18, 0, 8);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x700;
        *((u8 *)arg0 + 6) = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f26F |= 0x80;
    case 1:
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            *((u8 *)arg0 + 6) = 2;
            arg0->f1F4 = 45;
        }
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        if (--arg0->f1F4 == -1) {
            func_800551e0();
            arg0->f04 = 0x01000000;
        }
        func_80032b5c(arg0, 0);
        break;
    }

    flg = *arg0->f214;
    if (flg & 0x4000) {
        func_80077f30(0, (((flg & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 2;
    }
}

void func_8005925c(Arg0 *arg0) {
    extern S_800c76b0 D_800c76b0;

    D_800c76b0.f19A5C |= 0x40;
    D_8010dce8[arg0->f5](arg0, arg0->f1A4, arg0->f218);
}

void func_800592b8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_800551e0(void);
    extern f32 func_80077adc(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        }
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 0x12;
        (*(s32 *)(arg0)) &= ~4;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        func_800551e0();
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xED;
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) |= 2;
        return;
    }
}

void func_800593d0(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800551e0(void);
    extern void func_80077adc(s32, void *);
    extern u32 func_80089d54(void *, s32, s32, s32);

    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((*(u8 *)((u8 *)arg0 + 5) & 1) + 3) << 24) + 0x300;
        *(s32 *)((u8 *)arg0 + 0x1E0) = ((*(u8 *)((u8 *)arg0 + 5) & 1) * 400) - 200;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        func_80077adc((((*(u8 *)((u8 *)arg0 + 5) & 1) + 1) << 16) | 0x04000001, (u8 *)arg0 + 0x28);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
        *(s32 *)arg0 &= ~4;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) != 0) {
            func_80032b5c(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        func_800551e0();
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        *(u16 *)((u8 *)arg0 + 0x1F0) |= 2;
        return;
    }
}

#define OBJ_F06(o) (*(u8 *)((u8 *)(o) + 6))
#define OBJ_F1EA(o) (*(u8 *)((u8 *)(o) + 0x1EA))
void func_80059530(Obj *arg0) {
    extern void func_80032b5c(Obj *, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_800551e0(void);
    extern void func_80077adc(s32, s32 *);
    extern s32 func_80089d54(Obj *, s32, s32, s32);

    switch (OBJ_F06(arg0)) {
    case 0:
        arg0->f1E8 = 0x02000300;
        OBJ_F06(arg0) = 1;
        arg0->f1E0 = -800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f00 &= ~4;
        /* fallthrough */
    case 1:
        if (OBJ_F1EA(arg0) == 0) {
            OBJ_F06(arg0) = 2;
        }
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 150;
        if (arg0->f1AC & 1) {
            OBJ_F06(arg0) = 5;
        }
        break;
    case 2:
        arg0->f1E8 = 0x03000300;
        OBJ_F06(arg0) = 3;
        func_80077adc(0x022A0001, &arg0->f28);
        /* fallthrough */
    case 3:
        func_80032b5c(arg0, 0);
        OBJ_F06(arg0) += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 15;
        if (arg0->f1E0 > 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        func_800551e0();
        arg0->f04 = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= 0xED;
        break;
    case 5:
        arg0->f1E8 = 0x300;
        OBJ_F06(arg0) = 6;
        func_80077adc(0x02290001, &arg0->f28);
        func_80077adc(0x04020001, &arg0->f28);
        func_80052bd0(1, 0);
        func_80052c6c(5, 250, 0);
        /* fallthrough */
    case 6:
        OBJ_F06(arg0) += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        break;
    case 7:
        arg0->f1E8 = 0x04000300;
        OBJ_F06(arg0) = 8;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
        /* fallthrough */
    case 8:
        {
            s32 dmg;
            func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
            dmg = func_800331b8() * 5 + 1;
            arg0->f1F4 -= dmg;
            if (arg0->f1F4 < 0) {
                OBJ_F06(arg0) = 9;
            }
        }
        break;
    case 9:
        arg0->f1E8 = 0x01000300;
        OBJ_F06(arg0) = 10;
        arg0->f26F = 0;
        /* fallthrough */
    case 10:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            OBJ_F06(arg0) = 11;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            OBJ_F06(arg0) = 4;
        }
        break;
    }
}

void func_80059868(Obj59868 *arg0) {
    extern void func_80032b5c(void *, s32);
    extern void func_800551e0(void);
    extern void func_80077adc(u32, void *);
    extern u32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0_u7 D_800c76b0;

    switch (((Obj59868_b *)arg0)->f06) {
    case 0:
        arg0->f1E8 = 0x05000300;
        ((Obj59868_b *)arg0)->f06 = 1;
        arg0->f1E0 = 400;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077adc(0x04020001, arg0->f28);
        arg0->f00 &= ~4;
    case 1:
        if (((Obj59868_b *)arg0)->f1E9 == 5 && D_800c76b0.f19C6A == 3) {
            func_80077adc(0x04020001, arg0->f28);
        }
        func_80032b5c(arg0, 0);
        ((Obj59868_b *)arg0)->f06 += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        if (((Obj59868_b *)arg0)->f1EA != 0) {
            arg0->f1E0 -= 20;
        } else {
            arg0->f1E0 -= 50;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        ((Obj59868_b *)arg0)->f06 = 3;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
    case 3:
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = func_800331b8() * 3 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            ((Obj59868_b *)arg0)->f06 = 4;
        }
        break;
    case 4:
        arg0->f1E8 = 0x01000300;
        ((Obj59868_b *)arg0)->f06 = 5;
        arg0->f26F = 0;
    case 5:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            ((Obj59868_b *)arg0)->f06 = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            func_800551e0();
            arg0->f04 = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
}

void func_80059b04(void *arg0) {
    extern S59b04 D_800c76b0;

    D_800c76b0.f19a5c |= 0x40;
    D_8010dd00[*(u8 *)((s8 *)arg0 + 5)](arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218));
}

void func_80059b60(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033680();
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80052d10();
    extern s32 func_80077adc();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        func_80077adc(0x04030001, (unsigned char *)(arg0) + 0x28);
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        func_80052bd0(3, 0);
        func_80052c6c(8, 0xC8, 0);
        func_80052d10(0x5A, 0xC8, 0, 8);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x200));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        break;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
        func_80033680(arg0, 0, 1);
    }
}

void func_80059c7c(S59c7cObj *arg0) {
    extern S59c7cGlob D_800c76b0;

    D_800c76b0.f19a5c |= 0x40;
    arg0->f00 &= ~4;
    D_800c76b0.f18298[arg0->f250->f08 - 0x10](arg0, arg0->f224, arg0->f228);
}

void func_80059cec(S59cecArg *arg0) {
    extern S59cec D_800c76b0;

    D_800c76b0.f19a5c |= 0x40;
    arg0->f0 &= ~4;
    D_800c76b0.f18398[arg0->f250[8] - 0x10](arg0, arg0->f224, arg0->f228);
}

void func_80059d5c(void *arg0) {
    extern s32 D_800c76b0;

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x208)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        func_800341dc(temp_s0, D_800c76b0);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        
    case 1:
        (*(u16 *)((s8 *)(temp_s0) + (4))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (4))) + 8);
        (*(u16 *)((s8 *)(temp_s0) + (6))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (6))) + 8);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 func_80059e00(s32 arg0, s32 arg1) {
    extern S59e00C76b0 D_800c76b0;
    extern S59e00E1130 D_800e1130;

    S59e00E1130 *p = &D_800e1130;

    if (arg0 < 41) {
        arg0 += arg0 >> 1;
    }
    p->f1f2 -= arg0;
    if (arg1 == 1) {
        if (p->f1f2 < 0) {
            p->f1f2 = 0;
            p->f1f0 |= 0x1000;
            return 1;
        }
        return 0;
    } else if (arg1 == 0) {
        if (p->f1f2 < 0) {
            if (p->f1f2 >= -14 && !(p->f1f0 & 0x1000)) {
                p->f1f2 = 0;
                p->f1f0 |= 0x1000;
                return 1;
            }
            p->f26f |= 0x80;
            D_800c76b0.f19a3c |= 0x04000000;
            return 2;
        }
        return 0;
    }
}

void func_80059ed8(s32 arg0) {
    extern Unk59ed8 D_800e1130;

    D_800e1130.f1f2 += arg0;
    D_800e1130.f1f0 &= 0xEFFF;
    if ((s16)D_800e1130.f1f2 > D_800e1130.f1fe) {
        D_800e1130.f1f2 = D_800e1130.f1fe;
    }
}

void func_80059f1c(Player59F1C *arg0, WeaponMat *arg1) {
    extern GlobalC76B0_u15 D_800c76b0;

    SVECTOR base;
    MATRIX unused_m;
    SVECTOR sv;
    VECTOR v40;
    VECTOR v50;
    VECTOR v60;
    VECTOR unused_v;
    u8 type;
    s32 idx;
    CamEntry *cam;
    WpnOff *off;

    if (D_800c76b0.f19A76 >= 3) {
        return;
    }

    type = D_8010dd04[arg0->f1AA & 0xFFF];
    if (type == 0) {
        return;
    }

    cam = &D_800c76b0.f1827C->f24[D_800c76b0.f215FC];
    v50.vx = cam->f04.l - arg1->f38.t[0];
    v50.vy = cam->f08.l - arg1->f38.t[1];
    v50.vz = cam->f0C.l - arg1->f38.t[2];
    idx = type - 1;
    off = &D_8010dd18[idx];
    func_80040aa8(&v50, &v50);

    sv.vx = off->f02;
    sv.vy = off->f04;
    sv.vz = 0;
    func_80042824(&arg1->f38, &sv, &v60);
    func_80040aa8(&v60, &v60);

    if (v50.vx * v60.vx + v50.vy * v60.vy + v50.vz * v60.vz > 0x00FF069C) {
        {
            s32 dx = cam->f10 - cam->f04.l;
            s32 dz = cam->f18 - cam->f0C.l;
            v40.vx = dx;
            v40.vy = cam->f14 - cam->f08.l;
            v40.vz = dz;
        }
        func_80040aa8(&v40, &v40);

        sv.vx = cam->f04.w.l + (v40.vx >> 3) - (func_80033604() - 0x80);
        sv.vy = cam->f08.w.l + (v40.vy >> 3) - (func_80033604() - 0x80);
        sv.vz = cam->f0C.w.l + (v40.vz >> 3) - (func_80033604() - 0x80);
        func_80037780(0x070002C8, 0, &D_800e9028, &sv);

        if (idx != 0) {
            base.vx = cam->f04.w.l + (v40.vx >> 3);
            base.vy = cam->f08.w.l + (v40.vy >> 3);
            base.vz = cam->f0C.w.l + (v40.vz >> 3);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);
        }
    }
}
