/* Merged Pure-C TU: ovl01/game/ovl01_mod_197 (67 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
} Cmd71180;
typedef struct {
    u8 pad0[0x1C];
    Cmd71180 *cmd;
} Scr71180;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x334];
} Ent71180;
typedef struct {
    u8 pad0[0x19D38];
    Ent71180 *ptrs[34];
} Global71180;
typedef struct {
    u8 pad[8];
    u16 f8;
    u8 padA[6];
} Elem712e8;
typedef struct {
    u8 pad[0x20];
    Elem712e8 *f20;
} Sub1827C;
typedef struct {
    u8 pad[0x1827C];
    Sub1827C *f1827C;
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Cmd712e8;
typedef struct {
    u8 pad[0x1C];
    Cmd712e8 *f1C;
} Arg712e8;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8[3];
    s16 fe;
} Cmd71340;
typedef struct {
    u8 pad[0x1C];
    Cmd71340 *f1c;
} Arg71340;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Cmd713e0;
typedef struct {
    u8 pad[0x1C];
    Cmd713e0 *f1C;
} Arg713e0;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec16_713e0;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} S7148cVec;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    s16 f14;
} S7148cCmd;
typedef struct {
    u8 pad[0x1C];
    S7148cCmd *f1c;
} S7148cObj;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 f0, f1; u16 f2; u16 f4; u16 f6, f8, fA, fC, fE, f10, f12, f14; } ScriptOp;
typedef struct { u8 pad0[0x1C]; ScriptOp *f1C; } ScriptCtx;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S71618;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
} S716b0Arg;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad0[0x18 - 2];
    s16 f18;
    u8 pad1[0x6C - 0x1A];
    s32 f6c;
    u8 pad2[0x7C - 0x70];
} S716b0Ent;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x178 - 0x38];
} Part178;
typedef struct {
    u8 pad00[0x14];
    u8 f14[0x234 - 0x14];
    Part178 *f234;
} Work;
typedef struct {
    u8 pad00[0x19D38];
    Work *f19D38[18];
} GState;
typedef struct {
    u8 data[0x368];
} Entry368;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S71950A;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad8[0x1E0];
    u8 f1e8;
    s8 f1e9;
    u8 pad1ea[0x7E];
    s16 f268;
    u8 pad26a[6];
    s16 f270;
    s16 f272;
} S71950B;
typedef struct {
    u8 pad0[0x1C];
    S71950A *f1c;
    u8 pad20[0x134];
    S71950B *f154;
} S71950Arg;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 f8;
    u8 pad9[0x257];
    u16 f260;
    u16 f262;
    u8 pad264[3];
    u8 f267;
    u16 f268;
    u8 pad26A[6];
    s16 f270;
    s16 f272;
    u16 f274;
    u16 f276;
} Sub_154;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
} Cmd8;
typedef struct {
    u8 pad0[0x1C];
    Cmd8 *f1C;
    u8 pad20[0x134];
    Sub_154 *f154;
} Arg_7199c;
typedef struct { u8 pad[0x1C]; u8 *f1C; } Arg;
typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
} CmdA;
typedef struct {
    u8 pad0[0x13C];
    u8 f13C;
    u8 f13D;
} SubBC0;
typedef struct {
    u8 pad0[0x20C];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x22];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
} TargetObj;
typedef struct {
    u8 pad0[0x1C];
    CmdA *f1C;
    u8 pad20[0x134];
    TargetObj *f154;
} ScriptObj;
typedef struct {
    u8 pad[0x268];
    u16 f268;
} Sub71d28;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x134];
    Sub71d28 *f154;
} Arg71d28;
typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} ScriptCtx_u21;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    u16 f12;
    u16 f14;
} SpawnCmd;
typedef struct {
    u8 pad00[0x4C];
    u32 f4C;
} Sub27C;
typedef struct Obj {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 pad0A[2];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2A];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x64];
    u8 f1A0;
    u8 f1A1;
    u8 f1A2;
    u8 pad1A3;
    u32 f1A4;
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[8];
    s16 f1B4;
    s16 f1B6;
    u8 pad1B8[0x2E];
    u8 f1E6;
    u8 pad1E7;
    u8 f1E8;
    u8 pad1E9[3];
    u8 f1EC;
    u8 pad1ED[3];
    s16 f1F0;
    u8 pad1F2[2];
    u16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x20];
    u32 f218;
    u32 f21C;
    u32 f220;
    u32 f224;
    u32 f228;
    u8 pad22C[0x2C];
    u32 f258;
    u8 f25C;
    u8 pad25D;
    s16 f25E;
    u8 pad260[8];
    s16 f268;
    u8 f26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    u8 pad278[2];
    s16 f27A;
    u8 pad27C[4];
    u32 f280;
    u32 f284;
    u8 pad288[4];
    u32 f28C;
    u32 f290;
    u8 pad294[2];
    u8 f296;
    u8 pad297[9];
    u32 f2A0;
    u32 f2A4;
    u8 pad2A8[6];
    s16 f2AE;
} Obj;
typedef struct {
    u8 pad00[0x1827C];
    Sub27C *f1827C;
    u8 pad18280[4];
    u32 f18284;
    u8 pad18288[4];
    Obj **f1828C;
    u8 pad18290[0x17CC];
    u32 f19A5C;
    u8 pad19A60[0x16];
    u8 f19A76;
    u8 pad19A77[0x2C1];
    Obj *f19D38[32];
    u8 pad19DB8[0x7840];
    s16 f215F8;
} GlobalC76B0;
typedef struct {
    u8 pad00[0x145C];
    u32 f145C;
    Obj *f1460;
    u8 f1464;
    u8 pad1465;
    u8 f1466;
    u8 f1467;
    u8 f1468;
    u8 pad1469[3];
    u8 f146C;
    u8 f146D;
} Global113AD0;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} S722ccCmd;
typedef struct {
    u8 pad[0x1C];
    S722ccCmd *f1c;
} S722ccArg;
typedef struct {
    u8 pad[0x18264];
    s32 f18264;
} S722cc;
typedef struct {
    u8 pad[0x18268];
    u32 f18268;
} S_800c76b0_u23;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Cmd72314;
typedef struct {
    u8 pad[0x1C];
    Cmd72314 *f1C;
} Arg72314;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} ScriptOp_u26;
typedef struct {
    u8 pad0[0x1C];
    ScriptOp_u26 *f1C;
} ScriptCtx_u26;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT;
typedef struct {
    s16 f0;
    u8 pad2[0x2A];
} FadeSlot;
typedef struct {
    u8 pad[0x19A5C];
    u32 unk19A5C;
} S_800c76b0_u28;
typedef struct {
    u8 pad[0x146E];
    u8 f146E;
} S_80113ad0;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg725dc;
typedef struct {
    s32 f[10];
} Light72670;
typedef struct {
    u8 pad0[0x1C];
    s8 *f1C;
} Arg72670;
typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} ScdWork;
typedef struct {
    u8 pad00[8];
    u8 f08;
} UnkBF98;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} Item4;
typedef struct {
    u8 pad00[0x21818];
    Item4 f21818[16];
} GState_u37;
typedef struct {
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} S4;
typedef struct {
    u8 pad[0x21818];
    S4 unk21818[64];
} S_800c76b0_u38;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Item728ec;
typedef struct {
    u8 pad[0x21818];
    Item728ec items[16];
} G800c76b0;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg728ec;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S72978Arg;
typedef struct {
    u8 pad[0x1AA];
    u16 f1aa;
} S72978E1130;
typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fa;
} S72978BF98;
typedef struct {
    u8 pad0[0x18284];
    u32 f18284;
} S_800c76b0_u41;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg72a24;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Sub_208;
typedef struct {
    u8 pad0[0x208];
    Sub_208 *f208;
} Obj_72acc;
typedef struct {
    u32 f0;
    u8 pad4[0x19D34];
    Obj_72acc *f19D38[16];
} S_800c76b0_u42;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
} Cmd_14;
typedef struct {
    u8 pad0[0x1C];
    Cmd_14 *f1C;
} Arg_72acc;
typedef struct {
    u8 pad0[0x2C];
    u8 *f2C;
} Sub_72c3c;
typedef struct {
    u8 pad0[0x1827C];
    Sub_72c3c *f1827C;
    u8 pad1[0x937C];
    s16 f215FC;
} S_800c76b0_u43;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Obj_72c3c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Cmd_72c3c;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    u8 pad0[0x10];
    Entry6 e[4];
} Room28;
typedef struct {
    u8 pad[0x22];
    u16 f22[3];
} Elem72d04;
typedef struct {
    u8 pad[0x2C];
    Elem72d04 *f2C;
} Sub72d04;
typedef struct {
    u8 pad0[0x1827C];
    Sub72d04 *f1827C;
    u8 pad1[0x937C];
    s16 f215FC;
} S_800c76b0_u44;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg72d04;
typedef struct {
    u8 pad[0x2C];
    u8 *f2c;
} S72d64Inner;
typedef struct {
    u8 pad0[0x1827C];
    S72d64Inner *f1827c;
    u8 pad1[0x215FC - 0x18280];
    s16 f215fc;
} S72d64G;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S72d64Arg;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
} S72ddcTri;
typedef struct {
    u8 pad[0x10];
    S72ddcTri tris[4];
} S72ddcEntry;
typedef struct {
    u8 pad[0x2C];
    S72ddcEntry *f2c;
} S72ddcRoom;
typedef struct {
    u8 pad[0x1827C];
    S72ddcRoom *f1827c;
} S72ddcGlob;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
} S72ddcCmd;
typedef struct {
    u8 pad[0x1C];
    S72ddcCmd *f1c;
} S72ddcObj;
typedef struct {
    u8 pad[0x22];
    u16 f22[3];
} Elem72e9c;
typedef struct {
    u8 pad[0x2C];
    Elem72e9c *f2c;
} Sub72e9c;
typedef struct {
    u8 pad[0x1827C];
    Sub72e9c *f1827c;
} G800c76b0_u47;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg72e9c;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
} S72ef4Arg;
typedef struct {
    u8 pad0[0x2C];
    u8 *f2c;
} S72ef4Sub;
typedef struct {
    u8 pad0[0x1827C];
    S72ef4Sub *f1827c;
} S72ef4Glob;
typedef struct {
    u8 pad[0x21270];
    u16 unk21270;
} S_800c76b0_u49;
typedef struct {
    u16 f00;
    u8 pad[0xA];
} Elem72f94;
typedef struct {
    u8 pad[0x34];
    Elem72f94 *f34;
} Sub72f94;
typedef struct {
    u8 pad[0x1827C];
    Sub72f94 *f1827c;
} G800c76b0_u50;
typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg72f94;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x7F00];
    u16 f21960;
} S_800c76b0_u52;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad1[0x1A1];
    u16 f1AA;
    u8 pad2[0x46];
    u16 f1F2;
    u8 pad3[0xA];
    s16 f1FE;
    u8 pad4[0x54];
    s32 *f254;
    u8 pad5[4];
    s8 f25C;
    u8 pad6[0x5B];
    u16 f2B8;
} Sub73058;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad1[0x134];
    Sub73058 *f154;
} Arg73058;
typedef struct S73100Sub S73100Sub;
struct S73100Sub {
    u8 pad0[4];
    u32 f04;
    u8 pad1[0x1AA - 8];
    u16 f1aa;
    u8 pad2[0x1F2 - 0x1AC];
    s16 f1f2;
    u8 pad3[0x1FE - 0x1F4];
    s16 f1fe;
    u8 pad4[0x254 - 0x200];
    S73100Sub *f254;
    u8 pad5[0x25C - 0x258];
    u8 f25c;
};
typedef struct {
    u8 pad0[0x1C];
    s32 f1c;
    u8 pad1[0x154 - 0x20];
    S73100Sub *f154;
} S73100Arg;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
} S73100Glob;
typedef struct {
    u8 pad0[0x1F2];
    s16 unk1F2;
    u8 pad1[0xA];
    s16 unk1FE;
} S_Sub;
typedef struct {
    u8 pad0[0x19D3C];
    S_Sub *unk19D3C;
    u8 pad1[0x2195F - 0x19D40];
    s8 unk2195F;
    s16 unk21960;
} S_800c76b0_u54;
typedef struct {
    u8 pad0[0x19A41];
    u8 f19A41;
    u16 f19A42;
    u16 f19A44;
    u16 f19A46;
    u8 pad1[0x14];
    s32 f19A5C;
} S_800c76b0_u55;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} S_800c76b0_u56;
typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    u32 f60;
    u8 pad64[0xCC];
    u16 f130;
    u16 f132;
    u16 f134;
    u16 f136;
    s16 f138;
    u8 pad13A[2];
    u16 f13C;
    u8 pad13E[0x3A];
} Elem73224;
typedef struct {
    u8 pad0[0x234];
    Elem73224 *f234;
} Sub73224;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Cmd73224;
typedef struct {
    u8 pad0[0x1C];
    Cmd73224 *f1C;
    u8 pad20[0x134];
    Sub73224 *f154;
} Arg73224;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} G800c76b0_u57;
typedef struct { u8 f0, f1, f2, f3; u8 pad4[0x14]; s32 f18; } Entry_bc34;
typedef struct { Entry_bc34 entries[30]; u8 pad348[2]; u8 count; } Table_bc34;
typedef struct { u8 pad0[0x1C]; u8 *f1C; u8 pad20[0x134]; s32 f154; } Obj_7337c;
typedef struct {
    u8 pad0[0x19C72];
    u16 unk19C72;
    u8 pad1[0xA];
    u16 unk19C7E;
    u8 pad2[0xB4];
    s16 unk19D34;
    s8 unk19D36;
} S_800c76b0_u59;
typedef struct {
    u8 pad[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
} S_800c76b0_u60;
typedef struct {
    u8 pad0[0x10];
    s8 f10;
    u8 pad1[0x3579];
    u8 f358A;
} S_8012bf98;
typedef struct {
    u8 f0;
    u8 pad[0x43];
    u32 f44;
} S_80131780;
typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg73448;
typedef struct {
    u8 pad[0x28];
    s32 x;
    s32 y;
    s32 z;
} Ent734b0;
typedef struct {
    u8 pad[0x19D38];
    Ent734b0 *ents[16];
} G800c76b0_u61;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Cmd734b0;
typedef struct {
    u8 pad[0x1C];
    Cmd734b0 *f1c;
} Arg734b0;
typedef struct {
    u8 pad[0x19D34];
    u16 unk19D34;
} S_800c76b0_u62;
typedef struct {
    u8 pad[0x19D34];
    s16 f19D34;
    s8 f19D36;
} S_800c76b0_u63;

extern Ent71180 g_omodel_array[];
extern S716b0Ent g_esp_slot_pool[96];
extern Entry368 g_omodel_matrix_slots[];
extern u8 k_gte_identity_mtx[];
extern Pair2 k_scd_plc_walk_speed_table[];
extern Pair2 k_scd_plc_walk_back_speed_table[];
extern Pair2 k_scd_plc_limp_speed_table[];
extern Pair2 k_scd_plc_limp_back_speed_table[];
extern Pair2 k_scd_plc_run_speed_table[];
extern SpawnCmd *g_scd_em_set_cmd_ptr;
extern u8 g_enemy_defeated_flags_a[];
extern u8 g_enemy_defeated_flags_b[];
extern FadeSlot g_fade_channels[];
extern u8 g_rom_voice_volume;
extern u8 g_snd_se_master_vol;
extern Light72670 g_gfx_video_mode_table[];
extern s32 g_main_active_video_mode;
extern s32 k_tag_scd_itp;
extern u16 k_stat_item_icon_rom_ids[];
extern Table_bc34 g_omodel_tex_anim_table;
extern s32 g_scd_col_chg_anim_timer;
extern S_80131780 g_gameloop_ctrl;
extern s32 g_player_state_word;

extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern void esp_spawn_basic(u32, s32, s32, u16 *);
extern void esp_spawn_ext(u32, u32, s32, Vec16_713e0 *);
extern void esp_spawn_with_rot(u32, s32, s32, S7148cVec *, S7148cVec *);
extern void esp_spawn_ext_with_rot(u32, u32, s32, SVECTOR *, SVECTOR *);
extern void esp_kill_by_bank_id(u8, u8, s32);
extern s32 esp_kill_by_tag();
extern void esp_kill_all(void);
extern s32 esp_set_cmd_by_bank_id();
s32 bitflag_test(u8 *, u32);
void em_mgr_load_enemy_overlay(u32);
u32 scd_get_enemy_motion_group(u32);
u32 em_mgr_load_enemy_assets(u32, Obj *, u32);
u32 mdlutil_clone_model_instance(Obj *, Obj *, u32);
u32 skelanim_assign_part_buffer(Obj *, u32);
u32 skelanim_init_skeleton_full(Obj *, u32, u32, u32);
void morph_anim_init_actor_data(Obj *, u32);
extern s32 sndmgr_exec_bgm_cmd();
extern void sndmgr_set_bank_param_be();
extern void fade_start_channel(s32, s32, s32, s32);
extern void rom_voice_play(u8, u16);
extern void se_bank_apply_master_volume(s32);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void statcore_compact_inventory(void);
extern void main_request_bg_zbuf_clear(void);
extern void wpn_load_model_and_anim(S72978E1130 *);
extern void wpn_unload_parts(S72978E1130 *);
extern void rom_archive_load_entry(u16, u32, s32, void *);
extern s32 statmenu_insert_item_and_icon(u32, u8, u32);
extern void shadow_set_slot_color(void *, u32);
extern void fmvplay_start_movie();
extern s32 sca_raycast_los(s32 *, s32 *, u32, u32);
extern void pad_rumble_add_small();
extern void pad_rumble_add_large();
extern void pad_rumble_add_ramp();
void *scd_resolve_parent_matrix(s8 arg0, s8 arg1);

s32 scd_op_se_on(Scr71180 *arg0) {
    extern Global71180 g_game_state;

    s32 pos[3];
    Cmd71180 *cmd;
    Ent71180 *ent;
    s32 x, y, z;
    u8 a3;
    s32 a2;
    s32 a1;

    cmd = arg0->cmd;
    a1 = cmd->f04;
    a3 = cmd->f01;
    a2 = cmd->f02;
    switch ((u32)a1 >> 8) {
    case 0:
        z = y = x = 0;
        goto set_pos;
    case 1:
        ent = g_game_state.ptrs[0];
        break;
    case 2:
        ent = g_game_state.ptrs[1];
        break;
    case 3:
        ent = g_game_state.ptrs[(a1 & 0xFF) + 2];
        break;
    case 4:
        ent = &g_omodel_array[a1 & 0xFF];
        break;
    }
    x = ent->x;
    y = ent->y;
    z = ent->z;
set_pos:
    pos[0] = cmd->f06 + x;
    pos[1] = cmd->f08 + y;
    pos[2] = cmd->f0A + z;
    sndmgr_queue_sfx_3d(((u32)a3 << 24) | (((u32)a2 >> 8) << 16) | (a2 & 0xFF), pos);
    arg0->cmd = cmd + 1;
    return 1;
}

s32 scd_op_sca_id_set(Arg712e8 *arg0) {
    extern S_800c76b0 g_game_state;

    Cmd712e8 *cmd = arg0->f1C;
    u32 idx = cmd->f1 + 1;
    Elem712e8 *elem = &g_game_state.f1827C->f20[idx];
    elem->f8 = (elem->f8 & 0x7F) | (cmd->f2 & 0xFF80);
    arg0->f1C = cmd + 1;
    return 1;
}

s32 scd_op_espr_on(Arg71340 *arg0) {
    u16 sp10[3];
    u32 f2;
    Cmd71340 *p = arg0->f1c;
    u32 f4 = p->f4;
    s32 tmp;
    u32 a0;

    f2 = p->f2;
    tmp = scd_resolve_parent_matrix((s32)(f4 << 16) >> 24, (s8)f4);
    f4 = p->f6;
    a0 = ((f2 >> 8) << 24) | ((f2 & 0xFF) << 16) | f4;
    sp10[0] = p->f8[0];
    sp10[1] = p->f8[1];
    sp10[2] = p->f8[2];
    esp_spawn_basic(a0, p->fe, tmp, sp10);
    arg0->f1c = p + 1;
    return 1;
}

s32 scd_op_espr_on2(Arg713e0 *arg0) {
    Vec16_713e0 sp10;
    u32 temp_s0;
    Cmd713e0 *p;
    u32 temp_a1;
    s32 temp_a2;
    u32 a0;

    p = arg0->f1C;
    temp_a1 = p->f4;
    temp_s0 = p->f2;
    temp_a2 = scd_resolve_parent_matrix((s32)(temp_a1 << 16) >> 24, (s8)temp_a1);
    temp_a1 = p->f6;
    a0 = ((temp_s0 >> 8) << 24) | ((temp_s0 & 0xFF) << 16);
    sp10.x = p->f8;
    sp10.y = p->fA;
    sp10.z = p->fC;
    esp_spawn_ext(a0 | temp_a1, (p->fE << 16) | p->f1, temp_a2, &sp10);
    arg0->f1C = p + 1;
    return 1;
}

s32 scd_op_espr3d_on(S7148cObj *arg0) {
    S7148cCmd *cmd = arg0->f1c;
    u32 f02 = cmd->f02;
    s32 f04 = cmd->f04;
    s32 res;
    u32 id;
    S7148cVec v1;
    S7148cVec v2;

    f04 <<= 16;
    res = scd_resolve_parent_matrix(f04 >> 24, (f04 << 8) >> 24);
    id = ((f02 >> 8) << 24) | ((f02 & 0xFF) << 16) | cmd->f06;
    v1.x = cmd->f08;
    v1.y = cmd->f0a;
    v1.z = cmd->f0c;
    v2.x = cmd->f0e;
    v2.y = cmd->f10;
    v2.z = cmd->f12;
    esp_spawn_with_rot(id, cmd->f14, res, &v1, &v2);
    arg0->f1c = cmd + 1;
    return 1;
}

s32 scd_op_espr3d_on2(ScriptCtx *arg0) {
    SVECTOR v1, v2;
    ScriptOp *op = arg0->f1C;
    s32 f2 = op->f2;
    s32 f4 = (s16)op->f4; s32 res = scd_resolve_parent_matrix(f4 >> 8, (s8)f4);
    u32 a0 = (((u32)f2 >> 8) << 24) | ((f2 & 0xFF) << 16) | op->f6;
    v1.vx = op->f8; v1.vy = op->fA; v1.vz = op->fC;
    v2.vx = op->fE; v2.vy = op->f10; v2.vz = op->f12;
    esp_spawn_ext_with_rot(a0, (op->f14 << 16) | op->f1, res, &v1, &v2);
    arg0->f1C = (ScriptOp *)((u8 *)op + 0x16);
    return 1;
}

s32 scd_op_espr_kill(S71618 *arg0) {
    s32 ret = scd_resolve_parent_matrix((s8)arg0->f1c[3], (s8)arg0->f1c[4]);
    esp_kill_by_bank_id(arg0->f1c[1], arg0->f1c[2], ret);
    arg0->f1c += 5;
    return 1;
}

s32 scd_op_espr_kill_id(void *arg0) {
    esp_kill_by_tag((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_espr_kill_all(S716b0Arg *arg0) {
    u8 *cmd = arg0->f1c;
    u8 type = cmd[1];

    if (type != 6) {
        s32 id = scd_resolve_parent_matrix((s8)type, (s8)cmd[2]);
        u32 i;
        for (i = 0; i < 96; i++) {
            if (g_esp_slot_pool[i].f6c == id) {
                g_esp_slot_pool[i].f01 = 0;
                g_esp_slot_pool[i].f00 = 0;
                g_esp_slot_pool[i].f18 = 0;
            }
        }
    } else {
        esp_kill_all();
    }
    arg0->f1c += 3;
    return 1;
}

s32 scd_op_espr_ctl(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    esp_set_cmd_by_bank_id((*(u8 *)((s8 *)(temp_s0) + (1))), (*(u8 *)((s8 *)(temp_s0) + (2))), (*(u8 *)((s8 *)(temp_s0) + (3))), scd_resolve_parent_matrix((*(s8 *)((s8 *)(temp_s0) + (4))), (*(s8 *)((s8 *)(temp_s0) + (5)))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 6);
    return 1;
}

void *scd_resolve_parent_matrix(s8 arg0, s8 arg1) {
    extern GState g_game_state;

    Work *w;

    if ((arg0 & 0x80) == 0) {
        switch (arg0) {
        case 0:
            return k_gte_identity_mtx;
        case 1:
            return g_game_state.f19D38[0]->f14;
        case 2:
            return g_game_state.f19D38[1]->f14;
        case 3:
            return g_game_state.f19D38[arg1 + 2]->f14;
        case 4:
            return &g_omodel_matrix_slots[arg1];
        }
    } else {
        switch ((arg0 & 0x60) >> 5) {
        case 0:
            w = g_game_state.f19D38[0];
            break;
        case 1:
            w = g_game_state.f19D38[1];
            break;
        case 2:
            w = g_game_state.f19D38[arg1 + 2];
            break;
        }
        return w->f234[arg0 & 0x1F].f38;
    }
}

s32 scd_op_plc_motion(S71950Arg *arg0) {
    S71950A *a = arg0->f1c;
    S71950B *b = arg0->f154;
    s32 b2 = a->f2;
    s32 b3 = a->f3;
    s32 b1 = a->f1;

    b->f1e9 = 0;
    b->f270 = 0;
    b->f272 = 0;
    b->f04 = (b1 << 0x10) | 0x04000000;
    b->f1e8 = b2;
    b->f268 = b3;
    arg0->f1c += 1;
    return 1;
}

s32 scd_op_plc_dest(Arg_7199c *arg0) {
    Sub_154 *a2 = arg0->f154;
    Cmd8 *t0 = arg0->f1C;
    u32 a3 = a2->f8;
    u32 a1 = t0->f2;
    u8 b3;

    if (!(a2->f268 & 4) || ((u8 *)a2)[5] != a1) {
        a2->f4 = (a1 << 16) | 0x04000000;
    }
    if (a3 < 16) {
        switch (a1) {
        case 4:
        case 18:
            a2->f270 = k_scd_plc_walk_speed_table[a3 + 16].b;
            break;
        case 5:
            a2->f270 = k_scd_plc_run_speed_table[a3 + 16].b;
            break;
        case 7:
            a2->f270 = k_scd_plc_walk_back_speed_table[a3 + 16].b;
            break;
        case 8:
            a2->f270 = k_scd_plc_limp_back_speed_table[a3 + 16].b;
            break;
        case 9:
            a2->f270 = k_scd_plc_limp_speed_table[a3 + 16].b;
            break;
        }
    } else {
        switch (a1) {
        case 4:
        case 18:
            a2->f270 = k_scd_plc_walk_speed_table[a3 - 64].b;
            break;
        case 5:
            a2->f270 = k_scd_plc_run_speed_table[a3 - 64].b;
            break;
        case 7:
            a2->f270 = k_scd_plc_walk_back_speed_table[a3 - 64].b;
            break;
        case 8:
            a2->f270 = k_scd_plc_limp_back_speed_table[a3 - 64].b;
            break;
        case 9:
            a2->f270 = k_scd_plc_limp_speed_table[a3 - 64].b;
            break;
        }
    }
    b3 = t0->f3;
    a2->f268 = 0;
    a2->f272 = 0;
    a2->f267 = b3;
    a2->f260 = t0->f4;
    a2->f262 = t0->f6;
    a2->f274 = a2->f260;
    a2->f276 = a2->f262;
    arg0->f1C = t0 + 1;
    return 1;
}

s32 scd_op_plc_gun(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))) << 0x10) | 0x04000000);
    (*(s16 *)((s8 *)(temp_a1) + (0x270))) = 0;
    (*(s16 *)((s8 *)(temp_a1) + (0x272))) = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_plc_gun_eff_noop(Arg *arg0) {
    s32 sp[3];
    sp[0] = 140; sp[1] = 605; sp[2] = 0;
    sp[0] = 145; sp[1] = 500; sp[2] = -25;
    sp[0] = 145; sp[1] = 265; sp[2] = -50;
    arg0->f1C++;
    return 1;
}

s32 scd_op_plc_neck(ScriptObj *arg0) {
    TargetObj *obj = arg0->f154;
    s32 mode = arg0->f1C->f1;
    CmdA *cmd;
    SubBC0 *sub;
    s32 f8, f2, f4, f6;

    obj->f25C = 0x80;
    cmd = arg0->f1C;
    sub = (SubBC0 *)(obj->f234 + 0xBC0);
    f2 = cmd->f2;
    f4 = cmd->f4;
    f6 = cmd->f6;
    f8 = cmd->f8;
    switch (mode) {
    case 0:
        obj->f25C |= 0x12;
        break;
    case 2:
        obj->f25C |= 8;
        break;
    case 3:
        obj->f25C |= 0x2A;
        break;
    case 4:
        obj->f25C |= 0x58;
        break;
    case 1:
    case 5:
        obj->f25C |= 4;
        break;
    case 6:
        obj->f25C = 0;
        break;
    }
    obj->f20C = f2;
    obj->f20E = f4;
    obj->f210 = f6;
    if (mode == 5) {
        switch (obj->f20C) {
        case 1:
            obj->f20C = 0;
            break;
        case 2:
            obj->f20C = 1;
            break;
        default:
            obj->f20C = obj->f20E + 2;
            break;
        }
        obj->f20E = -0x8000;
    }
    {
        u32 hi;
        do {
            hi = (u32)f8 >> 8;
        } while (0);
        sub->f13C = hi;
    }
    sub->f13D = f8;
    arg0->f1C++;
    return 1;
}

s32 scd_op_plc_ret(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = 0x01000000;
    if ((u8) (*(u8 *)((s8 *)(temp_a1) + (8))) < 0x10U) {
        (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xFFF);
    }
    (*(s8 *)((s8 *)(temp_a1) + (0x25C))) = 0;
    (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xAFFF);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_plc_stop(void *arg0) {
    s32 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    temp_v1 = (*(s32 *)((s8 *)(temp_a1) + (4)));
    if (temp_v1 == 0x04140000) {
        (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x170)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x170))) = temp_v1;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (4))) = 0x04140000;
    }
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_plc_flg(Arg71d28 *arg0) {
    u8 *p = arg0->f1c;
    u32 op = p[1];
    u16 val = *(u16 *)(p + 2);

    switch (op) {
    case 0:
        arg0->f154->f268 |= val;
        break;
    case 1:
        arg0->f154->f268 = val;
        break;
    case 2:
        arg0->f154->f268 ^= val;
        break;
    }
    arg0->f1c += 4;
    return 1;
}

s32 scd_op_plc_rot(void *arg0) {
    u8 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_v1 = (*(u8 *)((s8 *)(temp_a1) + (1)));
    switch (temp_v1) {                              
    case 0:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x270))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    case 1:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x272))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}

s32 scd_op_plc_cnt(void *arg0) {
    (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x1E9))) = (u8) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_em_set(ScriptCtx_u21 *arg0) {
    extern GlobalC76B0 g_game_state;
    extern Global113AD0 g_scd_vm_work;

    GlobalC76B0 *g = &g_game_state;
    u8 *tbl;
    s32 idx;
    Obj *obj;
    u32 mem;

    g_scd_em_set_cmd_ptr = (SpawnCmd *)arg0->f1C;
    if (g->f215F8 >= 3 || (g->f19A5C & 0x02000000)) {
        tbl = g_enemy_defeated_flags_b;
    } else {
        tbl = g_enemy_defeated_flags_a;
    }

    if (g_scd_em_set_cmd_ptr->f09 == 0xFF || bitflag_test(tbl, g_scd_em_set_cmd_ptr->f09) == 0) {

    em_mgr_load_enemy_overlay(g_scd_em_set_cmd_ptr->f03);
    idx = g_scd_em_set_cmd_ptr->f02 + 2;
    if (idx != 1) {
        g->f19A76++;
    }

    obj = g->f19D38[idx] = (Obj *)(g->f18284 = (g->f18284 + 7) & ~7);
    obj->f0C = idx;
    g->f18284 += 0x300;
    if (g->f1828C < &g->f19D38[idx + 1]) {
        g->f1828C = &g->f19D38[idx + 1];
    }
    mem = g->f18284;

    obj->f00 = 1;
    obj->f296 = g_scd_em_set_cmd_ptr->f07;
    if (g_scd_vm_work.f146C != g_scd_em_set_cmd_ptr->f07) {
        if (g_scd_vm_work.f146C != 0) {
            g_scd_vm_work.f146D = g_scd_em_set_cmd_ptr->f07;
        } else {
            g_scd_vm_work.f146C = g_scd_em_set_cmd_ptr->f07;
        }
    }

    obj->f28 = obj->f34 = g_scd_em_set_cmd_ptr->f0A;
    obj->f2C = obj->f36 = g_scd_em_set_cmd_ptr->f0C;
    obj->f30 = obj->f38 = g_scd_em_set_cmd_ptr->f0E;
    obj->f1B4 = g_scd_em_set_cmd_ptr->f0A;
    obj->f1B6 = g_scd_em_set_cmd_ptr->f0E;
    obj->f64 = 0;
    obj->f66 = g_scd_em_set_cmd_ptr->f10;
    obj->f68 = 0;
    obj->f08 = g_scd_em_set_cmd_ptr->f03;
    obj->f1AA = g_scd_em_set_cmd_ptr->f04;
    obj->f26A = g_scd_em_set_cmd_ptr->f09;
    obj->f26B = g_scd_em_set_cmd_ptr->f08;
    obj->f1A2 = g_scd_em_set_cmd_ptr->f06;
    obj->f25E = g_scd_em_set_cmd_ptr->f06 * -1800;

    obj->f04 = 0;
    obj->f26C = 0;
    obj->f26F = 0;
    obj->f1F0 = 0;
    obj->f1E6 = 0;
    obj->f268 = 0;
    obj->f27A = 0x1000;
    obj->f270 = 0;
    obj->f272 = 0;
    obj->f274 = 0;
    obj->f276 = 0;
    obj->f2A0 = 0;
    obj->f2A4 = 0;
    obj->f280 = 0;
    obj->f2AE = 0;
    obj->f1A8 = 0;
    obj->f28C = 0;
    obj->f290 = 0;
    if (obj->f08 < 0x40) {
        obj->f09 = 4;
    } else {
        obj->f09 = 0x80;
    }

    obj->f134 = -0x5FA;
    obj->f136 = 0x1C2;
    obj->f138 = 0x1C2;
    obj->f13A = 0x5FA;
    obj->f12C = 0x1C2;
    obj->f12E = 0x1C2;
    obj->f1EC = idx & 7;
    obj->f284 = 0;
    obj->f130 = 0;
    obj->f132 = 0;

    if (obj->f08 != g_scd_vm_work.f1466) {
        Obj *prev;
        u32 v;

        g_scd_vm_work.f1466 = obj->f08;
        g_scd_vm_work.f1467 = obj->f26B;
        prev = g_scd_vm_work.f1460;
        g_scd_vm_work.f1460 = obj;
        v = scd_get_enemy_motion_group(obj->f08);
        if (v != g_scd_vm_work.f1468) {
            obj->f26B &= 0x7F;
        }
        g_scd_vm_work.f1468 = v;
        mem = em_mgr_load_enemy_assets(g_scd_vm_work.f1466, obj, mem);
        g_scd_vm_work.f1464 = 0;
        g_scd_vm_work.f145C = g_game_state.f1827C->f4C;
        if (obj->f26B & 0x80) {
            obj->f21C = prev->f21C;
            obj->f220 = prev->f220;
            obj->f224 = prev->f224;
            obj->f228 = prev->f228;
        }
    } else {
        obj->f1A4 = g_scd_vm_work.f1460->f1A4;
        obj->f218 = g_scd_vm_work.f1460->f218;
        obj->f21C = g_scd_vm_work.f1460->f21C;
        obj->f220 = g_scd_vm_work.f1460->f220;
        obj->f224 = g_scd_vm_work.f1460->f224;
        obj->f228 = g_scd_vm_work.f1460->f228;
        obj->f258 = g_scd_vm_work.f1460->f258;
        mem = mdlutil_clone_model_instance(g_scd_vm_work.f1460, obj, mem);
        obj->f1A0 = g_scd_vm_work.f1460->f1A0;
        obj->f1A1 = g_scd_vm_work.f1460->f1A1;
    }

    mem = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, mem), obj->f1A4, 0);
    morph_anim_init_actor_data(obj, obj->f258);
    g->f18284 = mem;
    obj->f1E8 = 0;
    obj->f1F4 = g_scd_em_set_cmd_ptr->f12;
    obj->f1F6 = g_scd_em_set_cmd_ptr->f14;
    if (obj->f1AA & 0x4000) {
        obj->f25C = 0x92;
    }
    }

    arg0->f1C += 0x16;
    return 1;
}

s32 scd_op_sce_key_ck(S722ccArg *arg0) {
    extern S722cc g_game_state;

    S722ccCmd *cmd = arg0->f1c;
    s32 a2 = cmd->f1;
    s32 mask = cmd->f2;

    arg0->f1c = cmd + 1;
    if (g_game_state.f18264 & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_trg_ck(Arg72314 *arg0) {
    extern S_800c76b0_u23 g_game_state;

    Cmd72314 *cmd = arg0->f1C;
    u32 a2 = cmd->f1;
    u32 mask = cmd->f2;
    arg0->f1C = cmd + 1;
    if (g_game_state.f18268 & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_bgm_control(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    sndmgr_exec_bgm_cmd(((*(u8 *)((s8 *)(temp_s0) + (1))) << 0x1C) | ((*(u8 *)((s8 *)(temp_s0) + (2))) << 0x18) | ((*(u8 *)((s8 *)(temp_s0) + (3))) << 0x10) | ((*(u8 *)((s8 *)(temp_s0) + (4))) << 8) | (*(u8 *)((s8 *)(temp_s0) + (5))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 6);
    return 1;
}

s32 scd_op_sce_bgmtbl_set(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    sndmgr_set_bank_param_be(((*(u16 *)((s8 *)(temp_v0) + (2))) << 0x10) | (*(u16 *)((s8 *)(temp_v0) + (4))) | (*(u16 *)((s8 *)(temp_v0) + (6))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8);
    return 1;
}

s32 scd_op_fade_set(ScriptCtx_u26 *arg0) {
    extern void fade_set_channel_rect(s32, s32, s32, RECT *);

    RECT rect;
    ScriptOp_u26 *op = arg0->f1C;
    s32 id = op->f1;
    s32 a0 = id | (op->f2 << 8);
    s32 a2 = op->f3;
    u16 val = op->f4;
    s16 sval = val;
    FadeSlot *slot;

    rect.w = 0x140;
    rect.x = 0;
    rect.y = 0;
    rect.h = 0xF0;
    fade_start_channel(a0, sval, a2, 7);
    fade_set_channel_rect(id, 0, 0, &rect);
    slot = &g_fade_channels[id];
    if (sval != 0) {
        if (sval <= 0) {
            slot->f0 = val + 0x8000;
        } else {
            slot->f0 = 0;
        }
    }
    arg0->f1C = (ScriptOp_u26 *)((u8 *)op + 6);
    return 1;
}

s32 scd_op_fade_adjust(void *arg0) {
    extern s32 fade_set_channel_rect();

    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    fade_set_channel_rect((*(u8 *)((s8 *)(temp_s0) + (1))), (*(s16 *)((s8 *)(temp_s0) + (2))), 0, 0);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 4);
    return 1;
}

s32 scd_op_xa_on(void *arg0) {
    extern S_800c76b0_u28 g_game_state;

    void *temp_v0;

    temp_v0 = (*(void **)((s8 *)(arg0) + (0x1C)));
    rom_voice_play((*(u8 *)((s8 *)(temp_v0) + (1))), (*(u16 *)((s8 *)(temp_v0) + (2))));
    g_game_state.unk19A5C |= 0x20;
    (*(void **)((s8 *)(arg0) + (0x1C))) = (void *)((u8 *)(*(void **)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_xa_vol(void *arg0) {
    u32 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)));
    if (temp_v1 < 0x80U) {
        g_rom_voice_volume = temp_v1;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_se_vol(Arg725dc *arg0) {
    extern S_80113ad0 g_scd_vm_work;

    if (g_scd_vm_work.f146E == 0xFF) {
        g_scd_vm_work.f146E = g_snd_se_master_vol;
        g_snd_se_master_vol = (g_snd_se_master_vol * arg0->f1C[1]) / 100;
    } else {
        g_snd_se_master_vol = g_scd_vm_work.f146E;
        g_scd_vm_work.f146E = 0xFF;
    }
    se_bank_apply_master_volume(0);
    arg0->f1C += 2;
    return 1;
}

s32 scd_op_sce_shake_on(Arg72670 *arg0) {
    Light72670 *base = g_gfx_video_mode_table;
    Light72670 *l = &base[g_main_active_video_mode];
    s8 *p = arg0->f1C;
    s32 dx = p[1];
    s32 dy = p[2];

    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
    arg0->f1C += 3;
    return 1;
}

s32 scd_op_sce_line_start_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_sce_line_main_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 6);
    return 1;
}

s32 scd_op_sce_line_end_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_mizu_div_set_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

u32 scd_op_keep_item_ck(void *arg0) {
    extern s32 statcore_find_item_slot(s32);

    u8 *temp_v0;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    val = temp_v0[1];
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 2;
    return (u32) ~statcore_find_item_slot(val) >> 0x1F;
}

s32 scd_op_item_num_ck(ScdWork *arg0) {
    extern GState_u37 g_game_state;
    extern UnkBF98 g_stat_work;

    u8 *p = arg0->f1C;
    u32 val;
    u8 op;
    u32 imm;

    if (g_stat_work.f08 & 0x80) {
        val = 0;
    } else {
        val = g_game_state.f21818[g_stat_work.f08].f01;
    }
    arg0->f1C += 3;
    op = p[1];
    imm = p[2];
    switch (op) {
    case 0:
        return val == imm;
    case 1:
        return val > imm;
    case 2:
        return val >= imm;
    case 3:
        return val < imm;
    case 4:
        return val <= imm;
    case 5:
        return val != imm;
    case 6:
        return (val & imm) != 0;
    }
    return 1;
}

s32 scd_op_sce_item_lost(void *arg0) {
    extern s32 statcore_find_item_slot(u32);
    extern S_800c76b0_u38 g_game_state;

    s32 temp_v0;

    temp_v0 = statcore_find_item_slot(*(u8 *)((s8 *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + (1)));
    if (temp_v0 >= 0) {
        g_game_state.unk21818[temp_v0].a = 0;
        g_game_state.unk21818[temp_v0].b = 0;
        g_game_state.unk21818[temp_v0].c = 0;
    }
    statcore_compact_inventory();
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *)((unsigned char *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_item_dec(Arg728ec *arg0) {
    extern s32 statcore_find_item_slot(s32);
    extern G800c76b0 g_game_state;

    u8 *p = arg0->f1c;
    s32 idx;

    arg0->f1c = p + 3;
    idx = statcore_find_item_slot(p[1]);
    if (idx < 0) {
        return 1;
    }
    g_game_state.items[idx].f1 -= p[2];
    if (g_game_state.items[idx].f1 == 0) {
        g_game_state.items[idx].f0 = 0;
        g_game_state.items[idx].f1 = 0;
        g_game_state.items[idx].f2 = 0;
    }
    statcore_compact_inventory();
    return 1;
}

s32 scd_op_weapon_chg(S72978Arg *arg0) {
    extern s32 statcore_find_item_slot(s32);
    extern S72978E1130 g_player_actor;
    extern S72978BF98 g_stat_work;

    s32 val;
    S72978E1130 *p = &g_player_actor;

    val = arg0->f1c[1];
    p->f1aa = (p->f1aa & 0xF000) | val;
    if (val != 0) {
        g_stat_work.f8 = statcore_find_item_slot(val);
        g_stat_work.fa = val;
    } else {
        g_stat_work.f8 = 0x80;
        g_stat_work.fa = 0;
    }
    wpn_unload_parts(p);
    wpn_load_model_and_anim(p);
    main_request_bg_zbuf_clear();
    arg0->f1c += 2;
    return 1;
}

s32 scd_op_sce_item_get(Arg72a24 *arg0) {
    extern S_800c76b0_u41 g_game_state;

    u32 a1 = (g_game_state.f18284 + 7) & ~7;
    u32 idx = arg0->f1C[1];

    g_game_state.f18284 = a1;
    rom_archive_load_entry(k_stat_item_icon_rom_ids[idx], a1, 0, &k_tag_scd_itp);
    statmenu_insert_item_and_icon(idx, arg0->f1C[2], g_game_state.f18284);
    arg0->f1C += 3;
    return 1;
}

s32 scd_op_kage_set(Arg_72acc *arg0) {
    extern S_800c76b0_u42 g_game_state;

    Sub_208 *s0;
    u32 a1, a3, a2;

    switch (arg0->f1C->f1) {
    case 1:
        s0 = g_game_state.f19D38[0]->f208;
        break;
    case 2:
        s0 = g_game_state.f19D38[1]->f208;
        break;
    case 3:
        s0 = g_game_state.f19D38[arg0->f1C->f2 + 2]->f208;
        break;
    }
    a3 = arg0->f1C->f4;
    a1 = arg0->f1C->f3;
    a2 = arg0->f1C->f5;
    if ((a1 | (a3 << 8) | (a2 << 16)) == 0xBFBF10) {
        shadow_set_slot_color(s0, g_game_state.f0);
    } else {
        shadow_set_slot_color(s0, (a1 << 24) | (a3 << 16) | (a2 << 8));
    }
    s0->f4 = arg0->f1C->f6;
    s0->f6 = arg0->f1C->f8;
    s0->f0 = arg0->f1C->fA;
    s0->f2 = arg0->f1C->fC;
    arg0->f1C = (Cmd_14 *)((u8 *)arg0->f1C + 14);
    return 1;
}

s32 scd_op_light_pos_set(Obj_72c3c *arg0) {
    extern S_800c76b0_u43 g_game_state;

    Cmd_72c3c *cmd = (Cmd_72c3c *)arg0->f1C;
    Room28 *r = (Room28 *)g_game_state.f1827C->f2C;
    Entry6 *dst = &r[g_game_state.f215FC].e[cmd->f2];
    switch (cmd->f3) {
    case 11:
        dst->f0 = cmd->f4;
        break;
    case 12:
        dst->f2 = cmd->f4;
        break;
    case 13:
        dst->f4 = cmd->f4;
        break;
    }
    arg0->f1C = (u8 *)cmd + 6;
    return 1;
}

s32 scd_op_light_kido_set(Arg72d04 *arg0) {
    extern S_800c76b0_u44 g_game_state;

    u8 *p = arg0->f1C;
    g_game_state.f1827C->f2C[g_game_state.f215FC].f22[p[1]] = *(u16 *)(p + 2);
    arg0->f1C = p + 4;
    return 1;
}

s32 scd_op_light_color_set(S72d64Arg *arg0) {
    extern S72d64G g_game_state;

    u8 *p = arg0->f1c;
    u8 *dst = g_game_state.f1827c->f2c + g_game_state.f215fc * 0x28 + (p[1] * 3 + 4);

    dst[0] = p[2];
    dst[1] = p[3];
    dst[2] = p[4];
    arg0->f1c = p + 6;
    return 1;
}

s32 scd_op_light_pos_set2(S72ddcObj *arg0) {
    extern S72ddcGlob g_game_state;

    S72ddcCmd *cmd = arg0->f1c;
    S72ddcTri *tri = &g_game_state.f1827c->f2c[cmd->f01].tris[cmd->f02];

    switch (cmd->f03) {
    case 11:
        tri->f00 = cmd->f04;
        break;
    case 12:
        tri->f02 = cmd->f04;
        break;
    case 13:
        tri->f04 = cmd->f04;
        break;
    }
    arg0->f1c = cmd + 1;
    return 1;
}

s32 scd_op_light_kido_set2(Arg72e9c *arg0) {
    extern G800c76b0_u47 g_game_state;

    u8 *p = arg0->f1c;
    g_game_state.f1827c->f2c[p[2]].f22[p[3]] = *(u16 *)(p + 4);
    arg0->f1c = p + 6;
    return 1;
}

s32 scd_op_light_color_set2(S72ef4Arg *arg0) {
    extern S72ef4Glob g_game_state;

    u8 *cmd = arg0->f1c;
    u8 *dst = g_game_state.f1827c->f2c + cmd[1] * 0x28 + (cmd[2] * 3 + 4);

    dst[0] = cmd[3];
    dst[1] = cmd[4];
    dst[2] = cmd[5];
    arg0->f1c = cmd + 6;
    return 1;
}

s32 scd_op_sce_scr_move(void *arg0) {
    extern S_800c76b0_u49 g_game_state;

    g_game_state.unk21270 = *(u16 *)((s8 *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + (2));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *)((unsigned char *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_flr_set(Arg72f94 *arg0) {
    extern G800c76b0_u50 g_game_state;

    u8 *p = arg0->f1c;
    Elem72f94 *arr = g_game_state.f1827c->f34;
    u32 idx = p[1];

    if (idx < arr[0].f00) {
        Elem72f94 *e = (Elem72f94 *)((u8 *)&arr[idx] + (12 | (((u32)idx << 1) & 1U)));
        if (p[2] == 1) {
            e->f00 &= ~0x80;
        } else {
            e->f00 |= 0x80;
        }
    }
    arg0->f1c += 3;
    return 1;
}

s32 scd_op_movie_on(void *arg0) {
    fmvplay_start_movie((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_splc_ret(Arg73058 *arg0) {
    extern S_800c76b0_u52 g_game_state;
    extern s32 g_player_actor;

    Sub73058 *p = arg0->f154;
    p->f4 = 0x01000000;
    p->f254 = &g_player_actor;
    p->f25C = 0;
    p->f1AA = (p->f1AA & 0xAFFF) | 0x400;
    g_game_state.f19A5C |= 0x10000000;
    p->f1F2 = g_game_state.f21960;
    p->f1FE = 0xC8;
    if (p->f8 == 0x45 || p->f8 == 0x4F) {
        p->f2B8 &= 0xDFFF;
    }
    arg0->f1C++;
    return 1;
}

s32 scd_op_splc_sce(S73100Arg *arg0) {
    extern S73100Glob g_game_state;

    S73100Sub *sub = arg0->f154;

    sub->f04 = 0x04060000;
    sub->f25c = 0x92;
    sub->f254 = sub;
    sub->f1aa = (sub->f1aa | 0x5000) & 0xFBFF;
    g_game_state.f19a5c &= 0xEFFFFFFF;
    sub->f1f2 = -1;
    sub->f1fe = -1;
    arg0->f1c++;
    return 1;
}

s32 scd_op_splc_hp_reset(void *arg0) {
    extern S_800c76b0_u54 g_game_state;

    g_game_state.unk2195F = 0;
    g_game_state.unk21960 = 0xC8;
    g_game_state.unk19D3C->unk1F2 = 0xC8;
    g_game_state.unk19D3C->unk1FE = 0xC8;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (*(s32 *)((s8 *)(arg0) + (0x1C))) + 1;
    return 1;
}

s32 scd_op_mirror_set(Arg0 *arg0) {
    extern S_800c76b0_u55 g_game_state;

    g_game_state.f19A5C |= 0x10000;
    g_game_state.f19A41 = arg0->f1C[1];
    g_game_state.f19A42 = *(u16 *)(arg0->f1C + 2);
    g_game_state.f19A46 = *(u16 *)(arg0->f1C + 4);
    g_game_state.f19A44 = *(u16 *)(arg0->f1C + 6);
    arg0->f1C += 8;
    return 1;
}

s32 scd_op_sce_parts_bomb(Arg73224 *arg0) {
    extern S_800c76b0_u56 g_game_state;

    Cmd73224 *p = arg0->f1C;
    Elem73224 *e = &arg0->f154->f234[p->f2];
    u32 flags = e->f0;
    u32 col;

    if (g_game_state.f21962 & 8) {
        flags |= 0x4A;
    }
    e->f0 = flags;
    col = p->f3 | (p->f4 << 8) | (p->f5 << 16);
    e->f138 = 0;
    e->f60 = col;
    e->f130 = p->f6;
    e->f134 = p->f8;
    e->f13C = p->fA;
    e->f132 = p->fC;
    e->f136 = p->fE;
    arg0->f1C++;
    return 1;
}

s32 scd_op_sce_parts_down(void *arg0) {
    extern G800c76b0_u57 g_game_state;

    s32 var_v1;
    void *temp_a0;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (u8 *)(*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(u8 *)((s8 *)(temp_a1) + (1))) * 0x178);
    var_v1 = (*(s32 *)(temp_a0));
    if (g_game_state.f21962 & 8) {
        var_v1 |= 0x1062;
    }
    (*(s32 *)(temp_a0)) = var_v1;
    (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0;
    (*(u16 *)((s8 *)(temp_a0) + (0x28))) = (*(u16 *)((s8 *)(temp_a1) + (2)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2C))) = (*(u16 *)((s8 *)(temp_a1) + (4)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2A))) = (*(u16 *)((s8 *)(temp_a1) + (6)));
    (*(u8 *)((s8 *)(temp_a0) + (0x111))) = (*(u8 *)((s8 *)(temp_a1) + (9)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2E))) = (*(u16 *)((s8 *)(temp_a1) + (0xA)));
    (*(u16 *)((s8 *)(temp_a0) + (0x30))) = (*(u16 *)((s8 *)(temp_a1) + (0xC)));
    (*(u16 *)((s8 *)(temp_a0) + (0x32))) = (*(u16 *)((s8 *)(temp_a1) + (0xE)));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 0x10);
    return 1;
}

s32 scd_op_col_chg_set(Obj_7337c *arg0) {
    u32 i;
    u32 cnt = g_omodel_tex_anim_table.count;
    Entry_bc34 *p;
    for (i = 0; i < cnt; i++) {
        p = &g_omodel_tex_anim_table.entries[i];
        if (p->f18 == arg0->f154) {
            goto found;
        }
    }
    goto done;
found:
    {
        u8 *src = arg0->f1C;
        p->f0 = (p->f0 & 0xC0) | src[1];
        p->f1 = src[2];
        p->f2 = src[3];
        p->f3 = src[4];
    }
done:
    g_scd_col_chg_anim_timer = 1;
    arg0->f1C += 5;
    return 1;
}

s32 scd_op_poison_clr(void *arg0) {
    extern S_800c76b0_u59 g_game_state;

    (*(s32 *)((s8 *)(arg0) + (0x1C))) += 1;
    g_game_state.unk19D34 = 0;
    g_game_state.unk19D36 = 0;
    g_game_state.unk19C72 = g_game_state.unk19C7E;
    return 1;
}

s32 scd_op_file_open(Arg73448 *arg0) {
    extern S_800c76b0_u60 g_game_state;
    extern S_8012bf98 g_stat_work;

    g_stat_work.f10 = 4;
    g_gameloop_ctrl.f0 = 1;
    g_gameloop_ctrl.f44 = g_game_state.f19A60;
    g_game_state.f19A5C |= 0x8000;
    g_stat_work.f358A = arg0->f1C[1];
    arg0->f1C += 2;
    return 1;
}

s32 scd_op_los_ck(Arg734b0 *arg0) {
    extern G800c76b0_u61 g_game_state;

    s32 sp10[3];
    s32 sp20[3];
    Cmd734b0 *cmd = arg0->f1c;
    s32 i1 = cmd->f1;
    s32 i2 = cmd->f2;

    sp10[0] = g_game_state.ents[i1]->x;
    sp10[1] = g_game_state.ents[i1]->y;
    sp10[2] = g_game_state.ents[i1]->z;
    sp20[0] = g_game_state.ents[i2]->x;
    sp20[1] = g_game_state.ents[i2]->y;
    sp20[2] = g_game_state.ents[i2]->z;
    arg0->f1c = (Cmd734b0 *)((u8 *)arg0->f1c + 6);
    return sca_raycast_los(sp10, sp20, cmd->f4, cmd->f3) == 0;
}

s32 scd_op_poison_ck(void *arg0) {
    extern S_800c76b0_u62 g_game_state;

    (*(s32 *)((s8 *)(arg0) + (0x1C))) += 1;
    return g_game_state.unk19D34 != 0;
}

s32 scd_op_pl_reset_poison(Arg0 *arg0) {
    extern S_800c76b0_u63 g_game_state;

    g_player_state_word = 0x01000000;
    arg0->f1C += 1;
    g_game_state.f19D34 = 0;
    g_game_state.f19D36 = 0;
    return 1;
}

s32 scd_op_rumble_small(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_small((*(u16 *)((s8 *)(temp_v0) + (2))), (*(u16 *)((s8 *)(temp_v0) + (4))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 scd_op_rumble_large(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_large((*(u16 *)((s8 *)(temp_v0) + (2))), (*(u8 *)((s8 *)(temp_v0) + (1))), (*(u16 *)((s8 *)(temp_v0) + (4))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 scd_op_rumble_ramp(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_ramp((*(u16 *)((s8 *)(temp_v0) + (4))), (*(u8 *)((s8 *)(temp_v0) + (2))), (*(u8 *)((s8 *)(temp_v0) + (3))), (*(u16 *)((s8 *)(temp_v0) + (6))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8);
    return 1;
}
