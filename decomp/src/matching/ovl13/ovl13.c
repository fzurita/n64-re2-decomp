/* Merged Pure-C TU: ovl13/ovl13_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    VECTOR pos;
    u8 pad34[0x100];
    s16 f134;
    u8 pad136[0x6E];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x36];
    u16 f2C6;
} Work;
typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad19A64[0x44];
    VECTOR pos;
} GState;
typedef struct {
    u8 pad[0x182DC];
    s32 (*f182DC)();
} S_c76b0;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x1A4];
    u16 f1AA;
    u8 pad1AC[0x10F];
    u8 f2BB;
    u8 f2BC;
    s8 f2BD;
    u8 pad2BE[8];
    u16 f2C6;
} Work_u3;
typedef void (*Fn1)(Work_u3 *);
typedef void (*Fn3)(Work_u3 *, s32, s32);
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 f19C72;
} S_c76b0_u4;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0xA];
    s16 f2C0;
    s16 f2C2;
    u8 pad2C4[0x2];
    u16 f2C6;
} Work_u5;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[3];
    s8 f2B9;
    u8 pad2BA[0xC];
    u16 f2C6;
} Work_u9;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState_u9;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x1A3];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x83];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 pad2B7[2];
    s8 f2B9;
    u8 pad2BA[0xC];
    u16 f2C6;
} Work_u11;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState_u11;
typedef struct {
    u8 pad0[0x19C72];
    s16 f_19C72;
    u8 pad1[0x19CDE - 0x19C74];
    s16 f_19CDE;
} GlobalC76B0;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x1C4];
    s16 f1F4;
    u8 pad1F6[0xC7];
    s8 f2BD;
} Work_u14;
typedef struct {
    u8 pad00[0x19C72];
    s16 f19C72;
    u8 pad19C74[0x6A];
    s16 f19CDE;
} GState_u14;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[3];
    s8 f2B9;
    u8 pad2BA[3];
    s8 f2BD;
} Work_u19;
typedef struct {
    u8 pad00[0x19C72];
    s16 f19C72;
} GState_u19;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0_u26;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x6];
    u8 f0D;
    u8 padE[0x1E];
    s32 f2C;
    u8 pad30[0x1B0];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    s8 f2B6;
    u8 pad2B7[4];
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[3];
    s16 f2C0;
} Work_u27;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x22A];
    u16 f19CDE;
} GState_u27;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u29;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x23];
    u16 f2A;
    s32 f2C;
    u16 f30;
    u16 f32;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x51];
    u8 f2B5;
    u8 pad2B6[4];
    s8 f2BA;
    u8 pad2BB[5];
    s16 f2C0;
} Work_u29;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0_u30;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x34];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0xA0];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    s8 f2B6;
    u8 pad2B7[9];
    s16 f2C0;
    u8 pad2C2[4];
    u16 f2C6;
} Work_u31;
typedef struct {
    u8 pad00[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19CDE - 0x19AB4];
    s16 f19CDE;
} GState_u31;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u33;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A86];
        s8 f1A86;
        u8 pad1A87[0x21];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x23];
    u16 f2A;
    s32 f2C;
    u8 pad30[2];
    u16 f32;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x88];
    u8 f2B4[4];
    u8 pad2B8[3];
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[3];
    s16 f2C0;
    u8 pad2C2[4];
    u16 f2C6;
} Work_u33;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[2];
    s8 f05;
    u8 pad06[6];
    s16 f0C;
    s16 f0E;
    s16 f10;
} SubWork;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 f1E8;
            u8 f1E9;
            u8 f1EA;
            u8 f1EB;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    SubWork sub;
} EnemyWork;
typedef struct {
    u8 pad0[0x18288];
    EnemyWork *f18288;
    u8 pad1828C[0x181C];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u35;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad00[0x178];
} Part178;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x1AE];
    s16 f1E2;
    u8 pad1E4[0x50];
    Part178 *f234;
} Work_u36;
typedef struct {
    u8 pad00[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GState_u36;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} S_800c76b0_u37;
typedef struct {
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0_u38;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x142];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x6A];
    s16 f25E;
    u8 pad260[0x55];
    u8 f2B5;
} Work_u39;
typedef struct {
    u8 pad00[0x19AE6];
    u16 f19AE6;
} GState_u40;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x6A];
    s16 f25E;
    u8 pad260[0x55];
    u8 f2B5;
} Work_u40;
typedef struct {
    u8 pad[0x19A7A];
    u16 f19A7A;
} S_800c76b0_u1;
typedef struct {
    u8 pad00[0xE];
    s8 f0E;
} SubWork_u1;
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
    SubWork_u1 *f208;
    u8 pad20C[0x52];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x45];
    u8 f2B5;
    u8 f2B6;
} Work_u1;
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
} GState_u1;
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

extern s32 D_800e1158;
extern Fn1 ovl13_D_80166590[];
extern Fn3 ovl13_D_801665cc[];
extern Fn1 ovl13_D_80166608[];
extern Fn3 ovl13_D_80166644[];
extern s32 D_800e9028;
extern s32 ovl13_D_80166680;
extern s32 ovl13_D_801666cc;
extern s32 ovl13_D_801666d8;
extern s32 D_800e13f0[];
extern s32 ovl13_D_801666e8;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern s32 func_8006ab40(VECTOR *, VECTOR *, s32, s32);
extern s32 func_800339dc();
extern s32 func_80069f1c();
extern u32 func_80033144(Work_u29 *, Work_u29 *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_800331b8(void);
extern s32 func_80059e00(s32, s32);
extern s32 func_800341dc();
extern void func_80040e58(void *, MATRIX *);
extern void func_800424ec(MATRIX *, void *, MATRIX *);
extern s32 func_8006a42c();
void ovl13_80161e14(void *arg0);
void ovl13_80164af0(void *arg0, s32 arg1);
void ovl13_80164b50(void *arg0, s32 arg1);
void ovl13_80165bc4(Obj_ovl13_80165bc4 *arg0);
void ovl13_80165c58(void *arg0, s8 arg1, s8 arg2);
void ovl13_80165c68(void *arg0, s8 arg1);
void ovl13_80165c74(void *arg0);
void ovl13_80165da8(Work_u12 *arg0);
void ovl13_80165f80(void *arg0);
void ovl13_80165ff0(s32 arg0);
void ovl13_8016601c(void *arg0);
void ovl13_8016608c(s32 arg0);
void ovl13_80166100(Obj_ovl13_80166100 *arg0);
void ovl13_801661d8(Obj_ovl13_801661d8 *arg0, s32 arg1);
void ovl13_80166294(void *arg0, s16 arg1);
void ovl13_801662a8(void *arg0);

void ovl13_80161cf0(Work *arg0) {
    extern GState D_800c76b0;
    extern void (*ovl13_D_80166570[])(Work *, s32, s32);

    VECTOR sp10;
    VECTOR sp20;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    sp10.vx = arg0->pos.vx;
    sp10.vy = arg0->pos.vy;
    sp10.vz = arg0->pos.vz;
    sp20.vx = D_800c76b0.pos.vx;
    sp20.vy = D_800c76b0.pos.vy;
    sp20.vz = D_800c76b0.pos.vz;
    if (func_8006ab40(&sp10, &sp20, 0x8400, 0) != 0) {
        arg0->f2C6 &= ~2;
    } else {
        arg0->f2C6 |= 2;
    }
    if (arg0->f28C < 0x384U) {
        arg0->f134 = -0x15E;
    } else {
        arg0->f134 = 0;
    }
    ovl13_D_80166570[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl13_80161e14(arg0);
    ovl13_8016601c(arg0);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
}

void ovl13_80161e14(void *arg0) {
    s32 temp_a1;
    s32 temp_lo;

    if ((*(u8 *)((s8 *)(arg0) + (4))) != 7) {
        temp_a1 = (*(s16 *)((s8 *)(arg0) + (0x25E))) - (*(s32 *)((s8 *)(arg0) + (0x2C)));
        if ((temp_a1 - 0xFA) > 0) {
            temp_lo = 0x57E40 / (s32) ((s32) (temp_a1 + 0x60E) >> 1);
            (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = (s32) (temp_lo | (temp_lo << 0x10));
            return;
        }
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = 0x01900190;
    }
}

void ovl13_80161ea0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern S_c76b0 D_800c76b0;
    extern void (*ovl13_D_80166570[])(s32, s32, s32);

    s32 temp_s0;
    void *temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xA;
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2CC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x274))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x276))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    func_80089d54(arg0, arg1, arg2, 0x200);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 8;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
    temp_v0 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0);
    (*(s16 *)((s8 *)(temp_v0) + (0x134))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x136))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x138))) = 0x200;
    (*(s16 *)((s8 *)(temp_v0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x13A))) = 0x138;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x15E;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x212;
    ovl13_80166294(arg0, 0x15E);
    temp_s0 = arg0 + 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x12C;
    (*(s16 *)((s8 *)(arg0) + (0x25E))) = func_80069f1c(temp_s0, 0xFA, 0x400, 0);
    func_800339dc(arg0 + 0x208, 0, 0xC800C8, 0, temp_s0);
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x4000) {
        (*(u8 *)((s8 *)(arg0) + (4))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        (*(s8 *)((s8 *)(arg0) + (5))) = (s8) ((*(u8 *)((s8 *)(arg0) + (0x1AB))) & 0xF);
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C6))) | 1);
        ovl13_D_80166570[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, arg1, arg2);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
    }
    D_800c76b0.f182DC = ovl13_801662a8;
}

void ovl13_80162098(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_800653d0(void *, void *, u32, s32);
    extern u8 func_80065628(void);
    extern S_800c76b0 D_800c76b0;

    s32 flag = 0;

    if (arg0->f2BC == 0) {
        if ((func_80033604() & 0x1F) == 0) {
            arg0->f2BC = func_80033604() & 0x7F;
            arg0->f2BB = func_80065628();
        }
    }
    if (D_800c76b0.f19C72 < 0) {
        if (arg0->f2BD != 0) {
            if (arg0->f2BC != 0) {
                flag = 1;
            }
            arg0->f2BD--;
        }
    } else if (!(arg0->f2C6 & 0x40) && arg0->f2BC != 0) {
        flag = 1;
    }
    if (flag != 0) {
        func_800653d0(arg0, &D_800e1158, arg0->f2BB, 1);
        if (--arg0->f2BC == 0xFF) {
            arg0->f2BB = 0;
        }
    } else {
        func_800653d0(arg0, &D_800e1158, 0, 0);
    }
    if (arg0->f1AA & 0x80) {
        ovl13_D_80166608[arg0->f5](arg0);
        ovl13_D_80166644[arg0->f5](arg0, arg1, arg2);
    } else {
        ovl13_D_80166590[arg0->f5](arg0);
        ovl13_D_801665cc[arg0->f5](arg0, arg1, arg2);
    }
}

void ovl13_80162254(void *arg0) {
    extern S_c76b0_u4 D_800c76b0;

    s32 var_a1;
    u16 temp_v0;
    u32 temp_a2;

    var_a1 = 0;
    if ((D_800c76b0.f19C72 >= 0) || (*(s8 *)((s8 *)arg0 + 0x2BD) > 0) || (*(u32 *)((s8 *)arg0 + 0x28C) >= 0x708U)) {
        temp_a2 = *(u32 *)((s8 *)arg0 + 0x28C);
        if (temp_a2 < 0x709U) {
            var_a1 = 1;
        }
        if ((D_800c76b0.f19A7A & 4) && (temp_a2 < 0x1519U)) {
            var_a1 = 1;
        }
        if (D_800c76b0.f19A7A & 1) {
            var_a1 = 1;
        }
        if (*(u16 *)((s8 *)arg0 + 0x2C6) & 1) {
            temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
            *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
            if ((s16)temp_v0 == -1) {
                var_a1 = 1;
            }
        }
        if (var_a1 != 0) {
            ovl13_80165c68(arg0, 1);
        }
    }
}

void ovl13_80162340(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, Work_u5 *);
    extern s32 func_80089d54(Work_u5 *, s32, s32, s32);

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f2B5 = (func_80033604() & 0xFF) % 100U;
        arg0->st.b.f06 = 7;
        break;
    case 1:
        arg0->f1E8.w = (((u8)((func_80033604() & 0xFF) % 5U)) << 16) + 0x700;
        arg0->f2B5 = 5;
        arg0->st.b.f06 = 10;
        break;
    case 2:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 8;
        break;
    case 3:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 9;
        break;
    case 4:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 11;
        break;
    case 5:
        arg0->f1E8.w = (((u8)((func_80033604() & 0xFF) % 7U)) << 16) + 0x02000700;
        arg0->st.b.f06 = 8;
        break;
    case 6:
        arg0->f1E8.w = 0x0A000700;
        arg0->f2B5 = ((func_80033604() & 0xFF) % 5U) + 15;
        arg0->st.b.f06 = 13;
        arg0->f2C0 = arg0->f28;
        arg0->f2C2 = arg0->f30;
        break;
    case 7:
        if (arg0->f2B5 == 0) {
            arg0->f2B4 = (func_80033604() & 0xFF) % 7U;
            if (arg0->f2B4 == 6) {
                if (!(func_80033604() & 0xF)) {
                    arg0->st.b.f06 = 6;
                } else {
                    arg0->st.b.f06 = 0;
                }
            } else {
                arg0->st.b.f06 = arg0->f2B4;
            }
        }
        arg0->f2B5--;
        break;
    case 9:
        if (func_80089d54(arg0, arg1, arg2, 0x10200)) {
            arg0->st.b.f06 = 0;
        }
        break;
    case 10:
        if (--arg0->f2B5 == 0xFF && !(arg0->f2C6 & 0x20) && (func_80033604() & 1)) {
            func_80077d18(6, arg0);
        }
    case 8:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 0;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 12;
            arg0->f2B5 = (func_80033604() & 0xFF) % 100U;
        }
        break;
    case 12:
        if (arg0->f2B5 == 0) {
            arg0->st.b.f06 = 3;
        }
        arg0->f2B5--;
        break;
    case 13:
        func_80089d54(arg0, arg1, arg2, 0x10200);
        ovl13_80165bc4(arg0);
        if (arg0->f1E8.b.b1 == arg0->f2B5) {
            arg0->st.b.f06 = 14;
            arg0->f1E8.w = ((0x27 - arg0->f2B5) << 16) + 0x0A000700;
        }
        break;
    case 14:
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 0;
            arg0->f28 = arg0->f2C0;
            arg0->f30 = arg0->f2C2;
        } else {
            ovl13_80165bc4(arg0);
        }
        break;
    }
}

void ovl13_80162720(void) {

}

void ovl13_80162728(void *arg0) {
    extern s32 func_80033604();

    u8 temp_v0;
    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (func_80033604() & 7);
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
                ovl13_80165c68(arg0, 3);
            } else {
                ovl13_80165c68(arg0, 2);
            }
        }
        break;
    }
}

void ovl13_801627b4(void) {

}

void ovl13_801627bc(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u9 *, s32, s32);
    extern void func_80032dbc(Work_u9 *, s32, s32, s32);
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, Work_u9 *);
    extern s32 func_80089d54(Work_u9 *, s32, s32, s32);
    extern GState_u9 D_800c76b0;

    s32 pad[2];
    s32 r;

    switch (arg0->f06) {
    case 0:
        r = func_80033604() & 7;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        arg0->f1E8 = (r << 16) + 0x07000700;
        arg0->f2B9 = 0;
        arg0->f1E0 = (func_80033604() & 0x1F) + 0x64;
        arg0->f1E2 = -10;
        arg0->f2B5 = 9 - r;
        arg0->f2B4 = 1;
        arg0->f06 = 5;
        arg0->f2C6 |= 1;
        goto case_5;
    case 1:
        arg0->f1E2 = -0x50;
        arg0->f2B5 = 6;
        arg0->f2B4 = 2;
        arg0->f06 = 5;
        goto case_5;
    case 2:
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E2 = -0x3C;
        arg0->f2B5 = 4;
        arg0->f2B4 = 3;
        arg0->f06 = 5;
        goto case_5;
    case 3:
        arg0->f1E2 = -0x64;
        arg0->f2B5 = 9;
        arg0->f2B4 = 4;
        arg0->f06 = 5;
        goto case_5;
    case 4:
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        arg0->f1E2 = -0x50;
        arg0->f2B5 = 0xFF;
        arg0->f06 = 5;
    case 5:
    case_5:
        if (--arg0->f2B5 == 0) {
            arg0->f06 = arg0->f2B4;
        }
        if (func_80033604() & 1) {
            s32 ax = arg0->f28;
            s32 x = D_800c76b0.f19AA8 - ax;
            s32 az = arg0->f30;
            func_80032dbc(arg0, x, D_800c76b0.f19AB0 - az, 0x20);
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        }
        func_80032bd8(arg0, 0, 0);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0++;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            ovl13_80165c68(arg0, 4);
        }
        break;
    }
}

void ovl13_80162a48(void) {

}

void ovl13_80162a50(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u11 *, s32, s32);
    extern void func_80032dbc(Work_u11 *, s32, s32, u8);
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, Work_u11 *);
    extern s32 func_80089d54(Work_u11 *, s32, s32, s32);
    extern GState_u11 D_800c76b0;

    switch (arg0->f06) {
    case 0:
        arg0->f1AA &= ~0x40;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x06000700;
        arg0->f2B9 = 0;
        arg0->f1E0 = (func_80033604() & 7) + 0x3C;
        arg0->f2B5 = 0xC;
        arg0->f1E2 = 0;
        arg0->f2B6 = 0;
        arg0->f2B4 = 1;
        arg0->f06 = 2;
        arg0->f2C6 |= 1;
        goto case_2;
    case 1:
        arg0->f00 &= ~8;
        arg0->f26F &= ~0x80;
        arg0->f1E0 = (func_80033604() & 7) | 0x50;
        arg0->f1E2 = 0x50;
        arg0->f2B5 = 0xFF;
        arg0->f2B6 = 0x20;
        arg0->f06 = 2;
    case 2:
    case_2:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f2B6);
        func_80032bd8(arg0, 0, 0);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0++;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 3;
        }
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = arg0->f2B4;
        }
        break;
    case 3:
        ovl13_80165c68(arg0, 4);
        break;
    }
}

void ovl13_80162c40(void *arg0) {
    extern s32 func_80033604();
    extern GlobalC76B0 D_800c76b0;

    if (*(u32 *)((u8 *)arg0 + 0x28C) >= 0x1C21U) {
        if (func_80033604() & 1) {
            ovl13_80165c68(arg0, 7);
        } else {
            ovl13_80165c68(arg0, 8);
        }
    }
    if (!(func_80033604() & 0xF)) {
        *(s16 *)((u8 *)arg0 + 0x1F4) = func_80033604() & 0x3F;
        if (D_800c76b0.f_19CDE - 0xE10 < *(s32 *)((u8 *)arg0 + 0x2C)) {
            ovl13_80165c68(arg0, 5);
        } else {
            ovl13_80165c68(arg0, 6);
        }
    }
    ovl13_80165c74(arg0);
    if (D_800c76b0.f_19C72 < 0 && *(s8 *)((u8 *)arg0 + 0x2BD) <= 0) {
        ovl13_80165ff0(arg0);
    } else {
        ovl13_80165da8(arg0);
        ovl13_80165f80(arg0);
    }
}

void ovl13_80162d54(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80032dbc();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        if (func_80033604() & 1) {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
            *(u8 *)((u8 *)arg0 + 0x2B4) = 2;
        } else {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x04000700;
            if (!(func_80033604() & 7)) {
                ovl13_801661d8(arg0, 1);
            }
            *(u8 *)((u8 *)arg0 + 0x2B4) = 3;
        }
        *(u8 *)((u8 *)arg0 + 0x2B5) = func_80033604() & 0x1F;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(u8 *)((u8 *)arg0 + 6) = 1;
    case 1:
        func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x20);
        func_80032bd8(arg0, 0, 0);
        if (*(s16 *)((u8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += *(u8 *)((u8 *)arg0 + 0x2B4);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--(*(u8 *)((u8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
}

void ovl13_80162e84(Work_u14 *arg0) {
    extern GState_u14 D_800c76b0;

    if (arg0->f2C < D_800c76b0.f19CDE - 0x12C0) {
        ovl13_80165c68(arg0, 4);
    }
    if (--arg0->f1F4 == -1) {
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165c74(arg0);
    if (D_800c76b0.f19C72 < 0 && arg0->f2BD <= 0) {
        ovl13_80165ff0(arg0);
        return;
    }
    ovl13_80165da8(arg0);
    ovl13_80165f80(arg0);
}

void ovl13_80162f48(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80032dbc();
    extern s32 func_80089d54();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x28;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 9U;
        }
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        func_80032bd8(arg0, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0x12C) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E0))) + 2);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        return;
    }
}

void ovl13_8016302c(void *arg0) {
    extern GlobalC76B0 D_800c76b0;

    if (D_800c76b0.f_19CDE - 0x708 < *(s32 *)((u8 *)arg0 + 0x2C)) {
        ovl13_80165c68(arg0, 4);
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165c74(arg0);
    if (D_800c76b0.f_19C72 < 0 && *(s8 *)((u8 *)arg0 + 0x2BD) <= 0) {
        ovl13_80165ff0(arg0);
    } else {
        ovl13_80165da8(arg0);
        ovl13_80165f80(arg0);
    }
}

void ovl13_801630f0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80032dbc();
    extern s32 func_80089d54();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000700;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xFU;
        }
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        func_80032bd8(arg0, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0x12C) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E0))) + 1);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        return;
    }
}

void ovl13_801631d4(void) {

}

void ovl13_801631dc(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u19 *, s32, s32);
    extern void func_80032dbc(Work_u19 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, Work_u19 *);
    extern s32 func_80089d54(Work_u19 *, s32, s32, s32);
    extern GState_u19 D_800c76b0;

    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000700;
        arg0->f1E0 = 0x32;
        arg0->f1E2 = 0x78;
        arg0->f2B9 = 0;
        arg0->f2B5 = 0;
        arg0->f04.b.b2 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            if (func_80033604() & 1) {
                func_80077d18(1, arg0);
            }
            arg0->f2B5 = 0xF;
        }
        sv.vx = arg0->f28;
        sv.vy = arg0->f2C;
        sv.vz = arg0->f30;
        func_80032bd8(arg0, 0, 0);
        {
            s32 y = arg0->f25E - 0xFA;
            if (arg0->f2C - y >= -0x12B) {
                arg0->f04.b.b2 = 2;
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f1E8 = 0x0A000700;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E0 = 0x32;
        arg0->f1E2 = 0xF;
        arg0->f2B5 = 0xF;
        arg0->f2B4 = 3;
        arg0->f04.b.b2 = 5;
        goto lbl_5;
    case 3:
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f2B5 = 5;
        arg0->f2B4 = 4;
        arg0->f04.b.b2 = 5;
        goto lbl_5;
    case 4:
        arg0->f1E0 = 0xA;
        arg0->f2B5 = 0xFF;
        arg0->f1E2 = 0;
        arg0->f04.b.b2 = 5;
        arg0->f2C = arg0->f25E - 0xFA;
    case 5:
    lbl_5:
        if (--arg0->f2B5 == 0) {
            arg0->f04.b.b2 = arg0->f2B4;
        }
        sv.vx = arg0->f28;
        sv.vy = arg0->f2C;
        sv.vz = arg0->f30;
        func_80032bd8(arg0, 0, 0);
        if (arg0->f2C > arg0->f25E - 0xFA) {
            arg0->f2C = arg0->f25E - 0xFA;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E0 = 0xA;
            arg0->f04.b.b2 = 6;
            arg0->f1E8 = 0x08000700;
        }
        break;
    case 6:
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x60);
        func_80032bd8(arg0, 0, 0);
        arg0->f2C = arg0->f25E - 0xFA;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (D_800c76b0.f19C72 < 0 && arg0->f2BD <= 0) {
                ovl13_80165c68(arg0, 0);
            } else {
                arg0->f1F4 = (func_80033604() & 0xFF) * 2;
                ovl13_80165c68(arg0, 2);
            }
        }
        break;
    }
}

void ovl13_801634ec(void *arg0) {

    ovl13_80165f80(arg0);
}

void ovl13_80163508(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80032dbc();
    extern s32 func_80032e74();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 pad[2];
    s32 var_s1;
    s8 temp_v0;
    s8 temp_v0_2;
    u8 *var_s2;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (func_80033604() & 0x3F);
        (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        var_s2 = (u8 *)arg0 + 0x2B4;
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) - 1;
        var_s2[2] = temp_v0;
        if ((temp_v0 & 0xFF) == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0xEU;
        }
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
        var_s1 = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (s8) (*(u8 *)((s8 *)(arg0) + (0x2B4))));
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if ((func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60) == 0) || (temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1, var_s2[1] = temp_v0_2, ((temp_v0_2 & 0xFF) == 0xFF))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            ovl13_80165c68(arg0, 4);
        }
        break;
    }
}

void ovl13_8016367c(void) {

}

void ovl13_80163684(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032dbc();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (func_80033604() & 0xF);
            ovl13_80165c68(arg0, 0);
        }
        return;
    }
}

void ovl13_80163738(void) {

}

void ovl13_80163740(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    SVECTOR sp10;
    s32 tmp;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        func_80077d18(3, arg0);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x09000700;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x2C0) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B9) = 0;
        *(u8 *)((s8 *)arg0 + 6) = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
        }
    case 2:
        *(s16 *)((s8 *)arg0 + 0x2C0) += 0x14;
        *(s32 *)((s8 *)arg0 + 0x2C) += *(s16 *)((s8 *)arg0 + 0x2C0);
        sp10.vx = *(s16 *)((s8 *)arg0 + 0x2A);
        sp10.vy = *(s16 *)((s8 *)arg0 + 0x2E);
        sp10.vz = *(s16 *)((s8 *)arg0 + 0x32);
        tmp = *(s16 *)((s8 *)arg0 + 0x25E) - 0xFA;
        if (tmp < *(s32 *)((s8 *)arg0 + 0x2C)) {
            func_80077d18(5, arg0);
            *(s32 *)((s8 *)arg0 + 0x2C) = tmp;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000700;
            *(u8 *)((s8 *)arg0 + 0x2B5) = func_80033604() & 0xF;
            *(s16 *)((s8 *)arg0 + 0x68) = 0;
            *(u8 *)((s8 *)arg0 + 6) = 3;
        }
        break;
    case 3:
        if (--(*(u8 *)((s8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        *(u8 *)((s8 *)arg0 + 0x1E9) -= 1;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            ovl13_80165c58(arg0, 1, 9);
        }
        break;
    }
}

void ovl13_801638e0(void *arg0) {
    extern s32 func_80032e74();
    extern S_c76b0_u26 D_800c76b0;

    if ((func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x60) != 0) || !((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 2)) {
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165f80(arg0);
}

void ovl13_8016394c(Work_u27 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u27 *, s32, s32);
    extern void func_80032dbc(Work_u27 *, s32, s32, s32);
    extern s32 func_80033604(void);
    extern s32 func_80065628(void);
    extern void func_80077d18(s32, Work_u27 *);
    extern s32 func_80089d54(Work_u27 *, s32, s32, s32);
    extern GState_u27 D_800c76b0;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04000700;
        {
            s16 t = D_800c76b0.f19CDE - 0xA8C;
            s32 d = t - arg0->f2C;
            do { arg0->f2C0 = t; } while (0);
            if (d < 0) {
                arg0->f2B4 = 0;
            } else {
                arg0->f2B4 = 1;
            }
        }
        arg0->f1E2 = 0;
        arg0->f2B5 = 0;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            func_80077d18(1, arg0);
            arg0->f2B6 = 0xE;
        }
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x60);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0 += 5;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f2B4 == 0) {
            if (arg0->f2C > arg0->f2C0) {
                arg0->f2C -= 0x28;
            }
        } else {
            if (arg0->f2C < arg0->f2C0) {
                arg0->f2C += 0x28;
            }
        }
        if (arg0->f0D == 0) {
            s32 c0 = arg0->f2C0;
            if (c0 - arg0->f2C > -0x168 && c0 - arg0->f2C < 0x168) {
                if (arg0->f1E0 >= 0xE7) {
                    ovl13_80165c68(arg0, 0xC);
                    return;
                }
                arg0->f2BC = func_80033604() & 0x7F;
                arg0->f2BB = func_80065628();
                ovl13_80165c68(arg0, 8);
                return;
            }
            if ((((u32)arg0) << 1) & 1U) {
                c0 = arg0->f2C0;
                arg0->f2C0 = c0;
            }
        } else {
            func_80032bd8(arg0, 0, 0);
        }
        break;
    }
}

void ovl13_80163b44(void *arg0) {

    ovl13_80165f80(arg0);
}

void ovl13_80163b60(Work_u29 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032e74(Work_u29 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, Work_u29 *);
    extern s32 func_80089d54(Work_u29 *, s32, s32, s32);
    extern Work_u29 D_800e1130;

    SVECTOR_u29 sv;
    s32 y;

    switch (arg0->f06) {
    case 0:
        if ((u8)func_80033144(arg0, &D_800e1130) != 0) {
            ovl13_80165c58(&D_800e1130, 2, 1);
        } else {
            ovl13_80165c58(&D_800e1130, 2, 0);
        }
        func_80052bd0(4, 0);
        func_80052c6c(0xA, 0x96, 0);
        func_80077d18(4, arg0);
        arg0->f1E8.w = 0x09000700;
        arg0->f1E2 = 0;
        arg0->f1E0 = 0;
        arg0->f2BA = 0;
        arg0->f2C0 = 0;
        arg0->f06 = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        arg0->f2C0 += 0x14;
        arg0->f2C += arg0->f2C0;
        sv.vx = arg0->f2A;
        sv.vy = (u16)(arg0->f2C & 0xFFFF);
        sv.vz = arg0->f32;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2C = y;
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = func_80033604() & 0xF;
            arg0->f06 = 3;
        }
        break;
    case 3:
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f1E8.b.b1--;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x400) == 0) {
                ovl13_80165c68(arg0, 9);
            } else {
                arg0->f1F4 = func_80033604() & 0xF;
                ovl13_80165c68(arg0, 0);
            }
        }
        break;
    }
}

void ovl13_80163d90(void *arg0) {
    extern s32 func_80032e74();
    extern S_800c76b0_u30 D_800c76b0;

    if ((func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0xC0) != 0) || !((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 2)) {
        ovl13_80166294(arg0, 0x15E);
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165f80(arg0);
}

void ovl13_80163e08(Work_u31 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u31 *, s32, s32);
    extern void func_80032dbc(Work_u31 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u31 *);
    extern void func_80089d54(Work_u31 *, s32, s32, s32);
    extern GState_u31 D_800c76b0;

    s32 d;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04000700;
        arg0->f2C0 = D_800c76b0.f19CDE - ((D_800c76b0.f19A5C >= 0) ? 0xB40 : 0xA8C);
        if (arg0->f2C0 - arg0->f2C < 0) {
            arg0->f2B4 = 0;
        } else {
            arg0->f2B4 = 1;
        }
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f64 = 0;
        arg0->f68 = 0;
        arg0->f2B5 = 0;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            func_80077d18(1, arg0);
            arg0->f2B6 = 0xE;
        }
        if (arg0->f2C6 & 4) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x60);
            if (arg0->f1E0 < 0x12C) {
                arg0->f1E0 += 4;
            }
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x180);
            if (arg0->f1E0 < 0x12C) {
                arg0->f1E0 += 0xC;
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        d = arg0->f2C0 - arg0->f2C;
        if (d < -0x3C || d > 0x3C) {
            if (d < -0x3C) {
                arg0->f2C -= 0x3C;
            } else if (d > 0x3C) {
                arg0->f2C += 0x3C;
            }
        }
        if (arg0->f28C < 0x384U) {
            ovl13_80166294(arg0, 0x64);
        }
        if (arg0->f28C < 0x28AU) {
            d = arg0->f2C0;
            if (d - arg0->f2C > -100 && d - arg0->f2C < 100) {
                ovl13_80165c68(arg0, 0xE);
            }
        } else {
            func_80032bd8(arg0, 0, 0);
        }
        break;
    }
}

void ovl13_80164038(void *arg0) {

    ovl13_80165f80(arg0);
}

void ovl13_80164054(Work_u33 *arg0, s32 arg1, s32 arg2) {
    extern void func_80037780(u32, s32, void *, SVECTOR_u33 *);

    extern void func_80032dbc(Work_u33 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_80065628(void);
    extern void func_80077d18(s32, Work_u33 *);
    extern void func_80089d54(Work_u33 *, s32, s32, s32);
    extern GameState D_800c76b0;
    extern s32 D_800e1130;

    SVECTOR_u33 pos;
    s32 r;

    if (D_800c76b0.s18000.f1C72 <= 0) {
        arg0->f2B4[0] = 0;
    } else {
        arg0->f2B4[0] = 1;
    }

    switch (arg0->f06) {
    case 0:
        if (D_800c76b0.s18000.f1C72 < 0) {
            goto case_5;
        }
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f64 = 0;
        arg0->f68 = 0;
        if (arg0->f2C6 & 4) {
            ovl13_8016608c(8);
            ovl13_8016608c(0x40);
            ovl13_80165c58(&D_800e1130, 5, 0);
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CA4 = arg0->f224;
            D_800c76b0.s18000.f1CA8 = arg0->f228;
        }
        arg0->f2C = arg0->f2C0;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
        arg0->f1E8 = 0x05000700;
        arg0->f2B4[1] = 0x64;
        arg0->f1E0 = 0x12C;
        arg0->f2B4[2] = 0;
        arg0->f06 = 1;
    case 1:
        if (arg0->f2C6 & 4) {
            func_80052bd0(6, 0);
            func_80052c6c(4, 0x96, 1);
            pos.vx = arg0->f2A;
            pos.vy = *(u16 *)((u8 *)arg0 + 0x2E) + 0x1F4;
            pos.vz = arg0->f32;
            func_80037780(0x11000, arg0->f66, &D_800e9028, &pos);
            if (!(func_80033604() & 3)) {
                ovl13_801661d8(arg0, 1);
            }
            func_80077d18(2, arg0);
            r = func_80059e00(5, arg0->f2B4[0]);
            if (r == 1) {
                goto case_5;
            }
            if (r == 2) {
                ovl13_8016608c(0x80);
                goto case_5;
            }
        } else {
            if (!(func_80033604() & 7)) {
                ovl13_801661d8(arg0, 1);
            }
        }
        arg0->f2B4[3] = 4;
        arg0->f06 = 2;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        {
            u8 *p = arg0->f2B4;
            if ((p[3] = arg0->f2B4[3] - 1) == 0xFF) {
                arg0->f2C0 = 0x96;
                arg0->f2B4[3] = p[2] = (func_80033604() & 7) + 2;
                arg0->f06 = 3;
            }
        }
        break;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        arg0->f2C -= arg0->f2C0;
        arg0->f2C0 -= 0xF;
        if (--arg0->f2B4[2] == 0xFF) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        arg0->f2C0 += 0xF;
        arg0->f2C += arg0->f2C0;
        if (--arg0->f2B4[3] == 0xFF) {
            arg0->f1E8 = 0x05000700;
            arg0->f06 = 1;
            arg0->f2B4[2] = 7;
        }
        break;
    case 5:
    case_5:
        arg0->f2BC = func_80033604() & 0x7F;
        arg0->f2BB = func_80065628();
        ovl13_80165c68(arg0, 4);
        if (arg0->f2C6 & 4) {
            ovl13_80166294(arg0, 0x15E);
            ovl13_8016608c(0x10);
            D_800c76b0.s18000.f1A86 = 3;
        }
        break;
    }
}

s32 ovl13_80164490(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_800653d0();

    func_800653d0(arg0, (s32) &D_800e1158, 0, 0);
    return ((s32 (*)(s32, s32, s32)) (&ovl13_D_80166680)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl13_80164504(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s16);
    extern s32 func_80032d14(s16, s16, s16, s16);
    extern s32 func_80032e74(void *, s16, s16, s32);
    extern u32 func_80033604(void);
    extern void func_80035b84(void *);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GState_u35 D_800c76b0;

    SVec sv;
    s32 tmp;

    switch (arg0->f06) {
    case 0:
        func_80077d18(3, arg0);
        arg0->f1E8.word = 0x09000700;
        arg0->f1E2 = 0;
        arg0->f1E0 = 0;
        arg0->sub.f05 = 0;
        arg0->sub.f0C = 0;
        tmp = (s16)func_80032d14(D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f28, arg0->f30);
        arg0->sub.f0E = tmp - arg0->f66;
        D_800c76b0.f18288->f1E0 = 0x64;
        if (func_80033604() & 1) {
            arg0->sub.f10 = 0xC8;
        } else {
            arg0->sub.f10 = -0xC8;
        }
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 1) | 2);
        arg0->sub.f01 = 3;
        arg0->sub.f02 = 3;
        arg0->f06 = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        {
            u8 *p = (u8 *)arg0 + 0x2B4;
            s8 t;
            t = arg0->sub.f01 - 1;
            p[1] = t;
            if ((t & 0xFF) == 0xFF) {
                ovl13_801661d8(arg0, 1);
            }
            t = arg0->sub.f02 - 1;
            p[2] = t;
            if ((t & 0xFF) == 0xFF) {
                ovl13_801661d8(arg0, 1);
            }
        }
        arg0->sub.f0C += 0x14;
        arg0->f2C += arg0->sub.f0C;
        func_80032b5c(D_800c76b0.f18288, arg0->sub.f0E);
        if (arg0->sub.f10 < 0) {
            if (arg0->f68 >= -0x7FF) {
                arg0->f68 += arg0->sub.f10;
            }
        } else {
            if (arg0->f68 < 0x800) {
                arg0->f68 += arg0->sub.f10;
            }
        }
        sv.x = arg0->f28;
        sv.y = arg0->f2C;
        sv.z = arg0->f30;
        tmp = arg0->f25E - 0xFA;
        if (tmp < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2C = tmp;
            arg0->f1E8.word = 0x0B000700;
            arg0->sub.f01 = func_80033604() & 0xF;
            arg0->f68 = 0;
            if (arg0->f1F2 < 0) {
                arg0->sub.f01 = 0xB;
                func_80035b84(arg0);
                arg0->f06 = 5;
            } else {
                arg0->f06 = 3;
            }
        }
        break;
    case 3:
        if (--arg0->sub.f01 == 0xFF) {
            arg0->f06 = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f1E8.b.f1E9--;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x400) != 0) {
                ovl13_80165c58(arg0, 1, 9);
            } else {
                arg0->f1F4 = func_80033604() & 0xF;
                ovl13_80165c58(arg0, 1, 0);
            }
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->sub.f01 == 0xFF) {
            ovl13_80165c58(arg0, 7, 0);
        }
        break;
    }
}

void ovl13_80164890(Work_u36 *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern u8 func_80033604(void);
    extern void func_80035b84(Work_u36 *);
    extern GState_u36 D_800c76b0;

    s32 pad[2];
    s32 ang;
    u32 r;

    arg0->f1E2 = 0;
    ang = func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, arg0->f2A, arg0->f32);
    r = func_80033604();
    ovl13_80164af0(&arg0->f234[0], ang);
    if (r & 1) {
        ovl13_80164af0(&arg0->f234[1], ang);
        ovl13_80164af0(&arg0->f234[2], ang);
    } else {
        ovl13_80164b50(&arg0->f234[1], ang);
        ovl13_80164b50(&arg0->f234[2], ang);
    }
    if (r & 2) {
        ovl13_80164af0(&arg0->f234[3], ang);
        ovl13_80164af0(&arg0->f234[4], ang);
        ovl13_80164af0(&arg0->f234[5], ang);
    } else {
        ovl13_80164b50(&arg0->f234[3], ang);
        ovl13_80164b50(&arg0->f234[4], ang);
        ovl13_80164b50(&arg0->f234[5], ang);
    }
    if (r & 4) {
        ovl13_80164af0(&arg0->f234[6], ang);
        ovl13_80164af0(&arg0->f234[7], ang);
        ovl13_80164af0(&arg0->f234[8], ang);
    } else {
        ovl13_80164b50(&arg0->f234[6], ang);
        ovl13_80164b50(&arg0->f234[7], ang);
        ovl13_80164b50(&arg0->f234[8], ang);
    }
    ovl13_80164af0(&arg0->f234[9], ang);
    ovl13_80164af0(&arg0->f234[10], ang);
    if (r & 8) {
        ovl13_80164af0(&arg0->f234[11], ang);
    } else {
        ovl13_80164b50(&arg0->f234[11], ang);
    }
    if (r & 0x10) {
        ovl13_80164af0(&arg0->f234[12], ang);
    } else {
        ovl13_80164b50(&arg0->f234[12], ang);
    }
    ovl13_80166100(arg0);
    ovl13_80166100(arg0);
    ovl13_80166100(arg0);
    ovl13_801661d8(arg0, (func_80033604() & 3) | 8);
    func_80035b84(arg0);
    ovl13_80165c58(arg0, 7, 1);
}

void ovl13_80164af0(void *arg0, s32 arg1) {
    extern S_800c76b0_u37 D_800c76b0;

    if (D_800c76b0.f21962 & 8) {
        (*(s32 *)(arg0)) |= 0x4A;
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0xA;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = (s16) arg1;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13C))) = -0x64;
    (*(s32 *)((s8 *)(arg0) + (0x60))) = 0x101040;
}

void ovl13_80164b50(void *arg0, s32 arg1) {
    extern s32 func_80033604();
    extern S_800c76b0_u38 D_800c76b0;

    if (D_800c76b0.unk21962 & 8) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x1062);
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x28))) = (s16) (arg1 + ((func_80033604() & 0xFF) * 4));
    (*(s16 *)((s8 *)(arg0) + (0x11E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C))) = (s16) ((func_80033604() & 0x7F) + 0x64);
    (*(s16 *)((s8 *)(arg0) + (0x2A))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x111))) = 0x14;
    (*(s16 *)((s8 *)(arg0) + (0x2E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x30))) = (s16) ((func_80033604() & 0xFF) * 0x10);
    (*(s16 *)((s8 *)(arg0) + (0x32))) = 0;
}

void ovl13_80164bfc(Work_u39 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80035b84(Work_u39 *);
    extern void func_80077d18(s32, Work_u39 *);
    extern s32 func_80089d54(Work_u39 *, s32, s32, s32);

    s32 pad[2];
    s32 y;

    switch (arg0->f06) {
    case 0:
        func_80035b84(arg0);
        func_80077d18(3, arg0);
        ovl13_80166294(arg0, 0x64);
        arg0->f1F2 = -1;
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 3) + 3);
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        arg0->f28 += arg0->f1E0;
        arg0->f2C += arg0->f1E2;
        arg0->f30 += arg0->f1E4;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            arg0->f2B5 = 8;
            arg0->f2C = y;
            arg0->f68 = 0;
            arg0->f06 = 3;
        }
        if (arg0->f1AC & 1) {
            if (arg0->f00 & 0x4000) {
                arg0->f64 = ((func_80033604() & 1) << 11) + 0x400;
                arg0->f66 = (func_80033604() & 0xFF) * 0x10;
                arg0->f68 = 0;
            } else {
                arg0->f68 = ((func_80033604() & 1) << 11) + 0x400;
                arg0->f64 = (func_80033604() & 0xFF) * 0x10;
                arg0->f66 = 0;
            }
            arg0->f1E8.w = 0x04000000;
            arg0->f1E8.b.b1 = 3;
            func_80089d54(arg0, arg1, arg2, 0x200);
            ovl13_80165c58(arg0, 7, 2);
        }
        break;
    case 3:
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        if (--arg0->f2B5 == 0xFF) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = 0xB;
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->f2B5 == 0xFF) {
            ovl13_80165c58(arg0, 7, 0);
        }
        break;
    case 5:
        break;
    }
}

void ovl13_80164ec8(Work_u40 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u40 *, s32);
    extern u32 func_80033604(void);
    extern void func_80035b84(Work_u40 *);
    extern void func_80077d18(s32, Work_u40 *);
    extern s32 func_80089d54(Work_u40 *, s32, s32, s32);
    extern GState_u40 D_800c76b0;

    s32 pad[2];
    s32 y;

    switch (arg0->f06) {
    case 0:
        func_80035b84(arg0);
        func_80077d18(3, arg0);
        ovl13_80166294(arg0, 0xA);
        arg0->f1F2 = -1;
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 3) + 5);
        {
            u16 ang = D_800c76b0.f19AE6;
            arg0->f1E0 = 0x258;
            arg0->f1E8 = 0x09000700;
            arg0->f06 = 1;
            arg0->f66 = ang;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        func_80032b5c(arg0, 0);
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2B5 = 0x10;
            arg0->f2C = y;
            arg0->f1E2 = 0;
            arg0->f06 = 3;
        }
        if (arg0->f1AC & 1) {
            func_80077d18(3, arg0);
            ovl13_80166100(arg0);
            arg0->f1E0 = 0x14;
            arg0->f1E2 = 0;
            arg0->f06 = 4;
            arg0->f66 += 0x800;
        }
        break;
    case 3:
        func_80032b5c(arg0, 0);
        arg0->f1E0 >>= 1;
        if (--arg0->f2B5 == 0xFF) {
            ovl13_80165c58(arg0, 7, 3);
        }
        break;
    case 4:
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        func_80032b5c(arg0, 0);
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            ovl13_80166294(arg0, 0x15E);
            func_80077d18(5, arg0);
            arg0->f2C = y;
            arg0->f1E2 = 0;
            ovl13_80165c58(arg0, 7, 3);
        }
        break;
    }
}

void ovl13_80165120(void) {

}

s32 ovl13_80165128(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_800653d0();

    func_800653d0(arg0, (s32) &D_800e1158, 0, 0);
    return ((s32 (*)(s32, s32, s32)) (&ovl13_D_801666cc)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void ovl13_8016519c(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0_u1 D_800c76b0;

    ovl13_80162340(arg0, arg1, arg2);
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
    extern s32 func_80032bd8();
    extern s32 func_80032dbc();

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
    extern s32 func_80032bd8();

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

void ovl13_80165850(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void func_80077d18(s32, Work_u1 *);
    extern void func_80089d54(Work_u1 *, s32, s32, s32);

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
    extern s32 func_80032e74(Work_u12 *, s32, s32, s32);

    extern u32 func_80033604(void);
    extern s8 func_80065628(void);
    extern GState_u1 D_800c76b0;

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
    extern s32 D_800e1130;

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
