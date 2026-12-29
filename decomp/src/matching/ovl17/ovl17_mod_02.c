/* Merged Pure-C TU: ovl17/ovl17_mod_02 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A7A];
    u16 unk_19A7A;
} GlobalC76B0;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s16 f8;
    u16 fA;
} Entry12;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x94];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
} Entry8;
typedef struct {
    Entry8 e[2];
} Table16;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
} Work_u3;
typedef struct Work_u4 Work_u4;
struct Work_u4 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[5];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s16 f2B4;
    s16 f2B6;
    u8 pad2B8[0x1B];
    u8 f2D3;
};
typedef struct {
    u8 pad00[0x19D3C];
    Work_u4 *f19D3C;
} GState;
typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x74];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    u16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work_u6;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk_19A78;
} GlobalC76B0_u1;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0xB8];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xBE];
    s16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 pad2BF[3];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC[6];
    s8 f2D2;
} Work_u1_2;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState_u1;
typedef struct {
    s32 d[8];
} Block32;
typedef struct {
    u8 pad00[5];
    s8 f05;
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C0];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x6D];
    s8 f2CD;
    u8 pad2CE[5];
    u8 f2D3;
} Work_u6_u1;
typedef struct {
    u8 pad00[0x19D3C];
    Work_u6_u1 *f19D3C;
} GState_u6;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
} Work_u9;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC;
    u8 f2CD;
    u8 pad2CE[4];
    s8 f2D2;
} Work_u10;
typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
} GState_u10;
typedef struct Work_u11 Work_u11;
struct Work_u11 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0xB6];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xCA];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    s16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
    u8 pad2CD[1];
    u8 f2CE;
    u8 pad2CF[3];
    s8 f2D2;
    u8 pad2D3[9];
    Work_u11 *f2DC;
};
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GlobalC76B0_u11;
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
} GlobalC76B0_u3;
typedef struct {
    s16 x;
    s16 pad0;
    s16 z;
    s16 pad1;
} OffTbl;
typedef struct {
    s32 w[8];
} Copy32;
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
} Work17_u5_2;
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
} Work_u5_2;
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
} S_800c76b0_u5;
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
} Work_u9_u5;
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
} Work_u10_u5;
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
    u8 pad[0x19D3C];
    void *f19D3C;
} GlobalC76B0_u5;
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
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u6;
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
} Part_u6;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x174];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part_u6 *f234;
    u8 pad238[0x86];
    u8 f2BE;
} Work_u6_2;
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
} S_800c76b0_u6;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19AAC - 0x19A60];
    s32 f19AAC;
    u8 pad2[0x19D3C - 0x19AB0];
    s8 *f19D3C;
} S_c76b0_u6_2;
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
} Sub17_u6;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad1[0x1CC];
    Sub17_u6 *f234;
    u8 pad2[0x7C];
    u8 f2B4[0x30];
} Work17_u6;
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

extern Entry12 ovl17_D_80167de8[];
extern Table16 ovl17_D_80167c00;
extern s32 ovl17_D_80167e0c;
extern u16 ovl17_D_80167df2;
extern s32 ovl17_D_80167e3c;
extern s16 ovl17_D_80167e5c[];
extern s32 ovl17_D_80167e6c;
extern s32 ovl17_D_80167e8c[];
extern s32 ovl17_D_80167ed8;
extern u8 ovl17_D_80167ee8[];
extern s32 ovl17_D_80167ef0;
extern s32 ovl17_D_80167f00;
extern s32 ovl17_D_80167f0c;
extern u8 ovl17_D_80167f18[];
extern void (*ovl17_D_80167f1c[])(void *, s32, s32);
extern s32 ovl17_D_80167f68;
extern s32 ovl17_D_80167f78;
extern s32 D_800e9028;
extern OffTbl ovl17_D_80167f84[];
extern s32 ovl17_D_80167fc4;
extern s32 ovl17_D_80167fd0;
extern s32 ovl17_D_80167fe0;
extern u8 ovl17_D_80167fec[];
extern Entry6 ovl17_D_80167ff4[];
extern u8 ovl17_D_80168038[];
extern u8 ovl17_D_8016803c[];

extern void ovl17_8016224c();
extern void func_80032dbc(Work_u4 *, s32, s32, s32);
extern s32 func_80033648();
extern s32 func_800667d4();
extern s32 ovl17_80162148();
extern s32 func_80035b84();
extern void func_800341dc(SubWork *, u32);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern s32 func_8006a42c(void *, Obj *);
extern void func_80069f1c(void *, s32, s32, s32);
extern s32 func_80033144();
extern s32 func_80059e00();
extern s32 func_80080e00();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern Work_u5 *func_80031ff0(s32);
extern u32 func_80036ed8(void *, s32, s32, s32);
s32 ovl17_80162c2c(Work_u6 *arg0, s32 arg1, s32 arg2);
void ovl17_80163908(Work_u6_u1 *arg0, s32 arg1, s32 arg2);
s32 ovl17_801645e8(void *arg0);
void ovl17_80164e1c(void *arg0, s32 arg1, s32 arg2);
void ovl17_80165a88(void *arg0);
s32 ovl17_80165e40(s32 arg0, s32 arg1, s32 arg2);
s32 ovl17_801661b8(s32 arg0, s32 arg1, s32 arg2);
void ovl17_80166248(Work17_u5_2 *arg0);
void ovl17_801668b4(Work_u9_u5 *arg0);
void ovl17_801669f8(Work_u10_u5 *arg0, s8 arg1);
s32 ovl17_80166b04(void *arg0, s16 arg1);
s32 ovl17_80166b94(Work_u12 *arg0);
void ovl17_80166c70(s32 arg0, s32 arg1);
void ovl17_80166cbc(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 ovl17_80166d58(void *arg0, s16 arg1);
s32 ovl17_80166e18(Obj_ovl17_80166e18 *arg0, s32 arg1, s32 arg2);
s16 ovl17_80166f84(Obj_ovl17_80166f84 *arg0, s16 arg1);
void ovl17_8016703c(Work_u6_2 *arg0, u8 arg1, u8 arg2);
void ovl17_801671ec(Work_u1 *arg0, s32 arg1, s16 arg2);
s32 ovl17_8016741c(void *arg0, s32 arg1, s32 arg2);
s32 ovl17_8016753c(Work17_u6 *arg0);
void ovl17_80167688(Work_u5 *arg0, u16 arg1, u8 arg2);
void ovl17_80167830(s32 arg0, s32 arg1);
void ovl17_80167884(s32 arg0);
void ovl17_80167938(void *arg0);
void ovl17_801679c8(void *arg0, s32 arg1);
s32 ovl17_801679f4(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void ovl17_80162310(void *arg0) {
    extern s32 func_80033604(void);
    extern GlobalC76B0 D_800c76b0;

    s16 s2;
    u16 s1;

    ovl17_8016224c(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = ovl17_80166b04(arg0, 0x80);
    ovl17_80166b04(arg0, 0x100);
    if ((s16)ovl17_80166b04(arg0, 0x400) != 0 && s1 < 0x1F40U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
    }
    if (D_800c76b0.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (func_80033604() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 < 0x1D4CU && s2 == 0 && s1 > 0xBB8U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
        }
        if (s1 < 0x1770U && s2 == 0 && s1 > 0x3E8U) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}

void ovl17_80162454(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        {
            s32 mot = ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f0;
            *((u8 *)arg0 + 6) = 1;
            arg0->f1E4 = 0;
            arg0->f1E8 = (mot << 24) + 0x300;
        }
        arg0->f1F4 = func_80033604() & 0x2E;
    case 1:
        arg0->f66 += ovl17_80166b04(arg0, ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f6);
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        ovl17_801669f8(arg0, 1);
        arg0->f1F6 = arg0->f1E0;
        arg0->f1E0 += ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].fA;
        if (--arg0->f1F4 == -1 || (arg0->f2BE == 0 && (arg0->f2D3 ? (arg0->f290 & 0x3FFFFFFF) < 1500 : arg0->f28C < 1500))) {
            arg0->f4 = 0x01000000;
        }
        break;
    }
    func_80032b5c(arg0, arg0->f2B6);
}

void ovl17_80162600(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((func_80033604() & 0xFF) + 0xA) & 0x3F);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x18U;
        if (func_80033604() & 1) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = -0x18U;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void ovl17_801626fc(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80089d54(Work_u3 *, s32, s32, s32);

    Table16 tbl = ovl17_D_80167c00;
    s16 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = (tbl.e[arg0->f04.b.b1 - 5].f00 << 24) + 0x300;
        arg0->f04.b.b2 = 1;
        arg0->f1F6 = (func_80033604() & 0x1F) + 0x3C;
    case 1:
        d = ovl17_80166b04(arg0, tbl.e[arg0->f04.b.b1 - 5].f06);
        arg0->f66 += d;
        arg0->f1F6--;
        if (arg0->f1F6 == -1 || d == 0) {
            arg0->f04.b.b2 = 2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        break;
    case 2:
        arg0->f04.w = 0x01000000;
        break;
    }
}

void ovl17_8016285c(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74(Work_u4 *, s32, s32, s32);

    extern void func_80032b5c(Work_u4 *, s32);
    extern u32 func_80033604(void);
    extern s32 func_80089d54(Work_u4 *, s32, s32, s32);
    extern GState D_800c76b0;
    extern Work_u4 D_800e1130;

    Work_u4 *target;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x04000300;
        arg0->f04.b.b2 = 1;
        arg0->f1E4 = 0;
    case 1:
        {
            s32 r = func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f1E0 = 0x64;
            arg0->f04.b.b2 += r;
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
        arg0->f04.b.b2 = 3;
    case 3:
        {
            s16 d = func_80032e74(arg0, target->f28, target->f30, 0x40);
            arg0->f66 += d;
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (d == 0) {
                arg0->f04.b.b2 = 4;
            }
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 4:
        arg0->f1E8 = 0x05000300;
        arg0->f04.b.b2 = 5;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0xA;
        arg0->f1E0 = 0x12C;
    case 5:
        {
            s32 flag = 0;
            func_80032dbc(arg0, target->f28, target->f30, 0x10);
            func_80032b5c(arg0, arg0->f2B6);
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (--arg0->f1F4 == -1 || arg0->f0D != 0xFF || (arg0->f1AC & 1) ||
                func_80032e74(arg0, target->f28, target->f30, 0x200) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                arg0->f04.b.b2 = 6;
            }
            if (ovl17_8016741c(arg0, 0x5DC, 0x10CC) != 0) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 6:
        arg0->f1E8 = 0x07000300;
        arg0->f1E0 = 0x64;
        arg0->f04.b.b2 = 7;
    case 7:
        func_80032b5c(arg0, arg0->f2B6);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 8:
        arg0->f04.w = 0x01000000;
        arg0->f2B4 = 0xF;
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_80162b2c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 pad[4];
    u8 temp_v1;
    (void)pad;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000300;
        ovl17_801671ec(arg0, (*(u8 *)((s8 *)(arg0) + (0x2BE))) + 8, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x2B6)))));
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
block_10:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0xF;
        }
        break;
    case 2:
        goto block_10;
    }
    ovl17_80167938(arg0);
    func_80033648(arg0);
}

s32 ovl17_80162c2c(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, void *);

    extern s32 func_80089d54(void *, s32, s32, s32);

    s32 id;

    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x0A000300;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (*arg0->f214 & 0x10000) {
            arg0->f7 = 2;
            func_80077d18(3, arg0);
            if (arg0->f2BE < 2) {
                ovl17_801671ec(arg0, arg0->f2BE + 8, (s16)(arg0->f66 + arg0->f2B6));
            } else {
                if ((arg0->f2D3 != 0) ? ((arg0->f290 & 0x3FFFFFFF) < 3000) : (arg0->f28C < 3000)) {
                    id = 0x89;
                } else {
                    id = 0x88;
                }
                ovl17_801671ec(arg0, id, ovl17_801645e8(arg0));
            }
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f7 = 3;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

void ovl17_80162d9c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14();
    extern s32 func_80040e58();
    extern s32 func_8004276c();

    extern s32 func_80032b5c();
    extern s32 func_80033604(void);
    extern s32 func_80089d54();
    extern GlobalC76B0_u7 D_800c76b0;
    extern s32 D_800e1130;

    MATRIX sp10;
    SVECTOR sp30;
    void *a3;
    s32 s0;

    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        a3 = D_800c76b0.unk_19D3C;
    } else {
        a3 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x08000300;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        sp30.vy = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32));
        sp30.vx = 0;
        { s32 r1 = func_80033604(); s32 r2 = func_80033604(); s32 t = (r1 & 0xFF) + 0x380; sp30.vy += t + ((r2 & 1) << 0xB); }
        sp30.vz = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = sp30.vy;
        func_80040e58(&sp30, &sp10);
        sp30.vx = (func_80033604() & 0x3F) + 0x190;
        sp30.vy = 0;
        sp30.vz = 0;
        func_8004276c(&sp10, &sp30, (s8 *)arg0 + 0x1E0);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += ovl17_80166b04(arg0, 0x60);
        func_80032b5c(arg0, *(s16 *)((s8 *)arg0 + 0x2B6) + *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x2B6));
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s16 *)((s8 *)arg0 + 0x2BA) = 0;
        break;
    }
}

void ovl17_80162f40(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e0c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80162f74(void *arg0) {
    extern s32 func_80033604(void);
    extern GlobalC76B0 D_800c76b0;

    s16 s2;
    u16 s1;

    ovl17_8016224c(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = ovl17_80166b04(arg0, 0x80);
    ovl17_80166b04(arg0, 0x100);
    ovl17_80166b04(arg0, 0x400);
    if (D_800c76b0.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (func_80033604() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 > 0xBB8U && s1 < 0x1D4CU) {
            if (s2 != 0) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            } else if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            }
        }
        if (s1 < 0xBB8U && s2 == 0) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}

void ovl17_801630a8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80040bb4();
    extern GlobalC76B0_u1 D_800c76b0;

    void *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    ovl17_80162454(arg0, arg1, arg2);
    s1 = *(void **)((s8 *)arg0 + 0x2DC);
    s2 = 0x270F;
    if (s1 != NULL && *(u8 *)((s8 *)s1 + 4) != 7) {
        dx = *(s32 *)((s8 *)arg0 + 0x28) - *(s32 *)((s8 *)s1 + 0x28);
        dz = *(s32 *)((s8 *)arg0 + 0x30) - *(s32 *)((s8 *)s1 + 0x30);
        s2 = func_80040bb4(dx * dx + dz * dz);
        if (*(u8 *)((s8 *)s1 + 0x2BE) < 2U) {
            s2 = 0x270F;
        }
    }
    if (func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x200) == 0 &&
        func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400) != 0) {
        if (s2 < 0x9C4) {
            *(s8 *)((s8 *)arg0 + 5) = (s1 != NULL) ? 0xB : 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        } else if (*(u8 *)((s8 *)arg0 + 0x2CE) == 0 && !(D_800c76b0.unk_19A78 & 0x20)) {
            *(u8 *)((s8 *)arg0 + 0x2CC) = ovl17_80166b94(arg0);
            if (*(u8 *)((s8 *)arg0 + 0x2CC) != 0) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { *(u8 *)((s8 *)arg0 + 0x2CC) = 0; } }
                ok = 0;
                *(u8 *)((s8 *)arg0 + 0x2CC) -= 1;
                if (ovl17_80166d58(arg0, 0x400) == 0) {
                    ok = ovl17_80166d58(arg0, -0x400) == 0;
                }
                if (ok != 0 && ovl17_80166e18(arg0, *(s32 *)((s8 *)arg0 + 0x2C4), *(u8 *)((s8 *)arg0 + 0x2CC)) != 0) {
                    *(s8 *)((s8 *)arg0 + 5) = 0xA;
                    *(s16 *)((s8 *)arg0 + 6) = 0;
                    *(s8 *)((s8 *)arg0 + 0x2D2) = 1;
                    D_800c76b0.unk_19A78 |= 0x20;
                }
            }
        } else {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        }
    }
}

void ovl17_80163264(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u8 temp_v0_4;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        
    case 1:
        temp_v0 = func_80089d54(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + temp_v0);
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0x2D);
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        
    case 3:
        temp_v0_2 = ovl17_80166b04(arg0, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0_2);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((temp_v0_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        temp_v0_3 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_3;
        if ((s16) temp_v0_3 == -1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0xA);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
        
    case 5:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ovl17_80166b04(arg0, 0x10));
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        temp_v0_4 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0_4;
        if ((temp_v0_4 << 0x18) == 0) {
            func_80077d18(3, arg0);
            ovl17_801671ec(arg0, 0x8A, (s16) (*(u16 *)((s8 *)(arg0) + (0x66))));
            (*(u8 *)((s8 *)(arg0) + (0x206))) = 0xCU;
        }
        temp_v0_5 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_5;
        var_s0 = 0;
        if (((s16) temp_v0_5 == -1) || ((ovl17_80166b04(arg0, 0x200) << 0x10) != 0)) {
            var_s0 = 1;
        }
        if ((var_s0 != 0) || ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) || ((*(u8 *)((s8 *)(arg0) + (0xD))) != 0xFF)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 6:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000300;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = 7U;
        
    case 7:
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 8:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0x3C;
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_80163518(Work_u1_2 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u1_2 *, s16);
    extern s32 func_80089d54(Work_u1_2 *, s32, s32, s32);
    extern GState_u1 D_800c76b0;
    extern Chunk32 ovl17_D_80167d10[];

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f66 &= 0xFFF;
        arg0->f1F4 = (arg0->f2C2 - arg0->f66) & 0xFFF;
        arg0->f1F6 = 0x18;
        if (arg0->f1F4 & 0x800) {
            arg0->f1F4 = (arg0->f66 - arg0->f2C2) & 0xFFF;
            arg0->f1F6 = -arg0->f1F6;
        }
        arg0->f1E8 = 0x03000300;
    case 1:
        if (arg0->f1F4 > 0) {
            arg0->f66 += arg0->f1F6;
            arg0->f1F4 -= 0x18;
        } else {
            arg0->f04.b.b2 = 2;
            arg0->f66 = arg0->f2C2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1E0 = 0x19;
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x0E000300;
    case 3:
        func_80032b5c(arg0, arg0->f2B6);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f2BE = 2;
            arg0->f1E0 = 0x1C2;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f2D2 = 0;
            arg0->f2C += 0x4E2;
            arg0->f2C8 = arg0->f2C;
            D_800c76b0.f19A78 &= ~0x20;
            ovl17_80163908(arg0, arg1, arg2);
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_8016373c(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74();

    extern s32 func_80032b5c();
    extern s32 func_80089d54();

    u16 temp_v0;
    void *temp_a2;

    temp_a2 = (*(s32 **)((s8 *)(arg0) + (0x2DC)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_a2) + (0x28))), (*(s32 *)((s8 *)(temp_a2) + (0x30))), 0x40);
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    ovl17_801669f8(arg0, 1);
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) += ovl17_D_80167df2;
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
    }
}

void ovl17_80163834(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e3c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80163868(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern Block32 ovl17_D_80167d10[];

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x64))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x64))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x400;
    }
    *(Block32 *)((u8 *)arg0 + 0x120) = ovl17_D_80167d10[2];
    (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    func_80089d54(arg0, arg1, arg2, 0x400);
}

void ovl17_80163908(Work_u6_u1 *arg0, s32 arg1, s32 arg2) {
    extern Work_u6_u1 D_800e1130;
    extern s32 func_80074d64(s32, s32);

    extern s32 func_80033604(void);
    extern GState_u6 D_800c76b0;

    Work_u6_u1 *target;
    s32 dy;
    s32 h;

    ovl17_80163868(arg0, arg1, arg2);
    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dy = target->f2C - arg0->f2C;
    if (dy >= 0xDAD) {
        h = func_80074d64(arg0->f28, arg0->f30);
        if (h >= arg0->f25E) {
            arg0->f1F4 = (dy - 0xDAC) / 100;
        } else {
            s32 base = arg0->f2C + 0x898;
            arg0->f1F4 = (h - base) / 100;
            if (arg0->f1F4 < 0) {
                arg0->f1F4 = 0;
            }
        }
        if (arg0->f1F4 != 0) {
            s32 r = func_80033604();
            arg0->f05 = 1;
            arg0->f2CD = 2;
            arg0->f06 = 0;
            arg0->f1F4 += r & 3;
            return;
        }
    }
    arg0->f05 = 2;
    arg0->f06 = 0x100;
    arg0->f1F4 = (func_80033604() & 0xF) + 0x1E;
}

void ovl17_80163a54(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        ovl17_80166cbc(arg0, 0, 0, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((func_80033604() & 0xF) + 0xF);
    }
}

void ovl17_80163b24(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0 ? ((u32) ((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) < 0xBB8U) : ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xBB8U)) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            }
        } else {
            (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl17_80163be8(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1F6 = ovl17_80166f84(arg0, 0x20);
        if (arg0->f1F6 == 0) {
            arg0->f5 = 7;
            *(u16 *)&arg0->f6 = 0;
            break;
        }
        arg0->f1F4 = (arg0->f1F6 > 0) ? 0x400 : -0x400;
        if (arg0->f2CC == 0) {
            arg0->f1F4 = -arg0->f1F4;
        }
    case 1:
        arg0->f6 = 2;
        arg0->f206 = (func_80033604() & 0xF) + 0xF;
        arg0->f1E8 = 0x02000300;
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        if ((arg0->f2C2 & 0xFFF) == (arg0->f1F4 & 0xFFF)) {
            arg0->f5 = 6;
            *(u16 *)&arg0->f6 = 0;
        } else if (--arg0->f206 == 0) {
            arg0->f6 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 1;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f6 = 1;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}

void ovl17_80163d6c(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(Work_u10 *, s32, s32, s32);
    extern GState_u10 D_800c76b0;

    s32 v;
    u16 av;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        if (arg0->f2CD == 0) {
            s16 *tbl = ovl17_D_80167e5c;
            arg0->f1F6 = tbl[func_80033604() & 7];
        } else {
            arg0->f1F6 = 0x40;
        }
        arg0->f2D2 = 1;
    case 1:
        arg0->f04.b.b2 = 2;
        if (arg0->f2CD == 0) {
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
        } else {
            arg0->f206 = -1;
        }
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        if (v == 0x20) {
            arg0->f1E8 = 0x02000300;
        } else {
            arg0->f1E8 = 0x01000300;
        }
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = arg0->f2C2;
            s32 off;
            av = v;
            off = av - 0x800;
            if ((((ang & 0xFFF) + off) & 0xFFF) <= av * 2) {
                if (D_800c76b0.f19A78 & 0x20) {
                    arg0->f04.b.b2 = 4;
                    arg0->f1E8 = 0x300;
                } else {
                    arg0->f04.b.b2 = 5;
                }
            }
        }
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 4:
        if (D_800c76b0.f19A78 & 0x20) {
            break;
        }
    case 5:
        arg0->f04.b.b2 = 6;
        arg0->f2C2 = 0x800;
        arg0->f2D2 = 1;
        D_800c76b0.f19A78 |= 0x20;
        arg0->f1E0 = 0x64;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8 = 0x02000300;
        break;
    case 6:
        ovl17_80166cbc(arg0, 0, 0, 0);
        if (arg0->f2C <= arg0->f2C8) {
            arg0->f2C = arg0->f2C8;
            arg0->f04.b.b1 = 5;
            arg0->f04.h.h2 = 0;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}

void ovl17_80164010(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(void *, s32, s32);

    extern void func_80032b5c(void *, s32);
    extern s32 func_80040bb4(s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0_u11 D_800c76b0;
    extern Chunk32 ovl17_D_80167d10[];

    s32 dist;
    Work_u11 *s1;
    s32 dx;
    s32 dz;

    dist = 9999;
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 6) = 1;
        if (arg0->f2CC & 1) {
            arg0->f1E0 = 0;
            arg0->f1E2 = 25;
        } else {
            arg0->f1E0 = 25;
            arg0->f1E2 = 0;
        }
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x300;
    case 1:
        s1 = arg0->f2DC;
        if (s1 != NULL && *((u8 *)s1 + 4) != 7) {
            dx = arg0->f28 - s1->f28;
            dz = arg0->f30 - s1->f30;
            dist = func_80040bb4(dx * dx + dz * dz);
            if (s1->f2BE != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x0E000300;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        func_80032bd8(arg0, 0, arg0->f2C2);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2BE = 1;
            arg0->f2B6 = 0x800;
            if (arg0->f2CC & 1) {
                arg0->f66 = arg0->f64 + 0x800;
            } else {
                arg0->f66 += 0x800;
            }
            arg0->f68 = 0x800;
            arg0->f2CE = 150;
            arg0->f64 = 0;
            arg0->f1E0 = 1225;
            arg0->f2C -= 475;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f120 = ovl17_D_80167d10[0];
            *(s16 *)((u8 *)arg0 + 0x134) = 0;
            arg0->f4 = 0x01000000;
            arg0->f2D2 = 0;
            D_800c76b0.f19A78 &= ~0x20;
            arg0->f2C1 = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_801642b0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80089d54();

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000300;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x05000300;
        }
        break;
    case 2:
        ovl17_80166cbc(arg0, 0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((ovl17_80166d58(arg0, *(s16 *)((s8 *)arg0 + 0x2C2)) != 0)
            || (*(u8 *)((s8 *)arg0 + 0xD) != 0xFF)
            || (*(s32 *)((s8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        if (ovl17_8016741c(arg0, 0x7D0, 0x10CC) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_80164444(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s16 temp_v0;
    s32 var_s0;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x10;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000300;
    case 1:
        temp_v0 = ovl17_80166f84(arg0, 0x40);
        ovl17_80166c70(arg0, temp_v0);
        if (temp_v0 == 0 || --(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000300;
            if ((*(u8 *)((s8 *)arg0 + 0x2D3) != 0 ? (u32)(*(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF) : *(u32 *)((s8 *)arg0 + 0x28C)) < 0xBB8U) {
                var_s0 = 0x89;
            } else {
                var_s0 = 0x88;
            }
            ovl17_801671ec(arg0, var_s0, ovl17_801645e8(arg0));
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    func_80033648(arg0);
}

s32 ovl17_801645e8(void *arg0) {
    s16 var_v1;

    var_v1 = (*(s16 *)((s8 *)(arg0) + (0x2C2)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        var_v1 = -var_v1;
    }
    return (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) + (var_v1 - (var_v1 >> 2))) & 0xFFF;
}

void ovl17_8016461c(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e6c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80164650(void *arg0, s32 arg1, s32 arg2) {
    ovl17_80163868(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void ovl17_80164680(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u32 var_v0;

    func_80089d54(arg0, arg1, arg2, 0x400);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_v0 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((var_v0 < 0x1C20U) || (ovl17_80166e18(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(u8 *)((s8 *)(arg0) + (0x2CC)))) != 0)) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
            if ((u32)((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        } else {
            if ((u32)(*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl17_80164734(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80074d64();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    ((s32 (*)(void *, s32, s32)) (ovl17_D_80167e8c)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])(arg0, arg1, arg2);
}

void ovl17_801647c8(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167ed8)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
}

void ovl17_801647fc(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 func_80033604();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            ovl17_8016703c(arg0, 0, 0);
        }
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        return;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 1 || (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = (ovl17_D_80167ee8[func_80033604() & 7] << 0x10) + 0x01000000;
        }
        return;
    }
}

void ovl17_80164910(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a0) + (0x1E))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_a0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_a0) + (0x1C))) << 8) + (*(u8 *)((s8 *)(temp_a0) + (0x1D))) + 0x01000000);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            ovl17_8016703c(arg0, 0, 0);
        }
        ovl17_80162148(arg0, arg1, arg2);
        return;
    }
    ovl17_801647fc(arg0, arg1, arg2);
}

void ovl17_801649c0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
        ovl17_8016703c(arg0, 1, 0);
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}

void ovl17_80164a78(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167ef0)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
}

void ovl17_80164aac(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        ovl17_8016753c(arg0);
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        return;
    }
}

void ovl17_80164b58(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        ovl17_8016753c(arg0);
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f00)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_80164e1c(arg0, arg1, arg2);
}

void ovl17_80164c34(s32 arg0) {
    extern s32 func_80033604();

    void *temp_v0;

    temp_v0 = (s8 *)arg0 + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
    (*(s8 *)((s8 *)(temp_v0) + (0xB))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (2))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl17_8016753c(arg0);
    ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
}

s32 ovl17_80164ccc(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 func_80032bd8();
    extern f32 func_80077d18();

    s16 temp_a0;
    s32 var_a0;

    func_80032bd8(arg0, 0, (s32) (*(s16 *)((s8 *)(arg0) + (0x1F4))));
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x200);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 0x200);
    }
    temp_a0 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_a0) {
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_a0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
            (*(s8 *)((s8 *)(arg0) + (6))) = 2;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09000300;
        }
        var_a0 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a0 = 6;
        }
        func_80077d18(var_a0, arg0);
    }
    return func_80089d54(arg0, arg1, arg2, 0x400);
}

void ovl17_80164db8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        (*(s8 *)((s8 *)(temp_s1) + (0xB))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x0C000000);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl17_80164e1c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
    }
    ovl17_80164aac(arg0, arg1, arg2);
}

void ovl17_80164e88(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();

    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        ovl17_8016753c(arg0);
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f0c)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_8016753c(arg0);
    ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}

void ovl17_80164f8c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    ovl17_80164c34(arg0);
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
    extern s32 func_80089d54();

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
    extern s32 func_80033604(void);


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

void ovl17_80165260(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);


    s32 temp_a1;
    u32 var_s0;

    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    ovl17_80164a78(arg0, arg1, arg2);
    for (var_s0 = 0; var_s0 < (u32)(2 - (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF)); var_s0++) {
        temp_a1 = (func_80033604() & 0xF) + 3;
        { u8 *p = *(u8 **)((s8 *)(arg0) + (0x234)); p += temp_a1 * 0x178; if (((*(s32 *)p) & 0x4B) == 1) { ovl17_8016703c(arg0, temp_a1, 5); } }
    }
}

void ovl17_8016534c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);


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
    extern s32 func_80033604(void);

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

    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x14;
    ovl17_8016703c(arg0, 0, 0xA);
    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    ovl17_80164a78(arg0, arg1, arg2);
}

void ovl17_801655e0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);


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
    extern s32 func_80074d64();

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

void ovl17_8016577c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f68)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_80165e40(arg0, arg1, arg2);
}

void ovl17_801657c8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();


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

void ovl17_801658fc(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f78)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void ovl17_80165930(void *arg0) {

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
    extern s32 func_80089d54();
    extern s32 func_80032bd8();

    extern f32 func_80077d18();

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
    extern void func_80037780();

    extern GlobalC76B0_u3 D_800c76b0;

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
    extern s32 func_80089d54();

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
    extern s32 func_80089d54();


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
    extern s32 func_80089d54();

    extern s32 func_80077d18();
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

s32 ovl17_80165e40(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 1);
    ovl17_8016703c(arg0, 0, 0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}

void ovl17_80165ec8(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167fd0)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_801661b8(arg0, arg1, arg2);
}

void ovl17_80165f14(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        (*(s32 *)(arg0)) |= 2;
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 6);
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if ((temp_v1 >= 9) && ((temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                ovl17_8016703c(arg0, 0, 7);
            }
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2DA))) == 0) {
                (*(u8 *)((s8 *)(arg0) + (0x2DA))) = 3U;
                (*(s8 *)((s8 *)(arg0) + (0x2DB))) = 1;
            }
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl17_80166038(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2004, (func_80033604() & 3) + 6);
    }
    ovl17_801658fc(arg0, arg1, arg2);
}

void ovl17_801660b8(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167fe0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl17_801660ec(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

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
    ovl17_80166248(arg0);
    ovl17_8016703c(arg0, 0x13, 1);
    ovl17_80167688(arg0, 0x2004, (func_80033604() & 3) + 6);
}

s32 ovl17_801661b8(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80089d54();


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

void ovl17_80166248(Work17_u5_2 *arg0) {
    extern S_c76b0 D_800c76b0;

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
    extern s32 func_80033604(void);


    s32 temp_s0;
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
                    ovl17_8016703c(arg0, temp_s0, var_s3);
                    ovl17_8016703c(arg0, temp_s0, 5);
                }
                var_s1 += 1;
            } while (var_s1 < 3U);
        }
    }
    ovl17_80165ec8(arg0, arg1, arg2);
}

void ovl17_80166428(Work_u5_2 *arg0, s32 arg1, s32 arg2) {
    extern GStateE7 D_800e76b0;
    extern s32 func_80033604(void);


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

void ovl17_80166564(s32 arg0, s32 arg1, s32 arg2) {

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
    ovl17_8016577c((void *)arg0, arg1, arg2);
}

void ovl17_80166634(s32 arg0, s32 arg1, s32 arg2) {

    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ovl17_801679c8(arg0, 0x3F3F3F);
        (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x1E;
        ovl17_8016703c(arg0, 0x13, 0xA);
        ovl17_8016703c(arg0, 0, 0xA);
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    ovl17_8016577c((void *)arg0, arg1, arg2);
}

void ovl17_801666c0(void) {

}

void ovl17_801666c8(M2cAutoStruct_ovl17_801666c8_arg0 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80089d54();

    extern S_800c76b0_u5 D_800c76b0;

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
    extern s32 func_80074d64(s32, s32);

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

void ovl17_801668b4(Work_u9_u5 *arg0) {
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

void ovl17_801669f8(Work_u10_u5 *arg0, s8 arg1) {
    extern s32 func_80040bb4(s32);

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

s32 ovl17_80166b04(void *arg0, s16 arg1) {
    extern s32 func_80032e74();
    extern S_800c76b0_u11 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;
    s32 ret;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_a2 = D_800c76b0.unk19D3C;
    } else {
        var_a2 = &D_800e1130;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
        ret = func_80032e74(arg0,
            (*(s32 *)((s8 *)(arg0) + (0x28))) - ((*(s32 *)((s8 *)(var_a2) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)))),
            (*(s32 *)((s8 *)(arg0) + (0x30))) - ((*(s32 *)((s8 *)(var_a2) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)))),
            arg1);
    } else {
        ret = func_80032e74(arg0,
            (*(s32 *)((s8 *)(var_a2) + (0x28))),
            (*(s32 *)((s8 *)(var_a2) + (0x30))),
            arg1);
    }
    return ret;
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
    extern s32 func_8004276c();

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
    extern GlobalC76B0_u5 D_800c76b0;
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
    extern GlobalC76B0_u5 D_800c76b0;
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

void ovl17_8016703c(Work_u6_2 *arg0, u8 arg1, u8 arg2) {
    extern s32 func_80032d14(s32, s32, s32, s32);

    extern void func_80037780(s32, s32, void *, SVECTOR_u6 *);
    extern void func_80040e58(SVECTOR_u6 *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR_u6 *, SVECTOR_u6 *);

    SVECTOR_u6 sp10;
    SVECTOR_u6 sp18;
    MATRIX sp20;
    s32 dir;
    s32 tmp;
    Part_u6 *p;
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
    extern S_800c76b0_u6 D_800c76b0;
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
    extern f32 func_80077d18();

    extern S_c76b0_u6_2 D_800c76b0;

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

s32 ovl17_8016753c(Work17_u6 *arg0) {
    extern S_800e76b0 D_800e76b0;
    extern s32 func_80033604(void);

    s32 temp_a0;
    s32 temp_a2;
    s32 var_a2;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 var_t0;
    u8 b8;
    u8 *temp_s0;
    Sub17_u6 *temp_v1;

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
    extern S_80167d10 ovl17_D_80167d10;
    extern s32 func_80033604(void);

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
    extern S_800c76b0_u6 D_800c76b0;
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
    extern f32 func_80077d18();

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
    extern s32 func_80033604(void);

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
