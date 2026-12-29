/* Merged Pure-C TU: ovl01/game/ovl01_mod_195 (78 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct S174 {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s8 f4[0x18];
    u8 *f1C;
    u8 pad20[0x120];
    u8 **f140;
    u8 pad144[0x30];
} S174;
typedef struct {
    u8 pad0[1];
    s8 f1;
    s8 f2;
    u8 pad1[1];
    s8 f4[0x1C - 4];
    s32 f1c;
    u8 pad2[0xC0 - 0x20];
    u8 fc0[0x140 - 0xC0];
    void *f140;
    s32 f144[8];
} S6db28;
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad[0x172];
} Unk6dbf4;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad1[5];
    s8 f8[4];
    u8 pad2[0x10];
    u8 *f1C;
    u8 pad3[0x80];
    u16 fA0[4][4];
} Arg0;
typedef struct {
    u8 pad0[2];
    s8 f02;
    u8 pad1[5];
    u8 f08[4];
    u8 pad2[0x10];
    u8 *f1c;
} Arg6dda4;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;
typedef struct {
    u8 pad[0xD00C];
    u8 fd00c;
} G800fe288;
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 f4[4]; s8 f8[4]; u8 fC[4][4];
    u8 *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4];
} Script_6de20;
typedef struct { u8 f0, f1; s16 f2; s16 f4; } Cmd_6de20;
typedef struct { u8 f0; u8 f1; s16 f2; u8 f4; u8 f5; } ScriptOp;
typedef struct { u8 pad0[2]; s8 f2; u8 pad3; u8 f4[4]; u8 f8[4]; u8 fC[4][4]; ScriptOp *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4]; } ScriptCtx;
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 f4[4]; s8 f8[4]; u8 fC[4][4];
    u8 *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4];
} Script_6dfe4;
typedef struct { u8 f0; u8 f1; s16 f2; } Cmd_6dfe4;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    s8 f8[0x14];
    s32 f1C;
    s32 f20[4][4];
} Unk6e09c;
typedef struct {
    u8 pad0[2];
    s8 f02;
    u8 pad3;
    u8 f04[4];
    s8 f08[4];
    u8 f0c[4][4];
    u8 *f1c;
    u8 *f20[4][4];
    u8 *f60[4][4];
} S6e0d4;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    s8 f8[4];
    u8 padC[0x10];
    u8 *f1C;
    u8 *f20[4][4];
} Arg6e138;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg6e1bc;
typedef struct {
    u8 pad0[2];
    s8 f02;
    u8 pad3;
    u8 f04[4];
    u8 f08[4];
    u8 f0c[4][4];
    u8 *f1c;
    u8 pad20[0x40];
    u8 *f60[4][4];
} Arg6e270;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
} Cmd;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad1[1];
    u8 f4[4];
    u8 f8[4];
    u8 pad2[0x10];
    Cmd *f1C;
    u8 pad3[0xA0];
    s32 fC0[4][8];
    s32 *f140;
} Arg0_u27;
typedef struct {
    u8 f0[0x20];
} Slot;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3;
    s8 f4[4];
    s8 f8[4];
    u8 padC[0x10];
    u8 *f1C;
    u8 pad20[0xA0];
    Slot fC0[4];
    Slot *f140;
    u8 *f144[4];
} Arg;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[1];
    s8 f4[0x18];
    s32 f1C;
    u8 pad20[0x120];
    s32 *f140;
    s32 f144[8];
} Unk6e43c;
typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3;
    u8 unk4[4];
    s8 unk8[4];
    u8 unkC[4][4];
    s32 unk1C;
    u8 pad20[0x40];
    s32 unk60[4][4];
} S_6e48c;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
} S6e4d4;
typedef union {
    u16 h;
    u8 b[2];
} U6e4d4;
typedef struct { u8 pad[0x1C]; u8 *f1C; } Arg_u33;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Arg6e5d0;
typedef struct { u8 pad00[0x1C]; u8 *f1C; } ScdWork;
typedef struct { u8 op; u8 pad; u16 f2; s16 f4; } ScdOp;
typedef struct { u8 pad00[0x1C]; ScdOp *f1C; } ScdWork2;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0_u37;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
} Cmd6e79c;
typedef struct {
    u8 pad[0x1C];
    Cmd6e79c *f1C;
} Arg6e79c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Cmd6e7e4;
typedef struct {
    u8 pad[0x1C];
    Cmd6e7e4 *f1C;
} Arg6e7e4;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg6eb08;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} S6eb80;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6eb80Arg;
typedef struct {
    u8 pad0[0x19A3C];
    s32 unk19A3C;
    u8 pad1[0x215FC - 0x19A40];
    union {
        s16 s;
        u8 b[2];
    } unk215FC;
} S_800c76b0_u44;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg6ec58;
typedef struct {
    u8 pad0[2];
    u8 a;
    u8 b;
    u8 pad4[0x10];
} Entry20;
typedef struct {
    u8 pad0[0x28];
    Entry20 *f28;
} Sub_1827C;
typedef struct {
    u8 pad0[2];
    u8 f2;
} Sub_18294;
typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C *f1827C;
    u8 pad18280[0x14];
    Sub_18294 *f18294;
    u8 pad18298[0x17A4];
    u32 f19A3C;
} S_800c76b0_u46;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Arg_6ecc0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad[0x11];
} Elem6edb0;
typedef struct {
    u8 pad[0x28];
    Elem6edb0 *f28;
} Sub6edb0;
typedef struct {
    u8 pad[0x1827C];
    Sub6edb0 *f1827c;
} G800c76b0_u47;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg6edb0;
typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_800c76b0_u48;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0_u48;
typedef struct {
    u8 pad0[0x184B0];
    void *f184b0[256];
    u8 pad1[0x20F54 - 0x184B0 - 256 * 4];
    u8 f20f54;
} S6ee90;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6ee90Arg;
typedef struct {
    u8 pad0[0x184B0];
    void *f184b0[256];
    u8 pad1[0x20F54 - 0x184B0 - 256 * 4];
    u8 f20f54;
} S6eef4;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6eef4Arg;
typedef struct {
    u8 pad0[0x184B0];
    void *f184B0[256];
    u8 pad1[0x86A4];
    u8 f20F54;
} S_800c76b0_u51;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg6ef68;
typedef struct {
    u8 pad0[0x184B0];
    void *f184B0[256];
    u8 pad1[0x86A4];
    u8 f20F54;
} S_800c76b0_u52;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg6efcc;
typedef struct {
    u32 f0;
    u8 pad4[0x1DD];
    u8 f1E1;
    u8 pad1E2[0x186];
} Ent368;
typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[32];
    u8 pad18530[0x1D18];
    Ent368 f1A248[32];
    u8 pad20F48[0xC];
    u8 f20F54;
    u8 pad20F55[0x6A3];
    s16 f215F8;
} S_800c76b0_u53;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2[0x10];
    u16 f12;
    u8 f14;
    u8 f15;
} Cmd16;
typedef struct {
    u8 pad0[0x1C];
    Cmd16 *f1C;
} ScriptObj;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x16];
    u16 f1A;
    u8 f1C;
    u8 f1D;
} Cmd1E;
typedef struct {
    u8 pad0[0x1C];
    Cmd1E *f1C;
} Arg6f1b0;
typedef struct {
    u32 f00;
    u8 pad04[0x1DD];
    u8 f1E1;
    u8 pad1E2[0x368 - 0x1E2];
} Ent368_u54;
typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[64];
    u8 pad185B0[0x1A248 - 0x185B0];
    Ent368_u54 f1A248[32];
    u8 pad20F48[0x20F54 - 0x20F48];
    u8 f20F54;
    u8 pad20F55[0x215F8 - 0x20F55];
    s16 f215F8;
} GlobalC76B0;
typedef struct { s16 x; s16 y; s16 z; } Vec3s;
typedef struct { u8 f0; u8 f1; u8 pad2[0xA]; Vec3s fC; u8 pad12[2]; Vec3s f14; } Obj6f32c;
typedef struct { u8 pad0[0x184B0]; Obj6f32c *f184B0[256]; } S_800c76b0_u55;
typedef struct { u8 f0; s8 f1; u8 f2; u8 f3; s16 x; s16 y; s16 z; } Cmd6f32c;
typedef struct { u8 pad[0x1C]; Cmd6f32c *f1C; } Arg6f32c;
typedef struct {
    u8 pad[0x184B0];
    u8 *f184b0[256];
} S6f3b4G;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6f3b4Arg;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u16 f08;
    u16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
} ScriptCmd26;
typedef struct {
    u8 pad0[0x1C];
    ScriptCmd26 *pc;
} ScriptCtx_u57;
typedef struct {
    s32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[7];
    s32 f10;
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    u8 f44[0x20];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0xBC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x174];
    void *f360;
    u8 pad364[4];
} Omodel368;
typedef struct {
    u8 pad0[8];
    u8 f08[0x4C];
    s32 f54;
    u8 pad58[0x58];
} RoomEntryB0;
typedef struct {
    u8 pad0[0x30];
    RoomEntryB0 *f30;
} RoomPtr;
typedef struct {
    u8 pad0[0x1827C];
    RoomPtr *f1827C;
    u8 pad18280[0x1814];
    u8 f19A94[0x2A4];
    u8 *f19D38[0x144];
    Omodel368 omodels[32];
    Omodel368 *omodel_end;
} G800c76b0_u57;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x14];
    Omodel368 *f18;
} Entry1C;
typedef struct {
    Entry1C entries[30];
    u8 pad348[2];
    u8 count;
} G8010bc34;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_178;
typedef struct {
    u8 pad0[0x14];
    u8 f14[0x220];
    Part_178 *f234;
} Actor_6f740;
typedef struct {
    u8 pad0[0x44];
    u8 f44[0x324];
} Obj_368;
typedef struct {
    u8 pad0[0x19A80];
    Actor_6f740 f19A80;
    u8 pad19CB8[0x80];
    Actor_6f740 *f19D38[16];
    u8 pad19D78[0x4D0];
    Obj_368 f1A248[16];
} S_800c76b0_u58;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u16 pad6A;
    u8 pad6C[4];
    void *f70;
} Sub_154;
typedef struct {
    u8 f0, f1, f2, f3;
    s16 f4, f6, f8, fA, fC, fE;
} Cmd_16;
typedef struct {
    u8 pad0[0x1C];
    Cmd_16 *f1C;
    u8 pad20[0x134];
    Sub_154 *f154;
} Arg_6f740;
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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x38];
    MATRIX f38;
    u8 pad58[0x120];
} S_part;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x10];
    MATRIX f44;
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x1CA];
    S_part *f234;
    u8 pad238[0x130];
} S_ent;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
} S_cmd;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
} S_f154;
typedef struct {
    u8 pad0[0x1C];
    S_cmd *f1C;
    u8 pad20[0x134];
    S_ent *f154;
} S_arg0;
typedef struct {
    u8 pad0[0x19D38];
    S_ent *arr[64];
} S_800c76b0_u59;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x134];
    void *f154;
    s32 f158[6];
} Arg_6fb48;
typedef struct {
    u8 pad0[0x19D38];
    void *f19D38[16];
} S_800c76b0_u61;
typedef struct {
    u8 pad[0x368];
} Obj_368_u61;
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Cmd_u63;
typedef struct {
    u8 pad0[0x1C];
    Cmd_u63 *unk1C;
    u8 pad20[0x138];
    u16 unk158[256];
} S_arg0_u63;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 pad1[0x64 - 0x34];
    u16 f64;
    u16 f66;
    u16 f68;
} S6fd58Sub;
typedef struct {
    u8 pad0[0x1C];
    s32 f1c;
    u8 pad1[0x154 - 0x20];
    S6fd58Sub *f154;
    s16 f158;
    s16 f15a;
    s16 f15c;
    s16 f15e;
    s16 f160;
    s16 f162;
} S6fd58Arg;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S6fe44A;
typedef struct {
    u8 pad[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
} S6fe44B;
typedef struct {
    u8 pad0[0x1C];
    S6fe44A *f1c;
    u8 pad20[0x134];
    S6fe44B *f154;
} S6fe44Arg;
typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Cmd6fe74;
typedef struct {
    u8 pad[0x64];
    s16 f64;
    s16 f66;
    s16 f68;
} Dst6fe74;
typedef struct {
    u8 pad0[0x1C];
    Cmd6fe74 *f1C;
    u8 pad20[0x134];
    Dst6fe74 *f154;
} Arg6fe74;
typedef struct {
    u16 f00;
    u16 f02;
    s16 f04;
} S70120Cmd;
typedef struct {
    u8 pad0[0x1C];
    S70120Cmd *f1c;
    u8 pad1[0x154 - 0x20];
    s32 f154;
} S70120Obj;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x154 - 0x20];
    s32 f154;
} S7040c;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x134];
    s32 f154;
} S70474;

extern G800fe288 D_800fe288;
extern u8 *D_80114f2c[1];
extern u8 D_80114f3b;
extern u32 *D_80115090[];
extern u16 D_80115120;
extern u8 D_80114f35;
extern u8 D_800e9183;
extern s32 D_801150b0;
extern s32 D_80115118;
extern s32 (*D_80115290[])(u8 *, u8 *);
extern u8 *D_801152cc;
extern G8010bc34 D_8010bc34;
extern S_ent D_800e1130;
extern S_part *D_800e1364;
extern void *D_80132118[];

extern void func_8006d100(u8);
extern void func_8006d334(void);
extern void func_8006d384(void);
extern s32 func_8006d5dc();
extern void func_8006d628(u32, u32);
extern void func_80065034();
extern s32 func_8006d284();
extern void func_80083c14(s32);
extern s32 func_8004ac04(s32, s32, s32, u32);
extern s32 func_800837ac(s32, u32);
extern void func_8004f9f0(s32, void *);
extern void func_80050eb8(Omodel368 *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_800608c8(SVECTOR *, SVECTOR *);
extern s32 func_80032e74();
s32 func_8006e1bc(Arg6e1bc *arg0, u8 *arg1, u8 arg2);
void func_8006e838(u32 arg0, u16 *arg1, s32 arg2);
void func_8006ebec(s32 arg0);
void func_8006ff48(u8 *arg0, s32 arg1, s32 arg2);
s32 func_800701d8(u8 *arg0, s32 arg1);
void *func_800704e0(u8 *arg0, s32 arg1);

void func_8006da14(void) {
    extern s32 (*D_80113898[])(S174 *);
    extern S174 D_80113ad0[10];

    u32 i;

    for (i = 0; i < 10U; i++) {
        S174 *p = &D_80113ad0[i];
        if (p->f1 == 0) {
            continue;
        }
    loop:
        func_8006d100(*p->f1C);
        switch (D_80113898[*p->f1C](p)) {
        case 1:
            goto loop;
        case 2:
            continue;
        }
        if (p->f4[p->f2] < 0) {
            continue;
        }
        p->f140--;
        p->f1C = *p->f140;
        p->f4[p->f2]--;
        goto loop;
    }
    func_8006d334();
    func_8006d384();
}

s32 func_8006db00(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 func_8006db14(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 func_8006db28(S6db28 *arg0) {
    s32 idx = arg0->f2;

    if (idx != 0) {
        s32 x;
        u8 *p;
        idx -= 1;
        x = arg0->f144[idx];
        p = &arg0->fc0[idx * 0x20] + (arg0->f4[idx] * 4 + 4);
        arg0->f2 = idx;
        arg0->f1c = x;
        arg0->f140 = p;
        return 1;
    }
    arg0->f1 = 0;
    return 2;
}

s32 func_8006db84(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 2;
}

s32 func_8006db98(s32 arg0) {
    func_8006d5dc(arg0, (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (3))));
    return 1;
}

s32 func_8006dbc0(void *arg0) {
    u8 *p = (*(u8 **)((s8 *)(arg0) + 0x1C));
    u32 a = p[1];
    u32 b = p[3];
    (*(u8 **)((s8 *)(arg0) + 0x1C)) = p + 4;
    func_8006d628(a, b);
    return 1;
}

s32 func_8006dbf4(void *arg0) {
    extern Unk6dbf4 D_80113ad0[];

    D_80113ad0[(*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)))].unk1 = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 func_8006dc34(void *arg0) {
    void **temp_v0;
    u8 *temp_a1;
    u8 *temp_v1;
    u8 c;
    u32 off;

    temp_v1 = *(u8 **)((s8 *)arg0 + 0x1C) + 4;
    temp_a1 = (u8 *)arg0 + *(s8 *)((s8 *)arg0 + 2);
    *(u8 **)((s8 *)arg0 + 0x1C) = temp_v1;
    c = temp_a1[4];
    off = *(u16 *)(temp_v1 - 2);
    temp_a1[4] = c + 1;
    temp_v0 = *(void ***)((s8 *)arg0 + 0x140);
    *temp_v0 = temp_v1 + off;
    *(void ***)((s8 *)arg0 + 0x140) = temp_v0 + 1;
    return 1;
}

s32 func_8006dc74(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_v1) + (*(u16 *)((s8 *)(temp_v1) + (2))));
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 func_8006dcac(void *arg0) {
    void *temp_a0;

    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 func_8006dce0(Arg0 *arg0) {
    u8 *p = arg0->f1C++;
    s32 idx = arg0->f2;
    s8 sub;

    sub = ++arg0->f8[idx];
    arg0->fA0[idx][sub] = *(u16 *)(p + 2);
    return 1;
}

s32 func_8006dd28(void *arg0) {
    s8 temp_v0;
    u16 temp_v0_2;
    void *temp_a1;
    void *temp_v1;

    temp_v0 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a1 = (unsigned char *)(arg0) + temp_v0;
    temp_v1 = (unsigned char *)(arg0) + (((*(s8 *)((s8 *)(temp_a1) + (8))) * 2) + (temp_v0 * 8));
    temp_v0_2 = (*(u16 *)((s8 *)(temp_v1) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v1) + (0xA0))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 3);
        (*(s8 *)((s8 *)(temp_a1) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a1) + (8))) - 1);
    }
    return 2;
}

s32 func_8006dd7c(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) + 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 func_8006dda4(Arg6dda4 *arg0) {
    extern G800c76b0 D_800c76b0;

    if (D_800c76b0.f19a5c & 0x20) {
        return 2;
    }
    if (D_800fe288.fd00c & 0x80) {
        return 2;
    }
    arg0->f1c += 1;
    arg0->f08[arg0->f02]--;
    return 2;
}

s32 func_8006de20(Script_6de20 *arg0) {
    Cmd_6de20 *cmd = (Cmd_6de20 *)arg0->f1C;
    s32 idx = arg0->idx;
    s32 off;
    if (cmd->f4 != 0) {
        s8 sp;
        u16 cnt;
        arg0->f8[idx]++;
        sp = arg0->f8[idx];
        off = cmd->f2;
        cnt = cmd->f4;
        cmd++;
        arg0->fA0[idx][sp] = cnt;
        arg0->f1C = (u8 *)cmd;
        arg0->f60[idx][sp] = (u8 *)cmd + off;
        arg0->f20[idx][sp] = (u8 *)cmd;
        arg0->fC[idx][sp] = arg0->f4[idx];
    } else {
        off = cmd->f2;
        arg0->f1C = (u8 *)cmd + off + 6;
    }
    return 1;
}

s32 func_8006debc(ScriptCtx *arg0) {
    extern s16 D_800e8c78[];

    ScriptOp *op = arg0->f1C;
    s32 idx = arg0->f2;
    s32 off;
    if (D_800e8c78[op->f5] != 0) {
        s8 depth = ++arg0->f8[idx];
        s32 tbl_idx = op->f5;
        off = op->f2;
        op = (ScriptOp *)((u8 *)op + 6);
        arg0->fA0[idx][depth] = D_800e8c78[tbl_idx];
        arg0->f1C = op;
        arg0->f60[idx][depth] = (u8 *)op + off;
        arg0->f20[idx][depth] = (u8 *)op;
        arg0->fC[idx][depth] = arg0->f4[idx];
    } else {
        off = op->f2;
        arg0->f1C = (ScriptOp *)((u8 *)op + off + 6);
    }
    return 1;
}

s32 func_8006df78(void *arg0) {
    s8 temp_a1;
    s8 temp_a3;
    u16 temp_v1;
    void *temp_a2;
    void *temp_v0;

    temp_a1 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a2 = (unsigned char *)(arg0) + temp_a1;
    temp_a3 = (*(s8 *)((s8 *)(temp_a2) + (8)));
    temp_v0 = (unsigned char *)(arg0) + ((temp_a3 * 2) + (temp_a1 * 8));
    temp_v1 = (*(u16 *)((s8 *)(temp_v0) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v0) + (0xA0))) = temp_v1;
    if ((temp_v1 << 0x10) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) (*(s32 *)((s8 *)(((unsigned char *)(arg0) + ((temp_a1 * 0x10) + (temp_a3 * 4)))) + (0x20)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
        (*(s8 *)((s8 *)(temp_a2) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a2) + (8))) - 1);
    }
    return 1;
}

s32 func_8006dfe4(Script_6dfe4 *arg0) {
    s32 idx = arg0->idx;
    Cmd_6dfe4 *cmd = (Cmd_6dfe4 *)arg0->f1C;
    s8 sp;
    s32 off;
    u8 *next;
    arg0->f8[idx]++;
    sp = arg0->f8[idx];
    off = cmd->f2;
    arg0->f20[idx][sp] = (u8 *)cmd;
    next = (u8 *)cmd + 4;
    arg0->f1C = next;
    arg0->f60[idx][sp] = next + off;
    arg0->fC[idx][sp] = arg0->f4[idx];
    if (func_8006e1bc(arg0, next, next[-3]) != 0) {
        return 1;
    }
    arg0->f1C = arg0->f60[idx][sp];
    arg0->f8[idx]--;
    return 1;
}

s32 func_8006e09c(Unk6e09c *arg0) {
    s8 idx = arg0->f2;
    arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
    arg0->f8[idx]--;
    return 1;
}

s32 func_8006e0d4(S6e0d4 *arg0) {
    u8 *p = arg0->f1c;
    s8 idx = arg0->f02;
    s8 cnt = ++arg0->f08[idx];
    s32 off = *(s16 *)(p + 2);
    p += 4;
    arg0->f1c = p;
    arg0->f20[idx][cnt] = p;
    arg0->f60[idx][cnt] = p + off;
    arg0->f0c[idx][cnt] = arg0->f04[idx];
    return 1;
}

s32 func_8006e138(Arg6e138 *arg0) {
    u8 *p = arg0->f1C + 2;
    s32 idx;
    arg0->f1C = p;
    idx = arg0->f2;
    if (func_8006e1bc(arg0, p, p[-1]) != 0) {
        arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
        return 1;
    }
    arg0->f8[idx]--;
    return 1;
}

s32 func_8006e1bc(Arg6e1bc *arg0, u8 *arg1, u8 arg2) {
    extern s32 (*D_80113898[])(Arg6e1bc *);

    u8 *end = arg1 + arg2;
    s32 res = D_80113898[*arg1](arg0);

    arg1 = arg0->f1c;
    while (arg1 != end) {
        u32 op = *(u16 *)arg1;
        s32 v;
        arg1 += 2;
        arg0->f1c = arg1;
        v = D_80113898[*arg1](arg0);
        arg1 = arg0->f1c;
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}

s32 func_8006e270(Arg6e270 *arg0) {
    extern s16 D_800e8c78[];

    s32 idx;
    u8 *p;
    u32 off;
    u32 var;
    s8 depth;
    s32 val;
    s32 target;

    idx = arg0->f02;
    p = arg0->f1c;
    off = *(u16 *)(p + 2);
    var = p[1];
    p += 4;
    depth = ++arg0->f08[idx];
    arg0->f60[idx][depth] = p + off;
    arg0->f0c[idx][depth] = arg0->f04[idx];
    val = D_800e8c78[var];
    while (1) {
        if (*p == 21) {
            p += 2;
            break;
        }
        if (*p == 22) {
            arg0->f08[idx]--;
            p += 2;
            break;
        }
        off = *(u16 *)(p + 2);
        target = *(s16 *)(p + 4);
        p += 6;
        if (val == target) {
            break;
        }
        p += off;
    }
    arg0->f1c = p;
    return 1;
}

s32 func_8006e338(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 6);
    return 1;
}

s32 func_8006e34c(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 func_8006e360(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) - 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 func_8006e388(Arg0_u27 *arg0) {
    s32 idx = arg0->f2;
    Cmd *cmd = arg0->f1C;
    u32 val = cmd->f1;
    u32 v2 = cmd->f2;
    s32 v4 = cmd->f4;

    arg0->f4[idx] = val;
    arg0->f140 = &arg0->fC0[idx][val + 1];
    arg0->f8[idx] = v2;
    arg0->f1C = (Cmd *)((u8 *)cmd + v4);
    return 1;
}

s32 func_8006e3d4(Arg *arg0) {
    u8 *p;
    s32 idx;
    s32 b1;
    u32 off;

    p = arg0->f1C;
    idx = arg0->f2;
    b1 = p[1];
    p += 2;
    arg0->f144[idx] = p;
    idx++;
    arg0->f4[idx] = -1;
    arg0->f8[idx] = -1;
    arg0->f140 = &arg0->fC0[idx];
    p = D_80114f2c[0];
    off = ((u16 *)p)[b1];
    arg0->f2 = idx;
    arg0->f1C = p + off;
    return 1;
}

s32 func_8006e43c(Unk6e43c *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->f2 - 1;
    arg0->f2 = temp_v1;
    arg0->f1C = arg0->f144[(s8) temp_v1];
    arg0->f140 = (s32 *) ((unsigned char *)(((unsigned char *)(arg0) + (((s8) temp_v1 << 5) + 0xC0))) + ((arg0->f4[(s8) temp_v1] * 4) + 4));
    return 1;
}

s32 func_8006e48c(S_6e48c *arg0) {
    s32 temp_v1;
    s32 temp_a2;
    u8 val;

    temp_v1 = arg0->unk2;
    temp_a2 = arg0->unk8[temp_v1];
    arg0->unk1C = arg0->unk60[temp_v1][temp_a2];
    val = arg0->unkC[temp_v1][temp_a2];
    arg0->unk8[temp_v1] = temp_a2 - 1;
    arg0->unk4[temp_v1] = val;
    return 1;
}

s32 func_8006e4d4(S6e4d4 *arg0) {
    extern U6e4d4 D_800e8c78[];

    u8 *p = arg0->f1c;
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    arg0->f1c = p;
    if (is16) {
        *(u16 *)(p + off) = D_800e8c78[idx].h;
    } else {
        *(p + off) = D_800e8c78[idx].b[1];
    }
    return 1;
}

s32 func_8006e534(void *arg0) {
    func_80065034();
    D_80114f3b = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 func_8006e574(Arg_u33 *arg0) {
    u8 *p = arg0->f1C;
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    arg0->f1C = p + 4;
    return (((*(u32 *)((u8 *)D_80115090[b1] + ((b2 >> 5) << 2))) & (0x80000000U >> (b2 & 0x1F))) != 0) ^ (b3 == 0);
}

s32 func_8006e5d0(Arg6e5d0 *arg0) {
    u8 *p = arg0->f1C;
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = 0x80000000U;

    arg0->f1C = p + 4;
    dst = &D_80115090[a][b >> 5];
    bit = b & 0x1F;
    switch (c) {
    case 0:
        *dst &= ~(mask >> bit);
        return 1;
    case 1:
        *dst |= mask >> bit;
        return 1;
    case 7:
        *dst ^= mask >> bit;
        return 1;
    }
    return 1;
}

s32 func_8006e68c(ScdWork *arg0) {
    extern s16 D_800e8c78[];

    u8 *p = arg0->f1C;
    u32 t = *(u16 *)(p + 2);
    s32 imm = *(s16 *)(p + 4);
    s32 idx;
    s32 val;
    arg0->f1C = p + 6;
    idx = t >> 8;
    val = D_800e8c78[idx];

    switch (t & 0xFF) {
    case 0: return val == imm;
    case 1: return val > imm;
    case 2: return val >= imm;
    case 3: return val < imm;
    case 4: return val <= imm;
    case 5: return val != imm;
    case 6: return (val & imm) != 0;
    }
}

s32 func_8006e730(void *arg0) {
    extern s16 D_800e8c78[];

    u8 *temp_v0;
    u32 idx;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    val = *(s16 *)(temp_v0 + 2);
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 4;
    D_800e8c78[idx] = val;
    return 1;
}

s32 func_8006e760(Arg0_u37 *arg0) {
    extern u16 D_800e8c78[];

    u8 *p = arg0->f1C;
    s32 dst = p[1];
    s32 src = p[2];

    arg0->f1C = p + 3;
    D_800e8c78[dst] = D_800e8c78[src];
    return 1;
}

s32 func_8006e79c(Arg6e79c *arg0) {
    extern u16 D_800e8c78[];

    Cmd6e79c *cmd = arg0->f1C;
    s32 a = cmd->f2;
    s32 b = cmd->f3;
    s32 c = cmd->f4;
    arg0->f1C = cmd + 1;
    func_8006e838(a, &D_800e8c78[b], c);
    return 1;
}

s32 func_8006e7e4(Arg6e7e4 *arg0) {
    extern s16 D_800e8c78[];

    Cmd6e7e4 *cmd = arg0->f1C;
    s32 val = D_800e8c78[cmd->f3];
    s32 a = cmd->f1;
    s16 *p = &D_800e8c78[cmd->f2];
    arg0->f1C = cmd + 1;
    func_8006e838(a, p, val);
    return 1;
}

void func_8006e838(u32 arg0, u16 *arg1, s32 arg2) {
    extern u16 func_800844cc(s16);

    u16 val;

    if (D_80115120 == 0) {
        switch (arg0) {
        case 0:
            *arg1 += arg2;
            break;
        case 1:
            *arg1 -= arg2;
            break;
        case 2:
            *arg1 = (s16)*arg1 * arg2;
            break;
        case 3:
            *arg1 = (s16)*arg1 / arg2;
            break;
        case 4:
            *arg1 = (s16)*arg1 % arg2;
            break;
        case 5:
            *arg1 |= arg2;
            break;
        case 6:
            *arg1 &= arg2;
            break;
        case 7:
            *arg1 ^= arg2;
            break;
        case 8:
            *arg1 = ~*arg1;
            break;
        case 9:
            *arg1 <<= arg2;
            break;
        case 10:
            *arg1 = (s32)*arg1 >> arg2;
            break;
        case 11:
            *arg1 = (s16)*arg1 >> arg2;
            break;
        }
    } else {
        val = func_800844cc((s16)*arg1);
        switch (arg0) {
        case 0:
            val += arg2;
            break;
        case 1:
            val -= arg2;
            break;
        case 2:
            val = (s16)val * arg2;
            break;
        case 3:
            val = (s16)val / arg2;
            break;
        case 4:
            val = (s16)val % arg2;
            break;
        case 5:
            val |= arg2;
            break;
        case 6:
            val &= arg2;
            break;
        case 7:
            val ^= arg2;
            break;
        case 8:
            val = ~*arg1;
            break;
        case 9:
            val <<= arg2;
            break;
        case 10:
            val = (s32)val >> arg2;
            break;
        case 11:
            val = (s16)val >> arg2;
            break;
        }
        *arg1 = func_800844cc((s16)val);
        D_80115120 = 0;
    }
}

s32 func_8006eae0(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    func_8006d284();
    return 1;
}

s32 func_8006eb08(Arg6eb08 *arg0) {
    extern S_800c76b0 D_800c76b0;

    D_800c76b0.f19A5C |= 0x100;
    func_8006ebec(arg0->f1C[1] & 0x7F);
    D_800c76b0.f19A5C |= 0x100000;
    arg0->f1C += 2;
    return 1;
}

s32 func_8006eb80(S6eb80Arg *arg0) {
    extern S6eb80 D_800c76b0;

    func_8006ebec(D_80114f35);
    D_800c76b0.f19a5c = (D_800c76b0.f19a5c | 0x100000) & ~0x100;
    arg0->f1c++;
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1c = (u8 *)arg0;
    }
    return 1;
}

void func_8006ebec(s32 arg0) {
    extern S_800c76b0_u44 D_800c76b0;

    u32 prev = D_800c76b0.unk215FC.b[1];
    D_800c76b0.unk215FC.s = arg0;
    D_800e9183 = 1;
    D_80114f35 = prev;
    if (!(D_800c76b0.unk19A3C & 0x02000000)) {
        func_80083c14(arg0);
    }
}

s32 func_8006ec58(Arg6ec58 *arg0) {
    extern G800c76b0 D_800c76b0;

    if (arg0->f1c[1] == 1) {
        D_800c76b0.f19a5c &= ~0x100;
    } else {
        D_800c76b0.f19a5c |= 0x100;
    }
    arg0->f1c += 2;
    return 1;
}

s32 func_8006ecc0(Arg_6ecc0 *arg0) {
    extern S_800c76b0_u46 D_800c76b0;

    u8 *cmd = arg0->f1C;
    Entry20 *p = D_800c76b0.f1827C->f28;
    s32 a2 = cmd[1];
    s32 a1 = cmd[2];

    while (p->a != 0xFF) {
        if (p->a == a2) {
            p->a = a1;
        } else if (p->a == a1) {
            p->a = a2;
        }
        if (p->b == a2) {
            p->b = a1;
        } else if (p->b == a1) {
            p->b = a2;
        }
        p++;
    }
    if (!(D_800c76b0.f19A3C & 0x02000000) && D_800c76b0.f18294->f2 == a2) {
        func_80083c14(a1);
    }
    arg0->f1C += 3;
    return 1;
}

s32 func_8006edb0(Arg6edb0 *arg0) {
    extern G800c76b0_u47 D_800c76b0;

    Elem6edb0 *p = D_800c76b0.f1827c->f28;
    s32 id = arg0->f1c[1];

    while (p->f2 != id) {
        p++;
    }
    id = arg0->f1c[2];
    p += id;
    p->f0 = arg0->f1c[3];
    arg0->f1c += 4;
    return 1;
}

s32 func_8006ee24(Arg0_u48 *arg0) {
    extern S_800c76b0_u48 D_800c76b0;

    u8 *p = arg0->f1C;
    s32 a2 = p[2];
    s32 a1 = p[3] | 0x300;
    u32 s0 = *(u16 *)(p + 4) << 16;

    arg0->f1C = p + 6;
    func_8004ac04(0, a1, a2, s0);
    D_800c76b0.f19A60 |= s0;
    return 1;
}

s32 func_8006ee90(S6ee90Arg *arg0) {
    extern S6ee90 D_800c76b0;

    u8 idx = arg0->f1c[1];
    if (D_800c76b0.f184b0[idx] == NULL) {
        D_800c76b0.f20f54 += 1;
    }
    D_800c76b0.f184b0[idx] = arg0->f1c + 2;
    arg0->f1c += 0x14;
    return 1;
}

s32 func_8006eef4(S6eef4Arg *arg0) {
    extern S6eef4 D_800c76b0;

    u8 idx = arg0->f1c[1];
    if (D_800c76b0.f184b0[idx] == NULL) {
        D_800c76b0.f20f54 += 1;
    }
    D_800c76b0.f184b0[idx] = arg0->f1c + 2;
    arg0->f1c[3] |= 0x80;
    arg0->f1c += 0x1C;
    return 1;
}

s32 func_8006ef68(Arg6ef68 *arg0) {
    extern S_800c76b0_u51 D_800c76b0;

    u32 idx = arg0->f1C[1];
    if (D_800c76b0.f184B0[idx] == NULL) {
        D_800c76b0.f20F54++;
    }
    D_800c76b0.f184B0[idx] = arg0->f1C + 2;
    arg0->f1C += 0x20;
    return 1;
}

s32 func_8006efcc(Arg6efcc *arg0) {
    extern S_800c76b0_u52 D_800c76b0;

    u32 idx = arg0->f1C[1];
    if (D_800c76b0.f184B0[idx] == NULL) {
        D_800c76b0.f20F54++;
    }
    D_800c76b0.f184B0[idx] = arg0->f1C + 2;
    arg0->f1C[3] |= 0x80;
    arg0->f1C += 0x28;
    return 1;
}

s32 func_8006f040(ScriptObj *arg0) {
    extern S_800c76b0_u53 D_800c76b0;

    s32 pad[2];
    S_800c76b0_u53 *g = &D_800c76b0;
    Cmd16 *cmd = arg0->f1C;
    u32 f12 = cmd->f12;
    u32 f14 = cmd->f14;
    u32 f1;
    s32 tbl;

    arg0->f1C++;
    f1 = cmd->f1;
    if (g->f184B0[f1] == NULL) {
        g->f20F54++;
    }
    g->f184B0[f1] = cmd->f2;
    if (g->f215F8 >= 4) {
        tbl = D_80115118;
    } else {
        tbl = D_801150b0;
    }
    if (func_800837ac(tbl, f12) != 0) {
        *g->f184B0[f1] = 0;
        if (f14 < 32U) {
            g->f1A248[f14].f0 = 0x80000000U;
            g->f1A248[f14].f1E1 = 0;
        }
    } else {
        f1 = cmd->f15;
        if (f14 < 32U) {
            g->f1A248[f14].f1E1 = f1;
            if (f1 & 2) {
                g->f1A248[f14].f0 = 0x80000000U;
            }
        }
    }
    return 1;
}

s32 func_8006f1b0(Arg6f1b0 *arg0) {
    extern GlobalC76B0 D_800c76b0;

    GlobalC76B0 *g = &D_800c76b0;
    Cmd1E *p;
    u32 id;
    u32 idx;
    u32 flg;
    s32 pad[2];
    (void)&pad;

    p = arg0->f1C;
    flg = p->f1A;
    id = p->f1C;
    p->f03 |= 0x80;
    arg0->f1C = p + 1;
    idx = p->f01;
    if (g->f184B0[idx] == NULL) {
        g->f20F54++;
    }
    g->f184B0[idx] = &p->f02;
    if (func_800837ac(g->f215F8 >= 4 ? D_80115118 : D_801150b0, flg) != 0) {
        *g->f184B0[idx] = 0;
        if (id < 0x20) {
            g->f1A248[id].f00 = 0x80000000;
            g->f1A248[id].f1E1 = 0;
        }
    } else {
        idx = p->f1D;
        if (id < 0x20) {
            g->f1A248[id].f1E1 = idx;
            if (idx & 2) {
                g->f1A248[id].f00 = 0x80000000;
            }
        }
    }
    return 1;
}

s32 func_8006f32c(Arg6f32c *arg0) {
    extern S_800c76b0_u55 D_800c76b0;

    Cmd6f32c *p = arg0->f1C;
    s32 x = p->f1;
    Obj6f32c *obj = D_800c76b0.f184B0[x];
    if (obj != NULL) {
        u8 flag;
        s32 y, z;
        obj->f0 = p->f2;
        x = obj->f1;
        flag = x & 0x80;
        obj->f1 = p->f3 | flag;
        if (flag != 0) {
            obj = (Obj6f32c *)&obj->f14;
            do { x = p->x; } while (0);
        } else {
            obj = (Obj6f32c *)&obj->fC;
            do { x = p->x; } while (0);
        }
        y = p->y;
        z = p->z;
        ((Vec3s *)obj)->x = x;
        ((Vec3s *)obj)->y = y;
        ((Vec3s *)obj)->z = z;
    }
    arg0->f1C = p + 1;
    return 1;
}

s32 func_8006f3b4(S6f3b4Arg *arg0) {
    extern S6f3b4G D_800c76b0;

    u8 *p = D_800c76b0.f184b0[arg0->f1c[1]];
    u8 *a0;

    D_801152cc = p;
    if (p[1] & 0x80) {
        a0 = p + 0x14;
    } else {
        a0 = p + 0xC;
    }
    D_80115290[p[0]](a0, p);
    arg0->f1c += 2;
    return 1;
}

s32 func_8006f448(ScriptCtx_u57 *arg0) {
    extern void func_80040e58(void *, void *);
    extern void func_800424ec(void *, void *, void *);
    extern G800c76b0_u57 D_800c76b0;
    extern s32 D_800e9028;

    ScriptCmd26 *cmd = arg0->pc;
    G800c76b0_u57 *g = &D_800c76b0;
    s32 t0, t1, t2;
    s32 id;
    Omodel368 *om;
    s32 old_f00;
    s32 parent_flag;
    RoomEntryB0 *re;

    t0 = cmd->f02;
    t1 = cmd->f06;
    id = cmd->f01;
    t2 = cmd->f08;
    om = &g->omodels[id];
    old_f00 = om->f00;
    om->f08 = t0;
    om->f1A2 = t1;
    om->f1AA = t2;
    parent_flag = cmd->f07;
    if (old_f00 != 0) {
        om->f00 = 0;
    } else {
        om->f00 = (s16)(cmd->f0A | 1);
    }
    if (D_800c76b0.omodel_end < om + 1) {
        D_800c76b0.omodel_end = om + 1;
    }
    {
        s32 f12 = cmd->f12;
        t0 = cmd->f0C;
        t1 = cmd->f0E;
        t2 = cmd->f10;
        om->f30 = f12;
        om->f10 = t0;
        om->f28 = t1;
        om->f2C = t2;
    }
    if (t0 & 0x20) {
        om->f00 &= ~1;
    }
    t0 = cmd->f14;
    t1 = cmd->f16;
    t2 = cmd->f18;
    om->f64 = t0;
    om->f66 = t1;
    om->f68 = t2;
    t0 = cmd->f1A;
    t1 = cmd->f1C;
    t2 = cmd->f1E;
    om->f130 = t0;
    om->f134 = t1;
    om->f132 = t2;
    t0 = cmd->f20;
    t1 = cmd->f22;
    t2 = cmd->f24;
    om->f1E8 = 1;
    om->f136 = t0;
    om->f13A = t1;
    om->f138 = t2;
    switch ((u32)(parent_flag & 0xC0)) {
    case 0x00:
        om->f70 = &D_800e9028;
        break;
    case 0x40:
        om->f70 = g->f19A94;
        break;
    case 0x80:
        om->f70 = g->f19D38[parent_flag & 0x3F] + 0x14;
        break;
    case 0xC0:
        om->f70 = g->omodels[parent_flag & 0x3F].f44;
        break;
    }
    { RoomEntryB0 *base = g->f1827C->f30; t0 = (s32)((u32)(id * 0xB0) + (u32)base); }
    if (((RoomEntryB0 *)t0)->f54 != 0) {
        func_8004f9f0(id, ((RoomEntryB0 *)t0)->f08);
    } else {
        om->f00 = 0;
    }
    func_80040e58(&om->f64, om->f14);
    func_800424ec(om->f70, om->f14, om->f44);
    t0 = cmd->f03;
    t1 = cmd->f04;
    t2 = cmd->f05;
    if (t0 & 0xC0) {
        Entry1C *e = &D_8010bc34.entries[D_8010bc34.count];
        e->f00 = t0;
        e->f02 = t1;
        e->f03 = t2;
        e->f01 = 0;
        e->f18 = om;
        om->f360 = e;
        D_8010bc34.count++;
    } else {
        om->f360 = NULL;
    }
    func_80050eb8(om);
    arg0->pc = (ScriptCmd26 *)((u8 *)cmd + 0x26);
    return 1;
}

s32 func_8006f740(Arg_6f740 *arg0) {
    extern S_800c76b0_u58 D_800c76b0;
    extern s32 D_800e9028;

    Cmd_16 *t0 = arg0->f1C;
    Sub_154 *a3 = arg0->f154;
    S_800c76b0_u58 *g = &D_800c76b0;
    u32 a1 = t0->f2;
    u32 a2 = t0->f3;
    Actor_6f740 *act;
    s32 x, y;

    switch (a1 & 0xC0) {
    case 0x00:
        a3->f70 = &D_800e9028;
        break;
    case 0x40:
        if (a2 & 0x80) {
            act = &g->f19A80;
            a3->f70 = act->f234[a2 & 0x7F].f38;
        } else {
            a3->f70 = g->f19A80.f14;
        }
        break;
    case 0x80:
        if (a2 & 0x80) {
            act = g->f19D38[a1 - 0x80];
            a3->f70 = act->f234[a2 & 0x7F].f38;
        } else {
            a3->f70 = g->f19D38[a1 - 0x80]->f14;
        }
        break;
    case 0xC0:
        a3->f70 = g->f1A248[a1 - 0xC0].f44;
        break;
    }
    x = t0->f4;
    y = t0->f6;
    a1 = t0->f8;
    a3->f28 = x;
    a3->f2C = y;
    a3->f30 = a1;
    x = t0->fA;
    y = t0->fC;
    a1 = t0->fE;
    a3->f64 = x;
    a3->f66 = y;
    a3->f68 = a1;
    arg0->f1C = t0 + 1;
    return 1;
}

s32 func_8006f8b0(S_arg0 *arg0) {
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
    extern S_800c76b0_u59 D_800c76b0;
    extern S_ent D_800e18f8[];
    extern MATRIX D_800e9028;

    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    SVECTOR v;
    MATRIX *mp;
    S_cmd *cmd;
    S_ent *ent;
    SVECTOR *svp;
    u32 a1, a2;

    cmd = arg0->f1C;
    a1 = cmd->f2;
    a2 = cmd->f3;
    switch (a1 & 0xC0) {
    case 0x00:
        mp = &D_800e9028;
        break;
    case 0x40:
        if (a2 & 0x80) {
            ent = &D_800e1130;
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &D_800e1130.f14;
        }
        break;
    case 0x80:
        if (a2 & 0x80) {
            ent = D_800c76b0.arr[a1 - 0x80];
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &D_800c76b0.arr[a1 - 0x80]->f14;
        }
        break;
    case 0xC0:
        mp = &D_800e18f8[a1 - 0xC0].f44;
        break;
    }
    svp = &sv;
    {
        s32 x = cmd->f4;
        s32 y = cmd->f6;
        s32 z = cmd->f8;
        m1.t[0] = x;
        m1.t[1] = y;
        m1.t[2] = z;
        x = cmd->fA;
        y = cmd->fC;
        z = cmd->fE;
        sv.vx = x;
        sv.vy = y;
        sv.vz = z;
    }
    func_80040e58(svp, &m1);
    func_800424ec(mp, &m1, &m2);
    ent = arg0->f154;
    ent->f14.t[0] = m2.t[0];
    ent->f14.t[1] = m2.t[1];
    ent->f14.t[2] = m2.t[2];
    sv.vx = 1000;
    sv.vy = 0;
    sv.vz = 0;
    func_8004276c(&m2, svp, &v);
    func_800608c8(&v, svp);
    ent->f64 = sv.vx;
    ent->f66 = sv.vy;
    ent->f68 = sv.vz + 0x400;
    arg0->f1C = cmd + 1;
    return 1;
}

s32 func_8006faf4(void *arg0) {
    extern s32 D_800e9028;

    u8 *temp_a1;
    u8 *temp_v0;
    s32 a, b, c;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x154)));
    temp_a1 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 **)(temp_v0 + 0x70)) = &D_800e9028;
    (*(s32 *)(temp_v0 + 0x28)) = (*(s32 *)(temp_v0 + 0x58));
    (*(s32 *)(temp_v0 + 0x2C)) = (*(s32 *)(temp_v0 + 0x5C));
    (*(s32 *)(temp_v0 + 0x30)) = (*(s32 *)(temp_v0 + 0x60));
    a = (*(s16 *)(temp_a1 + 2));
    b = (*(s16 *)(temp_a1 + 4));
    c = (*(s16 *)(temp_a1 + 6));
    (*(s16 *)(temp_v0 + 0x64)) = a;
    (*(s16 *)(temp_v0 + 0x66)) = b;
    (*(s16 *)(temp_v0 + 0x68)) = c;
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_a1 + 8;
    return 1;
}

s32 func_8006fb48(Arg_6fb48 *arg0) {
    extern S_800c76b0_u61 D_800c76b0;
    extern Obj_368_u61 D_800e18f8[];

    s32 *z = arg0->f158;
    u8 *p;
    s32 cmd;
    s32 id;

    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;

    p = arg0->f1C;
    cmd = p[1];
    id = ((s8 *)p)[2];
    arg0->f1C = p + 3;

    switch (cmd) {
    case 1:
        arg0->f154 = D_800c76b0.f19D38[0];
        break;
    case 2:
        arg0->f154 = D_800c76b0.f19D38[1];
        break;
    case 3:
        arg0->f154 = D_800c76b0.f19D38[id + 2];
        break;
    case 4:
        arg0->f154 = &D_800e18f8[id];
        break;
    case 5:
        arg0->f154 = D_80132118[id];
        break;
    }
    return 1;
}

s32 func_8006fc5c(s32 arg0) {
    extern s32 func_800844cc();

    s8 temp_a1;
    u16 temp_a0_2;
    void *temp_a0;
    void *temp_s0;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a1 = (*(s8 *)((s8 *)(temp_a0) + (3)));
    temp_a0_2 = (*(u16 *)((s8 *)(temp_a0) + (4)));
    temp_s0 = (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(s8 *)((s8 *)(temp_a0) + (2))) * 0x178);
    switch (temp_a1) {
    case 2:
        (*(u16 *)((s8 *)(temp_s0) + (2))) = temp_a0_2;
        break;
    case 3:
        (*(u16 *)(temp_s0)) = temp_a0_2;
        break;
    case 0:
        (*(u16 *)((s8 *)(temp_s0) + (0x60))) = temp_a0_2;
        (*(s16 *)((s8 *)(temp_s0) + (0xCC))) = func_800844cc((s16) temp_a0_2);
        break;
    case 1:
        (*(s8 *)((s8 *)(temp_s0) + (0x62))) = (s8) temp_a0_2;
        (*(s8 *)((s8 *)(temp_s0) + (0xCE))) = (s8) temp_a0_2;
        break;
    case 4:
        (*(u16 *)((s8 *)(temp_s0) + (0x58))) = temp_a0_2;
        break;
    case 5:
        (*(u16 *)((s8 *)(temp_s0) + (0x5A))) = temp_a0_2;
        break;
    case 6:
        (*(u16 *)((s8 *)(temp_s0) + (0x5C))) = temp_a0_2;
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 func_8006fd30(S_arg0_u63 *arg0) {
    Cmd_u63 *p = arg0->unk1C;
    u32 idx = p->unk1;
    u16 val = p->unk2;
    arg0->unk1C = p + 1;
    *(u16 *)((u32)(idx * 2) + (u32)arg0 + 0x158) = val;
    return 1;
}

s32 func_8006fd58(S6fd58Arg *arg0) {
    s32 dx = arg0->f158;
    S6fd58Sub *sub = arg0->f154;
    s32 dy = arg0->f15a;
    s32 dz = arg0->f15c;
    s32 rx, ry, rz;

    sub->f28 += dx;
    sub->f2c += dy;
    sub->f30 += dz;
    rx = arg0->f15e;
    ry = arg0->f160;
    rz = arg0->f162;
    sub->f64 += rx;
    sub->f66 += ry;
    sub->f68 += rz;
    arg0->f1c++;
    return 1;
}

s32 func_8006fdd0(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x158))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x158))) + (*(u16 *)((s8 *)(arg0) + (0x164))));
    (*(u16 *)((s8 *)(arg0) + (0x15A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15A))) + (*(u16 *)((s8 *)(arg0) + (0x166))));
    (*(u16 *)((s8 *)(arg0) + (0x15C))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15C))) + (*(u16 *)((s8 *)(arg0) + (0x168))));
    (*(u16 *)((s8 *)(arg0) + (0x15E))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15E))) + (*(u16 *)((s8 *)(arg0) + (0x16A))));
    (*(u16 *)((s8 *)(arg0) + (0x160))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x160))) + (*(u16 *)((s8 *)(arg0) + (0x16C))));
    (*(u16 *)((s8 *)(arg0) + (0x162))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x162))) + (*(u16 *)((s8 *)(arg0) + (0x16E))));
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 func_8006fe44(S6fe44Arg *arg0) {
    S6fe44A *a = arg0->f1c;
    S6fe44B *b = arg0->f154;
    s32 x = a->f2;
    s32 y = a->f4;
    s32 z = a->f6;

    b->f28 = x;
    b->f2c = y;
    b->f30 = z;
    arg0->f1c = a + 1;
    return 1;
}

s32 func_8006fe74(Arg6fe74 *arg0) {
    Cmd6fe74 *cmd = arg0->f1C;
    Dst6fe74 *dst = arg0->f154;
    s32 x = cmd->f2;
    s32 y = cmd->f4;
    s32 z = cmd->f6;
    dst->f64 = x;
    dst->f66 = y;
    dst->f68 = z;
    arg0->f1C = cmd + 1;
    return 1;
}

s32 func_8006fea4(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    func_8006ff48((*(s32 *)((s8 *)(arg0) + (0x154))), (*(u8 *)((s8 *)(temp_v0) + (1))), (*(s16 *)((s8 *)(temp_v0) + (2))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}

s32 func_8006feec(void *arg0) {
    extern s16 D_800e8c78[];

    u8 *temp_a1 = *(u8 **)((s8 *)arg0 + 0x1C);
    func_8006ff48(*(s32 *)((s8 *)arg0 + 0x154), temp_a1[1], D_800e8c78[temp_a1[2]]);
    *(u8 **)((s8 *)arg0 + 0x1C) += 3;
    return 1;
}

void func_8006ff48(u8 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        *(u16 *)(arg0 + 0x000) = arg2;
        break;
    case 0:
        *(u16 *)(arg0 + 0x002) = arg2;
        break;
    case 2:
        *(u8 *)(arg0 + 0x004) = arg2;
        break;
    case 3:
        *(u8 *)(arg0 + 0x005) = arg2;
        break;
    case 4:
        *(u8 *)(arg0 + 0x006) = arg2;
        break;
    case 5:
        *(u8 *)(arg0 + 0x007) = arg2;
        break;
    case 6:
        *(u8 *)(arg0 + 0x008) = arg2;
        break;
    case 7:
        *(u16 *)(arg0 + 0x1AA) = arg2;
        break;
    case 8:
        *(u8 *)(arg0 + 0x00A) = arg2;
        break;
    case 9:
        *(u8 *)(arg0 + 0x00B) = arg2;
        break;
    case 10:
        *(s32 *)(arg0 + 0x010) = arg2;
        break;
    case 11:
        *(s32 *)(arg0 + 0x028) = arg2;
        break;
    case 12:
        *(s32 *)(arg0 + 0x02C) = arg2;
        break;
    case 13:
        *(s32 *)(arg0 + 0x030) = arg2;
        break;
    case 14:
        *(s16 *)(arg0 + 0x064) = arg2;
        break;
    case 15:
        *(s16 *)(arg0 + 0x066) = arg2;
        break;
    case 16:
        *(s16 *)(arg0 + 0x068) = arg2;
        break;
    case 17:
        *(u8 *)(arg0 + 0x1A2) = arg2;
        break;
    case 18:
        *(u16 *)(arg0 + 0x1F0) = arg2;
        break;
    case 19:
        *(s16 *)(arg0 + 0x25E) = arg2;
        break;
    case 20:
        *(s16 *)(arg0 + 0x260) = arg2;
        break;
    case 21:
        *(s16 *)(arg0 + 0x262) = arg2;
        break;
    case 22:
        *(u16 *)(arg0 + 0x268) = arg2;
        break;
    case 23:
        *(s16 *)(arg0 + 0x270) = arg2;
        break;
    case 24:
        *(s16 *)(arg0 + 0x272) = arg2;
        break;
    case 25:
        *(s16 *)(arg0 + 0x274) = arg2;
        break;
    case 26:
        *(s16 *)(arg0 + 0x276) = arg2;
        break;
    case 27:
        *(u8 *)(arg0 + 0x1E0) = arg2;
        break;
    case 28:
        *(s16 *)(arg0 + 0x1E0) = arg2;
        break;
    case 29:
        *(s16 *)(arg0 + 0x1E2) = arg2;
        break;
    case 30:
        *(s16 *)(arg0 + 0x1E4) = arg2;
        break;
    case 31:
        *(u8 *)(arg0 + 0x1EA) = arg2;
        break;
    case 32:
        *(s16 *)(arg0 + 0x130) = arg2;
        break;
    case 33:
        *(s16 *)(arg0 + 0x134) = arg2;
        break;
    case 34:
        *(s16 *)(arg0 + 0x132) = arg2;
        break;
    case 35:
        *(u16 *)(arg0 + 0x136) = arg2;
        break;
    case 36:
        *(u16 *)(arg0 + 0x13A) = arg2;
        break;
    case 37:
        *(u16 *)(arg0 + 0x138) = arg2;
        break;
    case 38:
        *(s16 *)(arg0 + 0x27A) = arg2;
        break;
    case 39:
        *(s16 *)(arg0 + 0x1B4) = arg2;
        break;
    case 40:
        *(s16 *)(arg0 + 0x1B6) = arg2;
        break;
    case 41:
        *(u16 *)(arg0 + 0x2B4) = arg2;
        break;
    case 42:
        *(u16 *)(arg0 + 0x2B6) = arg2;
        break;
    case 43:
        *(u8 *)(arg0 + 0x26F) = arg2;
        break;
    }
}

s32 func_800700d0(void *arg0) {
    extern s16 D_800e8c78[];

    s8 *temp_v0;
    s32 idx;
    s32 a1;

    temp_v0 = (*(s8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    a1 = temp_v0[2];
    (*(s8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 3;
    D_800e8c78[idx] = func_800701d8((*(s32 *)((s8 *)(arg0) + (0x154))), a1);
    return 1;
}

s32 func_80070120(S70120Obj *arg0) {
    S70120Cmd *cmd = arg0->f1c;
    u32 op = cmd->f02;
    s32 val = cmd->f04;
    s32 lhs;

    arg0->f1c = cmd + 1;
    lhs = func_800701d8(arg0->f154, op >> 8);
    switch (op & 0xFF) {
    case 0:
        return lhs == val;
    case 1:
        return lhs > val;
    case 2:
        return lhs >= val;
    case 3:
        return lhs < val;
    case 4:
        return lhs <= val;
    case 5:
        return lhs != val;
    case 6:
        return (lhs & val) != 0;
    }
}

s32 func_800701d8(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        return *(u16 *)(arg0 + 0x000);
    case 0:
        return *(u16 *)(arg0 + 0x002);
    case 2:
        return *(u8 *)(arg0 + 0x004);
    case 3:
        return *(u8 *)(arg0 + 0x005);
    case 4:
        return *(u8 *)(arg0 + 0x006);
    case 5:
        return *(u8 *)(arg0 + 0x007);
    case 6:
        return *(u8 *)(arg0 + 0x008);
    case 7:
        return *(u16 *)(arg0 + 0x1AA);
    case 8:
        return *(u8 *)(arg0 + 0x00A);
    case 9:
        return *(u8 *)(arg0 + 0x00B);
    case 10:
        return *(s32 *)(arg0 + 0x010);
    case 11:
        return *(s32 *)(arg0 + 0x028);
    case 12:
        return *(s32 *)(arg0 + 0x02C);
    case 13:
        return *(s32 *)(arg0 + 0x030);
    case 14:
        return *(s16 *)(arg0 + 0x064);
    case 15:
        return *(s16 *)(arg0 + 0x066);
    case 16:
        return *(s16 *)(arg0 + 0x068);
    case 17:
        return *(u8 *)(arg0 + 0x1A2);
    case 18:
        return *(u16 *)(arg0 + 0x1F0);
    case 19:
        return *(s16 *)(arg0 + 0x25E);
    case 20:
        return *(s16 *)(arg0 + 0x260);
    case 21:
        return *(s16 *)(arg0 + 0x262);
    case 22:
        return *(u16 *)(arg0 + 0x268);
    case 23:
        return *(s16 *)(arg0 + 0x270);
    case 24:
        return *(s16 *)(arg0 + 0x272);
    case 25:
        return *(s16 *)(arg0 + 0x274);
    case 26:
        return *(s16 *)(arg0 + 0x276);
    case 27:
        return *(u8 *)(arg0 + 0x1E0);
    case 28:
        return *(s16 *)(arg0 + 0x1E0);
    case 29:
        return *(s16 *)(arg0 + 0x1E2);
    case 30:
        return *(s16 *)(arg0 + 0x1E4);
    case 31:
        return *(u8 *)(arg0 + 0x1EA);
    case 32:
        return *(s16 *)(arg0 + 0x130);
    case 33:
        return *(s16 *)(arg0 + 0x134);
    case 34:
        return *(s16 *)(arg0 + 0x132);
    case 35:
        return *(u16 *)(arg0 + 0x136);
    case 36:
        return *(u16 *)(arg0 + 0x13A);
    case 37:
        return *(u16 *)(arg0 + 0x138);
    case 38:
        return *(s16 *)(arg0 + 0x27A);
    case 39:
        return *(s16 *)(arg0 + 0x1B4);
    case 40:
        return *(s16 *)(arg0 + 0x1B6);
    case 41:
        return *(u16 *)(arg0 + 0x2B4);
    case 42:
        return *(u16 *)(arg0 + 0x2B6);
    case 43:
        return *(u8 *)(arg0 + 0x26F);
    }
}

s32 func_8007040c(S7040c *arg0) {
    u8 *p = arg0->f1c;
    u32 v1 = *(u16 *)(p + 2);
    s32 v2 = *(s16 *)(p + 4);

    func_8006e838(v1 >> 8, func_800704e0(arg0->f154, v1 & 0xFF), v2);
    arg0->f1c += 6;
    return 1;
}

s32 func_80070474(S70474 *arg0) {
    extern s16 D_800e8c78[];

    s32 tmp = func_800704e0(arg0->f154, arg0->f1c[2]);
    func_8006e838(arg0->f1c[1], tmp, D_800e8c78[arg0->f1c[3]]);
    arg0->f1c += 4;
    return 1;
}

void *func_800704e0(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        return arg0 + 0x000;
    case 0:
        return arg0 + 0x002;
    case 2:
        D_80115120++;
        return arg0 + 0x004;
    case 3:
        D_80115120++;
        return arg0 + 0x005;
    case 4:
        D_80115120++;
        return arg0 + 0x006;
    case 5:
        D_80115120++;
        return arg0 + 0x007;
    case 6:
        D_80115120++;
        return arg0 + 0x008;
    case 7:
        return arg0 + 0x1AA;
    case 8:
        D_80115120++;
        return arg0 + 0x00A;
    case 9:
        D_80115120++;
        return arg0 + 0x00B;
    case 10:
        return arg0 + 0x010;
    case 11:
        return arg0 + 0x028;
    case 12:
        return arg0 + 0x02C;
    case 13:
        return arg0 + 0x030;
    case 14:
        return arg0 + 0x064;
    case 15:
        return arg0 + 0x066;
    case 16:
        return arg0 + 0x068;
    case 17:
        return arg0 + 0x1A2;
    case 18:
        return arg0 + 0x1F0;
    case 19:
        return arg0 + 0x25E;
    case 20:
        return arg0 + 0x260;
    case 21:
        return arg0 + 0x262;
    case 22:
        return arg0 + 0x268;
    case 23:
        return arg0 + 0x270;
    case 24:
        return arg0 + 0x272;
    case 25:
        return arg0 + 0x274;
    case 26:
        return arg0 + 0x276;
    case 27:
        D_80115120++;
        return arg0 + 0x1E0;
    case 28:
        return arg0 + 0x1E0;
    case 29:
        return arg0 + 0x1E2;
    case 30:
        return arg0 + 0x1E4;
    case 31:
        D_80115120++;
        return arg0 + 0x1EA;
    case 32:
        return arg0 + 0x130;
    case 33:
        return arg0 + 0x134;
    case 34:
        return arg0 + 0x132;
    case 35:
        return arg0 + 0x136;
    case 36:
        return arg0 + 0x13A;
    case 37:
        return arg0 + 0x138;
    case 38:
        return arg0 + 0x27A;
    case 39:
        return arg0 + 0x1B4;
    case 40:
        return arg0 + 0x1B6;
    case 41:
        return arg0 + 0x2B4;
    case 42:
        return arg0 + 0x2B6;
    case 43:
        D_80115120++;
        return arg0 + 0x26F;
    }
}

s32 func_800706cc(void *arg0) {
    void *temp_v0;

    temp_v0 = (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = temp_v0;
    return func_80032e74((*(s32 *)((s8 *)(arg0) + (0x154))), (*(s16 *)((s8 *)(temp_v0) + (-6))), (*(s16 *)((s8 *)(temp_v0) + (-4))), (*(s16 *)((s8 *)(temp_v0) + (-2)))) == 0;
}
