/* Merged Pure-C TU: ovl28/ovl28_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pos2;
typedef struct {
    u8 pad00[8];
    u8 f08[0x50];
    u8 f58[2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x61];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 f2B7;
    u16 f2B8;
    u8 f2BA;
    u8 pad2BB[0xD];
    u8 f2C8;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x7B96];
    s16 f215FA;
} GState;
typedef struct {
    u8 b[15];
} Arr15;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;
typedef struct Part28 {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x14];
    s32 f4C;
    u8 pad50[8];
    SVECTOR f58;
    u8 pad60[4];
    void *f64;
    u8 pad68[0x40];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    s16 fC4;
    s16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[2];
    struct Part28 *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part28;
typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;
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
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x13];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part28 *f234;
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
    u8 pad270[0xA];
    s16 f27A;
    u8 pad27C[8];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    u8 pad2B7;
    s16 f2B8;
    s8 f2BA;
    u8 pad2BB;
    s8 f2BC;
    s8 f2BD;
    u8 pad2BE[5];
    s8 f2C3;
    u8 pad2C4[4];
    s8 f2C8;
} Work28;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x15A4];
    u32 f19A3C;
    u8 pad19A40[0x300];
    Work28 *f19D40;
} GameState;
typedef struct { u8 pad[5]; u8 f5; } Obj;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    s16 f0E;
    s16 f10;
} PartSub;
typedef struct {
    u8 pad00[0x120];
    PartSub *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part_u8;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x1E1];
    u32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part_u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x1D];
    s16 f27A;
} EnemyWork_u8;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x284];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 f19CEF;
} S_c76b0_u9;
typedef struct {
    u8 pad[0x18290];
    s32 f18290;
} S_800c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u12;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
} AtkEntry;
typedef struct {
    AtkEntry e[4];
} AtkTable;
typedef struct {
    u8 pad00[0x908];
    MATRIX f908;
} PartBuf;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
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
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    PartBuf *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7[1];
    u16 f2B8;
} Work_u12;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x178];
        s16 f1C60;
        s16 f1C62;
        s16 f1C64;
        u8 pad1C66[2];
        s8 f1C68;
        s8 f1C69;
        s8 f1C6A;
        u8 pad1C6B[0x39];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        Work_u12 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u12;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u14;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_u14;
typedef struct Work_u14 {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x28];
    s32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part_u14 *f234;
    u8 pad238[0x7E];
    s8 f2B6;
    u8 pad2B7[0x1];
    u16 f2B8;
} Work_u14;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1AC];
    s16 f19C60;
    s16 f19C62;
    s16 f19C64;
    u8 pad19C66[0x2];
    s8 f19C68;
    s8 f19C69;
    s8 f19C6A;
    u8 pad19C6B[0x39];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u14 *f19CD0;
    u8 pad19CD4[0x8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
} GState_u14;
typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} Part28_u16;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xF];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part28_u16 *f234;
    u8 pad238[0x28];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work28_u16;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x30];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[8];
    Part28_u16 *f19CB4;
    u8 pad19CB8[0x18];
    Work28_u16 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState_u16;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x284];
    u32 f28C;
} Obj_ovl28_80163f50;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xC2];
    u16 f2B8;
} Work_u18;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState_u18;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xCA];
    s8 f2B6;
    u8 pad2B7[1];
    u16 f2B8;
} Work_u20;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0_u20;
typedef struct {
    s16 x;
    s16 z;
} Point2S;
typedef struct {
    s16 a, b, c, d;
} Box4S;
typedef struct {
    u8 pad0[0x215FA];
    s16 f215FA;
} GlobalC76B0_u24;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u26;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} SubMat;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x20];
    u8 pad58[0x50];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    s16 fC4;
    s16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    SubMat *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part_u26;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part_u26 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[8];
    s16 f27A;
    u8 pad27C[0x3C];
    u16 f2B8;
    s8 f2BA;
    u8 pad2BB[5];
    s8 f2C0;
    s8 f2C1;
    s8 f2C2;
} Work_u26;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u28;
typedef struct {
    u32 f00;
    u8 pad04[4];
    MATRIX f08;
    u8 pad28[0x10];
    MATRIX f38;
    SVECTOR_u28 f58;
    u8 pad60[0xB1];
    s8 f111;
    u8 pad112[0xA];
    s16 f11C;
    u8 pad11E[2];
    SubMat *f120;
    u8 pad124[4];
    s16 f128;
    u8 pad12A[0x4E];
} Part_u28;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[1];
    u8 f08;
    u8 pad09[0x1D7];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part_u28 *f234;
    u8 pad238[0x38];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
    u8 pad2B6[4];
    s8 f2BA;
} Work_u28;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1D40];
        Work_u28 *f1D40;
    } s18000;
} GameState_u28;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    s16 pad0E;
    s16 f10;
} Sub120_u1;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xD9];
    s8 f111;
    s8 f112;
    u8 pad113[0x9];
    s16 f11C;
    s16 f11E;
    Sub120_u1 *f120;
    s16 f124;
} Part_u1;
typedef struct {
    u8 pad00[0x2B5];
    u8 f2B5;
} Work_u1;
typedef struct {
    u8 pad0[0x120];
    s16 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState_u1;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work28_u1;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} USVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u17;
typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GlobalC76B0_u1;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u18;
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
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u18;
typedef struct {
    u8 pad_00[0xC];
    s16 weight_a;
    u16 pad_0E;
    union {
        u16 u;
        s16 s;
    } weight_b;
} BirkinG1MorphWeights;

typedef struct {
    u8 pad_00[0x4C];
    s16 pos_x_hi;
    s16 pos_x_lo;
    union {
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_58[0xC8];
    BirkinG1MorphWeights *morph;
    u8 pad_124[0x54];
} BirkinG1BodyPart;

typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u16 id_pair;
            u8 step;
            u8 sub_step;
        } h;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad_08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_z;
    u8 pad_34[0x178];
    s32 col_flags;
    u8 pad_1B0[0x38];
    s32 anim_word;
    u8 pad_1EC[6];
    s16 hp;
    s16 pad_1F4;
    union {
        u16 u;
        s16 s;
    } target_yaw;
    u8 pad_1F8[0x3C];
    BirkinG1BodyPart *parts;
    u8 pad_238[0x28];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad_264[0xA];
    u8 hit_zone;
    u8 pad_26F[0x29];
    s32 saved_state_word;
    u8 pad_29C[0x18];
    s8 flinch_decay_timer;
    u8 flinch_accum;
    u8 pad_2B6;
    s8 retreat_pt_idx;
    u16 ai_flags;
    u8 pad_2BA[2];
    s8 hit_reaction_flag;
    s8 hit_reaction_timer;
    u8 pad_2BE[5];
    union {
        u8 u;
        s8 s;
    } spray_state;
    s8 spray_step;
    u8 pad_2C5;
    u16 spray_angle;
    u8 fire_fx_cooldown;
} BirkinG1Actor;

typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x13];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x42];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x48];
    u16 f2B8;
    u8 pad2BA[2];
    s8 f2BC;
    s8 f2BD;
    u8 pad2BE[5];
    s8 f2C3;
} Work_u18_u1;
typedef struct { u8 pad[0x19A5C]; s32 f19A5C; } S_c76b0_u1;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u24_u1;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part_u26_u1;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[0x48];
    Part_u26_u1 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork_u1;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x212];
    s16 f19C72;
} GState_u1;
typedef struct {
    u8 raw[7];
} Chunk7;
typedef struct {
    u8 raw[15];
} Chunk15;
typedef union {
    s16 s;
    struct {
        s8 hi;
        s8 lo;
    } b;
} S16Split;
typedef struct { u8 b[5]; } S5;
typedef struct { u8 b[3]; } S3;
typedef struct { u8 b[6]; } S6;

extern s32 g_player_actor;
extern void (*k_birkin_g1_main_state_tbl[])(EnemyWork *, s32, s32);
extern s8 g_birkin_g1_eye_uv_x;
extern s8 g_birkin_g1_eye_uv_y;
extern s8 g_birkin_g1_eye_uv_target_x;
extern s8 g_birkin_g1_eye_uv_target_y;
extern s32 k_birkin_g1_move_mode_tbl;
extern s32 k_birkin_g1_move_think_tbl;
extern s32 k_birkin_g1_move_exec_tbl;
extern s32 g_sca_query_hit_flags;
extern AtkTable k_birkin_g1_pipe_swing_tbl;
extern Box4S k_birkin_g1_retreat_zones_room_a[];
extern Box4S k_birkin_g1_retreat_zones_room_b[];
extern u16 k_birkin_g1_retreat_yaw_room_b[];
extern s8 k_birkin_g1_body_pulse_curve[];
extern s32 k_birkin_g1_face_anim_roar;
extern s32 k_birkin_g1_face_anim_mutate;
extern void (*k_birkin_g1_embryo_organ_tbl[])(void *);
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g1_flinch_weight_tbl[];
extern s32 k_birkin_g1_event_grab_tbl;
extern s32 k_birkin_g1_pl_death_tbl;
extern s32 g_em_eyeball_tex_slot;
extern Chunk7 k_birkin_g1_eye_uv_poly_ids;
extern S5 k_birkin_g1_face_poly_grp_a;
extern S3 k_birkin_g1_face_poly_grp_b;
extern S6 k_birkin_g1_face_poly_grp_c;
extern void (*k_birkin_g1_eyelid_morph_tbl[])(void *);

extern void actor_trigger_anim_sfx(EnemyWork *);
extern void ik_calc_head_yaw_offset(EnemyWork *, s32, s16 *);
extern void col_resolve_actor_all(EnemyWork *);
extern void col_check_actor_bg(EnemyWork *, s32);
extern void blk_path_update_enemy_route(EnemyWork *, VECTOR *, s32, s32);
extern void shadow_alloc_slot(Sub208 **, s32, s32, s32, void *);
extern s32 geom2d_point_in_quad();
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pl_apply_damage(s32, s32);
extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 actor_point_in_xz_rect();
extern void actor_turn_toward_yaw();
extern s32 actor_calc_turn_step_yaw();
extern u32 gte_sqrt_u32();
extern void gte_mtx_mul_inplace(MATRIX *, MATRIX *);
extern void gte_mul_matrix_asm(MATRIX *, MATRIX *);
extern void actor_set_defeated_flag(Work_u18_u1 *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
extern s32 gte_comp_matrix_asm();
void birkin_g1_update_embryo_organ(void *arg0, void *arg1);
void birkin_g1_damage_flinch(void *arg0, s32 arg1, s32 arg2);
void birkin_g1_spawn_fire_fx(void *arg0);
void birkin_g1_spawn_acid_fx(void *arg0);
void birkin_g1_spawn_grenade_fx(void *arg0);
void birkin_g1_spawn_rocket_fx(void *arg0);
void birkin_g1_spawn_spark_fx(Work28_u1 *arg0);
void birkin_g1_update_blood_spray(BirkinG1Actor *arg0);
void birkin_g1_die_counter_retreat(Work_u18_u1 *arg0, s32 arg1, s32 arg2);
void birkin_g1_player_grab_update(void *arg0);
void birkin_g1_player_death_update(void *arg0);
void birkin_g1_update_eyeball_uv(s32 arg0, s32 arg1);
void birkin_g1_step_face_anim(void *arg0, s32 arg1, s32 arg2);
void birkin_g1_update_eyelid_morph(void *arg0, void *arg1);
s32 birkin_g1_pulse_organ_morph(void *arg0, void *arg1);
void birkin_g1_get_pipe_matrix(void *arg0, s32 arg1);

void birkin_g1_update(EnemyWork *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern GState g_game_state;
    extern VECTOR g_player_pos;
    extern Pos2 k_birkin_g1_retreat_pts_room_a[];
    extern Pos2 k_birkin_g1_retreat_pts_room_b[];

    s32 pad[2];
    VECTOR sp18;
    s16 sp28;
    Part *p;

    sp18 = g_player_pos;
    if (arg0->f2B8 & 8) {
        if (g_game_state.f215FA != 3) {
            sp18.vx = k_birkin_g1_retreat_pts_room_a[arg0->f2B7 & 0xF].x;
            sp18.vz = k_birkin_g1_retreat_pts_room_a[arg0->f2B7 & 0xF].z;
        } else {
            sp18.vx = k_birkin_g1_retreat_pts_room_b[arg0->f2B7 & 0xF].x;
            sp18.vz = k_birkin_g1_retreat_pts_room_b[arg0->f2B7 & 0xF].z;
        }
    }
    blk_path_update_enemy_route(arg0, &sp18, 0, 0);
    if (!(g_game_state.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2B8 & 2) {
            arg0->f2B4--;
            if (arg0->f2B4 == 0xFF) {
                if (arg0->f2B5 != 0) {
                    arg0->f2B5--;
                }
                arg0->f2B4 = 15;
                if (arg0->f2B5 == 0) {
                    arg0->f2B8 &= ~2;
                }
            }
        }
        if (arg0->f2B8 & 4) {
            arg0->f2B8 |= 1;
        }
        if (arg0->f2B6 != 0) {
            arg0->f2B6--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        arg0->f2BA = (arg0->f2BA + 1) & 0x3F;
        k_birkin_g1_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        birkin_g1_update_blood_spray((BirkinG1Actor *)arg0);
        arg0->f250 = &g_player_actor;
        ik_calc_head_yaw_offset(arg0, arg0->f66, &sp28);
        sp28 &= 0xFFF;
        if (sp28 > 0x800) {
            sp28 -= 0xFFF;
        }
        p = &arg0->f234[3];
        p->f5A += sp28;
        gte_rot_matrix_yxz(p->f58, p->f08);
        p->f5A -= sp28;
        birkin_g1_update_eyeball_uv(arg0, &arg0->f234[4]);
        birkin_g1_update_eyelid_morph(arg0, &arg0->f234[4]);
        if (!(arg0->f2B8 & 0x40)) {
            actor_trigger_anim_sfx(arg0);
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void birkin_g1_unused_stub(void) {

}

void birkin_g1_init(Work28 *arg0, s32 arg1, s32 arg2) {
    extern Arr15 k_birkin_g1_eye_poly_ids;
    extern s16 g_birkin_g1_eye_uv_vel_x;
    extern s16 g_birkin_g1_eye_uv_vel_y;
    extern u16 g_birkin_g1_eye_uv_acc_x;
    extern u16 g_birkin_g1_eye_uv_acc_y;

    extern void gte_rot_matrix_yxz(SVECTOR *, void *);
    extern void morph_anim_eval_part_and_bones(Work28 *, Part28 *);
    extern void morph_anim_eval_bones_only(Work28 *, Part28 *);
    extern void skelanim_step_euler_keyframe(Work28 *, s32, s32, s32);
    extern GameState g_game_state;

    s32 pad_sp[2];
    Arr15 arr = k_birkin_g1_eye_poly_ids;
    Part28 *p;
    Part28 *p2;
    s32 i;
    s32 tmp32;

    arg0->f04.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1F2 = 500;
    if (g_game_state.f19A3C & 0x20) {
        arg0->f1F2 = 400;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25D = 3;
    arg0->f25C = 0;

    p = &arg0->f234[3];
    p->f134 = 0x20;
    p->f136 = 0x20;
    p->f138 = 0x264;
    p->f13A = 0x138;
    p->f130 = 0;
    p->f132 = 0;

    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2BA = 0;
    arg0->f2BC = 0;
    arg0->f2BD = 0;
    arg0->f2C3 = 0;
    arg0->f2C8 = 0;

    g_birkin_g1_eye_uv_x = 0;
    g_birkin_g1_eye_uv_y = 0;
    g_birkin_g1_eye_uv_vel_x = 0;
    g_birkin_g1_eye_uv_vel_y = 0;
    g_birkin_g1_eye_uv_acc_x = 0;
    g_birkin_g1_eye_uv_acc_y = 0;
    g_birkin_g1_eye_uv_target_x = 0;
    g_birkin_g1_eye_uv_target_y = 0;

    arg0->f134 = -1500;
    arg0->f2B8 = 0;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f136 = 800;
    arg0->f13A = 1500;
    arg0->f138 = 800;
    arg0->f12C = 800;
    arg0->f12E = 800;
    arg0->f28A = 500;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->f208, 0, 0x02BC0320, 0, &arg0->f234[0].f4C);
    g_game_state.f18298[arg0->f08 - 0x10] = (void *)birkin_g1_player_grab_update;
    g_game_state.f18398[arg0->f08 - 0x10] = (void *)birkin_g1_player_death_update;

    arg0->f00 |= 4;
    arg0->f234[16].f00 |= 0x4000;

    {
        Part28 *base = arg0->f234;
        p = &base[17];
        p2 = &base[6];
        p->f00 = 0;
        p->f64 = base[6].f38;
        p->f20 = 0x86;
        p->f24 = 0x1E;
        p->f12C = p2;
        p->f1C = 0xC;
        p->f58.vx = -200;
        p->f58.vy = 0;
        p->f58.vz = 0;
        gte_rot_matrix_yxz(&p->f58, p->f08);
    }
    arg0->f234[18].f00 = 0;

    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->f04.b.b1 = 1;
        return;
    }
    if ((arg0->f1AA & 0xFFF) == 3) {
        arg0->f04.b.b1 = 0xC;
        arg0->f1AA &= 0xF000;
        return;
    }

    arg0->f04.b.b1 = 0xA;
    arg0->f27A = 0xEB8;
    arg0->f1AA |= 0x4000;

    p = &arg0->f234[1];
    p->f120->f0C = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->f234[2];
    p->f120->f0C = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->f234[4];
    p->f120->f0C = 0x1000;
    p->f120->f10 = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    morph_anim_eval_bones_only(arg0, p);

    p = &arg0->f234[5];
    p->f120->f0C = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = arg0->f234;
    i = 16;
    do {
        p->f00 |= 0x400;
        p->f124 = 0xC28;
        p->f126 = 0xEB8;
        p->f128 = 0xC28;
        p++;
    } while (--i);

    arg0->f234[1].f00 &= ~0x400;
    arg0->f234[2].f00 &= ~0x400;
    arg0->f234[4].f00 &= ~0x400;
    arg0->f234[5].f00 &= ~0x400;
    arg0->f234[6].f00 &= ~0x400;

    p = &arg0->f234[16];
    p->f00 |= 0x4000;
    p2 = &arg0->f234[6];

    tmp32 = p->fA8; p->fA8 = p2->fA8; p2->fA8 = tmp32;
    tmp32 = p->fAC; p->fAC = p2->fAC; p2->fAC = tmp32;
    tmp32 = p->fB0; p->fB0 = p2->fB0; p2->fB0 = tmp32;
    tmp32 = p->fB4; p->fB4 = p2->fB4; p2->fB4 = tmp32;
    tmp32 = p->fC4; p->fC4 = p2->fC4; p2->fC4 = tmp32;
    tmp32 = p->fC6; p->fC6 = p2->fC6; p2->fC6 = tmp32;
    tmp32 = p->fCC; p->fCC = p2->fCC; p2->fCC = tmp32;
    tmp32 = p->fC8; p->fC8 = p2->fC8; p2->fC8 = tmp32;

    if (g_game_state.f19D40->f00 != 0) {
        Part28 *base = g_game_state.f19D40->f234;
        p = &arg0->f234[18];
        p2 = &base[8];
        p->f64 = base[8].f38;
        p->f1C = 0xEB;
        p->f12C = p2;
        p->f20 = -0xB7;
        p->f24 = 0;
        if (g_game_state.f19D40->f08 == 0x44) {
            p->f1C = 0xF6;
            p->f20 = -0xFB;
            p->f24 = 0;
        }
    }

    if ((arg0->f1AA & 0xFFF) == 2) {
        p = &arg0->f234[17];
        p->f00 = 1;
        arg0->f04.b.b1 = 0xB;
        p->f00 |= 0x400;
        p->f124 = 0x1000;
        p->f126 = 0x1000;
        p->f128 = 0;

        p = &arg0->f234[18];
        p->f00 = 0x4401;
        p->f124 = 0x1000;
        p->f126 = 0x1000;
        p->f128 = 0x1000;
        arg0->f207 = 0;
        p->f120->f0C = 0;
        p->f120->f10 = 0x1000;
        arg0->f1E8 = 0x14000000;
        arg0->f1AA |= 0x4000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }

    if ((arg0->f1AA & 0xFFF) == 5) {
        p = &arg0->f234[18];
        p->f64 = arg0->f234[0].f38;
        p->f12C = arg0->f234;
        p->f00 = 1;
        p->f120->f0C = 0x1000;
        p->f120->f10 = 0;
        morph_anim_eval_part_and_bones(arg0, p);
        p->f1C = 0;
        p->f20 = 0;
        p->f24 = 0;
        arg0->f04.b.b1 = 0;
        arg0->f00 |= 0xA;
        arg0->f208->f0E = 0;
        p = arg0->f234;
        i = 16;
        do {
            p->f00 |= 0x4000;
            p++;
        } while (--i);
    }

    if ((arg0->f1AA & 0xFFF) == 4) {
        arg0->f04.b.b1 = 0xD;
        arg0->f1AA &= 0xF000;
    }
}

void birkin_g1_move(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&k_birkin_g1_move_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void birkin_g1_move_normal(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *)) (&k_birkin_g1_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&k_birkin_g1_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

static __inline__ void barrier_cse(Obj *arg0, s32 f1, s32 live) {
    s32 a = 0;
    s32 b = 0;
    if (f1 != 0 && live != 0) a = 1;
    if (a != 0 && live != 0) b = 1;
    if (b != 0 && live != 0) arg0->f5 = 1;
}

void birkin_g1_move_alt(Obj *arg0, s32 arg1, s32 arg2) {
    extern void (*k_birkin_g1_retreat_yaw_room_a[])(Obj *, s32, s32);

    ((void (*)(Obj *))k_birkin_g1_retreat_yaw_room_a[arg0->f5])(arg0);
    barrier_cse(arg0, 0, (s32)arg0);
    k_birkin_g1_retreat_yaw_room_a[arg0->f5](arg0, arg1, arg2);
}

void birkin_g1_move_heart_pulse(s32 arg0) {
    birkin_g1_pulse_organ_morph(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1A70);
}

void birkin_g1_idle_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_c76b0 g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x320);
}

void birkin_g1_idle_exec(EnemyWork_u8 *arg0, s32 arg1, s32 arg2) {
    extern void morph_anim_eval_part_and_bones(EnemyWork_u8 *, Part_u8 *);
    extern void morph_anim_eval_bones_only(EnemyWork_u8 *, Part_u8 *);
    extern void skelanim_step_euler_keyframe(EnemyWork_u8 *, s32, s32, s32);

    Part_u8 *p;
    s32 i;

    switch (arg0->f06) {
        case 0:
            arg0->f1E8 = 0x1F00;
            arg0->f06 = 1;
            arg0->f207 = 1;
            arg0->f206 = 1;
            arg0->f25C &= 0xFD;
        case 1:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            p = arg0->f234;
            i = 16;
            do {
                i--;
                p->f124 += arg0->f207 * 35;
                p->f126 += arg0->f207 * 35;
                p->f128 += arg0->f207 * 35;
                p++;
            } while (i != 0);
            arg0->f27A += arg0->f207 * 16;

            p = &arg0->f234[1];
            p->f120->f0C -= arg0->f207 * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->f234[2];
            p->f120->f0C -= arg0->f207 * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->f234[5];
            p->f120->f0C -= arg0->f207 * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->f234[4];
            p->f120->f0C -= arg0->f207 * 200;
            p->f120->f10 += arg0->f207 * 200;
            if (p->f120->f0C < 0) {
                arg0->f207 *= -1;
            }
            if (p->f120->f0C > 0x1000) {
                arg0->f207 *= -1;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            morph_anim_eval_bones_only(arg0, p);

            p = &arg0->f234[1];
            p->f120->f0C -= arg0->f207 * 200;
            morph_anim_eval_part_and_bones(arg0, p);
            break;
    }
}

void birkin_g1_walk_think(Work *arg0) {
    extern s32 actor_calc_turn_step_xz(Work *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern S_c76b0_u9 g_game_state;

    s32 pad[14];
    u32 dist;
    s16 r1, r2;

    dist = arg0->f28C;
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x5F4);
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x270);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x338);

    if (r2 == 0 && dist < 0x5DCU) {
        arg0->f04 = 0x01050000;
        if (arg0->f2B6 < 10 && (actor_rand_u8() & 1)) {
            arg0->f04 = 0x01030000;
        }
    }

    if (arg0->f2B6 == 0 && g_game_state.f19CEF == 0) {
        if (r2 == 0 && dist < 0xBB8U && dist > 0x708U) {
            arg0->f04 = 0x01020000;
            if ((arg0->f2B8 & 1) && (actor_rand_u8() & 3)) {
                arg0->f04 = 0x01070000;
            }
            if (arg0->f2B8 & 0x20) {
                arg0->f04 = 0x01070000;
            }
        }
        if (r1 == 0 && dist < 0x9C4U && dist > 0x708U && !(actor_rand_u8() & 3)) {
            arg0->f04 = 0x01070000;
        }
        if (r2 == 0 && dist < 0x708U) {
            arg0->f04 = 0x01030000;
        }
    }

    if (g_game_state.f19CEF != 0 && dist < 0xBB8U) {
        arg0->f04 = 0x01040000;
    }
}

void birkin_g1_walk_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8(void);
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        if ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 1) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C001F00;
        }
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        if (actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x338) != 0) {
            actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1EA))) >= 0x10U) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) >>= 1;
        }
        if (geom2d_point_in_quad((unsigned char *)(arg0) + 0x28, g_game_state.f18290) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) += 0x28;
        }
        if ((skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(7, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_pipe_swing_think(void) {

}

void birkin_g1_pipe_swing_exec(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u12 *, SVECTOR_u12 *);

    extern void actor_apply_local_vel_xz(Work_u12 *, s32);
    extern void actor_turn_toward_xz(Work_u12 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u12 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR_u12 *);
    extern void actor_extract_anim_root_delta(Work_u12 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR_u12 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u12 *);
    extern s32 skelanim_step_euler_keyframe(Work_u12 *, s32, s32, s32);
    extern GameState_u12 g_game_state;
    extern s32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR_u12 sv0;
    SVECTOR_u12 sv1;
    MATRIX mat;
    u8 lim[2] = { 0x1E, 0x14 };
    AtkTable tbl;

    tbl = k_birkin_g1_pipe_swing_tbl;
    switch (arg0->f04.b.b2) {
    case 0:
        {
            AtkEntry *e = &tbl.e[arg0->f2B8 & 1];
            s32 hi = e->f02 << 16;
            s32 lo = (e->f00 << 8) + 0x04000000;
            arg0->f1E8.w = hi + lo;
        }
        if (arg0->f2B8 & 1) {
            sndmgr_queue_actor_sfx(3, arg0);
        }
        arg0->f04.b.b2 = 1;
        arg0->f206 = 0;
        if (arg0->f04.b.b1 == 7) {
            s32 idx = (arg0->f2B8 & 1) + 2;
            s32 hi = tbl.e[idx].f02 << 16;
            s32 lo = (tbl.e[idx].f00 << 8) + 0x0B000000;
            arg0->f206 = 1;
            arg0->f2B8 &= 0xFFDF;
            arg0->f1E8.w = hi + lo;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f207 = 0;
        arg0->f1F6 = 0;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->f1E8.b.b2 != 0) {
            arg0->f1E0 >>= 1;
            arg0->f1E4 >>= 1;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, tbl.e[arg0->f2B8 & 1].f04) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B6 = (arg0->f1F6 & 0xFF) + 0x1E;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->f1E8.b.b1 >= 6 && arg0->f1E8.b.b1 < lim[arg0->f206] && arg0->f207 == 0) {
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x20);
            if (arg0->f28C >= 0xED9U || actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x52C) != 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B6 = 0xA;
                if (!(actor_rand_u8() & 3)) {
                    arg0->f04.w = 0x01080000;
                }
            }
        }
        if (arg0->f206 == 0) {
            if (arg0->f1E8.b.b1 == 0x2E) {
                if (arg0->f207 == 0 || !(actor_rand_u8() & 3)) {
                    arg0->f1E8.w = (tbl.e[arg0->f2B8 & 1].f00 << 8) + 0x08000000;
                    arg0->f207 = 1;
                }
            }
        } else {
            if (arg0->f1E8.b.b1 == 0x1E && arg0->f207 == 0) {
                arg0->f1E8.w = (tbl.e[arg0->f2B8 & 1].f00 << 8) + 0x08000000;
                arg0->f207 = 1;
            }
        }
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x20);
            if (arg0->f207 != 0) {
                if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400) != 0) {
                    arg0->f66 += 0x80;
                }
            }
            sv0.vx = 0x1F4;
            sv0.vy = 0x183;
            sv0.vz = 0;
            sv1.vx = 0x44C;
            sv1.vy = 0x183;
            sv1.vz = 0;
            birkin_g1_get_pipe_matrix(arg0, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv0) != 0 || actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv1) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                if (g_game_state.s18000.f1CEF == 0) {
                    s32 ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo);
                    s16 dir = ang - 0x400;
                    s32 diff = ((g_game_state.s18000.f1AE6 - dir) + 0x400) & 0xFFF;
                    u8 back = (diff < 0x800);
                    if (arg0->f207 != 0) {
                        back = (diff >= 0x800);
                        dir = ang - 0xC00;
                    }
                    pl_apply_damage(0x1E, 1);
                    if (arg0->f206 == 0) {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0) {
                            g_game_state.s18000.f1AE6 = dir + 0x800;
                        }
                    } else {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0 && arg0->f207 == 0) {
                            g_player_state_word = 0x02050100;
                            g_game_state.s18000.f1C68 = 5;
                            g_game_state.s18000.f1C69 = 5;
                            g_game_state.s18000.f1C6A = 3;
                            g_game_state.s18000.f1C60 = 0x96;
                            g_game_state.s18000.f1C62 = 0;
                            g_game_state.s18000.f1C64 = 0;
                        } else if (arg0->f207 != 0) {
                            if (back == 0) {
                                g_game_state.s18000.f1AE6 = dir + 0x800;
                            }
                        }
                    }
                    g_game_state.s18000.f1CD0 = arg0;
                    g_game_state.s18000.f1CEF |= 0x80;
                    g_game_state.s18000.f1CA4 = arg0->f224;
                    g_game_state.s18000.f1CA8 = arg0->f228;
                    arg0->f207 = 1;
                    arg0->f2B8 &= 0xFFFE;
                    sndmgr_queue_actor_sfx(6, arg0);
                    arg0->f1F6 = 0xF;
                    pad_rumble_add_small(2, 0);
                    pad_rumble_add_large(6, 0xFA, 0);
                }
            }
            sv0.vx = 0x320;
            sv0.vy = 0x183;
            sv0.vz = 0;
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            mat.t[0] += sv0.vx;
            mat.t[1] += 0x96 + sv0.vy;
            mat.t[2] += sv0.vz;
            sca_query_floor_ceil_y(mat.t, 0x190, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                MATRIX *pm = &arg0->f234->f908;
                arg0->f04.w = 0x01060000;
                arg0->f2B6 = 0x1E;
                sv0.vx = 0x320;
                sv0.vy = 0x183;
                sv0.vz = 0;
                *pm = mat;
                esp_spawn_basic(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, arg0->f66, pm, &sv0);
                sv0.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, pm, &sv0);
            }
        }
        break;
    }
}

void birkin_g1_pipe_jab_think(void) {

}

void birkin_g1_pipe_jab_exec(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u14 *, s32);
    extern void actor_turn_toward_xz(Work_u14 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(void *, void *, s32, SVECTOR_u14 *);
    extern void actor_extract_anim_root_delta(Work_u14 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u14 *);
    extern s32 skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern GState_u14 g_game_state;
    extern s32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR_u14 sp10;
    SVECTOR_u14 sp18;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1E8 = 0x02000F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8 = 0x020A0F00;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.b2 = 1;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.w = 0x01010000;
            arg0->f2B6 = 0xF;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            void *m;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
            hit = 0;
            sp10.vx = 0x1F4;
            sp10.vy = 0x183;
            sp10.vz = 0;
            sp18.vx = 0x3E8;
            sp18.vy = 0x183;
            sp18.vz = 0;
            m = &arg0->f234[6].f38;
            if (actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &sp10) != 0 ||
                actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &sp18) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(0x14, 1);
                g_game_state.f19C68 = 5;
                g_game_state.f19C69 = 5;
                g_game_state.f19C6A = 3;
                g_game_state.f19C60 = 0x96;
                g_game_state.f19C62 = 0;
                g_game_state.f19C64 = 0;
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CDC |= 0x12;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_game_state.f19CA8 = arg0->f228;
                g_player_state_word = 0x02050100;
                arg0->f2B8 &= ~1;
                sndmgr_queue_actor_sfx(6, arg0);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(6, 0xFA, 0);
            }
        }
        break;
    }
}

void birkin_g1_overhead_smash_think(void) {

}

void birkin_g1_overhead_smash_exec(Work28_u16 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work28_u16 *, s32);
    extern void actor_turn_toward_xz(Work28_u16 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work28_u16 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work28_u16 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work28_u16 *);
    extern s32 skelanim_step_euler_keyframe(Work28_u16 *, s32, s32, s32);
    extern GameState_u16 g_game_state;
    extern u32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x01001F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8.w = 0x0C001F00;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 60;
        arg0->f1F6 = 90;
        arg0->f207 = 0;
    case 1:
        {
            u32 dist;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
            actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
            if (arg0->f1E8.b.b2 >= 0x15) {
                arg0->f1E0 >>= 1;
            }
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
            dist = arg0->f28C;
            if (dist > 2400) {
                arg0->f1E0 >>= 1;
            }
            if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
                if (dist > 2000) {
                    if (dist < 3300 &&
                        actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100) == 0) {
                        arg0->f04.b.b2 = 2;
                    }
                }
            }
            if (dist > 2000 && dist < 3300 &&
                actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100) == 0) {
                arg0->f207 = 1;
            }
            if (--arg0->f1F6 == -1) {
                if (arg0->f207 == 0) {
                    arg0->f04.w = 0x01010000;
                    if (!(actor_rand_u8() & 1)) {
                        arg0->f04.w = 0x01080000;
                    }
                } else {
                    arg0->f04.b.b2 = 2;
                }
                arg0->f2B6 = 10;
            }
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8.w = 0x06000F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8.b.b1 = 10;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 = 3;
        arg0->f207 = 0;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 4;
            if (arg0->f207 == 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B6 = 10;
                if (!(actor_rand_u8() & 1)) {
                    arg0->f04.w = 0x01080000;
                }
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            birkin_g1_get_pipe_matrix(arg0, &mtx);
            if (*arg0->f214 & 0x10000) {
                sca_query_floor_ceil_y(mtx.t, 200, 0x8000, 1);
                if (g_sca_query_hit_flags != 0) {
                    Part28_u16 *p = &arg0->f234[6];
                    arg0->f04.w = 0x01060000;
                    arg0->f2B6 = 30;
                    sv1.vx = 800;
                    sv1.vy = 0x183;
                    sv1.vz = 0;
                    p->mtx = mtx;
                    esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                    esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    return;
                }
            }
            hit = 0;
            sv1.vx = 300;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 1100;
            sv2.vy = 0x183;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 600, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, 600, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19C72 >= 0) {
                pl_apply_damage(500, 0);
                g_game_state.f19CD0 = arg0;
                g_game_state.f19A3C |= 0x100;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_player_state_word = 0x06000000;
                g_game_state.f19CA8 = arg0->f228;
                arg0->f207 = 1;
                arg0->f2B8 &= ~1;
                sndmgr_queue_actor_sfx(1, arg0);
            }
        }
        return;
    case 4:
        arg0->f1E8.w = 0x01001F00;
        arg0->f04.b.b2 = 5;
        arg0->f1F4 = 60;
    case 5:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if (arg0->f1E8.b.b2 >= 0x15) {
            arg0->f1E0 >>= 1;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 6;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 6:
        arg0->f1E8.w = 0x06000F00;
        arg0->f04.b.b2 = 7;
        arg0->f207 = 0;
    case 7:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 8;
        }
        if ((*arg0->f214 & 0x20000) && arg0->f207 == 0) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->f207 = 1;
            esp_spawn_basic(0x21000, arg0->f66, &g_game_state.f19CB4[0].mtx, NULL);
            esp_spawn_basic(0x21000, arg0->f66, &g_game_state.f19CB4[8].mtx, NULL);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 8:
        arg0->f04.b.b2 = 9;
        arg0->f1E8.w = 0x13001F00;
    case 9:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f1E8.b.b2 = 0x1C;
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 10:
        arg0->f1E8.w = 0x01001F00;
        arg0->f04.b.b2 = 11;
    case 11:
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, -0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g1_backstep_think(Obj_ovl28_80163f50 *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;

    s32 pad[14];
    u32 dist = arg0->f28C;

    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x5F4);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x338);
    if ((s16)actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400) == 0) {
        if (dist >= 0x9C5U) {
            arg0->f4 = 0x01010000;
        }
    }
}

void birkin_g1_backstep_exec(Work_u18 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u18 *, s32);
    extern void actor_turn_toward_xz(Work_u18 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u18 *, s32, s32, s32);
    extern void skelanim_step_euler_keyframe(Work_u18 *, s32, s32, s32);
    extern GState_u18 g_game_state;

    switch (((u8 *)arg0)[6]) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8 = 0x0C001F00;
        }
        ((u8 *)arg0)[6] = 1;
        arg0->f1F4 = 60;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if (((u8 *)arg0)[0x1EA] >= 21) {
            arg0->f1E0 >>= 1;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04 = 0x01010000;
        }
        break;
    }
}

void birkin_g1_pipe_clang_think(void) {

}

void birkin_g1_pipe_clang_exec(Work_u20 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u20 g_game_state;

    s32 ok;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x07000200;
        *((u8 *)arg0 + 6) = 1;
        arg0->f2B8 |= 0x20;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 40;
            if (!(actor_rand_u8() & 1)) {
                arg0->f4 = 0x01080000;
            }
            ok = 0;
            if (!(actor_rand_u8() & 1) && g_game_state.f19CEF == 0) {
                ok = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100) == 0;
            }
            if (ok != 0) {
                arg0->f4 = 0x01040200;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g1_rage_roar_think(void) {

}

void birkin_g1_rage_roar_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern S_c76b0 g_game_state;

    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x11000700;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x40);
        *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            *(s8 *)((s8 *)arg0 + 0x2B6) = 0xA;
            *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_retreat_jump_think(void) {

}

void birkin_g1_retreat_jump_exec(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern void actor_turn_toward_xz();
    extern void actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0_u24 g_game_state;
    extern s16 k_birkin_g1_retreat_pts_room_a[][2];
    extern s16 k_birkin_g1_retreat_pts_room_b[][2];
    extern u16 k_birkin_g1_retreat_yaw_room_a[];

    s32 i;

    switch (arg0->state.b.step) {
    case 0:
        arg0->anim_word = 0x0E001F00;
        arg0->state.b.step = 1;
        if (g_game_state.f215FA != 3) {
            u32 best;
            i = 2;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = arg0->pos_x.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)][0];
                dz = arg0->pos_z.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)][1];
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    arg0->retreat_pt_idx = i;
                }
            } while (i != 0);
        } else {
            u32 best;
            i = 5;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = arg0->pos_x.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)][0];
                dz = arg0->pos_z.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)][1];
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    arg0->retreat_pt_idx = i;
                }
            } while (i != 0);
        }
        arg0->ai_flags |= 8;
    case 1:
        if (g_game_state.f215FA != 3) {
            i = 2;
            do {
                if (actor_point_in_xz_rect(&arg0->pos_x, &k_birkin_g1_retreat_zones_room_a[i]) != 0) {
                    arg0->state.b.step = 2;
                    arg0->target_yaw.u = k_birkin_g1_retreat_yaw_room_a[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (actor_point_in_xz_rect(&arg0->pos_x, &k_birkin_g1_retreat_zones_room_b[i]) != 0) {
                    arg0->state.b.step = 2;
                    arg0->target_yaw.u = k_birkin_g1_retreat_yaw_room_b[i - 1];
                }
            } while (--i != 0);
        }
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->hp = 0;
        break;
    case 2:
        actor_turn_toward_yaw(arg0, arg0->target_yaw.s, 0x20);
        if (g_game_state.f215FA == 3) {
            if (actor_calc_turn_step_yaw(arg0, arg0->target_yaw.s, 0x10) == 0 && (arg0->col_flags & 1)) {
                arg0->state.b.step = 3;
                arg0->flags |= 8;
            }
        } else {
            if (actor_calc_turn_step_yaw(arg0, arg0->target_yaw.s, 0x10) == 0 && (arg0->col_flags & 1) && arg0->pos_x.w >= -0x2133) {
                arg0->state.b.step = 3;
                arg0->flags |= 8;
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->hp = 0;
        break;
    case 3:
        arg0->anim_word = 0x10001F00;
        arg0->state.b.step = 4;
        arg0->hp = -1;
    case 4:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.step = 5;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 5:
        break;
    }
}

void birkin_g1_mutate_intro_think(void) {

}

void birkin_g1_mutate_intro_exec(Work_u26 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u26 *, s32);
    extern void actor_extract_anim_root_delta(Work_u26 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u26 *);
    extern void morph_anim_eval_part_and_bones(Work_u26 *, Part_u26 *);
    extern void morph_anim_eval_bones_only(Work_u26 *, Part_u26 *);
    extern s32 skelanim_step_euler_keyframe(Work_u26 *, s32, s32, s32);

    SVECTOR_u26 sv;
    s32 i;
    Part_u26 *p;

    if (arg0->f04.b.b2 < 4) {
        p = &arg0->f234[1];
        p->f120->f0C = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5);
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->f234[2];
        p->f120->f0C = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5);
        morph_anim_eval_part_and_bones(arg0, p);
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x0E001F00;
        arg0->f1F4 = 0x78;
        arg0->f25C |= 2;
        if (arg0->f270 & 1) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 2;
            arg0->f1F4 = 0x50;
            arg0->f1F6 = 5;
            arg0->f1E8.w = 0x12001F00;
            arg0->f207 = 0;
            arg0->f206 = 1;
        }
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.b.b2 = 3;
            arg0->f1F4 = 0x5A;
            arg0->f1F6 = 5;
            arg0->f1E8.w = 0x0F001F00;
            arg0->f206 = 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->f1E8.b.b1 == 0x76) {
            Part_u26 *p2;
            s32 t;
            p = &arg0->f234[16];
            p2 = &arg0->f234[6];
            t = p->fA8; p->fA8 = p2->fA8; p2->fA8 = t;
            t = p->fAC; p->fAC = p2->fAC; p2->fAC = t;
            t = p->fB0; p->fB0 = p2->fB0; p2->fB0 = t;
            t = p->fB4; p->fB4 = p2->fB4; p2->fB4 = t;
            t = p->fC4; p->fC4 = p2->fC4; p2->fC4 = t;
            t = p->fC6; p->fC6 = p2->fC6; p2->fC6 = t;
            t = p->fCC; p->fCC = p2->fCC; p2->fCC = t;
            t = p->fC8; p->fC8 = p2->fC8; p2->fC8 = t;
        }
        break;
    case 3:
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
            arg0->f2C2 = 0;
        }
        if (arg0->f1F4 < 0x28) {
            p = &arg0->f234[2];
            p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
            arg0->f1F6 += 5;
            arg0->f206 *= -1;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        break;
    case 4:
        arg0->f27A = 0x1000;
        p = arg0->f234;
        for (i = 16; i != 0; i--) {
            p->f124 += 0x1E;
            p->f126 += 0xA;
            p->f128 += 0x1E;
            if (p->f128 >= 0x1001) {
                p->f00 &= ~0x400;
            }
            p++;
        }
        if (arg0->f1E8.b.b1 == 0xF) {
            void *m = arg0->f234[2].f38;
            sv.vx = 0x64;
            sv.vy = 0;
            sv.vz = -0xC8;
            esp_spawn_basic(0x1000, arg0->f66, m, &sv);
            sv.vy = -0xC8;
            esp_spawn_basic(0x11000, arg0->f66, m, &sv);
            sv.vy = -0x190;
            esp_spawn_basic(0xC18, arg0->f66, m, &sv);
            sv.vy = -0x258;
            esp_spawn_basic(0x830, arg0->f66, m, &sv);
            sv.vy = 0xC8;
            esp_spawn_basic(0x10830, arg0->f66, m, &sv);
        }
        if (arg0->f1E8.b.b1 >= 0x15) {
            p = &arg0->f234[1];
            p->f120->f0C -= 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f234[2];
            p->f120->f0C -= 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f234[4];
            p->f120->f0C -= 0xC8;
            p->f120->f10 += 0xC8;
            if (p->f120->f0C < 0) {
                p->f120->f0C = 0;
                p->f120->f10 = 0x1000;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        p = &arg0->f234[2];
        p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
        arg0->f206 *= -1;
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->f234[5];
        p->f120->f0C -= 0x64;
        if (p->f120->f0C < 0) {
            p->f120->f0C = 0;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        morph_anim_eval_bones_only(arg0, p);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.b.b2 = 5;
            arg0->f1E8.w = 0x13001F00;
            arg0->f1F4 = 0x5A;
            arg0->f207 = 0xA;
            arg0->f2BA = 0;
            arg0->f25C &= 0xFD;
        }
        actor_apply_local_vel_xz(arg0, 0);
        birkin_g1_step_face_anim(arg0, &arg0->f234[3], &k_birkin_g1_face_anim_mutate);
        break;
    case 5:
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 6;
            g_birkin_g1_eye_uv_target_x = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
            arg0->f2C2 = 0;
            arg0->f2B8 |= 0x40;
        }
        p = &arg0->f234[1];
        p->f120->f0C = -(s32)k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5;
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->f234[2];
        p->f120->f0C = -(s32)k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5;
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->f1F6 > 0) {
            p = &arg0->f234[2];
            p->f120->f0C += arg0->f1F6 * (s32)arg0->f206;
            arg0->f1F6 -= 0xA;
            arg0->f206 *= -1;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->f1F4 < 0x46) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            arg0->f207++;
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->f1F4 == 0x28) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = 0xE;
        }
        if (arg0->f1F4 == 0xA) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = -0xE;
        }
        break;
    case 6:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f1E8.b.b2 = 0x1C;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->f1E8.b.b1 == 0x32) {
            arg0->f04.b.b2 = 7;
            arg0->f1E8.w = 0x13001F00;
            arg0->f2C0 = 0;
            arg0->f2C1 = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        morph_anim_eval_bones_only(arg0, &arg0->f234[5]);
        birkin_g1_step_face_anim(arg0, &arg0->f234[3], &k_birkin_g1_face_anim_roar);
        break;
    case 7:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f1AA &= 0xBFFF;
            arg0->f2B8 &= 0xFFBF;
        }
        actor_apply_local_vel_xz(arg0, 0);
        morph_anim_eval_bones_only(arg0, &arg0->f234[5]);
        birkin_g1_step_face_anim(arg0, &arg0->f234[3], &k_birkin_g1_face_anim_roar);
        break;
    }
}

void birkin_g1_implant_scene_think(void) {

}

void birkin_g1_implant_scene_exec(Work_u28 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u28 *, s32);
    extern void actor_extract_anim_root_delta(Work_u28 *, s32, s32, s32);
    extern void gte_rot_matrix_yxz(SVECTOR_u28 *, MATRIX *);
    extern void morph_anim_eval_part_and_bones(Work_u28 *, Part_u28 *);
    extern s32 skelanim_step_euler_keyframe(Work_u28 *, s32, s32, s32);
    extern GameState_u28 g_game_state;

    s32 i;
    Part_u28 *p;
    s32 floor_y;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x14000000;
        arg0->f206 = 0x3C;
        arg0->f06 = 1;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        p = &arg0->f234[18];
        p->f11C = 0;
        p->f111 = 0;
        p = arg0->f234;
        for (i = 16; i != 0; i--) {
            p->f00 |= 0x4000;
            p++;
        }
        arg0->f234[4].f00 &= ~0x4000;
        arg0->f234[5].f00 &= ~0x4000;
        arg0->f234[6].f00 &= ~0x4000;
        arg0->f234[10].f00 &= ~0x4000;
        arg0->f234[11].f00 &= ~0x4000;
        arg0->f234[12].f00 &= ~0x4000;
        arg0->f234[13].f00 &= ~0x4000;
        arg0->f234[14].f00 &= ~0x4000;
        arg0->f234[15].f00 &= ~0x4000;
        p = &arg0->f234[4];
        p->f120->f0C = 0;
        p->f120->f10 = 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
    case 1:
        arg0->f1E4 = 0;
        arg0->f1E0 = arg0->f206 >> 2;
        if (arg0->f270 & 1) {
            arg0->f06 = 2;
            arg0->f207 = 1;
        }
        break;
    case 2:
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p = &arg0->f234[17];
        p->f128 += 0x199;
        p->f120->f0C = 0x1000 - (arg0->f207 * 0x1000);
        p->f120->f10 = arg0->f207 * 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        arg0->f207 = (arg0->f207 + 1) & 1;
        break;
    case 3:
        arg0->f1F4 = 0x2D;
        arg0->f06 = 4;
        arg0->f1F6 = 0x80;
        arg0->f206 = 6;
        arg0->f1F4 = 0;
    case 4:
        p = &arg0->f234[17];
        p->f120->f0C -= arg0->f1F6;
        morph_anim_eval_part_and_bones(arg0, p);
        if (--arg0->f206 == -1) {
            arg0->f206 = 6;
            arg0->f1F6 *= -1;
        }
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 5;
            arg0->f1F4 = 0;
        }
        break;
    case 5:
        p = &arg0->f234[17];
        if (arg0->f1F4 >= 0x10) {
            p->f128 += 0x14;
            p->f120->f0C -= 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
        } else {
            p->f120->f0C += 0x100;
            morph_anim_eval_part_and_bones(arg0, p);
            p->f128 -= 0x14;
        }
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 6;
            arg0->f1F4 = 0x1E;
            arg0->f1F6 = 0;
            arg0->f2B4 = 1;
            arg0->f2B5 = 0;
            p = &arg0->f234[18];
            p->f11C = 0;
            p->f111 = 0;
        }
        break;
    case 6:
        {
            Part_u28 *base = arg0->f234;
            s16 tmp;
            p = &base[17];
            p->f120->f10 += 0x100;
            morph_anim_eval_part_and_bones(arg0, p);
            p->f58.vx += arg0->f1F6;
            tmp = arg0->f1F6;
            arg0->f1F6 = tmp + 3;
            if (arg0->f1F4 < 5) {
                arg0->f1F6 = tmp - 3;
            }
            gte_rot_matrix_yxz(&base[17].f58, &base[17].f08);
        }
        if (--arg0->f1F4 == -1) {
            p = &arg0->f234[17];
            p->f00 |= 0x8040;
            p->f58.vx = 0x258;
            p->f58.vy = 0;
            p->f58.vz = 0x400;
            gte_rot_matrix_yxz(&p->f58, &p->f08);
            gte_mul_matrix_asm(&p->f38, &p->f08);
            p->f38.t[0] = -0x3543;
            p->f38.t[2] = -0x4450;
            arg0->f207 = 1;
            if (g_game_state.s18000.f1D40->f08 == 0x44) {
                p->f38.t[0] = -0x51BA;
                p->f38.t[2] = -0x61BC;
                arg0->f207 = 0;
            }
            arg0->f06 = 7;
            arg0->f1F4 = 0x1E;
            arg0->f206 = 3;
            arg0->f1E8 = 0x1F00;
            if (arg0->f207 != 0) {
                p->f38.t[1] -= 0x7D0;
            }
        }
        break;
    case 7:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p = &arg0->f234[17];
        p->f58.vx = arg0->f1F6;
        p->f58.vy = 0;
        p->f58.vz = 0;
        arg0->f1F6 -= 2;
        gte_rot_matrix_yxz(&p->f58, &p->f08);
        gte_mtx_mul_inplace(&p->f08, &p->f38);
        floor_y = 0;
        p->f38.t[1] += arg0->f1F4;
        arg0->f1F4 += 9;
        if (arg0->f207 != 0) {
            floor_y = 0x96;
        }
        {
            s32 lim = (s32)((u32)floor_y | (((u32)floor_y << 1) & 1U));
            if (lim < p->f38.t[1]) {
                p->f38.t[1] = lim;
            arg0->f1F4 = -(arg0->f1F4 >> 3);
            if (--arg0->f206 == -1) {
                arg0->f06 = 8;
                arg0->f1F4 = 8;
                arg0->f1E8 = 0x01001F00;
                arg0->f207 = 0;
                arg0->f206 = 0;
            }
            p->f120->f10 -= 0x100;
        }
        }
        p->f120->f10 -= 0x100;
        morph_anim_eval_part_and_bones(arg0, p);
        arg0->f1E0 = -0x14;
        arg0->f1E4 = 0;
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 8:
        p = &arg0->f234[17];
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 9;
            arg0->f1F4 = 8;
        }
        p->f120->f10 += 0x40;
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->f270 & 2) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            if (arg0->f207 < 0x5A) {
                arg0->f207++;
            }
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->f270 & 4) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 9:
        p = &arg0->f234[17];
        p->f120->f10 -= 0x40;
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 8;
            arg0->f1F4 = 8;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->f270 & 2) {
            p = &arg0->f234[4];
            p->f120->f10 -= arg0->f207 * 10;
            if (arg0->f207 < 0x5A) {
                arg0->f207++;
            }
            if (p->f120->f10 < 0) {
                p->f120->f10 = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->f270 & 4) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }

    if (arg0->f270 & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if (arg0->f270 & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if (arg0->f270 & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (arg0->f270 & 0x100) {
        p = &arg0->f234[4];
        p->f120->f10 += arg0->f206 * 10;
        if (arg0->f206 < 0x5A) {
            arg0->f206++;
        }
        if (p->f120->f10 >= 0x1001) {
            p->f120->f10 = 0x1000;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    birkin_g1_update_embryo_organ(arg0, &arg0->f234[18]);
    p = &arg0->f234[1];
    p->f120->f0C = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5);
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->f234[2];
    p->f120->f0C = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->f2BA] * 5);
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_update_embryo_organ(void *arg0, void *arg1) {
    k_birkin_g1_embryo_organ_tbl[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0);
}

void birkin_g1_embryo_hide(s32 arg0, s32 *arg1) {
    *arg1 |= 0x4000;
}

void birkin_g1_embryo_writhe(Work_u1 *arg0, Part_u1 *arg1) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void morph_anim_eval_part_and_bones(Work_u1 *, Part_u1 *);

    SVECTOR vec;

    switch (arg0->f2B5) {
    case 0:
        arg1->f11C = 0x1000;
        arg0->f2B5 = 1;
        arg1->f112 = 1;
        arg1->f11E = (actor_rand_u8() & 3) + 1;
        arg1->f111 = 0x1E;
        arg1->f00 &= ~0x4000;
    case 1:
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 2;
            arg1->f111 = 0x3C;
        }
        break;
    case 2:
        arg1->f124 -= 0x14;
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 3;
        }
        break;
    case 3:
        arg1->f124 -= 0x200;
        if (arg1->f124 < 0) {
            arg0->f2B5 = 4;
            arg1->f00 |= 0x4000;
        }
        break;
    case 4:
        break;
    }

    arg1->f120->f0C = 0x1000 - arg1->f11C;
    arg1->f120->f10 = arg1->f11C;
    morph_anim_eval_part_and_bones(arg0, arg1);
    arg1->f11C += arg1->f112 * 0x400;

    vec.vx = 0x10;
    vec.vy = 0x70;
    vec.vz = 0;

    if (arg0->f2B5 < 4) {
        if (--arg1->f11E == -1) {
            arg1->f112 *= -1;
            arg1->f11E = (actor_rand_u8() & 3) + 1;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C < 0) {
            arg1->f112 = 1;
            arg1->f11E = (actor_rand_u8() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C > 0x1000) {
            arg1->f112 = -1;
            arg1->f11E = (actor_rand_u8() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
    }
}

void birkin_g1_embryo_done(void) {

}

void birkin_g1_script_walk_a_think(void) {

}

void birkin_g1_script_walk_a_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 morph_anim_eval_part_and_bones();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    s32 temp_s1;
    u8 temp_v1;
    Part178 *p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        actor_extract_anim_root_delta(arg0, temp_s0, temp_s1, 0);
        skelanim_step_euler_keyframe(arg0, temp_s0, temp_s1, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;

    case 5:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 1;
    p->f120[6] = 0x1000 - k_birkin_g1_body_pulse_curve[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    morph_anim_eval_part_and_bones(arg0, p);
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 2;
    p->f120[6] = 0x1000 - k_birkin_g1_body_pulse_curve[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_script_walk_b_think(void) {

}

void birkin_g1_script_walk_b_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 morph_anim_eval_part_and_bones();
    extern s32 skelanim_step_euler_keyframe();

    u8 *p;
    s32 i;
    s32 temp_s0;
    s32 temp_s1;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        i = 0x10;
        p = (*(u8 **)((s8 *)(arg0) + (0x234)));
        do {
            i -= 1;
            *(s32 *)p |= 0x4000;
            p += 0x178;
        } while (i != 0);
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x758)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x8D0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0xEB0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1028)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x11A0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1318)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1490)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1608)) &= ~0x4000;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = 0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10)) = 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        actor_extract_anim_root_delta(arg0, temp_s0, temp_s1, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, temp_s0, temp_s1, 0x80));
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        }
        break;
    case 5:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
        break;
    case 6:
        break;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
        BirkinG1MorphWeights *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = ((BirkinG1BodyPart *)p)->morph;
        m->weight_b.u = (u16)(m->weight_b.u - ((*(s8 *)((s8 *)(arg0) + (0x207))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x207))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) + 1);
        }
        if (((BirkinG1BodyPart *)p)->morph->weight_b.s < 0) {
            ((BirkinG1BodyPart *)p)->morph->weight_b.s = 0;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x100) {
        BirkinG1MorphWeights *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = ((BirkinG1BodyPart *)p)->morph;
        m->weight_b.u = (u16)(m->weight_b.u + ((*(s8 *)((s8 *)(arg0) + (0x206))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x206))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) + 1);
        }
        if (((BirkinG1BodyPart *)p)->morph->weight_b.s >= 0x1001) {
            ((BirkinG1BodyPart *)p)->morph->weight_b.s = 0x1000;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (k_birkin_g1_body_pulse_curve[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    morph_anim_eval_part_and_bones(arg0, p);
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x2F0;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (k_birkin_g1_body_pulse_curve[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_damage(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern GameState_u1 g_game_state;

    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    BirkinG1BodyPart *p;

    if (arg0->state.b.step == 0) {
        p = &arg0->parts[1];
        ang = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mat);

        sv.vx = 100;
        sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if ((arg0->hit_zone % 3) == 0) {
            sv.vx = 100;
            sv.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);

        sv.vx += p->pos_x_lo;
        sv.vy += p->pos_y.s.lo;
        sv.vz += p->pos_z_lo;

        if (arg0->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv);
            sv.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv);
            if (arg0->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }

        arg0->hit_reaction_flag = 1;
        arg0->hit_reaction_timer = 0;

        if (arg0->hit_zone < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0x10 && arg0->fire_fx_cooldown == 0) {
            birkin_g1_spawn_fire_fx(arg0);
            arg0->fire_fx_cooldown = 0x2D;
        }
        if (arg0->state.b.sub_routine == 5 || arg0->state.b.sub_routine == 6) {
            arg0->spray_state.s = 1;
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((Work28_u1 *)arg0);
        }
        if (!(arg0->ai_flags & 4) && arg0->hp < 200) {
            arg0->flinch_accum = 50;
            arg0->ai_flags |= 4;
        }
        if (arg0->ai_flags & 0x80) {
            arg0->state.word = arg0->saved_state_word;
            birkin_g1_damage_flinch(arg0, arg1, arg2);
            return;
        }
        if (!(arg0->ai_flags & 1)) {
            if (arg0->state.b.sub_routine == 9) {
                arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1] >> 1;
                if (arg0->hit_zone < 3) {
                    arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1] >> 1;
                }
            } else {
                arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1];
            }
            if (!(arg0->ai_flags & 2)) {
                arg0->ai_flags |= 2;
                arg0->flinch_decay_timer = 0xF;
            }
        }
        if (arg0->flinch_accum < 12) {
            arg0->state.word = arg0->saved_state_word;
            birkin_g1_move(arg0, arg1, arg2);
            return;
        }
        arg0->flinch_accum = 0;
        arg0->flinch_decay_timer = 0;
        arg0->ai_flags &= 0xFFFD;
    }
    birkin_g1_damage_flinch(arg0, arg1, arg2);
}

void birkin_g1_damage_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_same_facing_hemi();
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((0xA - (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF)) << 0x18) + 0x300);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) | 0x80);
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0xB) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01080000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0xFF7F);
            sndmgr_queue_actor_sfx(7, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_spawn_fire_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
}

void birkin_g1_spawn_acid_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0xEE8, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x4A0, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x4A0, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0xA80, 0);
}

void birkin_g1_spawn_grenade_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x13E8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x328, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x38, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1640, 0);
}

void birkin_g1_spawn_rocket_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1B0, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x4A0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x790, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xBF8, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x328, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x38, 0);
}

void birkin_g1_spawn_spark_fx(Work28_u1 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);

    SVECTOR sv;
    u8 *p;
    u8 *q;

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0xFE28 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x38, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x1350, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0xA80, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x618, &sv);

    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x1B0, (SVECTOR *)0);

    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0xEE8, (SVECTOR *)0);

    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x618, (SVECTOR *)0);
}

void birkin_g1_update_blood_spray(BirkinG1Actor *arg0) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 gte_apply_matrix_sv_asm();
    extern GameState_u1 g_game_state;

    SVECTOR sp10;
    SVECTOR sp18;
    USVECTOR sp20;
    MATRIX sp28;
    u16 ang;

    switch (arg0->spray_state.u) {
    case 0:
        break;
    case 1:
        arg0->spray_state.u = 2;
        arg0->spray_step = 0;
        arg0->spray_angle = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
    case 2:
        sp10.vx = 0;
        ang = arg0->spray_angle;
        sp10.vz = 0;
        sp10.vy = ang;
        gte_rot_matrix_yxz(&sp10, &sp28);
        sp10.vx = -(arg0->spray_step * 0x64);
        sp10.vy = 0xC8;
        gte_apply_matrix_sv_asm(&sp28, &sp10, &sp18);
        sp10.vx = -0x64;
        sp10.vy = -0x1F4;
        sp10.vz = 0;
        if ((u8)(arg0->hit_zone % 3U) == 0) {
            sp10.vy = 0x1F4;
        }
        gte_apply_matrix_sv_asm(&sp28, &sp10, &sp20);
        {
            BirkinG1BodyPart *p = arg0->parts;
            sp10.vx = arg0->pos_x.s.lo + sp18.vx;
            sp10.vy = p[2].pos_y.u.lo + sp18.vy;
            sp10.vz = arg0->pos_z.s.lo + sp18.vz;
        }
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(sp20.vx + (arg0->pos_x.s.lo + sp18.vx)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(sp20.vz + (arg0->pos_z.s.lo + sp18.vz)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->spray_step == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &sp10);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + (sp20.vx * 2);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + (sp20.vz * 2);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + (sp20.vx * 4);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + (sp20.vz * 4);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 6);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 6);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x1E)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->spray_step++ >= 0x11) {
            arg0->spray_state.u = 0;
        }
        break;
    }
}

void birkin_g1_stub_a(void) {

}

void birkin_g1_die(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_apply_matrix_sv_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern GlobalC76B0_u1 g_game_state;

    SVECTOR_u17 sp10;
    MATRIX sp18;
    u16 ang;
    BirkinG1BodyPart *p;

    if ((arg0->ai_flags & 0x10) && (arg0->state.b.step == 0)) {
        p = &arg0->parts[1];
        ang = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.f19AAA, g_game_state.f19AB2);
        sp10.vx = 0;
        sp10.vy = ang;
        sp10.vz = 0;
        gte_rot_matrix_yxz(&sp10, &sp18);
        sp10.vx = 0x64;
        sp10.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if (!((arg0->hit_zone % 3U) & 0xFF)) {
            sp10.vx = 0x64;
            sp10.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&sp18, &sp10, &sp10);
        sp10.vx += p->pos_x_lo;
        sp10.vy += p->pos_y.s.lo;
        sp10.vz += p->pos_z_lo;
        if (arg0->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
            sp10.vy -= ((u8)(actor_rand_u8() & 0x3F)) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sp10);
            if (arg0->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }
        if (arg0->hit_zone < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((Work28_u1 *)arg0);
        }
        if (arg0->state.b.sub_routine == 5 || arg0->state.b.sub_routine == 6) {
            arg0->spray_state.s = 1;
        }
        if (arg0->state.b.sub_routine == 0x10) {
            birkin_g1_spawn_fire_fx(arg0);
        }
        arg0->state.word = arg0->saved_state_word;
        if (arg0->state.h.id_pair == 0x109) {
            birkin_g1_retreat_jump_exec(arg0, arg1, arg2);
            return;
        }
    }
    birkin_g1_die_counter_retreat((Work_u18_u1 *)arg0, arg1, arg2);
}

void birkin_g1_die_counter_retreat(Work_u18_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_state_word;
    extern s32 g_player_pos;
    extern void actor_turn_toward_xz(Work_u18_u1 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u18_u1 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, u32, SVECTOR_u18 *);

    extern void actor_apply_local_vel_xz(Work_u18_u1 *, s32);
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern u32 actor_same_facing_hemi(Work_u18_u1 *, void *);
    extern void actor_extract_anim_root_delta(Work_u18_u1 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u18_u1 *);
    extern s32 skelanim_step_euler_keyframe(Work_u18_u1 *, s32, s32, s32);
    extern GameState_u18 g_game_state;

    SVECTOR_u18 sv1;
    SVECTOR_u18 sv2;
    MATRIX mat;

    arg0->f1F2 = 0;
    switch (arg0->state.b.step) {
    case 0:
        arg0->f1E8.w = ((0xA - (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF)) << 0x18) + 0x300;
        arg0->f2BC = 2;
        arg0->state.b.step = 1;
        arg0->f2BD = 0;
        arg0->f26F |= 0x80;
        arg0->f2B8 |= 0x11;
        actor_set_defeated_flag(arg0);
        if (arg0->f26E < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((Work28_u1 *)arg0);
        }
        if ((u32)(arg0->state.b.sub_routine - 5) < 2U) {
            arg0->f2C3 = 1;
        }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8.w = 0x11000700;
            arg0->state.b.step = 2;
            arg0->f26F &= 0x7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_apply_local_vel_xz(arg0, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x04210300;
            arg0->state.b.step = 3;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            arg0->f207 = 0;
            sndmgr_queue_actor_sfx(3, arg0);
        }
        break;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.word = 0x01090000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->f1E8.b.b1 == 0x2E && arg0->f207 == 0) {
            arg0->f1E8.w = 0x08000300;
            arg0->f207 = 1;
        }
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x10);
            if (arg0->f207 != 0) {
                if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400) != 0) {
                    arg0->f66 += 0x80;
                }
            }
            sv1.vx = 0x1F4;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 0x44C;
            sv2.vy = 0x183;
            sv2.vz = 0;
            birkin_g1_get_pipe_matrix(arg0, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.s18000.f1CEF == 0) {
                s32 ang = actor_atan2_xz(arg0->f2A, arg0->f32, g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo);
                s16 dir = ang - 0x400;
                s32 diff = ((g_game_state.s18000.f1AE6 - dir) + 0x400) & 0xFFF;
                u8 back = diff < 0x800;
                if (arg0->f207 != 0) {
                    back = diff >= 0x800;
                    dir = ang - 0xC00;
                }
                pl_apply_damage(0x1E, 1);
                g_player_state_word = ((back + 4) << 0x10) + 0x02000000;
                if (back == 0) {
                    g_game_state.s18000.f1AE6 = dir + 0x800;
                }
                g_game_state.s18000.f1CD0 = arg0;
                g_game_state.s18000.f1CEF |= 0x80;
                g_game_state.s18000.f1CA4 = arg0->f224;
                g_game_state.s18000.f1CA8 = arg0->f228;
                sndmgr_queue_actor_sfx(6, arg0);
            }
        }
        break;
    }
}

void birkin_g1_event(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_stub_b(void) {

}

void birkin_g1_stub_c(void) {

}

void birkin_g1_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_player_hit_knockback(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern S_c76b0_u1 g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 5) << 0x18) + 0x300;
        g_game_state.f19A5C |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        if (*(u8 *)((s8 *)arg0 + 5) == 0) {
            sndmgr_queue_sfx_3d(0x04000001, (s8 *)arg0 + 0x28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, (s8 *)arg0 + 0x28);
        }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
            *(s8 *)((s8 *)arg0 + 0x25C) = 0;
            *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
            g_game_state.f19A5C &= ~0x40;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_player_slam_slide(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0_u24_u1 g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0: {
        s32 v = 1 | (s32)(((u32)arg0 << 1) & 1U);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01060300;
        *(u8 *)((s8 *)arg0 + 6) = v;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x320;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        g_game_state.unk_19A5C |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = v;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, (s8 *)arg0 + 0x28, v);
    }
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x96;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        }
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((s8 *)arg0 + 6) = 3;
    case 3:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x14;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
        g_game_state.unk_19A5C &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void birkin_g1_player_death_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_player_smash_death(EnemyWork_u1 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(EnemyWork_u1 *, s32, s32, s32);
    extern GState_u1 g_game_state;

    Part_u26_u1 *p;

    switch (arg0->f06) {
        case 0:
            arg0->f1E8.word = 0x07000300;
            arg0->f06 = 1;
            g_game_state.f19A5C |= 0x40;
            arg0->f25C = 1;
            arg0->f26F |= 0x80;
            g_game_state.f19C72 = -1;
            esp_spawn_basic(0x21000, arg0->f66, arg0->f234[8].f38, 0);
            sndmgr_queue_sfx_3d(0x04020001, arg0->f28);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(10, 250, 0);
            pad_rumble_add_ramp(30, 250, 80, 10);
            pad_rumble_add_small(2, 55);
            pad_rumble_add_small(3, 60);
            pad_rumble_add_small(3, 66);
            pad_rumble_add_small(8, 75);
            pad_rumble_add_large(30, 120, 45);
            pad_rumble_add_ramp(30, 120, 0, 75);
            pad_rumble_add_large(5, 250, 170);
            pad_rumble_add_ramp(60, 250, 0, 175);
        case 1:
            if (arg0->f1E8.bytes.b1 == 0x17) {
                sndmgr_queue_sfx_3d(0x04030001, arg0->f28);
            }
            if (arg0->f1E8.bytes.b1 < 10) {
                p = &arg0->f234[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, arg0->f66, p->f38, 0);
                p = &arg0->f234[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, arg0->f66, p[8].f38, 0);
            }
            if (arg0->f1E8.bytes.b1 == 5) {
                p = &arg0->f234[8];
                p->f00 |= 0x80;
                p->f130 = 0x40;
                p->f134 = 0x202030;
                p = &arg0->f234[0];
                p->f130 = 0x80;
                p->f134 = 0x101030;
                p->f00 |= 0x80;
            }
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f06 = 2;
                arg0->f00 |= 2;
            }
            break;
        case 2:
            break;
    }
}

void birkin_g1_update_eyeball_uv(s32 arg0, s32 arg1) {
    extern Chunk15 k_birkin_g1_eye_poly_ids;
    extern S16Split g_birkin_g1_eye_uv_vel_x;
    extern S16Split g_birkin_g1_eye_uv_vel_y;
    extern s16 g_birkin_g1_eye_uv_acc_x;
    extern s16 g_birkin_g1_eye_uv_acc_y;

    s16 old_x = g_birkin_g1_eye_uv_acc_x;
    s16 old_y = g_birkin_g1_eye_uv_acc_y;
    Chunk7 c7 = k_birkin_g1_eye_uv_poly_ids;
    Chunk15 c15 = k_birkin_g1_eye_poly_ids;
    s32 v;
    s16 dx, dy;

    if (g_birkin_g1_eye_uv_x > g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = -1;
    }
    if (g_birkin_g1_eye_uv_x < g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = 1;
    }
    if (g_birkin_g1_eye_uv_y > g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = -1;
    }
    if (g_birkin_g1_eye_uv_y < g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g1_eye_uv_acc_x == old_x) {
        g_birkin_g1_eye_uv_vel_x.s = (g_birkin_g1_eye_uv_vel_x.s * 2) / 3;
    }
    if (-g_birkin_g1_eye_uv_acc_y == old_y) {
        g_birkin_g1_eye_uv_vel_y.s = (g_birkin_g1_eye_uv_vel_y.s * 2) / 3;
    }
    if (g_birkin_g1_eye_uv_x == g_birkin_g1_eye_uv_target_x) {
        v = g_birkin_g1_eye_uv_vel_x.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_x = g_birkin_g1_eye_uv_target_x;
            g_birkin_g1_eye_uv_acc_x = 0;
            g_birkin_g1_eye_uv_vel_x.s = 0;
        }
    }
    if (g_birkin_g1_eye_uv_y == g_birkin_g1_eye_uv_target_y) {
        v = g_birkin_g1_eye_uv_vel_y.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_y = g_birkin_g1_eye_uv_target_y;
            g_birkin_g1_eye_uv_acc_y = 0;
            g_birkin_g1_eye_uv_vel_y.s = 0;
        }
    }
    old_x = g_birkin_g1_eye_uv_x;
    old_y = g_birkin_g1_eye_uv_y;
    g_birkin_g1_eye_uv_vel_x.s += g_birkin_g1_eye_uv_acc_x;
    g_birkin_g1_eye_uv_vel_y.s += g_birkin_g1_eye_uv_acc_y;
    g_birkin_g1_eye_uv_x += g_birkin_g1_eye_uv_vel_x.b.lo;
    g_birkin_g1_eye_uv_y += g_birkin_g1_eye_uv_vel_y.b.lo;
    if (g_birkin_g1_eye_uv_x > 20) {
        g_birkin_g1_eye_uv_x = 20;
    }
    if (g_birkin_g1_eye_uv_x < -17) {
        g_birkin_g1_eye_uv_x = -17;
    }
    if (g_birkin_g1_eye_uv_y > 20) {
        g_birkin_g1_eye_uv_y = 20;
    }
    if (g_birkin_g1_eye_uv_y < -17) {
        g_birkin_g1_eye_uv_y = -17;
    }
    dx = g_birkin_g1_eye_uv_x - old_x;
    dy = g_birkin_g1_eye_uv_y - old_y;
    actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g1_step_face_anim(void *arg0, s32 arg1, s32 arg2) {
    S5 sp0 = k_birkin_g1_face_poly_grp_a;
    S3 sp8 = k_birkin_g1_face_poly_grp_b;
    S6 sp10 = k_birkin_g1_face_poly_grp_c;
    u8 temp_a2;
    u8 temp_v1;
    u8 *var_v0;

    var_v0 = (u8 *)(((*(u8 *)((s8 *)(arg0) + (0x2C1))) * 2) + arg2);
    temp_a2 = var_v0[0];
    if (temp_a2 != 0xFF) {
        temp_v1 = var_v0[1];
        if (temp_v1 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
            return;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) -= 1;
            return;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2C0))) = temp_v1;
        (*(u8 *)((s8 *)(arg0) + (0x2C2))) = temp_a2;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) += 1;
    }
}

void birkin_g1_update_eyelid_morph(void *arg0, void *arg1) {
    k_birkin_g1_eyelid_morph_tbl[(*(u8 *)((s8 *)(arg0) + (0x2BC)))](arg0);
}

void birkin_g1_eyelid_idle(void) {

}

void birkin_g1_eyelid_blink(void *arg0, void *arg1) {
    extern s32 actor_rand_u8(void);
    extern s32 morph_anim_eval_part_and_bones();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case 0:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0x1001) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0x1000;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
            g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
        }
        break;
    case 1:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= *(u16 *)((s8 *)arg0 + 0x2BE);
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) < 0) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0;
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            g_birkin_g1_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g1_eyelid_twitch(void *arg0, void *arg1) {
    extern s32 actor_rand_u8(void);
    extern s32 morph_anim_eval_part_and_bones();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case 0:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0xC01) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0xC00;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
        }
        break;
    case 1:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 2;
        }
        break;
    case 2:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) += 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) -= 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
        }
        break;
    }
    g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    morph_anim_eval_part_and_bones(arg0, arg1);
}

s32 birkin_g1_pulse_organ_morph(void *arg0, void *arg1) {
    extern s32 morph_anim_eval_part_and_bones();

    switch (*(u8 *)((u8 *)arg0 + 5)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0x200;
        *(u8 *)((u8 *)arg0 + 5) = 1;
    case 1:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) += *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) > 0x624) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0xC0) {
                *(u8 *)((u8 *)arg0 + 5) = 2;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0xC0;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x180) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x180;
            }
        }
        break;
    case 2:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) += *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) < 0x200) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0x90) {
                *(u8 *)((u8 *)arg0 + 5) = 1;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x100) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        }
        break;
    }
    return morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g1_get_pipe_matrix(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    gte_comp_matrix_asm(temp_s1, temp_s2 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x180, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x2F8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x5E8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x760, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x8D8, arg1);
}
