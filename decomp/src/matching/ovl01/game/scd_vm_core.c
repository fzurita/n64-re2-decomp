/* Merged Pure-C TU: ovl01/game/ovl01_mod_085 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad5[3];
    s8 f8;
    u8 pad9[0x16B];
} Elem6d0b0;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 f00;
    u8 pad04[0x292];
    s8 f296;
} Ent6d120;
typedef struct {
    u8 pad0[0x1828C];
    Ent6d120 **f1828C;
    u8 pad18290[0x8CDF];
    u8 f20F6F;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x146C];
    union {
        u32 w;
        struct {
            u8 f146C;
            u8 f146D;
            u8 f146E;
            u8 f146F;
        } b;
    } u;
} Global113AD0;
typedef struct {
    u8 pad[0x21602];
    s16 unk21602;
} S_800c76b0;
typedef struct {
    u8 pad[0x1458];
    u32 unk1458;
} S_80113ad0;
typedef struct {
    s32 f0;
    u8 pad4[0x1DD];
    s8 f1E1;
    u8 pad1E2[0x186];
} Elem6d2c8;
typedef struct {
    u8 pad[2];
    u8 f2;
} Sub6d2c8;
typedef struct {
    u8 pad0[0x1827C];
    Sub6d2c8 *f1827C;
    u8 pad1[0x220];
    s32 f184A0;
    s32 f184A4;
    u8 pad2[0x1DA0];
    Elem6d2c8 f1A248[32];
} S_800c76b0_u6;
typedef struct {
    u8 pad0[0x19A64];
    s32 unk19A64;
    s32 unk19A68;
    s32 unk19A6C;
    s32 unk19A70;
    u8 pad1[0x215C8 - 0x19A74];
    s16 unk215C8;
    s16 unk215CA;
    s16 unk215CC;
    s16 unk215CE;
    u8 pad2[0x21654 - 0x215D0];
    s32 unk21654;
} S_800c76b0_u7;
typedef struct {
    u32 flags;
    u8 pad4[6];
    u16 fA;
    u8 padC[0x35C];
} Obj_368;
typedef struct {
    u8 pad0[2];
    u8 count;
} Sub_1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C *f1827C;
    u8 pad1[0xC];
    Obj_368 **f1828C;
} S_800c76b0_u8;
typedef struct {
    u8 f00;
    s8 f01;
    s8 f02;
    u8 f03;
    s8 f04;
    u8 pad05[3];
    s8 f08;
    u8 pad09[0x174 - 9];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[8];
    s32 f1460;
    u8 pad1464[2];
    u8 f1466;
    u8 f1467;
    u8 f1468;
    s8 f1469;
    s8 f146A;
    s8 f146B;
    s8 f146C;
    s8 f146D;
    u8 f146E;
} Global113AD0_u9;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x18];
    s16 f19A78;
    s16 f19A7A;
    u8 pad19A7C[4];
    s32 f19A80;
    u8 pad19A84[0x1A6];
    u16 f19C2A;
    u8 pad19C2C[0x114];
    s32 f19D40;
    u8 pad19D44[0x78C6];
    s16 f2160A;
    s16 f2160C;
    u8 pad2160E[0x42];
    s32 f21650;
} GlobalC76B0_u9;
typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad0[3];
    s8 f8;
    u8 pad1[0x13];
    u8 *f1C;
    u8 pad2[0xA0];
    u8 fC0[4][0x20];
    u8 *f140;
} Arg0;
typedef struct {
    u8 f0; u8 f1; u8 f2; u8 pad3[0x155];
    s32 f158[6]; u8 pad170[4];
} Slot_174;
typedef struct {
    Slot_174 slots[14]; u8 pad[0xC]; u8 f1464;
} S_80113ad0_u12;
typedef struct {
    u8 f0;
    u8 pad[27];
} S6d718Elem;
typedef struct {
    S6d718Elem arr[30];
    u8 pad[2];
    u8 cnt;
} S6d718;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[2];
    u8 count;
} Header6d7ac;
typedef struct {
    u8 pad0[0x1827C];
    Header6d7ac *f1827C;
} GlobalC76B0_u15;
typedef struct {
    s32 f00;
    u8 pad04[0x10];
    s32 f14[3];
    u8 pad20[0x1C1];
    u8 f1E1;
    u8 pad1E2[0x186];
} Entry6d7ac;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} S6d890;
typedef struct {
    u8 pad[0x48];
    s32 f48;
    s32 f4C;
} Sub;
typedef struct {
    u8 pad[0x1827C];
    Sub *f1827C;
} S_800c76b0_u17;
typedef struct {
    u8 pad[0x145C];
    s32 f145C;
    u8 pad2[4];
    s8 f1464;
} S_80113ad0_u17;
typedef struct {
    u8 pad[0x4C];
    s32 f4C;
} Sub1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub1827C *f1827C;
    u8 pad1[0x17E0];
    u32 f19A60;
} S_800c76b0_u18;
typedef struct {
    u8 pad0[0x145C];
    s32 f145C;
    u8 pad1[4];
    s8 f1464;
} S_80113ad0_u18;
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
} Arg0_u1;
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
typedef struct { u8 pad0[2]; s8 f2; u8 pad3; u8 f4[4]; u8 f8[4]; u8 fC[4][4]; ScriptOp *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4]; } ScriptCtx_u1;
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
} S_800c76b0_u1;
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
} Sub_1827C_u1;
typedef struct {
    u8 pad0[2];
    u8 f2;
} Sub_18294;
typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C_u1 *f1827C;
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
} GlobalC76B0_u1_2;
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
} Obj_368_u1;
typedef struct {
    u8 pad0[0x19A80];
    Actor_6f740 f19A80;
    u8 pad19CB8[0x80];
    Actor_6f740 *f19D38[16];
    u8 pad19D78[0x4D0];
    Obj_368_u1 f1A248[16];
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
} SVECTOR_u1;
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
typedef struct {
    u8 f00;
    u8 pad01[0xB];
    u16 f0C;
    s16 f0E;
    u16 f10;
    u8 f12;
} ItemObj;
typedef struct {
    u8 pad00[0x368];
} Obj368;
typedef struct {
    u8 pad00[0x184B0];
    ItemObj *f184B0[64];
    u8 pad185B0[0x14AC];
    u32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x883];
    struct {
        s32 f00;
        u8 pad04[0x364];
    } f1A30C[31];
    u8 pad20CA4[0x2B0];
    u8 f20F54;
    u8 pad20F55[0x6A3];
    union {
        s16 s;
        s32 w;
    } u215F8;
    u8 pad215FC[0x366];
    u8 f21962;
} GlobalC76B0_u1;
typedef struct {
    u8 *f00;
    u8 *f04;
} RandTable;

extern s32 g_scd_vm_prng_seed;
extern Ent6d120 *g_npc_enemy_ptr_list[];
extern Pair2 k_scd_enemy_se_pair_table[];
extern u8 g_scd_frame_trigger_latch;
extern u16 g_player_event_id;
extern u8 g_rom_voice_volume;
extern s32 g_bg_mask_cam_flags[64];
extern s32 g_aot_trigger_table[];
extern G800fe288 g_msg_work;
extern u8 g_scd_rbj_reset_flag;
extern u32 *k_scd_flag_bank_ptrs[];
extern u16 g_scd_member_is_u8_flag;
extern u8 g_scd_prev_camera_cut;
extern u8 g_cam_cut_pending_flag;
extern s32 k_scd_item_flag_bank_lo;
extern s32 k_scd_item_flag_bank_hi;
extern s32 (*k_aot_handler_table[])(u8 *, u8 *);
extern u8 *g_aot_cur_entry_ptr;
extern S_ent g_player_actor;
extern S_part *D_800e1364;
extern void *g_doortrans_obj_ptrs[];
extern s32 g_lcg_rng_seed;
extern u8 *g_rdt_rand_item_omd_buf;
extern s32 g_scd_rand_last_char_id;
extern RandTable *k_scd_rand_item_table_ptrs[2];
extern s32 k_scd_rand_seed_table[];

extern void omodel_pre_anim_noop(s32, S6d718Elem *);
extern void omodel_post_anim_noop(s32, S6d718Elem *);
extern void esp_spawn_basic(u32, s32, s32 *, SVECTOR *);
extern s32 fade_start_channel();
extern s32 fade_set_channel_rect();
extern void rdt_room_compact_models();
extern void camutil_switch_camera_cut(s32);
extern s32 msg_open_dialogue(s32, s32, s32, u32);
extern s32 bitflag_test(s32, u32);
extern void omodel_update_bounds(Omodel368 *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u1 *, SVECTOR_u1 *);
extern s32 wpn_vec_to_yaw_pitch(SVECTOR_u1 *, SVECTOR_u1 *);
extern s32 actor_calc_turn_step_xz();
void scd_clear_aot_table(void);
void scd_execute_all_threads(void);
s32 scd_eval_cond_expr(Arg6e1bc *arg0, u8 *arg1, u8 arg2);
void scd_apply_alu_op(u32 arg0, u16 *arg1, s32 arg2);
void scd_set_active_cut(s32 arg0);
typedef struct {
    u16 be_flag_hi;
    u16 be_flag_lo;
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 id;
    u8 reserved_a;
    u8 type;
    u8 obj_no;
    u8 reserved_b[4];
    s32 status_flag;
    u8 reserved_c[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 reserved_d[0x24];
    s32 old_pos_x;
    s32 old_pos_y;
    s32 old_pos_z;
    s16 cdir_x;
    s16 cdir_y;
    s16 cdir_z;
    u8 reserved_e[6];
    s32 *super_mtx;
    u8 reserved_f[0xBC];
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    u16 col_size_x;
    u16 col_size_z;
    u16 col_size_y;
    u8 reserved_g[0x66];
    u8 floor_no;
    u8 reserved_h[7];
    u16 model_type;
    u8 reserved_i[8];
    s16 dest_x;
    s16 dest_z;
    u8 reserved_j[0x28];
    union {
        u8 byte_val;
        s16 half_val;
    } speed_x;
    s16 speed_y;
    s16 speed_z;
    u8 reserved_k[4];
    u8 move_no;
    u8 reserved_l[5];
    u16 life;
    u8 reserved_m[0x6C];
    s16 neck_pos_y;
    s16 target_x;
    s16 target_z;
    u8 reserved_n[4];
    u16 neck_angle;
    u8 reserved_o[5];
    u8 damage_cnt;
    s16 free_0;
    s16 free_1;
    s16 free_2;
    s16 free_3;
    u8 reserved_p[2];
    s16 water_level;
    u8 reserved_q[0x38];
    u16 extra_0;
    u16 extra_1;
} ScdActorWork;

typedef struct {
    u8 op;
    u8 reserved_a;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdSuperResetCmd;

void scd_write_actor_member(u8 *arg0, s32 arg1, s32 arg2);
s32 scd_read_actor_member(u8 *arg0, s32 arg1);
void *scd_get_actor_member_ptr(u8 *arg0, s32 arg1);

void scd_init_all_threads(void) {
    extern Elem6d0b0 g_scd_vm_work[14];

    s32 i;
    Elem6d0b0 *p = g_scd_vm_work;

    i = 14;
    do {
        i--;
        p->f3 = i;
        p->f1 = 0;
        p->f2 = 0;
        p->f4 = -1;
        p->f8 = -1;
        p++;
    } while (i != 0);
    g_scd_vm_prng_seed = 0x138201C3;
}

void scd_debug_init_noop(void) {

}

void scd_debug_trace_op_noop(u8 arg0) {

}

s32 scd_get_enemy_motion_group(s32 arg0) {
    if (arg0 == 0x10) {
        return 0x10;
    }
    return 0x80;
}

void scd_resolve_enemy_se_pair(void) {
    extern GlobalC76B0 g_game_state;
    extern Global113AD0 g_scd_vm_work;

    s32 swap;
    Pair2 *p;
    s32 idx;
    u32 target;
    Ent6d120 **ep;

    if ((g_scd_vm_work.u.w & 0xFFFF0000U) == 0) {
        g_game_state.f20F6F = 0xFF;
        return;
    }
    swap = 0;
    p = k_scd_enemy_se_pair_table;
    target = g_scd_vm_work.u.b.f146C;
    for (idx = 0; p->a != 0xFF; p++, idx++) {
        if (p->a == target && (g_scd_vm_work.u.b.f146D == 0 || g_scd_vm_work.u.b.f146D == p->b)) {
            goto found;
        }
        if (p->b == target && (g_scd_vm_work.u.b.f146D == 0 || g_scd_vm_work.u.b.f146D == p->a)) {
            goto found_swap;
        }
    }
    g_game_state.f20F6F = 0xFF;
    return;
found_swap:
    swap = 1;
found:
    g_game_state.f20F6F = idx;
    for (ep = g_npc_enemy_ptr_list; ep != g_game_state.f1828C; ep++) {
        Ent6d120 *e = *ep;
        if (e->f00 & 1) {
            if (e->f296 == g_scd_vm_work.u.b.f146C) {
                if (swap == 1) {
                    e->f00 |= 0x2000;
                }
            } else if (e->f296 == g_scd_vm_work.u.b.f146D && swap == 0) {
                e->f00 |= 0x2000;
            }
        }
    }
}

void scd_advance_prng(void) {
    extern S_800c76b0 g_game_state;
    extern S_80113ad0 g_scd_vm_work;

    u32 temp_v1;
    u32 temp_a0;

    temp_a0 = g_scd_vm_work.unk1458 * 2;
    temp_v1 = ((g_scd_vm_work.unk1458 + (temp_a0 >> 16)) & 0xFFFF) + (temp_a0 & 0xFFFF0000);
    g_scd_vm_work.unk1458 = temp_v1;
    g_game_state.unk21602 = (s16)temp_v1;
}

void scd_reset_room_objects(void) {
    extern S_800c76b0_u6 g_game_state;

    S_800c76b0_u6 *g = &g_game_state;
    Elem6d2c8 *p;
    s32 i;
    g->f184A0 = 0;
    g->f184A4 = 0;
    p = g->f1A248;
    for (i = 32; i != 0; i--) {
        p->f0 = 0;
        p->f1E1 = 0;
        p++;
    }
    for (i = g->f1827C->f2; i != 0; i--) {
    }
}

void scd_reset_frame_triggers(void) {
    extern S_800c76b0_u7 g_game_state;

    g_game_state.unk215C8 = -1;
    g_game_state.unk215CA = -1;
    g_game_state.unk215CC = -1;
    g_game_state.unk215CE = -1;
    g_game_state.unk21654 = 0;
    g_game_state.unk19A64 = 0;
    g_game_state.unk19A68 = 0;
    g_game_state.unk19A6C = 0;
    g_game_state.unk19A70 = 0;
    g_scd_frame_trigger_latch = 0;
}

void scd_reset_actor_event_ids(void) {
    extern S_800c76b0_u8 g_game_state;
    extern Obj_368 g_omodel_array[];

    Obj_368 **pp;
    Obj_368 *p;
    Obj_368 *end;
    g_player_event_id = 0xFFFF;
    for (pp = (Obj_368 **)((u8 *)&g_player_event_id + 0x2B6); pp != g_game_state.f1828C; pp++) {
        if ((*pp)->flags & 1) {
            (*pp)->fA = 0xFFFF;
        }
    }
    p = g_omodel_array;
    end = p + g_game_state.f1827C->count;
    for (; p < end; p++) {
        if (p->flags & 1) {
            p->fA = 0xFFFF;
        }
    }
}

void scd_reset_room_vm_state(void) {
    extern GlobalC76B0_u9 g_game_state;
    extern Global113AD0_u9 g_scd_vm_work;

    GlobalC76B0_u9 *g = &g_game_state;
    u32 i;
    s32 *p;
    ScriptCtx *q;

    q = g_scd_vm_work.ctx;
    i = 0;
    do {
        q->f03 = i;
        q->f01 = 0;
        q->f02 = 0;
        q->f04 = -1;
        q->f08 = -1;
        q++;
        i++;
    } while (i < 10U);
    scd_clear_aot_table();
    g->f21650 = 0;
    g_scd_vm_work.f1469 = 0;
    g_scd_vm_work.f146A = 0;
    g_scd_vm_work.f146B = 0;
    g_rom_voice_volume = 0x78;
    g_game_state.f19A5C &= ~0x800;
    g_game_state.f19A5C &= ~0x400;
    g->f19A78 = 0;
    g->f19A7A = 0;
    g->f2160A = -1;
    g->f2160C = -1;
    g_scd_vm_work.f1466 = 0xFF;
    g_scd_vm_work.f1467 = 0xFF;
    g_scd_vm_work.f1468 = 0xFF;
    g_scd_vm_work.f146C = 0;
    g_scd_vm_work.f146D = 0;
    g_scd_vm_work.f146E = 0xFF;
    g_scd_vm_work.f1460 = g_game_state.f19D40;
    p = g_bg_mask_cam_flags;
    i = 0x40;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (g_game_state.f19A80 & 0x400) {
        g_game_state.f19A80 &= ~0x400;
    }
    g_game_state.f19C2A &= 0xFFF;
}

void scd_clear_aot_table(void) {
    extern u8 g_game_state[];

    s32 *var_v0;
    s32 var_v1;

    var_v0 = g_aot_trigger_table;
    var_v1 = 0x20;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    g_game_state[0x20F54] = 0;
}

void scd_load_thread_entry(Arg0 *arg0, s32 arg1) {
    extern u8 *g_scd_event_script_base_ptr;

    u8 *base = g_scd_event_script_base_ptr;
    u32 off = ((u16 *)base)[arg1];

    arg0->f1C = base + off;
    arg0->f1 = 1;
    arg0->f140 = arg0->fC0[arg0->f2];
    arg0->f0 = 0;
    arg0->f4 = -1;
    arg0->f8 = -1;
}

void scd_spawn_event_thread(u32 arg0, s32 arg1) {
    extern S_80113ad0_u12 g_scd_vm_work;

    S_80113ad0_u12 *g = &g_scd_vm_work;
    Slot_174 *p;
    s32 *q;
    s32 i;
    if (g->f1464 == 0) {
        if (arg0 >= 10) {
            arg0 = 2;
            while (g->slots[arg0].f1 != 0 && arg0 != 9) {
                arg0++;
                if (arg0 >= 10) return;
            }
        }
    } else {
        if (arg0 >= 14) {
            arg0 = 10;
            while (g->slots[arg0].f1 != 0 && arg0 != 13) {
                arg0++;
                if (arg0 >= 14) return;
            }
        }
    }
    p = &g->slots[arg0];
    p->f2 = 0;
    q = p->f158;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)arg1 << 1) & 1U) { g->slots[0].f158[0] = i; scd_load_thread_entry(q, arg1); } else { scd_load_thread_entry(p, arg1); }
}

void scd_update_dynamic_col_anims(void) {
    extern S6d718 g_omodel_tex_anim_table;

    u32 i;
    S6d718Elem *p;
    u32 cnt = g_omodel_tex_anim_table.cnt;

    if (cnt != 0) {
        i = 0;
        p = g_omodel_tex_anim_table.arr;
        do {
            if (p->f0 & 0x80) {
                omodel_pre_anim_noop(i, p);
            } else if (p->f0 & 0x40) {
                omodel_post_anim_noop(i, p);
            }
            p++;
            i++;
        } while (i < cnt);
    }
}

void scd_post_init_noop(void) {

}

void scd_spawn_item_glint_fx(void) {
    extern GlobalC76B0_u15 g_game_state;
    extern Entry6d7ac g_omodel_array[];

    SVECTOR sv;
    u32 count = g_game_state.f1827C->count;
    u32 i = 0;

    while (i < count) {
        Entry6d7ac *cur = &g_omodel_array[i++];
        if (cur->f00 & 1) {
            u32 v = cur->f1E1;
            if (v & 0x80) {
                v = (v & 0x60) >> 5;
                sv.vx = 0;
                sv.vy = -90;
                sv.vz = 0;
                if (v == 0) {
                    v = 1;
                }
                esp_spawn_basic((((v * 8) + 7) << 16) | 0x05002800, 0, cur->f14, &sv);
            }
        }
    }
}

void scd_check_room_fade_trigger(void) {
    extern S6d890 g_game_state;

    if (g_game_state.f19a5c & 0x80000) {
        fade_start_channel(0x102, -0x8000, 2, 7);
        fade_set_channel_rect(2, 0x1800, 0, 0);
    }
}

void scd_run_room_init_scripts(void) {
    extern S_800c76b0_u17 g_game_state;
    extern S_80113ad0_u17 g_scd_vm_work;

    scd_advance_prng();
    scd_reset_frame_triggers();
    scd_reset_room_vm_state();
    g_scd_vm_work.f1464 = 0;
    g_scd_vm_work.f145C = g_game_state.f1827C->f48;
    scd_spawn_event_thread(0, 0);
    g_scd_vm_work.f145C = g_game_state.f1827C->f4C;
    scd_spawn_event_thread(1, 0);
    scd_execute_all_threads();
    scd_resolve_enemy_se_pair();
    scd_update_dynamic_col_anims();
    scd_post_init_noop();
    scd_spawn_item_glint_fx();
}

void scd_run_room_main_scripts(void) {
    extern S_800c76b0_u18 g_game_state;
    extern S_80113ad0_u18 g_scd_vm_work;

    scd_check_room_fade_trigger();
    if (!(g_game_state.f19A60 & 0x02000000)) {
        scd_advance_prng();
        g_scd_vm_work.f1464 = 0;
        g_scd_vm_work.f145C = g_game_state.f1827C->f4C;
        scd_spawn_event_thread(0, 1);
        scd_execute_all_threads();
    }
}

void scd_execute_all_threads(void) {
    extern s32 (*k_scd_opcode_handler_table[])(S174 *);
    extern S174 g_scd_vm_work[10];

    u32 i;

    for (i = 0; i < 10U; i++) {
        S174 *p = &g_scd_vm_work[i];
        if (p->f1 == 0) {
            continue;
        }
    loop:
        scd_debug_trace_op_noop(*p->f1C);
        switch (k_scd_opcode_handler_table[*p->f1C](p)) {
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
    scd_reset_frame_triggers();
    scd_reset_actor_event_ids();
}

s32 scd_op_break_point(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_nop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_evt_end(S6db28 *arg0) {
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

s32 scd_op_evt_next(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 2;
}

s32 scd_op_evt_chain(s32 arg0) {
    scd_load_thread_entry(arg0, (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (3))));
    return 1;
}

s32 scd_op_evt_exec(void *arg0) {
    u8 *p = (*(u8 **)((s8 *)(arg0) + 0x1C));
    u32 a = p[1];
    u32 b = p[3];
    (*(u8 **)((s8 *)(arg0) + 0x1C)) = p + 4;
    scd_spawn_event_thread(a, b);
    return 1;
}

s32 scd_op_evt_kill(void *arg0) {
    extern Unk6dbf4 g_scd_vm_work[];

    g_scd_vm_work[(*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)))].unk1 = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_if_start(void *arg0) {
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

s32 scd_op_else_start(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_v1) + (*(u16 *)((s8 *)(temp_v1) + (2))));
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 scd_op_endif(void *arg0) {
    void *temp_a0;

    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 scd_op_sleep(Arg0_u1 *arg0) {
    u8 *p = arg0->f1C++;
    s32 idx = arg0->f2;
    s8 sub;

    sub = ++arg0->f8[idx];
    arg0->fA0[idx][sub] = *(u16 *)(p + 2);
    return 1;
}

s32 scd_op_sleeping(void *arg0) {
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

s32 scd_op_wsleep(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) + 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_wsleeping(Arg6dda4 *arg0) {
    extern G800c76b0 g_game_state;

    if (g_game_state.f19a5c & 0x20) {
        return 2;
    }
    if (g_msg_work.fd00c & 0x80) {
        return 2;
    }
    arg0->f1c += 1;
    arg0->f08[arg0->f02]--;
    return 2;
}

s32 scd_op_for(Script_6de20 *arg0) {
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

s32 scd_op_for2(ScriptCtx_u1 *arg0) {
    extern s16 g_scd_work_vars[];

    ScriptOp *op = arg0->f1C;
    s32 idx = arg0->f2;
    s32 off;
    if (g_scd_work_vars[op->f5] != 0) {
        s8 depth = ++arg0->f8[idx];
        s32 tbl_idx = op->f5;
        off = op->f2;
        op = (ScriptOp *)((u8 *)op + 6);
        arg0->fA0[idx][depth] = g_scd_work_vars[tbl_idx];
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

s32 scd_op_next(void *arg0) {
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

s32 scd_op_while(Script_6dfe4 *arg0) {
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
    if (scd_eval_cond_expr(arg0, next, next[-3]) != 0) {
        return 1;
    }
    arg0->f1C = arg0->f60[idx][sp];
    arg0->f8[idx]--;
    return 1;
}

s32 scd_op_ewhile(Unk6e09c *arg0) {
    s8 idx = arg0->f2;
    arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
    arg0->f8[idx]--;
    return 1;
}

s32 scd_op_do(S6e0d4 *arg0) {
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

s32 scd_op_edwhile(Arg6e138 *arg0) {
    u8 *p = arg0->f1C + 2;
    s32 idx;
    arg0->f1C = p;
    idx = arg0->f2;
    if (scd_eval_cond_expr(arg0, p, p[-1]) != 0) {
        arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
        return 1;
    }
    arg0->f8[idx]--;
    return 1;
}

s32 scd_eval_cond_expr(Arg6e1bc *arg0, u8 *arg1, u8 arg2) {
    extern s32 (*k_scd_opcode_handler_table[])(Arg6e1bc *);

    u8 *end = arg1 + arg2;
    s32 res = k_scd_opcode_handler_table[*arg1](arg0);

    arg1 = arg0->f1c;
    while (arg1 != end) {
        u32 op = *(u16 *)arg1;
        s32 v;
        arg1 += 2;
        arg0->f1c = arg1;
        v = k_scd_opcode_handler_table[*arg1](arg0);
        arg1 = arg0->f1c;
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}

s32 scd_op_switch(Arg6e270 *arg0) {
    extern s16 g_scd_work_vars[];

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
    val = g_scd_work_vars[var];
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

s32 scd_op_case(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 6);
    return 1;
}

s32 scd_op_default(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_eswitch(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) - 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_goto(Arg0_u27 *arg0) {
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

s32 scd_op_gosub(Arg *arg0) {
    extern u8 *g_scd_event_script_base_ptr[1];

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
    p = g_scd_event_script_base_ptr[0];
    off = ((u16 *)p)[b1];
    arg0->f2 = idx;
    arg0->f1C = p + off;
    return 1;
}

s32 scd_op_return(Unk6e43c *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->f2 - 1;
    arg0->f2 = temp_v1;
    arg0->f1C = arg0->f144[(s8) temp_v1];
    arg0->f140 = (s32 *) ((unsigned char *)(((unsigned char *)(arg0) + (((s8) temp_v1 << 5) + 0xC0))) + ((arg0->f4[(s8) temp_v1] * 4) + 4));
    return 1;
}

s32 scd_op_break(S_6e48c *arg0) {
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

s32 scd_op_work_copy(S6e4d4 *arg0) {
    extern U6e4d4 g_scd_work_vars[];

    u8 *p = arg0->f1c;
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    arg0->f1c = p;
    if (is16) {
        *(u16 *)(p + off) = g_scd_work_vars[idx].h;
    } else {
        *(p + off) = g_scd_work_vars[idx].b[1];
    }
    return 1;
}

s32 scd_op_rbj_reset(void *arg0) {
    rdt_room_compact_models();
    g_scd_rbj_reset_flag = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_ck_flag(Arg_u33 *arg0) {
    u8 *p = arg0->f1C;
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    arg0->f1C = p + 4;
    return (((*(u32 *)((u8 *)k_scd_flag_bank_ptrs[b1] + ((b2 >> 5) << 2))) & (0x80000000U >> (b2 & 0x1F))) != 0) ^ (b3 == 0);
}

s32 scd_op_set_flag(Arg6e5d0 *arg0) {
    u8 *p = arg0->f1C;
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = 0x80000000U;

    arg0->f1C = p + 4;
    dst = &k_scd_flag_bank_ptrs[a][b >> 5];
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

s32 scd_op_cmp(ScdWork *arg0) {
    extern s16 g_scd_work_vars[];

    u8 *p = arg0->f1C;
    u32 t = *(u16 *)(p + 2);
    s32 imm = *(s16 *)(p + 4);
    s32 idx;
    s32 val;
    arg0->f1C = p + 6;
    idx = t >> 8;
    val = g_scd_work_vars[idx];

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

s32 scd_op_save(void *arg0) {
    extern s16 g_scd_work_vars[];

    u8 *temp_v0;
    u32 idx;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    val = *(s16 *)(temp_v0 + 2);
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 4;
    g_scd_work_vars[idx] = val;
    return 1;
}

s32 scd_op_copy(Arg0_u37 *arg0) {
    extern u16 g_scd_work_vars[];

    u8 *p = arg0->f1C;
    s32 dst = p[1];
    s32 src = p[2];

    arg0->f1C = p + 3;
    g_scd_work_vars[dst] = g_scd_work_vars[src];
    return 1;
}

s32 scd_op_calc(Arg6e79c *arg0) {
    extern u16 g_scd_work_vars[];

    Cmd6e79c *cmd = arg0->f1C;
    s32 a = cmd->f2;
    s32 b = cmd->f3;
    s32 c = cmd->f4;
    arg0->f1C = cmd + 1;
    scd_apply_alu_op(a, &g_scd_work_vars[b], c);
    return 1;
}

s32 scd_op_calc2(Arg6e7e4 *arg0) {
    extern s16 g_scd_work_vars[];

    Cmd6e7e4 *cmd = arg0->f1C;
    s32 val = g_scd_work_vars[cmd->f3];
    s32 a = cmd->f1;
    s16 *p = &g_scd_work_vars[cmd->f2];
    arg0->f1C = cmd + 1;
    scd_apply_alu_op(a, p, val);
    return 1;
}

void scd_apply_alu_op(u32 arg0, u16 *arg1, s32 arg2) {
    extern u16 camutil_bswap16(s16);

    u16 val;

    if (g_scd_member_is_u8_flag == 0) {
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
        val = camutil_bswap16((s16)*arg1);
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
        *arg1 = camutil_bswap16((s16)val);
        g_scd_member_is_u8_flag = 0;
    }
}

s32 scd_op_rnd(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    scd_advance_prng();
    return 1;
}

s32 scd_op_cut_chg(Arg6eb08 *arg0) {
    extern S_800c76b0_u1 g_game_state;

    g_game_state.f19A5C |= 0x100;
    scd_set_active_cut(arg0->f1C[1] & 0x7F);
    g_game_state.f19A5C |= 0x100000;
    arg0->f1C += 2;
    return 1;
}

s32 scd_op_cut_old(S6eb80Arg *arg0) {
    extern S6eb80 g_game_state;

    scd_set_active_cut(g_scd_prev_camera_cut);
    g_game_state.f19a5c = (g_game_state.f19a5c | 0x100000) & ~0x100;
    arg0->f1c++;
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1c = (u8 *)arg0;
    }
    return 1;
}

void scd_set_active_cut(s32 arg0) {
    extern S_800c76b0_u44 g_game_state;

    u32 prev = g_game_state.unk215FC.b[1];
    g_game_state.unk215FC.s = arg0;
    g_cam_cut_pending_flag = 1;
    g_scd_prev_camera_cut = prev;
    if (!(g_game_state.unk19A3C & 0x02000000)) {
        camutil_switch_camera_cut(arg0);
    }
}

s32 scd_op_cut_auto(Arg6ec58 *arg0) {
    extern G800c76b0 g_game_state;

    if (arg0->f1c[1] == 1) {
        g_game_state.f19a5c &= ~0x100;
    } else {
        g_game_state.f19a5c |= 0x100;
    }
    arg0->f1c += 2;
    return 1;
}

s32 scd_op_cut_replace(Arg_6ecc0 *arg0) {
    extern S_800c76b0_u46 g_game_state;

    u8 *cmd = arg0->f1C;
    Entry20 *p = g_game_state.f1827C->f28;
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
    if (!(g_game_state.f19A3C & 0x02000000) && g_game_state.f18294->f2 == a2) {
        camutil_switch_camera_cut(a1);
    }
    arg0->f1C += 3;
    return 1;
}

s32 scd_op_cut_be_set(Arg6edb0 *arg0) {
    extern G800c76b0_u47 g_game_state;

    Elem6edb0 *p = g_game_state.f1827c->f28;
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

s32 scd_op_message_on(Arg0_u48 *arg0) {
    extern S_800c76b0_u48 g_game_state;

    u8 *p = arg0->f1C;
    s32 a2 = p[2];
    s32 a1 = p[3] | 0x300;
    u32 s0 = *(u16 *)(p + 4) << 16;

    arg0->f1C = p + 6;
    msg_open_dialogue(0, a1, a2, s0);
    g_game_state.f19A60 |= s0;
    return 1;
}

s32 scd_op_aot_set(S6ee90Arg *arg0) {
    extern S6ee90 g_game_state;

    u8 idx = arg0->f1c[1];
    if (g_game_state.f184b0[idx] == NULL) {
        g_game_state.f20f54 += 1;
    }
    g_game_state.f184b0[idx] = arg0->f1c + 2;
    arg0->f1c += 0x14;
    return 1;
}

s32 scd_op_aot_set_4p(S6eef4Arg *arg0) {
    extern S6eef4 g_game_state;

    u8 idx = arg0->f1c[1];
    if (g_game_state.f184b0[idx] == NULL) {
        g_game_state.f20f54 += 1;
    }
    g_game_state.f184b0[idx] = arg0->f1c + 2;
    arg0->f1c[3] |= 0x80;
    arg0->f1c += 0x1C;
    return 1;
}

s32 scd_op_door_aot_set(Arg6ef68 *arg0) {
    extern S_800c76b0_u51 g_game_state;

    u32 idx = arg0->f1C[1];
    if (g_game_state.f184B0[idx] == NULL) {
        g_game_state.f20F54++;
    }
    g_game_state.f184B0[idx] = arg0->f1C + 2;
    arg0->f1C += 0x20;
    return 1;
}

s32 scd_op_door_aot_set_4p(Arg6efcc *arg0) {
    extern S_800c76b0_u52 g_game_state;

    u32 idx = arg0->f1C[1];
    if (g_game_state.f184B0[idx] == NULL) {
        g_game_state.f20F54++;
    }
    g_game_state.f184B0[idx] = arg0->f1C + 2;
    arg0->f1C[3] |= 0x80;
    arg0->f1C += 0x28;
    return 1;
}

s32 scd_op_item_aot_set(ScriptObj *arg0) {
    extern S_800c76b0_u53 g_game_state;

    s32 pad[2];
    S_800c76b0_u53 *g = &g_game_state;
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
        tbl = k_scd_item_flag_bank_hi;
    } else {
        tbl = k_scd_item_flag_bank_lo;
    }
    if (bitflag_test(tbl, f12) != 0) {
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

s32 scd_op_item_aot_set_4p(Arg6f1b0 *arg0) {
    extern GlobalC76B0_u1_2 g_game_state;

    GlobalC76B0_u1_2 *g = &g_game_state;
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
    if (bitflag_test(g->f215F8 >= 4 ? k_scd_item_flag_bank_hi : k_scd_item_flag_bank_lo, flg) != 0) {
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

s32 scd_op_aot_reset(Arg6f32c *arg0) {
    extern S_800c76b0_u55 g_game_state;

    Cmd6f32c *p = arg0->f1C;
    s32 x = p->f1;
    Obj6f32c *obj = g_game_state.f184B0[x];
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

s32 scd_op_aot_on(S6f3b4Arg *arg0) {
    extern S6f3b4G g_game_state;

    u8 *p = g_game_state.f184b0[arg0->f1c[1]];
    u8 *a0;

    g_aot_cur_entry_ptr = p;
    if (p[1] & 0x80) {
        a0 = p + 0x14;
    } else {
        a0 = p + 0xC;
    }
    k_aot_handler_table[p[0]](a0, p);
    arg0->f1c += 2;
    return 1;
}

s32 scd_op_obj_model_set(ScriptCtx_u57 *arg0) {
    extern G8010bc34 g_omodel_tex_anim_table;

    extern void omodel_init_slot(s32, void *);

    extern void gte_rot_matrix_yxz(void *, void *);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern G800c76b0_u57 g_game_state;
    extern s32 k_gte_identity_mtx;

    ScriptCmd26 *cmd = arg0->pc;
    G800c76b0_u57 *g = &g_game_state;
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
    if (g_game_state.omodel_end < om + 1) {
        g_game_state.omodel_end = om + 1;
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
        om->f70 = &k_gte_identity_mtx;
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
        omodel_init_slot(id, ((RoomEntryB0 *)t0)->f08);
    } else {
        om->f00 = 0;
    }
    gte_rot_matrix_yxz(&om->f64, om->f14);
    gte_comp_matrix_asm(om->f70, om->f14, om->f44);
    t0 = cmd->f03;
    t1 = cmd->f04;
    t2 = cmd->f05;
    if (t0 & 0xC0) {
        Entry1C *e = &g_omodel_tex_anim_table.entries[g_omodel_tex_anim_table.count];
        e->f00 = t0;
        e->f02 = t1;
        e->f03 = t2;
        e->f01 = 0;
        e->f18 = om;
        om->f360 = e;
        g_omodel_tex_anim_table.count++;
    } else {
        om->f360 = NULL;
    }
    omodel_update_bounds(om);
    arg0->pc = (ScriptCmd26 *)((u8 *)cmd + 0x26);
    return 1;
}

s32 scd_op_super_set(Arg_6f740 *arg0) {
    extern S_800c76b0_u58 g_game_state;
    extern s32 k_gte_identity_mtx;

    Cmd_16 *t0 = arg0->f1C;
    Sub_154 *a3 = arg0->f154;
    S_800c76b0_u58 *g = &g_game_state;
    u32 a1 = t0->f2;
    u32 a2 = t0->f3;
    Actor_6f740 *act;
    s32 x, y;

    switch (a1 & 0xC0) {
    case 0x00:
        a3->f70 = &k_gte_identity_mtx;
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

s32 scd_op_super_on(S_arg0 *arg0) {
    extern void gte_rot_matrix_yxz(SVECTOR_u1 *, MATRIX *);
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
    extern S_800c76b0_u59 g_game_state;
    extern S_ent g_omodel_array[];
    extern MATRIX k_gte_identity_mtx;

    MATRIX m1;
    MATRIX m2;
    SVECTOR_u1 sv;
    SVECTOR_u1 v;
    MATRIX *mp;
    S_cmd *cmd;
    S_ent *ent;
    SVECTOR_u1 *svp;
    u32 a1, a2;

    cmd = arg0->f1C;
    a1 = cmd->f2;
    a2 = cmd->f3;
    switch (a1 & 0xC0) {
    case 0x00:
        mp = &k_gte_identity_mtx;
        break;
    case 0x40:
        if (a2 & 0x80) {
            ent = &g_player_actor;
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &g_player_actor.f14;
        }
        break;
    case 0x80:
        if (a2 & 0x80) {
            ent = g_game_state.arr[a1 - 0x80];
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &g_game_state.arr[a1 - 0x80]->f14;
        }
        break;
    case 0xC0:
        mp = &g_omodel_array[a1 - 0xC0].f44;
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
    gte_rot_matrix_yxz(svp, &m1);
    gte_comp_matrix_asm(mp, &m1, &m2);
    ent = arg0->f154;
    ent->f14.t[0] = m2.t[0];
    ent->f14.t[1] = m2.t[1];
    ent->f14.t[2] = m2.t[2];
    sv.vx = 1000;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&m2, svp, &v);
    wpn_vec_to_yaw_pitch(&v, svp);
    ent->f64 = sv.vx;
    ent->f66 = sv.vy;
    ent->f68 = sv.vz + 0x400;
    arg0->f1C = cmd + 1;
    return 1;
}

s32 scd_op_super_reset(void *arg0) {
    extern s32 k_gte_identity_mtx;

    ScdSuperResetCmd *cmd;
    ScdActorWork *actor;
    s32 a, b, c;

    actor = (*(ScdActorWork **)((s8 *)(arg0) + (0x154)));
    cmd = (*(ScdSuperResetCmd **)((s8 *)(arg0) + (0x1C)));
    actor->super_mtx = &k_gte_identity_mtx;
    actor->pos_x = actor->old_pos_x;
    actor->pos_y = actor->old_pos_y;
    actor->pos_z = actor->old_pos_z;
    a = cmd->rot_x;
    b = cmd->rot_y;
    c = cmd->rot_z;
    actor->cdir_x = a;
    actor->cdir_y = b;
    actor->cdir_z = c;
    (*(ScdSuperResetCmd **)((s8 *)(arg0) + (0x1C))) = cmd + 1;
    return 1;
}

s32 scd_op_work_set(Arg_6fb48 *arg0) {
    extern S_800c76b0_u61 g_game_state;
    extern Obj_368_u61 g_omodel_array[];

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
        arg0->f154 = g_game_state.f19D38[0];
        break;
    case 2:
        arg0->f154 = g_game_state.f19D38[1];
        break;
    case 3:
        arg0->f154 = g_game_state.f19D38[id + 2];
        break;
    case 4:
        arg0->f154 = &g_omodel_array[id];
        break;
    case 5:
        arg0->f154 = g_doortrans_obj_ptrs[id];
        break;
    }
    return 1;
}

s32 scd_op_parts_set(s32 arg0) {
    extern s32 camutil_bswap16();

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
        (*(s16 *)((s8 *)(temp_s0) + (0xCC))) = camutil_bswap16((s16) temp_a0_2);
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

s32 scd_op_speed_set(S_arg0_u63 *arg0) {
    Cmd_u63 *p = arg0->unk1C;
    u32 idx = p->unk1;
    u16 val = p->unk2;
    arg0->unk1C = p + 1;
    *(u16 *)((u32)(idx * 2) + (u32)arg0 + 0x158) = val;
    return 1;
}

s32 scd_op_add_speed(S6fd58Arg *arg0) {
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

s32 scd_op_add_aspeed(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x158))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x158))) + (*(u16 *)((s8 *)(arg0) + (0x164))));
    (*(u16 *)((s8 *)(arg0) + (0x15A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15A))) + (*(u16 *)((s8 *)(arg0) + (0x166))));
    (*(u16 *)((s8 *)(arg0) + (0x15C))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15C))) + (*(u16 *)((s8 *)(arg0) + (0x168))));
    (*(u16 *)((s8 *)(arg0) + (0x15E))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15E))) + (*(u16 *)((s8 *)(arg0) + (0x16A))));
    (*(u16 *)((s8 *)(arg0) + (0x160))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x160))) + (*(u16 *)((s8 *)(arg0) + (0x16C))));
    (*(u16 *)((s8 *)(arg0) + (0x162))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x162))) + (*(u16 *)((s8 *)(arg0) + (0x16E))));
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_pos_set(S6fe44Arg *arg0) {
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

s32 scd_op_dir_set(Arg6fe74 *arg0) {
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

s32 scd_op_member_set(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    scd_write_actor_member((*(s32 *)((s8 *)(arg0) + (0x154))), (*(u8 *)((s8 *)(temp_v0) + (1))), (*(s16 *)((s8 *)(temp_v0) + (2))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}

s32 scd_op_member_set2(void *arg0) {
    extern s16 g_scd_work_vars[];

    u8 *temp_a1 = *(u8 **)((s8 *)arg0 + 0x1C);
    scd_write_actor_member(*(s32 *)((s8 *)arg0 + 0x154), temp_a1[1], g_scd_work_vars[temp_a1[2]]);
    *(u8 **)((s8 *)arg0 + 0x1C) += 3;
    return 1;
}

void scd_write_actor_member(u8 *arg0, s32 arg1, s32 arg2) {
    ScdActorWork *actor = (ScdActorWork *)arg0;

    switch (arg1) {
    case 1:
        actor->be_flag_hi = arg2;
        break;
    case 0:
        actor->be_flag_lo = arg2;
        break;
    case 2:
        actor->routine_0 = arg2;
        break;
    case 3:
        actor->routine_1 = arg2;
        break;
    case 4:
        actor->routine_2 = arg2;
        break;
    case 5:
        actor->routine_3 = arg2;
        break;
    case 6:
        actor->id = arg2;
        break;
    case 7:
        actor->model_type = arg2;
        break;
    case 8:
        actor->type = arg2;
        break;
    case 9:
        actor->obj_no = arg2;
        break;
    case 10:
        actor->status_flag = arg2;
        break;
    case 11:
        actor->pos_x = arg2;
        break;
    case 12:
        actor->pos_y = arg2;
        break;
    case 13:
        actor->pos_z = arg2;
        break;
    case 14:
        actor->cdir_x = arg2;
        break;
    case 15:
        actor->cdir_y = arg2;
        break;
    case 16:
        actor->cdir_z = arg2;
        break;
    case 17:
        actor->floor_no = arg2;
        break;
    case 18:
        actor->life = arg2;
        break;
    case 19:
        actor->neck_pos_y = arg2;
        break;
    case 20:
        actor->target_x = arg2;
        break;
    case 21:
        actor->target_z = arg2;
        break;
    case 22:
        actor->neck_angle = arg2;
        break;
    case 23:
        actor->free_0 = arg2;
        break;
    case 24:
        actor->free_1 = arg2;
        break;
    case 25:
        actor->free_2 = arg2;
        break;
    case 26:
        actor->free_3 = arg2;
        break;
    case 27:
        actor->speed_x.byte_val = arg2;
        break;
    case 28:
        actor->speed_x.half_val = arg2;
        break;
    case 29:
        actor->speed_y = arg2;
        break;
    case 30:
        actor->speed_z = arg2;
        break;
    case 31:
        actor->move_no = arg2;
        break;
    case 32:
        actor->col_ofs_x = arg2;
        break;
    case 33:
        actor->col_ofs_y = arg2;
        break;
    case 34:
        actor->col_ofs_z = arg2;
        break;
    case 35:
        actor->col_size_x = arg2;
        break;
    case 36:
        actor->col_size_y = arg2;
        break;
    case 37:
        actor->col_size_z = arg2;
        break;
    case 38:
        actor->water_level = arg2;
        break;
    case 39:
        actor->dest_x = arg2;
        break;
    case 40:
        actor->dest_z = arg2;
        break;
    case 41:
        actor->extra_0 = arg2;
        break;
    case 42:
        actor->extra_1 = arg2;
        break;
    case 43:
        actor->damage_cnt = arg2;
        break;
    }
}

s32 scd_op_member_copy(void *arg0) {
    extern s16 g_scd_work_vars[];

    s8 *temp_v0;
    s32 idx;
    s32 a1;

    temp_v0 = (*(s8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    a1 = temp_v0[2];
    (*(s8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 3;
    g_scd_work_vars[idx] = scd_read_actor_member((*(s32 *)((s8 *)(arg0) + (0x154))), a1);
    return 1;
}

s32 scd_op_member_cmp(S70120Obj *arg0) {
    S70120Cmd *cmd = arg0->f1c;
    u32 op = cmd->f02;
    s32 val = cmd->f04;
    s32 lhs;

    arg0->f1c = cmd + 1;
    lhs = scd_read_actor_member(arg0->f154, op >> 8);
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

s32 scd_read_actor_member(u8 *arg0, s32 arg1) {
    ScdActorWork *actor = (ScdActorWork *)arg0;

    switch (arg1) {
    case 1:
        return actor->be_flag_hi;
    case 0:
        return actor->be_flag_lo;
    case 2:
        return actor->routine_0;
    case 3:
        return actor->routine_1;
    case 4:
        return actor->routine_2;
    case 5:
        return actor->routine_3;
    case 6:
        return actor->id;
    case 7:
        return actor->model_type;
    case 8:
        return actor->type;
    case 9:
        return actor->obj_no;
    case 10:
        return actor->status_flag;
    case 11:
        return actor->pos_x;
    case 12:
        return actor->pos_y;
    case 13:
        return actor->pos_z;
    case 14:
        return actor->cdir_x;
    case 15:
        return actor->cdir_y;
    case 16:
        return actor->cdir_z;
    case 17:
        return actor->floor_no;
    case 18:
        return actor->life;
    case 19:
        return actor->neck_pos_y;
    case 20:
        return actor->target_x;
    case 21:
        return actor->target_z;
    case 22:
        return actor->neck_angle;
    case 23:
        return actor->free_0;
    case 24:
        return actor->free_1;
    case 25:
        return actor->free_2;
    case 26:
        return actor->free_3;
    case 27:
        return actor->speed_x.byte_val;
    case 28:
        return actor->speed_x.half_val;
    case 29:
        return actor->speed_y;
    case 30:
        return actor->speed_z;
    case 31:
        return actor->move_no;
    case 32:
        return actor->col_ofs_x;
    case 33:
        return actor->col_ofs_y;
    case 34:
        return actor->col_ofs_z;
    case 35:
        return actor->col_size_x;
    case 36:
        return actor->col_size_y;
    case 37:
        return actor->col_size_z;
    case 38:
        return actor->water_level;
    case 39:
        return actor->dest_x;
    case 40:
        return actor->dest_z;
    case 41:
        return actor->extra_0;
    case 42:
        return actor->extra_1;
    case 43:
        return actor->damage_cnt;
    }
}

s32 scd_op_member_calc(S7040c *arg0) {
    u8 *p = arg0->f1c;
    u32 v1 = *(u16 *)(p + 2);
    s32 v2 = *(s16 *)(p + 4);

    scd_apply_alu_op(v1 >> 8, scd_get_actor_member_ptr(arg0->f154, v1 & 0xFF), v2);
    arg0->f1c += 6;
    return 1;
}

s32 scd_op_member_calc2(S70474 *arg0) {
    extern s16 g_scd_work_vars[];

    s32 tmp = scd_get_actor_member_ptr(arg0->f154, arg0->f1c[2]);
    scd_apply_alu_op(arg0->f1c[1], tmp, g_scd_work_vars[arg0->f1c[3]]);
    arg0->f1c += 4;
    return 1;
}

void *scd_get_actor_member_ptr(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        return arg0 + 0x000;
    case 0:
        return arg0 + 0x002;
    case 2:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x004;
    case 3:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x005;
    case 4:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x006;
    case 5:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x007;
    case 6:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x008;
    case 7:
        return arg0 + 0x1AA;
    case 8:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x00A;
    case 9:
        g_scd_member_is_u8_flag++;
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
        g_scd_member_is_u8_flag++;
        return arg0 + 0x1E0;
    case 28:
        return arg0 + 0x1E0;
    case 29:
        return arg0 + 0x1E2;
    case 30:
        return arg0 + 0x1E4;
    case 31:
        g_scd_member_is_u8_flag++;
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
        g_scd_member_is_u8_flag++;
        return arg0 + 0x26F;
    }
}

s32 scd_op_dir_ck(void *arg0) {
    void *temp_v0;

    temp_v0 = (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = temp_v0;
    return actor_calc_turn_step_xz((*(s32 *)((s8 *)(arg0) + (0x154))), (*(s16 *)((s8 *)(temp_v0) + (-6))), (*(s16 *)((s8 *)(temp_v0) + (-4))), (*(s16 *)((s8 *)(temp_v0) + (-2)))) == 0;
}

#define RAND_ROUND(out, scale, bias) \
    { \
        f32 v, av, frac; \
        g_lcg_rng_seed = g_lcg_rng_seed * 0x41C64E6D + 0x3039; \
        v = (f32)((((f64)(((g_lcg_rng_seed >> 16) & 0x7FFF) % 32767) / 32767.0) * (scale)) + (bias)); \
        frac = av = (v < 0.0f) ? -v : v; \
        frac = frac - (f32)(s32)av; \
        if ((f64)frac > 0.5) { \
            if ((f64)v > 0.0) { \
                v = (f32)((f64)v + (1.0 - (f64)frac)); \
            } else { \
                v = v - frac; \
            } \
        } else if ((f64)v >= 0.0) { \
            v = v - frac; \
        } else { \
            v = (f32)((f64)v - (1.0 - (f64)frac)); \
        } \
        (out) = v; \
    }
void scd_randomize_room_items(void) {
    extern GlobalC76B0_u1 g_game_state;
    extern void omodel_init_slot(u32, u8 *, u8 *, u8 *);

    s32 saved_rng;
    s32 idx;
    s32 r_idx;
    u32 count;
    u32 total;
    u32 char_idx;

    if (g_game_state.u215F8.s == 0 || g_game_state.u215F8.w == 0x10000) {
        return;
    }
    if (g_game_state.f19A88 == 14 || g_game_state.f19A88 == 15) {
        g_scd_rand_last_char_id = g_game_state.f19A88;
        return;
    }
    if (g_scd_rand_last_char_id == 14 || g_scd_rand_last_char_id == 15) {
        g_scd_rand_last_char_id = g_game_state.f19A88;
        return;
    }

    idx = 0;
    count = 0;
    saved_rng = g_lcg_rng_seed;
    total = g_game_state.f20F54;
    char_idx = g_game_state.f19A5C >> 31;
    g_scd_rand_last_char_id = g_game_state.f19A88;

    while (1) {
        ItemObj *item;
        u8 *entry = NULL;

        if (count >= total) {
            break;
        }
        item = g_game_state.f184B0[idx++];

        if (item == NULL) {
            continue;
        }
        do { count++; } while (0);
        if (item->f00 != 2) {
            continue;
        }

        g_lcg_rng_seed = k_scd_rand_seed_table[g_game_state.f21962 >> 4] * item->f10 * 0x41C64E6D + 0x3039;

        switch (item->f0C) {
        case 29:
            RAND_ROUND(item->f0E, 36.0, 36.0);
            goto pick_ammo;
        case 21:
            RAND_ROUND(item->f0E, 7.0, 7.0);
            goto pick_ammo;
        case 20:
            RAND_ROUND(item->f0E, 15.0, 15.0);
            goto pick_ammo;
        case 22:
            RAND_ROUND(item->f0E, 8.0, 8.0);
            goto pick_ammo;
        case 25:
            RAND_ROUND(item->f0E, 6.0, 6.0);
            goto pick_ammo;
        case 24:
            RAND_ROUND(item->f0E, 6.0, 6.0);
        pick_ammo:
            { f32 r; RAND_ROUND(r, 9.0, 0.0); r_idx = (s32)r; entry = k_scd_rand_item_table_ptrs[char_idx | (((u32)item << 1) & 1U)]->f00 + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x26) {
                item->f0E = 1;
            }
            break;
        case 35:
        case 38:
        case 39:
        case 40:
            { f32 r; RAND_ROUND(r, 7.0, 0.0); r_idx = (s32)r; entry = k_scd_rand_item_table_ptrs[char_idx | (((u32)item << 1) & 1U)]->f04 + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x14) {
                RAND_ROUND(item->f0E, 15.0, 15.0);
            }
            break;
        default:
            continue;
        }

        if (entry != NULL) {
            u32 slot = item->f12;
            item->f0C = entry[0];
            if (slot < 0x20U) {
                s32 has_obj = g_game_state.f1A30C[slot].f00;
                u8 *base = g_rdt_rand_item_omd_buf;
                if (base != NULL && has_obj != 0) {
                    omodel_init_slot(slot, base + entry[1] * 0xB0 + 8, base, entry);
                }
            }
        }
    }

    g_lcg_rng_seed = saved_rng;
}
