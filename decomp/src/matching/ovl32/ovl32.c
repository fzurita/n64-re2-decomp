/* Merged Pure-C TU: ovl32/ovl32_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x8];
    u8 f08[0x50];
    u8 f58[0x2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x41];
    u8 f1E9;
    u8 pad1EA[0x2E];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4D];
    u8 f2BD;
    u8 f2BE;
    u8 pad2BF[0x3];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work;
typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_c76b0;
typedef struct {
    u8 pad[0x2B8];
    void *f2B8;
} S_e1130;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;
typedef struct Part_u2 Part_u2;
struct Part_u2 {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0x64];
    u32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    u8 pad124[8];
    Part_u2 *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
};
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x8C];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part_u2 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    s32 f28C;
    u8 pad290[0x14];
    void (*f2A4)(void *);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    s8 f2B7;
    s16 f2B8;
    u8 pad2BA[5];
    s8 f2BF;
    s8 f2C0;
    s8 f2C1;
    u8 pad2C2[2];
    s8 f2C4;
    s8 f2C5;
} Enemy;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x10];
} Ovl32Entry;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
} Unk19D44;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 f19A3C;
    u8 pad19A40[0x19D44 - 0x19A40];
    Unk19D44 *f19D44;
} GState;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f_19A3C;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CEF - 0x19C74];
    u8 f_19CEF;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 f207;
    u8 pad208[0x84];
    u32 f28C;
    u8 pad290[0x34];
    u8 f2C4;
} Work32;
typedef struct {
    u8 pad0[4];
    s32 f04_32;
} Work32Hdr;
typedef struct {
    u8 b[4][4];
} Table4x4;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} Sub120_u10;
typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f20;
    u8 pad24[0xFC];
    Sub120_u10 *f120;
    s16 f124;
    u8 pad126[0x52];
} Part32;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part32 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
} Work32_u10;
typedef struct {
    u8 pad0[0x19D44];
    Work32_u10 *f19D44;
    Work32_u10 *f19D48;
    Work32_u10 *f19D4C;
    Work32_u10 *f19D50;
} GameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
} SubObj;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0xE8];
    SubObj *f120;
    u8 pad124[0x54];
} Part_u14;
typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 pad07[0x5F];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part_u14 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    s8 f2B4;
    s8 f2B5;
} Work_u14;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x1F2];
    s16 f19C76;
    u8 pad19C78[0x2C];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u14 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState_u14;
typedef struct {
    u8 pad0[0x19A4E];
    u16 f19A4E;
    u8 pad19A50[0x2];
    u16 f19A52;
    u8 pad19A54[0x2];
    u16 f19A56;
} GState_u25;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x2];
    u16 f52;
    u8 pad54[0x2];
    u16 f56;
    u8 pad58[0x120];
} Part_u25;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part_u25 *f234;
} Work_u25;
typedef struct { s16 vx, vy, vz; } SVECTOR_u26;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 f4E; u8 pad50[2]; u16 f52; u8 pad54[2]; u16 f56; u8 pad58[0x120]; } Part_u26;
typedef struct { u8 pad0[0x66]; s16 f66; u8 pad68[0x1CC]; Part_u26 *f234; } Work_u26;
typedef struct { u8 pad0[0x19A4E]; u16 f19A4E; u8 pad19A50[2]; u16 f19A52; u8 pad19A54[2]; u16 f19A56; } GState_u26;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u27;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u27;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    Part_u27 *parts;
} Work_u27;
typedef struct {
    u8 pad00[0x19A4E];
    u16 f19A4E;
    u16 pad1;
    u16 f19A52;
    u16 pad2;
    u16 f19A56;
} GState_u27;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work_u28;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x107E];
    s16 f107E;
} SubWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1CC];
        SubWork *f1CB4;
    } s18000;
} GameState_u1;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f30;
    u8 pad34[0x10E];
    s16 f142;
    u8 pad144[2];
    s16 f146;
    u8 pad148[2];
    s16 f14A;
    u8 pad14C[0x122];
    u8 f26E;
    u8 pad26F[0x29];
    s32 f298;
    u8 pad29C[0x21];
    s8 f2BD;
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    u16 f2C2;
} Work_u1;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
} GameState_u2;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[8];
    s16 f200;
    u8 pad202[2];
    s16 f204;
    u8 pad206[0x56];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u2;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0_u2;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState_u2;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} Sub120_u2;
typedef struct {
    u8 pad00[0x120];
    Sub120_u2 *f120;
} Arg1;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    u8 pad2B6;
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work_u12;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A84];
        u8 f1A84;
        u8 f1A85;
        u8 pad1A86[0x1EC];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u15;
typedef struct {
    u8 pad0[0x120];
    Sub120_u15 *f120;
} Work2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[1];
    s8 f3;
    s16 f4;
    s16 f6;
    s8 f8;
} Sub2B4;
typedef struct {
    u8 pad0[0x2B4];
    Sub2B4 f2B4;
} Work_u15;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} SubObj_u2;
typedef struct {
    u8 pad0[0x120];
    SubObj_u2 *f120;
} Arg1Work;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    u8 f2B7;
    u16 f2B8;
    s16 f2BA;
} EnemyWork;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u17;
typedef struct {
    u8 pad0[0x120];
    Sub120_u17 *f120;
} Work2_u17;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
} Work_u17;
typedef struct {
    u8 pad[0x19D44];
    s32 *unk19D44;
    s32 *unk19D48;
    s32 *unk19D4C;
    s32 *unk19D50;
} S_800c76b0;
typedef struct {
    u8 pad[0x19D38];
    void *f19D38[16];
} S_800c76b0_u19;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u20;
typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[3];
} Item32;
typedef struct {
    u8 pad0[0x178];
} Part32_u2;
typedef struct {
    u8 pad0[0x234];
    Part32_u2 *parts;
} Work32_u2;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u23;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part_u2_2;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    Part_u2_2 *f234;
    u8 pad238[0x8A];
    u16 f2C2;
} Work_u23;

extern void (*ovl32_D_80166f10[])(Work *, s32, s32);
extern s32 ovl32_D_80166f8c;
extern s32 ovl32_D_80166f90;
extern s32 ovl32_D_80166fa4;
extern s32 ovl32_D_80166fb8[][2];
extern const Table4x4 ovl32_D_80166e20;
extern s16 ovl32_D_80167500;
extern s32 D_800e1134;
extern s32 D_800e9028;
extern u8 ovl32_D_80166ff8[];
extern SVECTOR_u2 ovl32_D_8016700c[];
extern s32 ovl32_D_8016702c;
extern s32 ovl32_D_80167030;
extern s32 ovl32_D_8016731c;
extern s32 ovl32_D_80167388;
extern void (*ovl32_D_80167400[])(void *, void *);
extern s32 D_800e1158;
extern s16 ovl32_D_80167418[];
extern s32 D_800eb290;

extern void func_80033648(Work *);
extern void func_800349d0(Work *, s32, s16 *);
extern void func_8004d3a0(void *, Work *);
extern void func_8004da40(Work *, void *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80066288(Enemy *, Part_u2 *, Part_u2 *);
extern void func_800331fc(void *, s32, s32, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80052d10();
extern void func_80032ef4(void *, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036734();
extern s32 func_800424ec();
extern s32 func_800666ec();
extern s32 func_80033024();
extern void func_800341f4(Part32_u2 *, s16, s16, s32);
void ovl32_8016464c(void *arg0, s32 arg1, s32 arg2);
void ovl32_80164750(u8 *arg0, s32 arg1, s32 arg2);
void ovl32_8016534c(void *arg0);
void ovl32_80165390(void *arg0);
s32 ovl32_80165568(s32 arg0, s32 arg1);
void ovl32_801655b4(void *arg0);
void ovl32_80165670(void *arg0, void *arg1);
void ovl32_8016676c(s32 arg0);
void ovl32_801667c0(s32 arg0, s32 arg1);
void ovl32_8016680c(void *arg0);
void ovl32_8016698c(u8 arg0, s32 arg1, s32 arg2);
void ovl32_801669b4(Work32_u2 *arg0, u8 arg1);
void ovl32_80166c40(Work_u23 *arg0);

void ovl32_80161cf0(Work *arg0) {
    extern void func_80040e58(void *, void *);

    extern u32 func_80033604(void);
    extern S_c76b0 D_800c76b0;
    extern S_e1130 D_800e1130;

    s32 pad[2];
    s16 sp18;
    Part *p;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f2C2 & 1) {
        if (--arg0->f2BD == 0xFF) {
            if (arg0->f2BE != 0) {
                arg0->f2BE--;
            }
            arg0->f2BD = 0xF;
            if (arg0->f2BE == 0) {
                arg0->f2C2 &= 0xFFFE;
            }
        }
    }

    ovl32_D_80166f10[arg0->f04](arg0, arg0->f1A4, arg0->f218);

    if (arg0->f2C5 != 0) {
        arg0->f2C5--;
    }

    if (!(arg0->f2C2 & 8)) {
        if (!(arg0->f1E9 & 0xF)) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(0, a, b);
        }
        if ((arg0->f1E9 & 0xF) == 7) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(1, a, b);
        }
    }

    ovl32_801669b4(arg0, 0);
    ovl32_801669b4(arg0, 1);
    ovl32_8016680c(arg0);
    ovl32_80166c40(arg0);
    func_80033648(arg0);
    ovl32_80165670(arg0, &arg0->f234[2]);

    sp18 = 0;
    arg0->f250 = &D_800e1130;
    func_800349d0(arg0, arg0->f66, &sp18);
    sp18 &= 0xFFF;
    if (sp18 > 0x800) {
        sp18 -= 0xFFF;
    }

    p = &arg0->f234[1];
    p->f5A += sp18;
    func_80040e58(p->f58, p->f08);
    p->f5A -= sp18;

    func_8004da40(arg0, &arg0->f28);
    arg0->f0D = 0xFF;
    func_8004d3a0(D_800e1130.f2B8, arg0);
}

void ovl32_80161fc0(void *arg0) {
    ovl32_801655b4(arg0);
}

void ovl32_80161fdc(Enemy *arg0, s32 arg1, s32 arg2) {
    extern Ovl32Entry ovl32_D_80166f54[2];

    extern void func_80089d54(Enemy *, s32, s32, s32);
    extern GState D_800c76b0;

    s32 pad[10];
    Part_u2 *p;
    Part_u2 *p2;

    arg0->f04 = 0x01000000;
    arg0->f1F2 = 0x258;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = 0x190;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25C = 1;
    arg0->f25D = 1;
    arg0->f66 = 0;
    p = &arg0->f234[1];
    p->f134 = 8;
    p->f136 = 8;
    p->f138 = 0xD4;
    p->f13A = 0xD4;
    p->f130 = 0;
    p->f132 = 0;
    arg0->f28C = 0x7530;
    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2B8 = 0;
    arg0->f2B7 = 0;
    arg0->f2BF = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    ovl32_D_80166f54[0].f00 = 0;
    ovl32_D_80166f54[0].f01 = 0;
    ovl32_D_80166f54[0].f02 = 0;
    ovl32_D_80166f54[0].f03 = 0;
    ovl32_D_80166f54[0].f04 = 0;
    ovl32_D_80166f54[0].f06 = 0;
    ovl32_D_80166f54[0].f08 = 0;
    ovl32_D_80166f54[0].f0A = 0;
    ovl32_D_80166f54[1].f00 = 0;
    ovl32_D_80166f54[1].f01 = 0;
    ovl32_D_80166f54[1].f02 = 0;
    ovl32_D_80166f54[1].f03 = 0;
    ovl32_D_80166f54[1].f04 = 0;
    ovl32_D_80166f54[1].f06 = 0;
    ovl32_D_80166f54[1].f08 = 0;
    ovl32_D_80166f54[1].f0A = 0;
    arg0->f130 = -0x7D0;
    arg0->f134 = -0x5DC;
    arg0->f284 = 2;
    arg0->f132 = 0;
    arg0->f136 = 0x1770;
    arg0->f138 = 0x1770;
    arg0->f12C = 0x1770;
    arg0->f154 = -0x5DC;
    arg0->f13A = 0x5DC;
    arg0->f12E = 0x1770;
    arg0->f152 = 0;
    arg0->f150 = 0x898;
    arg0->f156 = 0x514;
    arg0->f158 = 0x514;
    arg0->f14C = 0x514;
    arg0->f14E = 0x514;
    arg0->f00 |= 8;
    arg0->f15A = 0x5DC;
    arg0->f00 |= 2;
    arg0->f28A = 0x1644;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f18298[arg0->f08 - 0x10] = &ovl32_8016534c;
    D_800c76b0.f18398[arg0->f08 - 0x10] = &ovl32_80165390;
    arg0->f00 |= 4;
    func_800339dc(arg0->f208, 0, 0x0FA00FA0, 0, (u8 *)arg0->f234 + 0x4C);
    arg0->f234->f00 |= 0x4000;
    if (D_800c76b0.f19D44->f2C == 0) {
        D_800c76b0.f18284 = ovl32_80165568(arg0, D_800c76b0.f18284);
    }
    arg0->f2A4 = &ovl32_80161fc0;
    p = &arg0->f234[0];
    p->fCC = 0x808080FF;
    p = &arg0->f234[1];
    p->fCC = 0x808080FF;

    p = &arg0->f234[2];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x708;
    p->f20 = 0x1194;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[3];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x320;
    p->f20 = 0x1F4;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[4];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[2];
    p->f00 = 1;
    p->f1C = 0x6A2;
    p->f20 = -0x576;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[5];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x598;
    p->f20 = -0xA83;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = 0x3FF;

    p = &arg0->f234[6];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x596;
    p->f20 = -0x8EC;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = -0x81E;

    p = &arg0->f234[2];
    p->f120->f0C = 0;
    p->f120->f10 = 0;
    func_80066288(arg0, p, p2);
    ((u8 *)arg0)[5] = 2;
}

void ovl32_801623b0(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&ovl32_D_80166f8c)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void ovl32_801623e8(void *arg0, s32 arg1, s32 arg2) {
    if (((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 6) == 4) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
        return;
    }
    ((s32 (*)(void *)) (&ovl32_D_80166f90)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&ovl32_D_80166fa4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl32_80162484(void *arg0) {
    extern s16 func_80032e74();
    extern void func_80059e00();

    extern GlobalC76B0 D_800c76b0;

    u32 dist;
    s16 hit;

    dist = *(u32 *)((u8 *)arg0 + 0x28C);
    hit = func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x80);
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0x2328 && dist < 0x1770U && hit == 0 &&
        D_800c76b0.f_19CEF == 0 && D_800c76b0.f_19C72 <= 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x2C2) & 4)) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        func_80059e00(0x1F4, 0);
        D_800c76b0.f_19CEF |= 0x80;
        *(s8 *)((u8 *)arg0 + 0x2B4) = 4;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        D_800c76b0.f_19A3C |= 0x100;
    }
}

void ovl32_8016255c(Work32 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x1F00;
        arg0->f06 = 1;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x78;
        arg0->f207 = 0;
        if (arg0->f28 < 0x1F40 || arg0->f28C >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                return;
            }
            arg0->f207 = 1;
            arg0->f1F4 = 0xA;
        }
        arg0->f206 = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
        if (arg0->f28C < 0x1B58U) {
            arg0->f206 = 0;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0 && (func_80033604() & 3)) {
            func_80077d18(9, arg0);
        }
        if (!(arg0->f1F4 & 0xF)) {
            if (!(arg0->f207 & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (arg0->f28C < 0x1B58U) {
                        arg0->f206 = 0;
                    }
                    ovl32_801667c0(
                        buf[(func_80033604() & 0xFF) % (u32)cnt],
                        ovl32_D_80166fb8[arg0->f206][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                    );
                }
            }
        }
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            arg0->f207 |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && ((arg0->f2C4 >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                if ((func_80033604() & 3) && arg0->f28 < 0x2710) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28C >= 0x2711U) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28 >= 0x2329 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                }
                if (arg0->f28 < 0x1B58 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
            }
        }
        break;
    }
}

void ovl32_801628c8(void) {

}

void ovl32_801628d0(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_800334c8();
    extern u32 func_80033604(void);
    extern void func_80077d18();
    extern s32 func_80089d54();

    Table4x4 sp10 = ovl32_D_80166e20;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x05001F00;
        *(u8 *)(arg0 + 6) = 1;
        ovl32_8016676c(0xB01);
        func_80077d18(0xA, arg0);
        {
            u32 r = func_80033604();
            *(s8 *)(arg0 + 0x207) = ((s32)(r & 0xFF) >> (func_80033604() & 3)) & 3;
        }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 7) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xA) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x37) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x70B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3D) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x70B01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x5A) {
            func_80077d18(0xB, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        *(s16 *)(arg0 + 0x1E0) += *(s16 *)(arg0 + 0x1E0) >> 1;
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(s32 *)(arg0 + 0x28) < 0x2EE0) {
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 3;
        func_80077d18(0xA, arg0);
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(u8 *)(arg0 + 0x1E9) == 0x55) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x19) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x90B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x90B01);
        }
        break;
    }
}

void ovl32_80162ca4(void) {

}

void ovl32_80162cac(Work32_u10 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work32_u10 *, s32);
    extern void func_800334c8(Work32_u10 *, s32, s32, s32);
    extern void func_80077d18(s32, Work32_u10 *);
    extern s32 func_80089d54(Work32_u10 *, s32, s32, s32);
    extern GameState D_800c76b0;

    GameState *pG = &D_800c76b0;
    Part32 *p;
    Work32_u10 *w;
    s32 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        p = &arg0->f234[2];
        arg0->f25C &= ~2;
        p->f120->f0C = 0;
        p->f120->f10 = 0;
        p->f120->f14 = 0;
        p->f120->f18 = 0;
        if (arg0->f270 & 1) {
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            arg0->f28 = -9000;
            arg0->f30 = -23400;
            arg0->f1F4 = 0;
            arg0->f00 &= ~2;
            ovl32_D_80167500 = p->f20.h.lo;
            arg0->f2B4 = 3;
            arg0->f2B5 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 1:
        arg0->f1F4++;
        if (arg0->f1F4 == 10) {
            w = pG->f19D44;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 30) {
            w = pG->f19D4C;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D50;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
            func_80077d18(9, arg0);
        }
        if (arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 2;
            w = pG->f19D44; w->f04.b.b2 = 6;
            w = pG->f19D48; w->f04.b.b2 = 6;
            w = pG->f19D4C; w->f04.b.b2 = 6;
            w = pG->f19D50; w->f04.b.b2 = 6;
            func_80077d18(11, arg0);
            func_80077d18(10, arg0);
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        d = (u32)(d * 0x113F) >> 11;
        p[2].f120->f10 = d;
        break;
    case 3:
        arg0->f1F4 = 0;
        arg0->f04.b.b2 = 4;
        arg0->f1E8 = 0x03001F00;
        func_80077d18(9, arg0);
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 30) {
            w = pG->f19D44; w->f04.b.b2 = 8;
            w = pG->f19D48; w->f04.b.b2 = 8;
            w = pG->f19D4C; w->f04.b.b2 = 8;
            w = pG->f19D50; w->f04.b.b2 = 8;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 5;
            arg0->f1F4 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 45) {
            w = pG->f19D4C; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 56) {
            w = pG->f19D50; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 6;
            arg0->f1F4 = 0;
            arg0->f1E8 = 0x04001F00;
            w = pG->f19D44; w->f04.b.b2 = 7;
            w = pG->f19D48; w->f04.b.b2 = 7;
            w = pG->f19D4C; w->f04.b.b2 = 7;
            w = pG->f19D50; w->f04.b.b2 = 7;
            func_80077d18(11, arg0);
        }
        break;
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].f120->f10 = d;
        break;
    case 7:
        arg0->f234[2].f120->f10 = 0;
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 8;
        w = pG->f19D44; w->f04.b.b2 = 9;
        w = pG->f19D48; w->f04.b.b2 = 9;
        w = pG->f19D4C; w->f04.b.b2 = 9;
        w = pG->f19D50; w->f04.b.b2 = 9;
        func_80077d18(10, arg0);
    case 8:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 9:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 10;
        arg0->f1F4 = 0;
        func_80077d18(9, arg0);
    case 10:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 35) {
            w = pG->f19D4C; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 50) {
            w = pG->f19D50; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 11;
        }
        break;
    case 11:
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 12;
        w = pG->f19D44; w->f04.w = 0x010A0400;
        w = pG->f19D4C; w->f04.w = 0x010A0400;
        func_80077d18(10, arg0);
    case 12:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 13:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 14;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        arg0->f1F4 = 60;
        func_80077d18(9, arg0);
        ovl32_8016676c(0x601);
    case 14:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            arg0->f25C = 0;
            func_80077d18(10, arg0);
            func_80077d18(9, arg0);
        }
        break;
    }
}

void ovl32_80163430(void) {

}

void ovl32_80163438(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u8 arr[4];
    s32 i;
    u8 cnt;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        func_80077d18(0xB, arg0);
        *(u16 *)(arg0 + 0x1F6) = 0;
        *(s8 *)(arg0 + 0x207) = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
    case 1:
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x1F4) += 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0x32) {
                *(s8 *)(arg0 + 0x206) |= 1;
                func_80077d18(0xB, arg0);
            }
        }
        if (*(s8 *)(arg0 + 0x206) == 1) {
            *(s16 *)(arg0 + 0x1F4) -= 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0) {
                *(s8 *)(arg0 + 0x206) = 2;
                func_80077d18(0xA, arg0);
            }
        }
        *(u16 *)(arg0 + 0x1E0) = *(u16 *)(arg0 + 0x1F4);
        if (*(s32 *)(arg0 + 0x28) > 0xFA0) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x1F4);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (!(*(u16 *)(arg0 + 0x1F6) & 0x1F)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = *(u8 *)(arg0 + 0x2C4);
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (*(u32 *)(arg0 + 0x28C) < 0x1B58U) {
                    *(s8 *)(arg0 + 0x207) = 0;
                }
                ovl32_801667c0(
                    arr[(u32)(func_80033604() & 0xFF) % cnt],
                    ovl32_D_80166fb8[*(s8 *)(arg0 + 0x207)][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                );
            }
        }
        *(u16 *)(arg0 + 0x1F6) += 1;
        break;
    }
}

void ovl32_80163698(void) {

}

void ovl32_801636a0(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void func_8003331c(Work_u14 *, s32, s32, s32);

    extern u32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);
    extern void func_80077d18(s32, Work_u14 *);
    extern s32 func_80089d54(Work_u14 *, s32, s32, s32);
    extern GState_u14 D_800c76b0;
    extern s32 D_800e1130;

    SVECTOR sp10;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        D_800c76b0.f19CD0 = arg0;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1134 = 0x06000000;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f26F |= 0x80;
        arg0->f00 |= 0x1000;
        D_800c76b0.f19A80 |= 0x1002;
        D_800c76b0.f19C76 = arg0->f66 + 0x800;
        func_80077d18(6, arg0);
    case 1:
        if (arg0->f1E8.b.b1 == 0xA) {
            func_80077d18(7, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f1E8.b.b1 < 0x1E) {
            Part_u14 *p = arg0->f234;
            u32 r;
            sp10.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vy = 0x100 - (func_80033604() & 0xFF) * 2;
            sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            r = func_80033604();
            func_80037780(((r & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x17D0), arg0->f66, &p[4].f38, &sp10);
        }
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8.w = 0x02000700;
        arg0->f06 = 3;
        func_80077d18(0xA, arg0);
        arg0->f1F6 = 0x96;
    case 3:
        {
            Part_u14 *p;
            func_80089d54(arg0, arg1, arg2, 0x200);
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
            }
            p = &arg0->f234[2];
            if (arg0->f1F6 == 0 && p->f120->f0C < 0x1770) {
                arg0->f2B4 = 0;
                arg0->f2B5 = 0;
            }
        }
        break;
    }
}

void ovl32_80163924(void) {

}

void ovl32_8016392c(void) {

}

void ovl32_80163934(void) {

}

void ovl32_8016393c(void) {

}

void ovl32_80163944(void) {

}

void ovl32_8016394c(void) {

}

void ovl32_80163954(void) {

}

void ovl32_8016395c(void) {

}

void ovl32_80163964(void) {

}

void ovl32_8016396c(void) {

}

void ovl32_80163974(Work_u25 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);
    extern GState_u25 D_800c76b0;

    SVECTOR sp10;
    Part_u25 *p;
    void *m;

    p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    m = &p->f38;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    func_80037780(((func_80033604() & 0xFF) * 4) | 0x040F1000, arg0->f66, m, &sp10);
    sp10.vx += 0x320;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    sp10.vx -= 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x32C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x7F4;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
}

void ovl32_80163bbc(Work_u26 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s16, void *, SVECTOR_u26 *);
    extern GState_u26 D_800c76b0;

    SVECTOR_u26 sp10;
    Part_u26 *p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx += 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2710) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx -= 0x320;
    sp10.vz -= 0x264;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz += 0x4C8;
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz - 0x364) + ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz + 0x100) - ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
}

void ovl32_80163ddc(Work_u27 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR_u27 *);
    extern GState_u27 D_800c76b0;

    SVECTOR_u27 sv;
    Part_u27 *p;

    p = &arg0->parts[2];
    sv.vx = D_800c76b0.f19A4E - p->f4E;
    sv.vy = D_800c76b0.f19A52 - p->f52;
    sv.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780(0x05042710, arg0->rot_y, p->f38, &sv);
    func_80037780(((func_80033604() & 0xFF) << 2) | 0x040F1000, arg0->rot_y, p->f38, &sv);
}

void ovl32_80163e98(Work_u28 *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780(u32, s16, void *, SVECTOR *);

    SVECTOR sp10;
    u8 *p1;
    u8 *p2;

    p1 = arg0->f234;
    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x934 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
    p1 += 0x38;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xEAC - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x510 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    sp10.vx = 0xD71 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xB28 - (func_80033604() & 0xFF) * 2;
    sp10.vz = -0x450 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x6CD - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    p2 = arg0->f234;
    sp10.vx = 0x6B8 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    p2 += 0x1B0;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1A28) | 0x06000000, arg0->f66, p2, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x040F0000, arg0->f66, p2, &sp10);
}

void ovl32_80164180(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern GameState_u1 D_800c76b0;
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR *);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

    extern void func_80077d18(s32, Work_u1 *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (arg0->f04.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = D_800c76b0.s18000.f1AE6;
        func_80040e58(&sv1, &mat);
        sv1.vx = 0x1000;
        sv1.vy = 0;
        func_8004276c(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -0x40 && arg0->f04.b.b1 != 0x10 && (arg0->f04.b.b1 < 9 || arg0->f04.b.b1 > 0xC)) {
            u32 r;
            s32 px = D_800c76b0.s18000.f1AA8.w - 0xC6F;
            sv2.vz = (sv1.vz * (arg0->f28.w - px)) / sv1.vx;
            sv2.vx = arg0->f28.h.lo + 0xC6F;
            sv2.vy = -0x578;
                if ((u8)(arg0->f26E % 3) == 0) {
                    sv1.vy = -0x2BC;
                }
                if ((u8)(arg0->f26E % 3) == 2) {
                    sv1.vy = -0x7D0;
                }
                sv2.vz += D_800c76b0.s18000.f1AB0.h.lo;
                if (sv2.vz >= -0x5013) {
                    sv2.vz = -0x5014;
                }
                if (sv2.vz < -0x6590) {
                    sv2.vz = -0x6590;
                }
                if (arg0->f04.b.b1 == 1) {
                    sv2.vz = D_800c76b0.s18000.f1CB4->f107E;
                }
                func_80037780(((func_80033604() & 1) << 0x10) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), 0, &D_800e9028, &sv2);
                sv2.vx += 0x1F4;
                sv2.vz -= (func_80033604() & 0xFF) - 0x80;
                func_80037780(((func_80033604() & 1) << 0x10) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), 0, &D_800e9028, &sv2);
                if (sv2.vz < -0x57E4) {
                    if (sv2.vz >= -0x5DBF) {
                        hit = 1;
                    }
                }
        }
        ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
        if (hit == 1) {
            sv2.vx = arg0->f142 + 0x1F4;
            sv2.vy = arg0->f146;
            sv2.vz = arg0->f14A;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1FA0, (s16)ang, &D_800e9028, &sv2);
            sv1.vx += 0x1F4;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)ang, &D_800e9028, &sv2);
            if (arg0->f04.b.b1 != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 0x11) {
            ovl32_80163ddc(arg0);
        }
        if (arg0->f04.b.b1 == 0xA) {
            ovl32_80163974(arg0);
        }
        if (arg0->f04.b.b1 == 0xB) {
            ovl32_80163bbc(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            ovl32_80163e98(arg0);
        }
        if (ovl32_D_80166ff8[arg0->f04.b.b1 - 1] >= 0xB) {
            arg0->f2C1 = 7;
        }
        if (arg0->f2C2 & 2) {
            arg0->f04.w = arg0->f298;
            if (arg0->f04.b.b0 == 1) {
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
        } else {
            arg0->f2BE += ovl32_D_80166ff8[arg0->f04.b.b1 - 1];
            if (!(arg0->f2C2 & 1)) {
                arg0->f2C2 |= 1;
                arg0->f2BD = 0xF;
            }
            if (arg0->f2BE < 0xF) {
                arg0->f04.w = arg0->f298;
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
            arg0->f2BE = 0;
            arg0->f2BD = 0;
            arg0->f2C2 &= ~1;
        }
    }
    ovl32_8016464c(arg0, arg1, arg2);
}

void ovl32_8016464c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80089d54();

    extern f32 func_80077d18();

    (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) | 2);
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        func_80077d18(0xC, arg0);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            func_80077d18(9, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 0xFFFD);
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl32_80164734(u8 *arg0, s32 arg1, s32 arg2) {
    ovl32_80164750(arg0, arg1, arg2);
}

void ovl32_80164750(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_8004276c();

    extern s32 func_80037780();
    extern void func_80040e58(void *, void *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern s32 func_80077d18();
    extern u32 func_800844e4(u32);
    extern s32 func_80089d54();
    extern GameState_u2 D_800c76b0;

    SVECTOR_u2 sp10;
    SVECTOR_u2 sp18;
    MATRIX sp20;
    u8 sp40[8];
    u8 *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 flag;
        sp18.vx = 0;
        sp18.vz = 0;
        sp18.vy = D_800c76b0.s18000.f1AE6;
        func_80040e58(&sp18, &sp20);
        sp18.vx = 0x1000;
        sp18.vy = 0;
        func_8004276c(&sp20, &sp18, &sp18);
        flag = 0;
        if (sp18.vx < -0x40) {
            u8 c = *(u8 *)(arg0 + 5);
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = D_800c76b0.s18000.f1AA8 - 0xC6F;
                s32 dz = (s32)(sp18.vz * (*(s32 *)(arg0 + 0x28) - px)) / sp18.vx;
                sp10.vz = dz;
                sp10.vx = *(u16 *)(arg0 + 0x2A) + 0xC6F;
                sp10.vy = -0x578;
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
                    sp18.vy = -0x2BC;
                }
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 2) {
                    sp18.vy = -0x7D0;
                }
                sp10.vz += (u16)D_800c76b0.s18000.f1AB0;
                if (sp10.vz >= -0x5013) {
                    sp10.vz = -0x5014;
                }
                if (sp10.vz < -0x6590) {
                    sp10.vz = -0x6590;
                }
                if (*(u8 *)(arg0 + 5) == 1) {
                    sp10.vz = *(u16 *)(D_800c76b0.s18000.f1CB4 + 0x107E);
                }
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), 0, &D_800e9028, &sp10);
                sp10.vx += 0x1F4;
                sp10.vz = (u16)sp10.vz - ((func_80033604() & 0xFF) - 0x80U);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), 0, &D_800e9028, &sp10);
                if (sp10.vz < -0x57E4) {
                    if (sp10.vz >= -0x5DBF) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0);
        if (flag == 1) {
            sp10.vx = *(u16 *)(arg0 + 0x142) + 0x1F4;
            sp10.vy = *(u16 *)(arg0 + 0x146);
            sp10.vz = *(u16 *)(arg0 + 0x14A);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1FA0, (s16)tmp, &D_800e9028, &sp10);
            sp18.vx += 0x1F4;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)tmp, &D_800e9028, &sp10);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 9 || *(u8 *)(arg0 + 5) == 0x11) {
            ovl32_80163ddc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xA) {
            ovl32_80163974(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            ovl32_80163bbc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl32_80163e98(arg0);
        }
        *(u8 *)(arg0 + 0x2C1) = 0xF0;
        if (*(u16 *)(arg0 + 0x2C2) & 2) {
            *(s16 *)(arg0 + 0x1F2) = 0;
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            *(u16 *)(arg0 + 0x2C2) |= 4;
            if (*(u8 *)(arg0 + 4) == 1) {
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
            ovl32_8016464c(arg0, arg1, arg2);
            return;
        }
        *(s16 *)(arg0 + 0x1F2) = -1;
        *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x270) |= 2;
        func_80077d18(0xA, arg0);
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        cnt = 7;
        do {
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, 0);
            p += 0x178;
        } while (--cnt != 0);
        *(s8 *)(arg0 + 0x2B4) = 5;
        *(s8 *)(arg0 + 0x2B5) = 0;
        *(u8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x25C) |= 2;
        func_80077d18(0xD, arg0);
        func_80052c6c(0xFA, 0xB4, 0);
        func_80052d10(0x96, 0xB4, 0, 0xFA);
        func_80052d10(0xA, 0xB4, 0xDC, 0x14);
        func_80052d10(0xA, 0xDC, 0xB4, 0x1E);
        func_80052d10(0xA, 0xB4, 0xDC, 0x28);
        func_80052d10(0xA, 0xDC, 0xB4, 0x32);
        func_80052d10(0xA, 0xB4, 0xDC, 0x41);
        func_80052d10(0xA, 0xDC, 0xB4, 0x4B);
        func_80052d10(0xA, 0xB4, 0xDC, 0xE6);
        func_80052d10(0xA, 0xDC, 0xB4, 0xF0);
    }
    case 1: {
        s32 idx;
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x07001F00;
            *(u16 *)(arg0 + 0x1F4) = 0xFA;
        }
        idx = *(s8 *)(arg0 + 0x207) >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            sp10.vx = ovl32_D_8016700c[idx].vx;
            sp10.vy = ovl32_D_8016700c[idx].vy;
            sp10.vz = ovl32_D_8016700c[idx].vz;
            sp18.vx = ovl32_D_8016700c[next].vx - ovl32_D_8016700c[idx].vx;
            sp18.vy = ovl32_D_8016700c[next].vy - ovl32_D_8016700c[idx].vy;
            sp18.vz = ovl32_D_8016700c[next].vz - ovl32_D_8016700c[idx].vz;
            d0 = sp18.vx / 16;
            sp18.vx = (*(u8 *)(arg0 + 0x207) & 0xF) * d0;
            d1 = sp18.vy / 16;
            sp18.vy = (*(u8 *)(arg0 + 0x207) & 0xF) * d1;
            d2 = sp18.vz / 16;
            sp18.vz = (*(u8 *)(arg0 + 0x207) & 0xF) * d2;
            sp10.vx += sp18.vx;
            sp10.vy += sp18.vy;
            sp10.vz += sp18.vz;
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x328, &sp10);
            *(u8 *)(arg0 + 0x207) += 1;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3C) {
            *(u8 *)(arg0 + 0x207) = 0;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    }
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
            if (!(func_80033604() & 3)) {
                *(s32 *)(arg0 + 0x1E8) = 0x08001F00;
            }
        }
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            u8 *base;
            *(u8 *)(arg0 + 6) = 3;
            *(u16 *)(arg0 + 0x2C2) |= 8;
            ovl32_8016698c(0, 0, 0);
            ovl32_8016698c(1, 0, 0);
            base = *(u8 **)(arg0 + 0x234);
            *(u32 *)(base + 0x2F0) |= 0x400;
            p = base + 0x2F0;
            *(s16 *)(p + 0x124) = 0x1000;
            *(s16 *)(p + 0x126) = 0x1000;
            *(s16 *)(p + 0x128) = 0x1000;
            *(s32 *)(arg0 + 0x1E8) = 0x0A001F00;
            func_80052c6c(5, 0xC8, 0);
            func_80052d10(0xC8, 0xC8, 0, 5);
            func_80052bd0(3, 0);
            func_80052bd0(3, 5);
            func_80052bd0(2, 0xF);
            func_80052bd0(3, 0x3C);
            func_80052bd0(3, 0x41);
            func_80052bd0(2, 0x4B);
            func_80052bd0(3, 0x5A);
            func_80052bd0(3, 0x5F);
            func_80052bd0(2, 0x69);
            func_80052bd0(2, 0x6E);
            func_80052bd0(2, 0x73);
            func_80052bd0(1, 0x78);
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    case 3:
        if (!(*(u16 *)(arg0 + 0x1F4) & 1)) {
            *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        }
    case 4: {
        s16 val;
        s32 y;
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(u16 *)(arg0 + 0x1F4) & 1) {
            p = *(u8 **)(arg0 + 0x234);
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
        }
        p = *(u8 **)(arg0 + 0x234) + 0x2F0;
        val = *(s16 *)(*(u8 **)(p + 0x120) + 0x14);
        tmp = 0x10;
        if (val >= 0xC01) {
            tmp = 4;
        } else if (val >= 0x801) {
            tmp = 8;
        } else if (val >= 0x401) {
            tmp = 0xC;
        }
        *(s16 *)(*(u8 **)(p + 0x120) + 0x14) += tmp;
        if (*(s16 *)(*(u8 **)(p + 0x120) + 0x14) >= 0x1001) {
            *(u8 *)(arg0 + 6) = 5;
        }
        y = 0x1194 - ((s32)(*(s16 *)(*(u8 **)(p + 0x120) + 0x14) * 0xB86) / 4096);
        *(s32 *)(p + 0x20) = y;
        *(s32 *)(arg0 + 0x2C) = 0x1194 - y;
        break;
    }
    case 5:
        break;
    }
}

void ovl32_80165308(void *arg0) {
    ((s32 (*)()) (&ovl32_D_8016702c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_8016533c(void) {

}

void ovl32_80165344(void) {

}

void ovl32_8016534c(void *arg0) {
    ((s32 (*)()) (&ovl32_D_8016702c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_80165380(void) {

}

void ovl32_80165388(void) {

}

void ovl32_80165390(void *arg0) {
    ((s32 (*)()) (&ovl32_D_80167030)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_801653c4(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void func_8003331c(void *, s32, s32, s32);

    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0_u2 D_800c76b0;

    s32 pad[2];

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f6 = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        func_80077adc(0x04010001, &arg0->f28);
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        func_80032ef4(arg0, arg0->f1F6, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1E9) == 8) {
            arg0->f6 = 2;
            arg0->f66 = arg0->f1F6;
            func_80077adc(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        D_800c76b0.f19AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.f19AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f6 = 3;
        }
        break;
    }
}

s32 ovl32_80165568(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_80167388, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_8016731c, arg1));
}

void ovl32_801655b4(void *arg0) {
    extern s32 func_80040e58();

    s32 pad[8];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;

    temp_s1 = (s32)((unsigned char *)(arg0) + 0x14);
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    func_800424ec(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    func_800424ec(temp_s1_2, temp_s0 + 0x470, temp_s0 + 0x4A0);
    func_80036290(arg0, temp_s0, &ovl32_D_8016731c);
    func_80036290(arg0, temp_s0, &ovl32_D_80167388);
    func_80036734(arg0, temp_s0);
}

void ovl32_80165670(void *arg0, void *arg1) {
    ovl32_D_80167400[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0, arg1);
    func_800666ec(arg0, arg1, (*(s32 *)((s8 *)(arg1) + (0xB4))), (*(s32 *)((s8 *)(arg1) + (0x120))));
}

void ovl32_801656cc(Work_u12 *arg0, Arg1 *arg1) {
    extern u32 func_80033604(void);
    extern s32 func_80032e74(Work_u12 *, s32, s32, s32);

    extern void func_80059e00(s32, s32);
    extern GState_u2 D_800c76b0;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = (func_80033604() & 0x1F) + 0xB4;
        arg0->f2BA = 6;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->f0C += arg0->f2BA;
        if (arg0->f2BA < 0xA2 && arg0->f2B7 == 0) {
            arg0->f2BA += 6;
            if (arg0->f2BA >= 0xA2) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xA2;
            }
        }
        if (arg1->f120->f0C > 8000) {
            arg0->f2BA -= 6;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 2;
                arg0->f2BA = 8;
                arg0->f2B7 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->f0C -= arg0->f2BA;
        if (arg0->f2BA < 0xC0 && arg0->f2B7 == 0) {
            arg0->f2BA += 8;
            if (arg0->f2BA >= 0xC0) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xC0;
            }
        }
        if (arg1->f120->f0C < -0x224) {
            arg0->f2BA -= 8;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 1;
                arg0->f2BA = 6;
                arg0->f2B7 = 0;
            }
        }
        break;
    default:
        return;
    }

    if (arg0->f28C < 0x1770U && arg0->f2C5 == 0 &&
        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80) == 0 &&
        D_800c76b0.f19CEF == 0 && !(arg0->f2C2 & 4)) {
        arg0->f2B4 = 1;
        arg0->f2B5 = 0;
        if (D_800c76b0.f19C72 <= 0 && arg0->f1F2 >= 0) {
            arg0->f04 = 0x01040000;
            func_80059e00(0x1F4, 0);
            D_800c76b0.f19CEF |= 0x80;
            arg0->f2B4 = 4;
            arg0->f2B5 = 0;
            D_800c76b0.f19A3C |= 0x100;
        }
    }
}

void ovl32_80165940(u8 *arg0, u8 *arg1) {
    extern u32 func_80033604(void);

    extern s32 func_80037780();
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80059e00();
    extern s32 func_80077d18();
    extern GameState_u13 D_800c76b0;

    SVECTOR_u2 sp10;

    switch (*(u8 *)(arg0 + 0x2B5)) {
    case 0:
        *(u8 *)(arg0 + 0x2B5) = 1;
        *(u16 *)(arg0 + 0x2B8) = 0;
        *(u16 *)(arg0 + 0x2BA) = 0;
        *(s8 *)(arg0 + 0x2B7) = 0;
    case 1:
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >>= 1;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) -= *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) < -0xFD0) {
            *(u8 *)(arg0 + 0x2B5) = 2;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8) >> 1;
        *(u16 *)(arg0 + 0x2B8) += 0x20;
        break;
    case 2:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) > 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) = 0;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >= 0x15C5) {
            *(u8 *)(arg0 + 0x2B5) = 3;
            *(u16 *)(arg0 + 0x2BA) = 0xF;
            func_80077d18(6, arg0);
        }
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x2B8) >> 3;
        if (*(s32 *)(arg0 + 0x28) >= 0x2EE1) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x2B8) >> 3;
        }
        if ((*(s16 *)(arg0 + 0x2B8) >> 3) >= 0xB) {
            *(s8 *)(arg0 + 0x2C1) = 4;
        }
        *(s16 *)(arg0 + 0x150) += 0x1F4;
        if (*(s16 *)(arg0 + 0x150) >= 0xE75) {
            *(s16 *)(arg0 + 0x150) = 0xE74;
        }
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0x5DC) != 0 &&
            (D_800c76b0.s18000.f1CEF == 0 ||
             (*(s8 *)(arg0 + 0x2B7) == 0 && D_800c76b0.s18000.f1C72 >= 0 &&
              D_800c76b0.s18000.f1A84 == 5 && D_800c76b0.s18000.f1A85 < 2))) {
            func_80059e00(0x28, 1);
            if ((((u32)arg1) << 1) & 1U) {
                func_80052bd0(0, (s32)arg1);
            }
            D_800e1134 = 0x02020000;
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CEF |= 0x80;
            *(s8 *)(arg0 + 0x2B7) = 0xA;
            func_80077d18(0xE, arg0);
            func_80052bd0(8, 0);
            func_80052c6c(0xA, 0xFA, 4);
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        *(u16 *)(arg0 + 0x2B8) += 0x100;
        break;
    case 3:
        if (--(*(s16 *)(arg0 + 0x2BA)) == -1) {
            *(u8 *)(arg0 + 0x2B5) = 4;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = (*(u16 *)(*(u8 **)(arg1 + 0x120) + 0x18) + 0x40) - ((*(u16 *)(arg0 + 0x2BA) & 1) << 8);
        break;
    case 4:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x40;
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0xBB8) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x20;
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) < 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = 0;
            *(s8 *)(arg0 + 0x2B4) = 0;
            *(u8 *)(arg0 + 0x2B5) = 0;
            *(s8 *)(arg0 + 0x2C5) = 5;
        }
        *(s16 *)(arg0 + 0x150) -= 0xF;
        if (*(s16 *)(arg0 + 0x150) < 0x898) {
            *(s16 *)(arg0 + 0x150) = 0x898;
        }
        break;
    }
    if (*(s8 *)(arg0 + 0x2B7) != 0) {
        u8 *p1 = *(u8 **)(arg0 + 0x234);
        u8 *p2;
        *(u8 *)(arg0 + 0x2B7) -= 1;
        sp10.vx = 0x4B0;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        p1 += 0x618;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        sp10.vx = 0x578;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        p2 = D_800c76b0.s18000.f1CB4;
        sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp10.vy = 0;
        sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x17D0), 0, p2 + 0x38, &sp10);
    }
}

void ovl32_80165e18(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = 0x24U;
        (*(u8 *)((s8 *)(arg0) + (0x2B7))) = 0xAU;
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xAU;
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = 1;
    case 1:
        temp_a0 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_a0) + (0x10))) += (*(u16 *)((s8 *)(arg0) + (0x2B8)));
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) -= (*(s16 *)((s8 *)(arg0) + (0x2BA))) * 4;
        if (--(*(s8 *)((s8 *)(arg0) + (0x2B7))) == -1) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = (*(u8 *)((s8 *)(arg0) + (0x2BC)));
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) -= 1;
            (*(s16 *)((s8 *)(arg0) + (0x2BA))) *= -1;
            if ((*(s8 *)((s8 *)(arg0) + (0x2B7))) == 0) {
                (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
            }
        }
        break;
    }
}

void ovl32_80165edc(Work_u15 *arg0, Work2 *arg1) {
    extern u32 func_80033604(void);

    switch (arg0->f2B4.f1) {
    case 0:
        arg0->f2B4.f1 = 1;
        arg0->f2B4.f4 = (func_80033604() & 0x1F) + 0x1E;
        arg0->f2B4.f6 = 6;
        arg0->f2B4.f3 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC += arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xA2 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 6;
            if (arg0->f2B4.f6 >= 0xA2) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xA2;
            }
        }
        if (arg1->f120->fC >= 0x2135) {
            arg0->f2B4.f6 -= 6;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 2;
                arg0->f2B4.f6 = 8;
                arg0->f2B4.f3 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->fC -= arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xC0 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 8;
            if (arg0->f2B4.f6 >= 0xC0) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xC0;
            }
        }
        if (arg1->f120->fC < -0x418) {
            arg0->f2B4.f6 -= 8;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 1;
                arg0->f2B4.f6 = 6;
                arg0->f2B4.f3 = 0;
            }
        }
        if ((u16)(arg1->f120->fC - 1) < 0x7FFU) {
            arg0->f2B4.f1 = 6;
        }
        if (arg0->f2B4.f4 != 0) {
            arg0->f2B4.f4--;
        }
        break;
    case 3:
        arg0->f2B4.f3 = (func_80033604() & 3) + 7;
        arg0->f2B4.f1 = 4;
        arg0->f2B4.f6 = 0;
    case 4:
        arg1->f120->fC -= 0x858;
        if (--arg0->f2B4.f6 == -1) {
            arg0->f2B4.f6 = 2;
            arg0->f2B4.f1 = 5;
        }
        break;
    case 5:
        {
            Sub2B4 *p = &arg0->f2B4;
            arg1->f120->fC += 0x2C8;
            if ((p->f6 = arg0->f2B4.f6 - 1) == -1) {
                arg0->f2B4.f1 = 4;
                arg0->f2B4.f6 = 0;
                if ((p->f3 = arg0->f2B4.f3 - 1) == -1) {
                    arg0->f2B4.f1 = 0;
                }
            }
        }
        break;
    case 6:
        arg0->f2B4.f8 = 0;
        arg0->f2B4.f1 = 7;
    case 7:
        arg1->f120->fC = 0x1F40 - ovl32_D_80167418[arg0->f2B4.f8] * 0x18;
        if (++arg0->f2B4.f8 == 0x6E) {
            arg0->f2B4.f1 = 6;
        }
        break;
    }
}

void ovl32_801661ec(EnemyWork *arg0, Arg1Work *arg1) {
    extern u32 func_80033604(void);

    extern void func_80037780(s32, s16, u8 *, SVec *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_80077d18(s32, void *);

    SVec sv;
    u8 *p234;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
        func_80052bd0(0x1E, 0);
        func_80052c6c(0x23, 0xFA, 0xF);
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
            arg0->f2B8 = 0x400;
        }
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->f0C += arg0->f2B8;
        if (arg1->f120->f0C >= 0x2711) {
            arg0->f2B5 = 3;
            arg0->f2B7 = (func_80033604() & 0x3F) + 0x40;
            arg0->f2B8 = 0;
            arg0->f2BA = (func_80033604() & 0xFF) + ((func_80033604() & 0xFF) << 1) + ((func_80033604() & 0xFF) << 2) + ((func_80033604() & 0xFF) << 3) + ((func_80033604() & 0xFF) << 4);
            func_80077d18((func_80033604() & 1) ? 6 : 0xE, arg0);
            p234 = arg0->f234;
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            p234 += 0x618;
            func_80037780(((func_80033604() & 0xFF) << 2) + 0x1FA0, arg0->f66, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780((((func_80033604() & 0xFF) << 2) + 0x1FA0) | 0x10000, arg0->f66, p234, &sv);
            func_80052bd0((func_80033604() & 3) + 2, func_80033604() & 3);
            func_80052c6c((func_80033604() & 3) + 3, 0xFA, func_80033604() & 3);
        }
        break;
    case 3:
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < arg0->f2BA) {
            arg0->f2B5 = 2;
            arg0->f2B8 = ((func_80033604() & 0xFF) << 2) + 0x800;
        }
        arg0->f2B8 += (s8)arg0->f2B7;
        break;
    }
}

void ovl32_80166500(Work_u17 *arg0, Work2_u17 *arg1) {
    extern u32 func_80033604(void);

    extern void func_80037780(s32, s32, void *, SVECTOR_u2 *);

    SVECTOR_u2 sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC -= arg0->f2B8;
        if (arg1->f120->fC < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->fC += 0x20 + ((s32)((func_80033604() & 0xFF) << 2) * (1 - ((arg0->f2BA & 1) << 1)));
        if (arg1->f120->fC > 0x1F40) {
            arg1->f120->fC = 0x1F40;
        }
        if (arg1->f120->fC < -0x1388) {
            arg1->f120->fC = -0x1388;
        }
        if (++arg0->f2BA > 300) {
            arg0->f2B5 = 3;
        }
        s4 = 0x1FA0;
        if (arg0->f2BA > 150) {
            s4 = 0x17D0;
        }
        if (arg0->f2BA > 250) {
            s4 = 0xFD0;
        }
        if (arg0->f2BA & 1) {
            p = arg0->f234;
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            r1 = func_80033604();
            r2 = func_80033604();
            func_80037780((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((func_80033604() & 0xFF) << 2)), arg0->f66, p + 0x618, &sv);
        }
        break;
    case 3:
        arg1->f120->fC += 0x40;
        if (arg1->f120->fC > 12000) {
            arg0->f2B5 = 4;
        }
        break;
    case 4:
        arg1->f120->fC -= 0x80;
        if (arg1->f120->fC < 0) {
            arg0->f2B5 = 5;
        }
        break;
    case 5:
        break;
    }
}

void ovl32_8016676c(s32 arg0) {
    extern s32 func_800844e4();
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;
    s32 temp_v0;

    temp_v0 = func_800844e4(arg0);
    g->unk19D44[1] = temp_v0;
    g->unk19D48[1] = temp_v0;
    g->unk19D4C[1] = temp_v0;
    g->unk19D50[1] = temp_v0;
}

void ovl32_801667c0(s32 arg0, s32 arg1) {
    extern s32 func_800844e4();
    extern S_800c76b0_u19 D_800c76b0;

    void *p = D_800c76b0.f19D38[arg0 + 3];
    *(s32 *)((u8 *)p + 4) = func_800844e4(arg1);
}

void ovl32_8016680c(void *arg0) {
    extern s32 func_80052c6c();
    extern GlobalC76B0_u20 D_800c76b0;

    *(u8 *)((s8 *)arg0 + 0x2BF) &= 0xFE;
    *(u8 *)((s8 *)arg0 + 0x2C0) &= 0xFE;
    if (*(u8 *)((s8 *)arg0 + 0x2C1) != 0) {
        *(u8 *)((s8 *)arg0 + 0x2C1) -= 1;
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x79) {
        *(u8 *)((s8 *)arg0 + 0x2C0) |= 1;
        func_80052c6c(3, 0x96, 0);
        func_80052d10(0x1E, 0x96, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x15) {
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(u8 *)((s8 *)arg0 + 0x2BF) == 0) {
        D_800c76b0.unk_19A5C &= ~8;
    } else {
        D_800c76b0.unk_19A5C |= 8;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2C0) == 0) {
        D_800c76b0.unk_19A5C &= ~4;
    } else {
        D_800c76b0.unk_19A5C |= 4;
    }
}

void ovl32_8016698c(u8 arg0, s32 arg1, s32 arg2) {
    extern u8 ovl32_D_80166f54;

    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + &ovl32_D_80166f54;
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void ovl32_801669b4(Work32_u2 *arg0, u8 arg1) {
    extern Item32 ovl32_D_80166f54[];

    Item32 *p = &ovl32_D_80166f54[arg1];
    s16 old08 = p->f08;
    s16 old0A = p->f0A;
    Part32_u2 *part = &arg0->parts[p->f14];
    s16 dx;
    s16 dy;

    if (p->f00 > p->f02) {
        p->f08 = -1;
    }
    if (p->f00 < p->f02) {
        p->f08 = 1;
    }
    if (p->f01 > p->f03) {
        p->f0A = -1;
    }
    if (p->f01 < p->f03) {
        p->f0A = 1;
    }
    if (-p->f08 == old08) {
        p->f04 = (p->f04 * 2) / 3;
    }
    if (-p->f0A == old0A) {
        p->f06 = (p->f06 * 2) / 3;
    }
    if (p->f00 == p->f02) {
        if (my_abs(p->f04) < 3) {
            p->f00 = p->f02;
            p->f08 = 0;
            p->f04 = 0;
        }
    }
    if (p->f01 == p->f03) {
        if (my_abs(p->f06) < 3) {
            p->f01 = p->f03;
            p->f0A = 0;
            p->f06 = 0;
        }
    }
    { u8 t = p->f00; old08 = (s8)t; old0A = p->f01; p->f04 += p->f08; p->f06 += p->f0A; p->f00 = t + p->f04; }
    p->f01 += p->f06;
    if (p->f00 > p->f15) {
        p->f00 = p->f15;
    }
    if (p->f00 < p->f16) {
        p->f00 = p->f16;
    }
    if (p->f01 > p->f17) {
        p->f01 = p->f17;
    }
    if (p->f01 < p->f18) {
        p->f01 = p->f18;
    }
    dx = p->f00 - old08;
    dy = p->f01 - old0A;
    func_800341f4(part, dy, dx, D_800eb290);
}

void ovl32_80166c40(Work_u23 *arg0) {
    extern u32 func_80033604(void);

    extern void func_80037780(s32, s32, void *, SVECTOR_u23 *);

    SVECTOR_u23 sv;
    Part_u2_2 *p;

    if (!(arg0->f2C2 & 4)) {
        return;
    }
    if (!(arg0->f2C2 & 2)) {
        return;
    }
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    if ((arg0->f1E9 & 7) == 0) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[0].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[4].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[5].f38, &sv);
    }
    if ((arg0->f1E9 & 7) == 4) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[6].f38, &sv);
        p = arg0->f234;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[1].f38, &sv);
    }
}
