/* Merged Pure-C TU: ovl01/game/ovl01_mod_093 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x2D8];
    void *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
} Arg_79470;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x1760];
    Mat32 dst;
} Sub79560;
typedef struct {
    u8 pad[0x234];
    Sub79560 *f234;
} Arg79560;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x15E8];
    Mat32 dst;
} Sub79664;
typedef struct {
    u8 pad[0x234];
    Sub79664 *f234;
} Arg79664;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
} Sys79818;
typedef struct {
    u8 pad0[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
} Sub79818;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            s8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x123];
    u16 f12C;
    u16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u16 f136;
    u16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[8];
    u8 f208[0x2C];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
    void *f254;
    u8 pad258[4];
    u8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[8];
    s16 f278;
    u16 f27A;
    u8 pad27C[8];
    s32 f284;
} Enemy79818;
typedef struct {
    u16 v[28];
} Arr28;
typedef struct {
    u16 v[2][28];
} Arr2x28u;
typedef struct {
    s16 v[2][28];
} Arr2x28s;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} S_sub;
typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0x40];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    S_sub *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} S_part;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    S_part *f234;
} S_arg0;
typedef struct {
    u32 f00;
    u8 pad04[0xA4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
} PartCopy;
typedef struct {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0x12C - 0x68];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1780;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x1028 - 0x38];
    PartCopy f1028;
    u8 pad10F8[0x1608 - 0x10F8];
    PartCopy f1608;
    u8 pad16D8[0x1780 - 0x16D8];
    Sub1780 f1780;
} Sub234;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 pad06[0x1AA - 6];
    u16 f1AA;
    u8 pad1AC[0x1ED - 0x1AC];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub234 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x2A0 - 0x25D];
    void (*f2A0)(void);
    void (*f2A4)(void);
    u8 pad2A8[0x10];
    s16 f2B8;
    s16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Obj79f14;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x19A5C - 0x18288];
    u32 f19A5C;
    u8 pad19A60[0x21960 - 0x19A60];
    u16 f21960;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xC];
    s16 f0c;
} Sub120;
typedef struct {
    s32 f00;
    u8 pad04[4];
    s32 f08[5];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0xB8];
    Sub120 *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} Part7a0f8;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part7a0f8 *f234;
} Arg7a0f8;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GlobalC76B0_u18;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7F00];
    u16 f21960;
} S_800c76b0_u19;
typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u16 pad5E;
    u8 pad60[4];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1608;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x15D0];
    Sub1608 f1608;
} Sub_7a250;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[0x1E7];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub_7a250 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x5B];
    s16 f2B8;
    u16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Arg_7a250;
typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x58];
    s32 f60;
    u8 pad64[0x44];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x4C];
    s16 f11C;
    u8 pad11E[0x5A];
} Part7a3e0;
typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;
typedef struct {
    u8 pad0[0x1A8];
    union {
        s32 status_word;
        struct {
            u16 floor_y;
            u16 status_flags;
        } fields;
    } status;
    u8 pad1AC[0x5C];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part7a3e0 *f234;
} Arg7a3e0;
typedef struct {
    u8 pad[0x18284];
    s32 f18284;
} S7a54c;
typedef struct {
    u8 pad[0x19E80];
    void (*f19e80[28])(void);
} S7a754G;
typedef struct {
    s32 f00;
    u8 pad04[0xA4];
    s32 fa8; s32 fac; s32 fb0; s32 fb4;
    u8 padb8[0xC];
    u16 fc4; u16 fc6; s32 fc8; s32 fcc;
    u8 padd0[0x178 - 0xD0];
} S7aElem;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1aa;
    u8 pad1ac[0x88];
    S7aElem *f234;
} S7aArg;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} S7ac14Glob;
typedef struct {
    u8 pad[0x234];
    u8 *f234;
} S7ac14Obj;
typedef struct {
    u8 pad0[5];
    u8 f05;
    u8 pad6[2];
    u8 f08;
} Obj7ad70;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} Sub120_u1;
typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38[0xE8];
    Sub120_u1 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x24];
    s32 f22C;
    s32 f230;
    Part178 *f234;
} Obj7A;
typedef struct {
    u8 pad0[6];
    u8 f6;
} Player7A;
typedef struct {
    u8 pad0[0x19D44];
    Player7A *f19D44;
    u8 pad19D48[0x7C1A];
    u8 f21962;
} GlobalC76B0_u1;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    s16 x, y, z;
} Vec16;
typedef struct {
    u8 pad_0[0xC];
    s16 f_0xC;
} Sub7B;
typedef struct {
    s32 f_0x0;
    u8 pad_4[0x34];
    u8 f_0x38[0xE8];
    Sub7B *f_0x120;
    u8 pad_124[0x54];
} Part7B;
typedef struct {
    u8 pad_0[6];
    u8 f_0x6;
    u8 pad_7[0x5F];
    s16 f_0x66;
    u8 pad_68[0x180];
    union {
        s32 w;
        struct {
            u8 f_0x1E8;
            u8 f_0x1E9;
            u8 f_0x1EA;
            u8 f_0x1EB;
        } b;
    } u1E8;
    u8 pad_1EC[8];
    s16 f_0x1F4;
    u8 pad_1F6[0x10];
    s8 f_0x206;
    s8 f_0x207;
    u8 pad_208[0x24];
    s32 f_0x22C;
    s32 f_0x230;
    Part7B *f_0x234;
} Obj7B;
typedef struct {
    u8 pad_0[0x19D44];
    Obj7B *f_0x19D44;
    u8 pad_19D48[0x21962 - 0x19D48];
    u8 f_0x21962;
} S_800c76b0_u1;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec4;
typedef struct {
    s16 a0, a1, a2;
    s16 b0, b1, b2;
} EntryC;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x28 - 9];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x254 - 0x34];
    void *f254;
    u8 pad258[0x274 - 0x258];
    s16 f274;
    s16 f276;
    u8 pad278[0x2B4 - 0x278];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    s16 f2BA;
} Obj7ba00;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19AA8 - 0x19A60];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19D3C - 0x19AB4];
    Obj7ba00 *f19D3C;
} GlobalC76B0_u2;
typedef struct {
    u8 pad0[0x1AA];
    union { u16 h; struct { u8 hi; u8 lo; } b; } f1AA;
    u8 pad1AC[0x10C];
    u16 f2B8;
} Arg7bc9c;
typedef struct {
    u8 pad[5];
    u8 unk5;
} Obj_8007bd9c;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007be18;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7be94;
typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007c008;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7c084;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007c1f8;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7c274;
typedef struct S_obj {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    u16 f2E;
    u8 pad30[0x1C0];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct S_obj *f250;
} S_obj;
typedef struct Obj7c5b4 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    s16 f2E;
    u8 pad30[0x17A];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct Obj7c5b4 *f250;
} Obj7c5b4;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[10];
    s16 f1FE;
    u8 pad200[0x8C];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
} Obj7c724;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Obj7c724_06;
typedef struct {
    u8 pad0[8];
    u8 f08;
} Target7c724;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[9];
    u8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x7EAB];
    u8 f2195F;
} GlobalC76B0_u2_2;
typedef struct {
    u8 pad0[0x2195F];
    u8 f2195F;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[8];
    u8 f8;
} S_b54c;
typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0xB4];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} S_arg0_u2;
typedef struct {
    u16 a[3];
} S7caec;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E1];
    s32 f1e8;
    u8 pad2[1];
    s8 f1ed;
    u8 pad3[0x2E];
    s32 f21c;
    s32 f220;
} Arg7caec;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x72];
    u8 f2C6;
} Obj_7cb74;
typedef struct Obj7cc24 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    s16 f2E;
    u8 pad30[0x17A];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct Obj7cc24 *f250;
} Obj7cc24;
typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
} S_800c76b0_u24;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x1F];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
} Sub_b54c;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0x3D];
    s8 f1ED;
    u8 pad1EE[0x72];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u16 pad2BE;
    s16 f2C0;
} Arg_7ccec;
typedef struct {
    u8 pad_0[0x4];
    s32 f_0x4;
    u8 pad_1[0x5E];
    u16 f_0x66;
    u8 pad_2[0x144];
    s32 f_0x1AC;
    u8 pad_3[0xB0];
    s16 f_0x260;
    s16 f_0x262;
    u8 pad_4[0x54];
    u16 f_0x2B8;
    u16 f_0x2BA;
    s16 f_0x2BC;
    u8 pad_5[0x2];
    u16 f_0x2C0;
} M2cAutoStruct_func_8007cf98_arg0;
typedef struct {
    u8 pad[0x19A85];
    u8 f19a85;
} G800c76b0;
typedef struct {
    s16 a[3];
} S16x3;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A0];
    s16 f1A8;
    u8 pad1AA[2];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
} Arg7d154;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Arg7d154_06;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} TargetObj;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0xB0];
    s16 f260;
    s16 f262;
    u8 pad264[0x54];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    s16 pad2BE;
    s16 f2C0;
} WorkObj;
typedef struct M2cAutoStruct_func_8007d4b0_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x5E]; u16 f_0x66; u8 pad_2[0x144]; s32 f_0x1AC; u8 pad_3[0xB0]; s16 f_0x260; s16 f_0x262; u8 pad_4[0x54]; u16 f_0x2B8; u16 f_0x2BA; s16 f_0x2BC; u8 pad_5[0x2]; u16 f_0x2C0; } M2cAutoStruct_func_8007d4b0_arg0;
typedef struct {
    s8 a[3];
} S_b9c20;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0];
    u8 pad1EC_x[0];
} S_dummy;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_bad;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_ok;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_fix;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 f1E8;
        struct {
            u8 b0;
            u8 b1;
            u8 f1EA;
            u8 b3;
        } bytes;
    } u1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_u29;
typedef struct {
    u8 pad[0x19AE6];
    s16 f19ae6;
} G800c76b0_u30;
typedef struct {
    u8 a[3];
} Byte3;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 pad207[0xD];
    s32 *f214;
} Arg7d814;
typedef struct {
    u8 pad0[0x1EA];
    u8 f1EA;
} Arg7d814_1EA;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u32;
typedef struct {
    s16 a[3];
} S7d9e0Tbl;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E0 - 7];
    s32 f1e0;
    s16 f1e4;
    u8 pad2[2];
    s32 f1e8;
    u8 pad3[1];
    s8 f1ed;
    u8 pad4[0x214 - 0x1EE];
    s32 *f214;
    u8 pad5[4];
    s32 f21c;
    s32 f220;
} S7d9e0Obj;

extern void (*k_npcai_main_state_table[])(void *, s32, s32);
extern void (*k_npcai_post_update_table[])(void *);
extern s32 g_common_flags;
extern s32 g_ex_costume_event_flags;
extern const Arr28 k_npc_init_scale_table;
extern const Arr2x28u k_npc_init_speed_table;
extern const Arr2x28s k_npc_init_radius_table;
extern void (*k_npcai_init_actor_table[])(Enemy79818 *);
extern s32 g_player_actor;
extern s32 g_scenario_flags;
extern Pair2 k_npcai_fade_part_pairs[];
extern s32 g_npcai_fade_prim_alpha;
extern s32 k_npcai_damage_state_table;
extern s32 k_npcai_death_state_table;
extern s32 k_npcai_dead_loop_state_table;
extern s32 (*k_npcai_special_event_table[][8])(Obj7ad70 *, s32, s32);
extern EntryC k_npcai_follow_goal_offsets[];
extern void (*k_adaai_tactic_dispatch_table[])(void *, s32, s32);
extern u8 k_adaai_tactic_flags_table[];
extern u8 g_partner_ai_tactic_eval_timer;
extern void (*k_adaai_act_no_enemy_table[])(Obj_8007bd9c *);
extern void (*k_adaai_act_one_near_front_table[])(Unk_func_8007be18 *);
extern void (*k_adaai_act_one_far_pl_front_table[])(Unk7be94 *);
extern Fn1 k_adaai_act_one_near_back_table[];
extern void (*k_adaai_act_one_far_pl_back_table[])(void *);
extern void (*k_adaai_act_multi_near_front_table[])(Unk_func_8007c008 *);
extern void (*k_adaai_act_multi_far_pl_front_table[])(Unk7c084 *);
extern Fn1 k_adaai_act_multi_near_back_table[];
extern void (*k_adaai_act_multi_far_pl_back_table[])(void *);
extern void (*k_adaai_act_multi_near_both_table[])(Unk_func_8007c1f8 *);
extern void (*k_adaai_act_multi_far_pl_both_table[])(Unk7c274 *);
extern u16 g_partner_ai_second_enemy_dist;
extern u16 g_partner_ai_nearest_dists;
extern u8 k_adaai_enemy_class_table[];
extern void (*k_adaai_idle_cautious_aim_table[])(void *, u16);
extern void (*k_adaai_idle_alert_aim_table[])(S_arg0_u2 *, u16);
extern S7caec k_partner_idle_anim_ids;
extern void (*k_adaai_walk_evade_aim_table[])(void *, u16);
extern S_b9c20 k_partner_run_anim_ids;
extern Byte3 k_partner_sidestep_anim_ids;
extern void (*k_adaai_aim_substate_table[])(void *);

extern void ik_update_head_look_at(void *, s32);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern s32 ik_update_coat_tail_part();
extern s32 ik_update_hair_chain_all();
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 skin_init_torso_limb_joints(Obj79f14 *, s32);
extern void partner_ai_pre_render_hook(void);
extern void partner_ai_post_render_noop(void);
extern void mirror_post_pass_noop(void *, s32);
extern s32 skin_init_passthrough();
extern s32 skin_draw_with_mirror_check();
extern s32 gte_sqrt_u32(s32);
extern void blk_path_update_enemy_route(Obj7ba00 *, Vec32 *, s32, s32);
extern u8 blk_path_find_zone_at_pos(s32, s32);
extern void partner_ai_pick_closer_offset(s32, s32, s32, SVec4 *);
extern void sherryai_eval_tactics_and_run(s32, s32, s32);
extern void partner_ai_scan_nearest_enemies(void *);
extern u32 partner_ai_classify_threat_state(void *, s32);
extern s32 actor_calc_turn_step_yaw();
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void partner_gun_dispatch_state(void *, s32, s32);
void npcai_update_fade_parts(void *arg0);
void npcai_kendo_clear_flag(void *arg0);
void npcai_irons_alt_bloody_swap(S7aArg *arg0);
void npcai_ben_bloody_tex_swap(void *arg0);
void npcai_annette_bloody_tex_swap(void *arg0);
void npcai_marvin_bloody_tex_swap(void *arg0);
void npcai_irons_gore_tex_swap(S7ac14Obj *arg0);
void npcai_ada_tex_swap_flag100(void *arg0);
void npcai_ada_tex_swap_flag200(void *arg0);
void npcai_update_follow_goal(Obj7ba00 *arg0);
void adaai_eval_tactics_and_run(Arg7bc9c *arg0, s32 arg1, s32 arg2);

void npcai_update_actor(Arg_79470 *arg0) {
    extern S_800c76b0 g_game_state;

    u8 pad[24];
    npcai_update_follow_goal(arg0);
    if (arg0 == g_game_state.f19D3C) {
        if (g_game_state.f19A60 & 0x40000000) {
            return;
        }
    } else {
        if (g_game_state.f19A60 & 0x20000000) {
            return;
        }
    }
    k_npcai_main_state_table[arg0->f4](arg0, arg0->f1A4, arg0->f218);
    ik_update_head_look_at(arg0, arg0->f66);
    k_npcai_post_update_table[arg0->f8 - 0x40](arg0);
    col_resolve_actor_all(arg0);
    if (arg0->f8 == 0x45 || arg0->f8 == 0x4F) {
        col_check_actor_bg(arg0, 0x800);
    } else {
        col_check_actor_bg(arg0, 0x1000);
    }
}

void npcai_post_irons_copy_part(Arg79560 *arg0) {
    Sub79560 *p = arg0->f234;
    p->dst = p->src;
}

void npcai_post_irons_alt(void *arg0) {
    npcai_irons_alt_bloody_swap(arg0);
}

void npcai_post_ada_swap_part(void *arg0, void *arg1) {
    u16 temp_v1;
    void *temp_a0;
    void *temp_v1_2;
    void *var_a1;

    var_a1 = arg1;
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x800) {
        var_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xF7FF);
        temp_a0 = (unsigned char *)(var_a1) + 0x1608;
        temp_v1_2 = (unsigned char *)(var_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(var_a1) + (0x1028))) = 1;
        (*(s32 *)((s8 *)(var_a1) + (0x1608))) = 0;
    }
    npcai_ada_tex_swap_flag100(arg0);
    npcai_ada_tex_swap_flag200(arg0);
}

void npcai_post_ben_copy_part(Arg79664 *arg0) {
    Sub79664 *p = arg0->f234;
    p->dst = p->src;
    npcai_ben_bloody_tex_swap(arg0);
}

void npcai_post_sherry_pendant(s32 arg0) {
    extern s32 bitflag_test();

    if (bitflag_test(&g_common_flags, 0xFF) != 0) {
        ik_update_coat_tail_part(arg0);
    }
}

void npcai_post_annette(void *arg0) {
    npcai_annette_bloody_tex_swap(arg0);
}

void npcai_post_marvin(void *arg0) {
    npcai_marvin_bloody_tex_swap(arg0);
}

void npcai_post_kendo(void *arg0) {
    npcai_kendo_clear_flag(arg0);
}

void npcai_post_fade_npc(void *arg0) {
    npcai_update_fade_parts(arg0);
}

void npcai_post_prop_noop(void) {

}

void npcai_post_leon_tex_swap(void *arg0) {
    extern s32 bitflag_test();
    extern s32 t64rq_bind_secondary_tex_variant();

    u16 temp_v1;

    if ((bitflag_test(&g_ex_costume_event_flags, 5) == 0) && (bitflag_test(&g_ex_costume_event_flags, 0xF) == 0)) {
        temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
        if (temp_v1 & 0x100) {
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
            t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        }
    }
}

void npcai_post_claire_hair(void) {
    ik_update_hair_chain_all();
}

void npcai_post_static_noop(void) {

}

void npcai_init_actor(Enemy79818 *e, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Enemy79818 *, s32, s32, s32);

    extern Sys79818 g_game_state;

    Arr28 t1 = k_npc_init_scale_table;
    Arr2x28u t2 = k_npc_init_speed_table;
    Arr2x28s t3 = k_npc_init_radius_table;
    u16 hp;

    e->f04.w = 0x01000000;
    hp = t1.v[e->f08 - 0x40];
    e->f26C = 0;
    e->f268 = 0;
    e->f278 = 0;
    e->f264 = 0;
    e->f26F = 0;
    e->f250 = e;
    e->f254 = e;
    e->f1E8 = 0;
    e->f27A = hp;
    skelanim_step_euler_keyframe(e, arg1, arg2, 0x100);
    if (e->f08 != 0x4B) {
        Sub79818 *sub;
        e->f25D = 8;
        e->f25C = 0;
        sub = (Sub79818 *)(e->f234 + 0xBC0);
        sub->f134 = 0x60;
        sub->f136 = 0x60;
        sub->f138 = 0x200;
        sub->f130 = 0;
        sub->f132 = 0;
        sub->f13A = 0x138;
        e->f25C |= 0x92;
    }
    e->f284 = 1;
    e->f130 = 0;
    {
        s32 w = t2.v[0][e->f08 - 0x40];
        e->f132 = 0;
        e->f134 = -w * 0x12;
    }
    e->f136 = t2.v[1][e->f08 - 0x40];
    e->f13A = t2.v[0][e->f08 - 0x40] * 0x12;
    e->f138 = t2.v[1][e->f08 - 0x40];
    e->f12C = t2.v[1][e->f08 - 0x40];
    e->f12E = t2.v[1][e->f08 - 0x40];
    shadow_alloc_slot(e->f208, 0, t3.v[0][e->f08 - 0x40] | (t3.v[1][e->f08 - 0x40] << 16), 0, e->f234 + 0x4C);
    e->f1AA |= 0x1000;
    if (e->f1AA & 0x400) {
        g_game_state.f19A5C |= 0x10000000;
        e->f1AA &= ~0x1000;
    } else {
        e->f1AA |= 0x4000;
        e->f1F2 = -1;
        e->f1FE = -1;
        if (e->f08 == 0x41 || e->f08 == 0x43 || e->f08 == 0x45 || e->f08 == 0x4F) {
            g_game_state.f19A5C &= ~0x10000000;
        }
    }
    if (e->f1AA & 0x4000) {
        e->f04.b.b0 = 4;
        e->f04.b.b1 = 6;
    }
    k_npcai_init_actor_table[e->f08 - 0x40](e);
}

void npcai_init_irons(S_arg0 *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void morph_anim_eval_part_and_bones(S_arg0 *, S_part *);
    extern void t64rq_bind_secondary_tex_variant(S_arg0 *, S_part *, s32);
    extern S_800c76b0_u15 g_game_state;

    S_part *p;

    arg0->f234[15].f0 = 0;
    if (arg0->f1AA & 0x800) {
        S_part *base = arg0->f234;
        S_part *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        base[15].f0 = 0;
        base[11].f0 = 1;
    }
    {
        S_part *base = arg0->f234;
        p = &base[16];
        base[16].f0 = 0;
        p->f64 = base->f64;
        p->f12C = base->f12C;
        p->f1C = base->f1C;
        p->f20 = base->f20;
        p->f24 = base->f24;
        p->f58 = 0;
        p->f5A = 0;
        p->f5C = 0;
        gte_rot_matrix_yxz(&base[16].f58, &base[16].f8);
    }
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[0], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[9], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[10], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[12], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[13], 0);
    p = &arg0->f234[0];
    p->f120->f10 = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->f234[16];
    p->f120->f10 = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (g_game_state.f21962 & 8) {
            p = &arg0->f234[0];
            p->f120->f10 = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
            {
                S_part *base = arg0->f234;
                base[16].f0 |= 1;
                p = &base[16];
                p->f120->f10 = 0x1000;
                morph_anim_eval_part_and_bones(arg0, p);
            }
        }
        npcai_irons_gore_tex_swap(arg0);
    }
}

void npcai_init_irons_alt(void *arg0) {
    void *temp_a0;
    void *temp_a1;
    void *temp_v1;

    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1608))) = 0;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x800) {
        temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        temp_a0 = (unsigned char *)(temp_a1) + 0x1608;
        temp_v1 = (unsigned char *)(temp_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(temp_a1) + (0x1608))) = 0;
        (*(s32 *)((s8 *)(temp_a1) + (0x1028))) = 1;
    }
}

void npcai_init_ada(Obj79f14 *arg0) {
    extern s32 bitflag_test(void *, s32);
    extern GlobalC76B0 g_game_state;

    u8 *s;
    u8 *p;

    if (arg0->f1AA & 0x400) {
        arg0->f1AA |= 0x800;
    }
    arg0->f234->f1608.f00 = 0;
    if (arg0->f1AA & 0x800) {
        Sub234 *v = arg0->f234;
        arg0->f1AA &= ~0x800;
        s = (u8 *)&v->f1608;
        p = (u8 *)&v->f1028;
        ((PartCopy *)p)->fA8 = ((PartCopy *)s)->fA8;
        ((PartCopy *)p)->fAC = ((PartCopy *)s)->fAC;
        ((PartCopy *)p)->fB0 = ((PartCopy *)s)->fB0;
        ((PartCopy *)p)->fB4 = ((PartCopy *)s)->fB4;
        ((PartCopy *)p)->fC4 = ((PartCopy *)s)->fC4;
        ((PartCopy *)p)->fC6 = ((PartCopy *)s)->fC6;
        ((PartCopy *)p)->fCC = ((PartCopy *)s)->fCC;
        ((PartCopy *)p)->fC8 = ((PartCopy *)s)->fC8;
        v->f1028.f00 = 1;
        v->f1608.f00 = 0;
    }
    p = (u8 *)&arg0->f234->f1780;
    s = (u8 *)arg0->f234;
    ((Sub234 *)s)->f1780.f00 = 0;
    ((Sub1780 *)p)->f64 = ((Sub234 *)s)->f38;
    ((Sub1780 *)p)->f1C = 0x42;
    ((Sub1780 *)p)->f12C = s;
    ((Sub1780 *)p)->f20 = -0x28E;
    ((Sub1780 *)p)->f24 = 0;
    ((Sub1780 *)p)->f58 = 0;
    ((Sub1780 *)p)->f5A = 0;
    ((Sub1780 *)p)->f5C = 0;
    ((Sub1780 *)p)->f130 = 0;
    ((Sub1780 *)p)->f132 = 0;
    if (bitflag_test(&g_scenario_flags, 0x50) != 0) {
        ((Sub234 *)s)->f1780.f00 = 1;
    }
    arg0->f234->f00 |= 0x4000;
    arg0->f2A0 = partner_ai_pre_render_hook;
    arg0->f2A4 = partner_ai_post_render_noop;
    if (!(arg0->f1AA & 0x80)) {
        g_game_state.f18284 = skin_init_torso_limb_joints(arg0, g_game_state.f18284);
    }
    arg0->f1AA |= 0x80;
    if (g_game_state.f19A5C & 0x10000000) {
        arg0->f254 = &g_player_actor;
        arg0->f04 = 1;
        arg0->f25C = 0;
        arg0->f05 = 0;
        arg0->f1F2 = g_game_state.f21960;
        arg0->f1FE = 200;
    }
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
}

void npcai_init_ben(Arg7a0f8 *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void morph_anim_eval_part_and_bones(Arg7a0f8 *, Part7a0f8 *);
    extern void t64rq_bind_secondary_tex_variant(Arg7a0f8 *, Part7a0f8 *, s32);
    extern GlobalC76B0_u18 g_game_state;

    Part7a0f8 *base = arg0->f234;
    Part7a0f8 *p = &base[15];
    Sub120 *sub;

    p->f00 = 0;
    p->f64 = base->f64;
    p->f12C = base->f12C;
    p->f1C = base->f1C;
    p->f20 = base->f20;
    p->f24 = base->f24;
    p->f58 = 0;
    p->f5A = 0;
    p->f5C = 0;
    gte_rot_matrix_yxz(&p->f58, p->f08);
    t64rq_bind_secondary_tex_variant(arg0, arg0->f234, 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[9], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[12], 0);
    p = arg0->f234;
    sub = p->f120;
    sub->f0c = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->f234[15];
    sub = p->f120;
    sub->f0c = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (g_game_state.f21962 & 8) {
            p = arg0->f234;
            sub = p->f120;
            sub->f0c = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f234[15];
            p->f00 |= 1;
            sub = p->f120;
            sub->f0c = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        arg0->f1AA |= 0x100;
    }
}

void npcai_init_sherry(Arg_7a250 *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 bitflag_test(void *, s32);
    extern S_800c76b0_u19 g_game_state;

    Sub_7a250 *s1;
    Sub1608 *s0;

    if (g_game_state.f19A5C & 0x10000000) {
        u16 hp;
        arg0->f254 = &g_player_actor;
        arg0->f4 = 1;
        arg0->f25C = 0;
        arg0->f5 = 0;
        hp = g_game_state.f21960;
        arg0->f1FE = 0xC8;
        arg0->f1F2 = hp;
    }
    s1 = arg0->f234;
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
    s0 = &s1->f1608;
    s1->f1608.f0 = 0;
    s0->f64 = s1->f38;
    s0->f1C = 8;
    s0->f12C = s1;
    s0->f20 = -0x1AD;
    s0->f24 = 0;
    s0->f58 = 0;
    s0->f5A = 0;
    s0->f5C = 0;
    gte_rot_matrix_yxz(&s1->f1608.f58, s1->f1608.f8);
    s0->f130 = 0;
    s0->f132 = 0;
    s1->f1608.f0 |= 0x40;
    if (bitflag_test(&g_common_flags, 0xFF) != 0) {
        s1->f1608.f0 |= 1;
    }
}

void npcai_init_annette_marvin(void *arg0) {
    void *temp_a0;
    void *temp_a1;
    void *temp_v1;

    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1608))) = 0;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x800) {
        temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        temp_a0 = (unsigned char *)(temp_a1) + 0x1608;
        temp_v1 = (unsigned char *)(temp_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(temp_a1) + (0x1608))) = 0;
        (*(s32 *)((s8 *)(temp_a1) + (0x1028))) = 1;
    }
}

void npcai_init_kendo_noop(void) {

}

void npcai_init_fade_npc(Arg7a3e0 *arg0) {
    s32 i;
    Part7a3e0 *p;

    g_npcai_fade_prim_alpha = 0xFF;
    arg0->f208->f0E = 0;
    if (arg0->status.fields.status_flags & 0x800) {
        Part7a3e0 *base = arg0->f234;
        Part7a3e0 *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        src->f00 = 0;
        p->f00 = 1;
    }
    i = 7;
    if (arg0->status.status_word & 0x300) {
        g_npcai_fade_prim_alpha = 0;
        arg0->status.fields.status_flags &= 0xFCFF;
        return;
    }
    do {
        p = &arg0->f234[k_npcai_fade_part_pairs[i - 1].f0];
        mirror_post_pass_noop(&p->f04, 1);
        p->f11C = 0;
        p->f60 = 0;
        p->f04 |= 2;
        i--;
    } while (i != 0);
}

void npcai_init_prop_actor(void *arg0) {
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x20))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
    (*(s8 *)((s8 *)(arg0) + (4))) = 4;
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0x14;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0xA);
}

void npcai_init_leon_noop(void) {

}

void npcai_init_leon_special(void *arg0) {
    extern S7a54c g_game_state;

    s32 *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    *temp_v1 |= 0x4000;
    (*(s32 **)((s8 *)(arg0) + (0x2A0))) = (s32 *)&skin_draw_with_mirror_check;
    (*(s32 **)((s8 *)(arg0) + (0x2A4))) = (s32 *)&partner_ai_post_render_noop;
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x80)) {
        g_game_state.f18284 = skin_init_passthrough(arg0, g_game_state.f18284);
    }
    (*(s16 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x80);
}

void npcai_init_claire_ponytail(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    temp_v1 = (unsigned char *)(temp_a0) + 0x1608;
    (*(s32 *)((s8 *)(temp_v1) + (0x1C))) = -0x28;
    (*(s32 *)((s8 *)(temp_v1) + (0x20))) = -0x170;
    (*(s32 *)((s8 *)(temp_v1) + (0x24))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x5A))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (0x1608))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x1608))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x194))) = -0x30;
    (*(s32 *)((s8 *)(temp_v1) + (0x198))) = -0x20;
    (*(s32 *)((s8 *)(temp_v1) + (0x30C))) = -0x5B;
    (*(s32 *)((s8 *)(temp_v1) + (0x310))) = 0x61;
    (*(s32 *)((s8 *)(temp_v1) + (0x484))) = -1;
    (*(s32 *)((s8 *)(temp_v1) + (0x488))) = 0x7F;
    (*(s32 *)((s8 *)(temp_v1) + (0x19C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2A8))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2AA))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x1D2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x314))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x420))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x422))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x34A))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x48C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x598))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x59A))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x4C2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x178))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x178))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x2F0))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x2F0))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x468))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x468))) | 0x41);
}

void npcai_init_static_noop(void) {

}

void npcai_dispatch_damage_state(void *arg0) {
    ((s32 (*)()) (&k_npcai_damage_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void npcai_dispatch_death_state(void *arg0) {
    ((s32 (*)()) (&k_npcai_death_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void npcai_dispatch_dead_loop_state(void *arg0) {
    ((s32 (*)()) (&k_npcai_dead_loop_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void npcai_unused_stub_a(void) {

}

void npcai_register_all_handlers(void) {
    extern S7a754G g_game_state;

    g_game_state.f19e80[0] = npcai_update_actor;
    g_game_state.f19e80[1] = npcai_update_actor;
    g_game_state.f19e80[2] = npcai_update_actor;
    g_game_state.f19e80[3] = npcai_update_actor;
    g_game_state.f19e80[4] = npcai_update_actor;
    g_game_state.f19e80[5] = npcai_update_actor;
    g_game_state.f19e80[6] = npcai_update_actor;
    g_game_state.f19e80[7] = npcai_update_actor;
    g_game_state.f19e80[8] = npcai_update_actor;
    g_game_state.f19e80[9] = npcai_update_actor;
    g_game_state.f19e80[10] = npcai_update_actor;
    g_game_state.f19e80[11] = npcai_update_actor;
    g_game_state.f19e80[12] = npcai_update_actor;
    g_game_state.f19e80[13] = npcai_update_actor;
    g_game_state.f19e80[14] = npcai_update_actor;
    g_game_state.f19e80[15] = npcai_update_actor;
    g_game_state.f19e80[16] = npcai_update_actor;
    g_game_state.f19e80[17] = npcai_update_actor;
    g_game_state.f19e80[18] = npcai_update_actor;
    g_game_state.f19e80[19] = npcai_update_actor;
    g_game_state.f19e80[20] = npcai_update_actor;
    g_game_state.f19e80[21] = npcai_update_actor;
    g_game_state.f19e80[22] = npcai_update_actor;
    g_game_state.f19e80[23] = npcai_update_actor;
    g_game_state.f19e80[24] = npcai_update_actor;
    g_game_state.f19e80[25] = npcai_update_actor;
    g_game_state.f19e80[26] = npcai_update_actor;
    g_game_state.f19e80[27] = npcai_update_actor;
}

void npcai_update_fade_parts(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;
    void *temp_v1;

    var_a2 = 7;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x200) {
        do {
            temp_v1 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + (k_npcai_fade_part_pairs[var_a2 - 1].f0 * 0x178));
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 0) {
                temp_v0 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0x10101;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0;
                if ((temp_v0 & 0xFFFFFF) == 0x404040) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 1;
                }
            }
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 1) {
                temp_v0_2 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0xFFFEFEFF;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0_2;
                if (!(temp_v0_2 & 0xFFFFFF)) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 2;
                    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFDFF);
                    (*(s32 *)((s8 *)(temp_v1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (4))) & ~2);
                }
            }
            var_a2 -= 1;
        } while (var_a2 != 0);
        temp_v0_3 = g_npcai_fade_prim_alpha - 2;
        g_npcai_fade_prim_alpha = temp_v0_3;
        if (temp_v0_3 < 0) {
            g_npcai_fade_prim_alpha = 0;
        }
    }
}

void npcai_unused_stub_b(void) {

}

void npcai_kendo_clear_flag(void *arg0) {
    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
    }
}

void npcai_irons_alt_bloody_swap(S7aArg *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    if (arg0->f1aa & 0x100) {
        S7aElem *arr = arg0->f234;
        S7aElem *src = &arr[16];
        S7aElem *dst = &arr[1];
        arg0->f1aa &= 0xFEFF;
        dst->fa8 = src->fa8;
        dst->fac = src->fac;
        dst->fb0 = src->fb0;
        dst->fb4 = src->fb4;
        dst->fc4 = src->fc4;
        dst->fc6 = src->fc6;
        dst->fcc = src->fcc;
        dst->fc8 = src->fc8;
        if (((u32)dst << 1) & 1U) { dst->f00 = 0; }
        arr[16].f00 = 0;
        arg0->f234[2].f00 = 0;
        arg0->f234[3].f00 = 0;
        arg0->f234[4].f00 = 0;
        arg0->f234[5].f00 = 0;
        do { arg0->f234[6].f00 = 0; } while (0);
        arg0->f234[7].f00 = 0;
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[8], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[0], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[9], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[10], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[12], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[13], 1);
    }
}

void npcai_ben_bloody_tex_swap(void *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
    }
}

void npcai_annette_bloody_tex_swap(void *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
    }
}

void npcai_marvin_bloody_tex_swap(void *arg0) {
    extern void t64rq_bind_secondary_tex_variant(void *, s32, s32);

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x178, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x758, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xEB0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1318, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
    }
}

void npcai_irons_gore_tex_swap(S7ac14Obj *arg0) {
    extern S7ac14Glob g_game_state;

    extern void t64rq_bind_secondary_tex_variant(S7ac14Obj *, void *, s32);

    if (g_game_state.f21962 & 0xC) {
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234 + 0xBC0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234 + 0xD38, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234 + 0xEB0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234 + 0x11A0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->f234 + 0x1318, 1);
    }
}

void npcai_ada_tex_swap_flag100(void *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        t64rq_bind_secondary_tex_variant(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void npcai_ada_tex_swap_flag200(void *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x200) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFDFF);
        t64rq_bind_secondary_tex_variant(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        t64rq_bind_secondary_tex_variant(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void npcai_unused_stub_c(void) {

}

s32 npcai_dispatch_special_event(Obj7ad70 *arg0, s32 arg1, s32 arg2) {
    return k_npcai_special_event_table[arg0->f08 - 0x40][arg0->f05](arg0, arg1, arg2);
}

extern __inline__ void call_66288(Obj7A *arg0, Part178 *p) {
    call_66288(arg0, p);
}

void npcai_irons_chestburst_seq(Obj7A *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, Vec3s *);
    extern void t64rq_bind_secondary_tex_variant(Obj7A *, Part178 *, s32);
    extern s32 skelanim_step_euler_keyframe(Obj7A *, s32, s32, s32);
    extern GlobalC76B0_u1 g_game_state;

    Vec3s sp10;
    s32 s3 = arg0->f22C;
    s32 s4 = arg0->f230;
    Part178 *p;

    switch (arg0->f6) {
        case 0:
            arg0->f1E8.w = 0xF00;
            arg0->f6 = 1;
            if (g_game_state.f21962 & 8) {
                arg0->f234[16].f0 |= 1;
                p = &arg0->f234[0];
                p->f120->f10 = 0x200;
                call_66288(arg0, p);
                p = &arg0->f234[16];
                p->f120->f10 = 0x200;
                call_66288(arg0, p);
            }
            {
                void *pos;
                p = arg0->f234;
                sp10.x = 0xC8;
                sp10.y = -0x190;
                sp10.z = -0xC8;
                pos = p->f38;
                esp_spawn_basic(0x1770, arg0->f66, pos, &sp10);
                sp10.x = 0x96;
                sp10.y = -0x15E;
                sp10.z = -0xC8;
                esp_spawn_basic(0x1770, arg0->f66 + 0x800, pos, &sp10);
            }
            arg0->f1F4 = 0;
            arg0->f206 = 5;
            arg0->f207 = 0;
            arg0->f234[9].f0 |= 0x8000;
            arg0->f234[10].f0 |= 0x8000;
            arg0->f234[11].f0 |= 0x8000;
        case 1:
            if (arg0->f1E8.b[1] < 0x2AU) {
                if (!(arg0->f1E8.b[1] & 3)) {
                    void *pos;
                    p = arg0->f234;
                    sp10.x = 0xC8;
                    sp10.y = arg0->f1F4 * 0x1E - 0x190;
                    sp10.z = arg0->f1F4 * 0xF - 0xC8;
                    pos = p->f38;
                    esp_spawn_basic(0x10BB8, arg0->f66, pos, &sp10);
                    sp10.x = 0x64;
                    sp10.y = arg0->f1F4 * 0x19 - 0x15E;
                    sp10.z = arg0->f1F4 * 0xF - 0xC8;
                    esp_spawn_basic(0x1388, arg0->f66 + 0x800, pos, &sp10);
                    arg0->f1F4++;
                }
                if (arg0->f1E8.b[1] < 0x2AU) {
                    if (g_game_state.f21962 & 8) {
                        if (arg0->f206 >= 4) {
                            p = &arg0->f234[0];
                            p->f120->f10 += 0xC8;
                            call_66288(arg0, p);
                            p = &arg0->f234[16];
                            p->f120->f10 += 0xC8;
                            call_66288(arg0, p);
                        } else {
                            p = &arg0->f234[0];
                            p->f120->f10 -= 0x50;
                            call_66288(arg0, p);
                            p = &arg0->f234[16];
                            p->f120->f10 -= 0x50;
                            call_66288(arg0, p);
                        }
                    }
                    arg0->f206--;
                    if (arg0->f206 == -1) {
                        arg0->f206 = 5;
                    }
                }
            }
            if (arg0->f1E8.b[1] == 0x28) {
                if (g_game_state.f21962 & 0xC) {
                    t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[0], 1);
                }
            }
            if (arg0->f1E8.b[1] == 0x32 && (g_game_state.f21962 & 0xC)) {
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[8], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[9], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[10], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[12], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[13], 1);
            }
            if (arg0->f1E8.b[1] >= 0x33U && arg0->f207 == 0 && (g_game_state.f21962 & 8)) {
                p = &arg0->f234[0];
                p->f120->f10 += 0xC8;
                if (p->f120->f10 >= 0x1001) {
                    p->f120->f10 = 0x1000;
                    arg0->f207 = 1;
                }
                call_66288(arg0, p);
                p = &arg0->f234[16];
                p->f120->f10 += 0xC8;
                if (p->f120->f10 >= 0x1001) {
                    p->f120->f10 = 0x1000;
                }
                call_66288(arg0, p);
            }
            if (arg0->f1E8.b[1] >= 0x24U && arg0->f1E8.b[1] < 0x37U && !(arg0->f1E8.b[1] & 3)) {
                esp_spawn_basic(0x21770, arg0->f66, arg0->f234[0].f38, NULL);
            }
            if (arg0->f1E8.b[1] == 0x46) {
                g_game_state.f19D44->f6 = 5;
            }
            arg0->f6 += skelanim_step_euler_keyframe(arg0, s3, s4, 0x100);
            break;
        case 2:
            arg0->f1F4 = 0x96;
            arg0->f6 = 3;
        case 3:
            if (arg0->f1F4 == 0x82) {
                g_game_state.f19D44->f6++;
            }
            if (g_game_state.f21962 & 8) {
                if (arg0->f1F4 >= 0x78 && arg0->f1F4 < 0x82) {
                    p = &arg0->f234[0];
                    p->f120->f10 += 0x64;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 += 0x64;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x72 && arg0->f1F4 < 0x77) {
                    p = &arg0->f234[0];
                    p->f120->f10 -= 0xC8;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 -= 0xC8;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x67 && arg0->f1F4 < 0x71) {
                    p = &arg0->f234[0];
                    p->f120->f10 += 0x50;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 += 0x50;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x61 && arg0->f1F4 < 0x66) {
                    p = &arg0->f234[0];
                    p->f120->f10 -= 0xA0;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 -= 0xA0;
                    call_66288(arg0, p);
                }
            }
            if ((u16)arg0->f1F4 >= 0x74U && (u16)arg0->f1F4 < 0x8CU && !(arg0->f1F4 & 7)) {
                esp_spawn_basic(0x20FA0, arg0->f66, arg0->f234[0].f38, NULL);
            }
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                arg0->f6 = 4;
                g_game_state.f19D44->f6++;
            }
            break;
        case 4:
            break;
    }
}

void npcai_ben_chestburst_seq(Obj7B *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, Vec16 *);
    extern void morph_anim_eval_part_and_bones(Obj7B *, Part7B *);
    extern void t64rq_bind_secondary_tex_variant(Obj7B *, Part7B *, s32);
    extern u8 skelanim_step_euler_keyframe(Obj7B *, s32, s32, s32);
    extern S_800c76b0_u1 g_game_state;

    Vec16 v;
    s32 s3 = arg0->f_0x22C;
    s32 s4 = arg0->f_0x230;
    Part7B *p;

    switch (arg0->f_0x6) {
    case 0: {
        void *p38;
        arg0->u1E8.w = 0xF00;
        arg0->f_0x6 = 1;
        if (g_game_state.f_0x21962 & 8) {
            arg0->f_0x234[15].f_0x0 |= 1;
            p = &arg0->f_0x234[0];
            p->f_0x120->f_0xC = 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f_0x234[15];
            p->f_0x120->f_0xC = 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        p = arg0->f_0x234;
        p38 = p->f_0x38;
        v.x = 0xC8;
        v.y = -0x190;
        v.z = -0xC8;
        esp_spawn_basic(0x1770, arg0->f_0x66, p38, &v);
        v.x = 0x96;
        v.y = -0x15E;
        v.z = -0xC8;
        esp_spawn_basic(0x1770, arg0->f_0x66 + 0x800, p38, &v);
        arg0->f_0x1F4 = 0;
        arg0->f_0x206 = 5;
        arg0->f_0x207 = 0;
    }
    case 1:
        if (arg0->u1E8.b.f_0x1E9 < 0x2A) {
            if (!(arg0->u1E8.b.f_0x1E9 & 3)) {
                void *p38;
                p = arg0->f_0x234;
                p38 = p->f_0x38;
                v.x = 0xC8;
                v.y = arg0->f_0x1F4 * 0x1E - 0x190;
                v.z = arg0->f_0x1F4 * 0xF - 0xC8;
                esp_spawn_basic(0x10BB8, arg0->f_0x66, p38, &v);
                v.x = 0x64;
                v.y = arg0->f_0x1F4 * 0x19 - 0x15E;
                v.z = arg0->f_0x1F4 * 0xF - 0xC8;
                esp_spawn_basic(0x1388, arg0->f_0x66 + 0x800, p38, &v);
                arg0->f_0x1F4++;
            }
            if (arg0->u1E8.b.f_0x1E9 < 0x2A) {
                if (g_game_state.f_0x21962 & 8) {
                    if (arg0->f_0x206 >= 4) {
                        Sub7B *s;
                        p = &arg0->f_0x234[0];
                        p->f_0x120->f_0xC += 0xC8;
                        morph_anim_eval_part_and_bones(arg0, p);
                        p = &arg0->f_0x234[15];
                        s = p->f_0x120;
                        s->f_0xC += 0xC8;
                        morph_anim_eval_part_and_bones(arg0, p);
                    } else {
                        Sub7B *s;
                        p = &arg0->f_0x234[0];
                        p->f_0x120->f_0xC -= 0x50;
                        morph_anim_eval_part_and_bones(arg0, p);
                        p = &arg0->f_0x234[15];
                        s = p->f_0x120;
                        s->f_0xC -= 0x50;
                        morph_anim_eval_part_and_bones(arg0, p);
                    }
                }
                if (--arg0->f_0x206 == -1) {
                    arg0->f_0x206 = 5;
                }
            }
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x28) {
            if (g_game_state.f_0x21962 & 0xC) {
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f_0x234[9], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->f_0x234[0], 1);
            }
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x32 && (g_game_state.f_0x21962 & 0xC)) {
            t64rq_bind_secondary_tex_variant(arg0, &arg0->f_0x234[8], 1);
            t64rq_bind_secondary_tex_variant(arg0, &arg0->f_0x234[12], 1);
        }
        if (arg0->u1E8.b.f_0x1E9 >= 0x33 && arg0->f_0x207 == 0 && (g_game_state.f_0x21962 & 8)) {
            p = &arg0->f_0x234[0];
            p->f_0x120->f_0xC += 0xC8;
            if (p->f_0x120->f_0xC > 0x1000) {
                p->f_0x120->f_0xC = 0x1000;
                arg0->f_0x207 = 1;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f_0x234[15];
            p->f_0x120->f_0xC += 0xC8;
            if (p->f_0x120->f_0xC > 0x1000) {
                p->f_0x120->f_0xC = 0x1000;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->u1E8.b.f_0x1E9 >= 0x24 && arg0->u1E8.b.f_0x1E9 <= 0x36 && !(arg0->u1E8.b.f_0x1E9 & 3)) {
            esp_spawn_basic(0x21770, arg0->f_0x66, arg0->f_0x234[0].f_0x38, NULL);
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x46) {
            g_game_state.f_0x19D44->f_0x6 = 5;
        }
        arg0->f_0x6 += skelanim_step_euler_keyframe(arg0, s3, s4, 0x100);
        break;
    case 2:
        arg0->f_0x1F4 = 0x96;
        arg0->f_0x6 = 3;
    case 3:
    case 4:
        break;
    }
}

void npcai_update_follow_goal(Obj7ba00 *arg0) {
    extern GlobalC76B0_u2 g_game_state;

    Vec32 sp10;
    SVec4 sp20;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        idx = 1;
    }
    if (!(g_game_state.f19A5C & 0x10000000) || arg0 != g_game_state.f19D3C) {
        sp10.x = arg0->f274;
        sp10.z = arg0->f276;
        sp10.y = 0;
        blk_path_update_enemy_route(arg0, &sp10, 0, 0);
        return;
    }
    switch (arg0->f2B8 & 3) {
    case 0:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].a0, k_npcai_follow_goal_offsets[idx].a1, k_npcai_follow_goal_offsets[idx].a2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    case 1:
        sp10.x = arg0->f2B4;
        sp10.y = 0;
        sp10.z = arg0->f2B6;
        break;
    case 2:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].b0, k_npcai_follow_goal_offsets[idx].b1, k_npcai_follow_goal_offsets[idx].b2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    }
    if (blk_path_find_zone_at_pos((s16)sp10.x, (s16)sp10.z) == 0xFF) {
        arg0->f2B4 = g_game_state.f19AA8;
        arg0->f2B6 = g_game_state.f19AB0;
        sp10.x = g_game_state.f19AA8;
        sp10.z = g_game_state.f19AB0;
    }
    blk_path_update_enemy_route(arg0, &sp10, 0, 0);
    dx = arg0->x - arg0->f2B4;
    dz = arg0->z - arg0->f2B6;
    arg0->f254 = &g_player_actor;
    arg0->f2BA = gte_sqrt_u32(dx * dx + dz * dz);
}

void npcai_dispatch_partner_ai(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    if ((*(u16 *)((s8 *)(arg0) + (0xE))) & 0x8000) {
        temp_v1 = ((*(u8 *)((s8 *)(arg0) + (0x2BF))) + 1) & 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = temp_v1;
        if (temp_v1 >= 0x3DU) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = (u8) (temp_v1 | 0x80);
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    }
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2C6)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2C6))) = (u8) (temp_v0 - 1);
    }
    temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (8)));
    if ((temp_v1_2 == 0x45) || (temp_v1_2 == 0x4F)) {
        sherryai_eval_tactics_and_run(arg0, arg1, arg2);
        return;
    }
    adaai_eval_tactics_and_run(arg0, arg1, arg2);
}

void npcai_unused_stub_d(void) {

}

void adaai_eval_tactics_and_run(Arg7bc9c *arg0, s32 arg1, s32 arg2) {
    u8 prev;
    partner_ai_scan_nearest_enemies(arg0);
    if (g_partner_ai_tactic_eval_timer == 0) {
        prev = arg0->f1AA.b.lo & 0xF;
        arg0->f1AA.h &= 0xFF00;
        arg0->f1AA.h |= partner_ai_classify_threat_state(arg0, 0xBB8);
        arg0->f2B8 &= 0x7FFF;
        if (prev != (arg0->f1AA.h & 0xF)) {
            arg0->f2B8 &= 0x7FFC;
            arg0->f2B8 = (arg0->f2B8 | k_adaai_tactic_flags_table[arg0->f1AA.h & 0xF]) | 0x8000;
        }
        g_partner_ai_tactic_eval_timer = 0xF;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    k_adaai_tactic_dispatch_table[arg0->f1AA.h & 0xF](arg0, arg1, arg2);
}

void adaai_tactic_no_enemy(Obj_8007bd9c *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Obj_8007bd9c *, s32, s32);

    k_adaai_act_no_enemy_table[arg0->unk5](arg0);
    k_partner_ai_anim_state_table[arg0->unk5](arg0, arg1, arg2);
}

void adaai_tactic_one_near_front(Unk_func_8007be18 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk_func_8007be18 *, s32, s32);

    k_adaai_act_one_near_front_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_tactic_one_far_pl_front(Unk7be94 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk7be94 *, s32, s32);

    k_adaai_act_one_far_pl_front_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_tactic_one_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern Fn3 k_partner_ai_anim_state_table[];

    k_adaai_act_one_near_back_table[*(u8 *)((u8 *)arg0 + 5)](arg0);
    k_partner_ai_anim_state_table[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}

void adaai_tactic_one_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_adaai_act_one_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void adaai_tactic_multi_near_front(Unk_func_8007c008 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk_func_8007c008 *, s32, s32);

    k_adaai_act_multi_near_front_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_tactic_multi_far_pl_front(Unk7c084 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk7c084 *, s32, s32);

    k_adaai_act_multi_far_pl_front_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_tactic_multi_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern Fn3 k_partner_ai_anim_state_table[];

    k_adaai_act_multi_near_back_table[*(u8 *)((u8 *)arg0 + 5)](arg0);
    k_partner_ai_anim_state_table[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}

void adaai_tactic_multi_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_adaai_act_multi_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void adaai_tactic_multi_near_both(Unk_func_8007c1f8 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk_func_8007c1f8 *, s32, s32);

    k_adaai_act_multi_near_both_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_tactic_multi_far_pl_both(Unk7c274 *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(Unk7c274 *, s32, s32);

    k_adaai_act_multi_far_pl_both_table[arg0->f5](arg0);
    k_partner_ai_anim_state_table[arg0->f5](arg0, arg1, arg2);
}

void adaai_try_aim_ground_target(void *arg0, s32 arg1) {
    extern s32 partner_ai_pick_best_front_enemy();
    extern s32 partner_ai_pick_alternate_enemy();
    extern s32 g_partner_ai_nearest_enemies;

    s32 var_a1;
    u16 temp_v1;

    var_a1 = g_partner_ai_nearest_enemies;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((arg1 & 0xF) == 0xA) {
            var_a1 = partner_ai_pick_best_front_enemy(arg0);
            if (var_a1 == 0) {
                return;
            }
            if (((*(s16 *)((s8 *)(var_a1) + (0x1F2))) < 0) || ((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000)) {
                var_a1 = partner_ai_pick_alternate_enemy(arg0, (void *) var_a1);
            }
        }
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (!(temp_v1 & 0x2000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000;
            } else if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000;
            }
        }
    }
}

void adaai_try_aim_primary_or_second(void *arg0) {
    extern s32 g_partner_ai_nearest_enemies;
    extern s32 g_partner_ai_second_enemy_ptr;

    s32 var_a1;
    u16 temp_v1;
    u16 t;

    var_a1 = g_partner_ai_nearest_enemies;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (temp_v1 & 0x2000) {
                if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                    (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                    (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000);
                }
                goto check_second_enemy;
            }
            goto engage_enemy;
        }
check_second_enemy:
        var_a1 = g_partner_ai_second_enemy_ptr;
        t = g_partner_ai_second_enemy_dist;
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0) && !((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000) && (t < 0xBB8U)) {
engage_enemy:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
            (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000);
        }
    }
}

void adaai_try_aim_elevated_target(S_obj *arg0, s32 arg1) {
    extern S_obj *partner_ai_pick_best_front_enemy(S_obj *);
    extern S_obj *partner_ai_pick_alternate_enemy(S_obj *, S_obj *);
    extern S_obj *g_partner_ai_nearest_enemies;

    S_obj *target = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if ((arg1 & 0xF) == 10) {
        target = partner_ai_pick_best_front_enemy(arg0);
        if (target != NULL && target->f1F2 < 0) {
            target = partner_ai_pick_alternate_enemy(arg0, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->f2E - arg0->f2E;
        if (target->f1F2 >= 0 && dist < 1500) {
            if (dy > -5000) {
                if (dy < 2000) {
                    arg0->f4 = 0x01050000;
                    arg0->f250 = target;
                    arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
                    if (dy < -2000 && dy > -5000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                    }
                    if (dy > -500 && dy < 2000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                    }
                }
            }
        }
    }
}

void adaai_try_aim_elevated_pair(Obj7c5b4 *arg0) {
    extern Obj7c5b4 *g_partner_ai_nearest_enemies;
    extern Obj7c5b4 *g_partner_ai_second_enemy_ptr;

    Obj7c5b4 *p;
    s16 dy;
    u16 dist;

    p = g_partner_ai_nearest_enemies;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            dy = p->f2E - arg0->f2E;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
            return;
        }
    }
    p = g_partner_ai_second_enemy_ptr;
    dist = g_partner_ai_second_enemy_dist;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2000 && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
        }
    }
}

void adaai_target_noop_a(void) {

}

void adaai_target_noop_b(void) {

}

void adaai_decide_idle_cautious(Obj7c724 *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_is_target_in_front(void *, void *);
    extern GlobalC76B0_u2_2 g_game_state;
    extern Target7c724 *g_partner_ai_nearest_enemies;

    s32 res;
    s32 ok;

    if (((Obj7c724_06 *)arg0)->f06 == 0) {
        s32 ratio;
        arg0->f1ED = 0;
        ratio = (arg0->f1F2 << 12) / arg0->f1FE;
        if (g_game_state.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (ratio < 2000) {
            arg0->f1ED = 1;
        }
        if (ratio < 800) {
            arg0->f1ED = 2;
        }
    }
    if (g_partner_ai_nearest_enemies != NULL && (g_game_state.f19A7A & 1)) {
        k_adaai_idle_cautious_aim_table[k_adaai_enemy_class_table[g_partner_ai_nearest_enemies->f08 - 16]](arg0, arg0->f1AA);
    }
    res = actor_calc_turn_step_xz(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    if (arg0->f2B8 & 0x8000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if ((arg0->f1AA & 0xF) == 10 && arg0->f2BA > 500) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 3000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 6000) {
        u32 cmd = 0x01020000;
        if (res != 0) cmd = 0x010D0000;
        arg0->f04 = cmd;
        return;
    }
    ok = 0;
    if (arg0->f28C < 4000 && g_game_state.f19A85 == 2 && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
        ok = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x200) == 0;
    }
    if (ok) {
        arg0->f04 = 0x01030000;
        return;
    }
    {
        s32 ok2 = 0;
        if (arg0->f28C < 1000 && g_game_state.f19A85 == 1 && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
            ok2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x200) == 0;
        }
        if (ok2) {
            arg0->f04 = 0x01030000;
        }
    }
}

void adaai_decide_idle_alert(S_arg0_u2 *arg0) {
    extern s32 actor_calc_turn_step_xz(S_arg0_u2 *, s32, s32, s32);
    extern S_800c76b0_u2 g_game_state;
    extern S_b54c *g_partner_ai_nearest_enemies;

    S_b54c *p = g_partner_ai_nearest_enemies;
    s32 res;
    u16 d;

    if (((u8 *)arg0)[6] == 0) {
        s32 val;
        arg0->f1ED = 0;
        val = (arg0->f1F2 << 12) / arg0->f1FE;
        if (g_game_state.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (val < 2000) {
            arg0->f1ED = 1;
        }
        if (val < 800) {
            arg0->f1ED = 2;
        }
    }
    if (p != NULL) {
        k_adaai_idle_alert_aim_table[k_adaai_enemy_class_table[p->f8 - 16]](arg0, arg0->f1AA);
    }
    res = actor_calc_turn_step_xz(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    d = arg0->f2BA;
    if (d > 3000) {
        u32 val = 0x01010000;
        if (res != 0) {
            val = 0x010C0000;
        }
        arg0->f4 = val;
    } else if (d > 6000) {
        if (res != 0) {
            arg0->f4 = 0x010D0000;
        } else {
            arg0->f4 = 0x01020000;
        }
    }
}

void adaai_anim_idle_stance(Arg7caec *arg0) {
    extern void skelanim_step_euler_keyframe(Arg7caec *, s32, s32, s32);

    S7caec sp10 = k_partner_idle_anim_ids;
    u32 v;

    switch (arg0->f06) {
    case 0:
        v = sp10.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f21c, arg0->f220, 0x200);
        break;
    }
}

void adaai_try_aim_close_target(Obj_7cb74 *arg0) {
    extern Obj_7cb74 *g_partner_ai_nearest_enemies;

    Obj_7cb74 *p = g_partner_ai_nearest_enemies;
    u16 dist = g_partner_ai_nearest_dists;
    if (arg0->f2C6 != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2500) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
        return;
    }
    if (p->f1F2 >= 0 && (p->f1AA & 1) && (p->f0 & 0x04000000)) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
    }
}

void adaai_try_aim_close_elevated(Obj7cc24 *arg0) {
    extern Obj7cc24 *g_partner_ai_nearest_enemies;

    Obj7cc24 *p = g_partner_ai_nearest_enemies;
    u16 dist = g_partner_ai_nearest_dists;
    s16 dy;

    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2500 && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
        }
    }
}

void adaai_unused_stub_e(void) {

}

void adaai_decide_walk_evade(Arg_7ccec *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_turn_toward_yaw(void *, s32, s32);
    extern u8 actor_is_target_in_front(void *, void *);
    extern u32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(void *);
    extern S_800c76b0_u24 g_game_state;
    extern Sub_b54c *g_partner_ai_nearest_enemies;

    Sub_b54c *p = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if (arg0->f1AC & 1) {
        if (!(arg0->f2B8 & 0x1000)) {
            if (++arg0->f2C0 > 60) {
                s32 r1;
                s32 r2;
                s32 off;
                arg0->f2B8 |= 0x1000;
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                off = ((((s32)(r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
                arg0->f2C0 = 30;
                arg0->f2BC = arg0->f66 - off;
                return;
            }
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        actor_turn_toward_yaw(arg0, arg0->f2BC, 40);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (p != NULL) {
        if (arg0->f1ED != 0) {
            k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->f8 - 16]](arg0, arg0->f1AA);
        }
        if (dist < 2000 && dist < arg0->f28C) {
            k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->f8 - 16]](arg0, arg0->f1AA);
        }
    }
    if (arg0->f2BA < 300) {
        arg0->f4 = 0x010B0000;
        return;
    }
    if (arg0->f2BA > 5000) {
        arg0->f4 = 0x01020000;
        return;
    }
    if (arg0->f2BA < 2000 && g_game_state.f19A85 == 2 && !actor_is_target_in_front(arg0, &g_player_actor)) {
        arg0->f4 = 0x01030000;
        return;
    }
    if (dist < 1500 && actor_calc_turn_step_xz(arg0, p->f28, p->f30, 1200) == 0 && !(arg0->f1AC & 1)) {
        actor_turn_toward_xz(arg0, p->f28, p->f30, -40);
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 40);
    }
    col_em_check_climb_drop(arg0);
}

void adaai_decide_walk_follow(M2cAutoStruct_func_8007cf98_arg0 *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_is_target_in_front();
    extern s32 actor_rand_u8();
    extern s32 col_em_check_climb_drop();
    extern G800c76b0 g_game_state;

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;

    if (arg0->f_0x1AC & 1) {
        if (!(arg0->f_0x2B8 & 0x1000)) {
            temp_v0 = arg0->f_0x2C0 + 1;
            arg0->f_0x2C0 = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 | 0x1000);
                temp_s0 = actor_rand_u8();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
                arg0->f_0x2C0 = 0x1EU;
                arg0->f_0x2BC = (s16) (arg0->f_0x66 - temp_s0_2);
                return;
            }
        }
        if (!(arg0->f_0x1AC & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(arg0->f_0x2B8 & 0x1000)) {
        arg0->f_0x2C0 = 0U;
check_evade_mode:
        if (arg0->f_0x2B8 & 0x1000) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) arg0->f_0x2C0 != 0) {
        actor_turn_toward_yaw(arg0, arg0->f_0x2BC, 0x28);
        temp_v0_2 = arg0->f_0x2C0 - 1;
        arg0->f_0x2C0 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 & 0xEFFF);
        }
    } else {
follow_player:
        temp_v1 = arg0->f_0x2BA;
        if (temp_v1 < 0x12CU) {
            arg0->f_0x4 = 0x010B0000;
            return;
        }
        if (temp_v1 >= 0x1389U) {
            arg0->f_0x4 = 0x01020000;
            return;
        }
        if (temp_v1 < 0x7D0U) {
            if ((g_game_state.f19a85 == 2) && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
                arg0->f_0x4 = 0x01030000;
                return;
            }
        }
        actor_turn_toward_xz(arg0, arg0->f_0x260, arg0->f_0x262, 0x28);
        col_em_check_climb_drop(arg0);
    }
}

void adaai_anim_walk_step(Arg7d154 *arg0) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S16x3 k_partner_walk_anim_ids;

    S16x3 tbl;
    s32 flags;

    tbl = k_partner_walk_anim_ids;
    switch (((Arg7d154_06 *)arg0)->f06) {
    case 0:
        arg0->f1E8 = (tbl.a[arg0->f1ED] << 24) + 0x700;
        ((Arg7d154_06 *)arg0)->f06 = 1;
        arg0->f1F4 = 60;
        arg0->f1F6 = 60;
    case 1:
        actor_extract_anim_root_delta(arg0, arg0->f21C, arg0->f220, 0);
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        if (arg0->f2BA < 1500 && (arg0->f1AC & 1)) {
            if (--arg0->f1F4 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F4 = 60;
        }
        if (arg0->f28C < 1500) {
            if (--arg0->f1F6 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F6 = 60;
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_run_evade(WorkObj *arg0) {
    extern void actor_turn_toward_xz(WorkObj *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(WorkObj *, s32, s32, s32);
    extern void actor_turn_toward_yaw(WorkObj *, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(WorkObj *);
    extern TargetObj *g_partner_ai_nearest_enemies;

    TargetObj *tgt = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0++;
        if (arg0->f2C0 >= 61) {
            s32 r1, r2, d;
            arg0->f2B8 |= 0x1000;
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            d = ((((r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 15;
            arg0->f2BC = arg0->f66 - d;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        actor_turn_toward_yaw(arg0, arg0->f2BC, 80);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (arg0->f2BA < 3000) {
        arg0->f4 = 0x01010000;
        return;
    }
    if (dist < 2000 && actor_calc_turn_step_xz(arg0, tgt->f28, tgt->f30, 0x400) == 0 && !(arg0->f1AC & 1)) {
        actor_turn_toward_xz(arg0, tgt->f28, tgt->f30, -56);
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 56);
    }
    col_em_check_climb_drop(arg0);
}

void adaai_decide_run_follow(M2cAutoStruct_func_8007d4b0_arg0 *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_rand_u8();
    extern s32 col_em_check_climb_drop();

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if (arg0->f_0x1AC & 1) {
        if (!(arg0->f_0x2B8 & 0x1000)) {
            temp_v0 = arg0->f_0x2C0 + 1;
            arg0->f_0x2C0 = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 | 0x1000);
                temp_s0 = actor_rand_u8();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
                arg0->f_0x2C0 = 0xFU;
                arg0->f_0x2BC = (s16) (arg0->f_0x66 - temp_s0_2);
                return;
            }
        }
        if (!(arg0->f_0x1AC & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(arg0->f_0x2B8 & 0x1000)) {
        arg0->f_0x2C0 = 0U;
check_evade_mode:
        if (arg0->f_0x2B8 & 0x1000) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) arg0->f_0x2C0 != 0) {
        actor_turn_toward_yaw(arg0, arg0->f_0x2BC, 0x50);
        temp_v0_2 = arg0->f_0x2C0 - 1;
        arg0->f_0x2C0 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 & 0xEFFF);
        }
    } else {
follow_player:
        if ((u16) arg0->f_0x2BA < 0xBB8U) {
            arg0->f_0x4 = 0x01010000;
            return;
        }
        actor_turn_toward_xz(arg0, arg0->f_0x260, arg0->f_0x262, 0x38);
        col_em_check_climb_drop(arg0);
    }
}

void adaai_anim_run_step(S_arg0_u29 *arg0) {
    extern void actor_apply_local_vel_xz(S_arg0_u29 *, s32);
    extern void actor_extract_anim_root_delta(S_arg0_u29 *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, S_arg0_u29 *);
    extern void skelanim_step_euler_keyframe(S_arg0_u29 *, s32, s32, s32);

    S_b9c20 tab = k_partner_run_anim_ids;
    u32 flags;

    switch (arg0->f6) {
    case 0: {
        u8 b = tab.a[arg0->f1ED];
        arg0->f6 = 1;
        arg0->u1E8.f1E8 = (b << 24) + 0x700;
    }
    case 1:
        actor_extract_anim_root_delta(arg0, arg0->f21C, arg0->f220, 0);
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
    if (arg0->u1E8.bytes.f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_sidestep_turn(s32 arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern G800c76b0_u30 g_game_state;

    s32 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        temp_v0_2 = actor_calc_turn_step_xz((s32) &g_player_actor, (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 1);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (temp_v0_2 * 0x60);
        if ((temp_v0_2 * 0x600000) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x60U;
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    }
    if ((actor_calc_turn_step_yaw(arg0, (s32) g_game_state.f19ae6, 0x200) == 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 6)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 0x79) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
}

void adaai_anim_sidestep_step(Arg7d814 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = k_partner_sidestep_anim_ids;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
        arg0->f06 = 1;
        arg0->f206 = 0;
        v = actor_calc_turn_step_xz(&g_player_actor, arg0->f28, arg0->f30, 1);
        arg0->f1F6 = (s16)(v << 7);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = 0x80;
        }
        arg0->f1F4 = 0x3C;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        arg0->f206++;
        break;
    }
    if (((Arg7d814_1EA *)arg0)->f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_face_player(void *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern S_800c76b0_u32 g_game_state;

    if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x50);
    }
}

void adaai_anim_turn_in_place(S7d9e0Obj *arg0) {
    extern void sndmgr_play_footstep_sfx(s32, s32, S7d9e0Obj *);
    extern void skelanim_step_euler_keyframe(S7d9e0Obj *, s32, s32, s32);
    extern S7d9e0Tbl k_partner_walk_anim_ids;

    S7d9e0Tbl tbl = k_partner_walk_anim_ids;
    s32 flags;
    s32 v;

    switch (arg0->f06) {
    case 0:
        v = tbl.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e0 = 0;
        arg0->f1e4 = 0;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f21c, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
}

void adaai_dispatch_aim_substate(void *arg0) {
    k_adaai_aim_substate_table[*(u8 *)((s8 *)(arg0) + 6)](arg0);
}

void adaai_run_gun_combat(void *arg0) {
    partner_gun_dispatch_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
    if (((*(u8 *)((s8 *)(arg0) + (6))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0)) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}
