/* Merged Pure-C TU: ovl30/ovl30_mod_01 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x1];
    u8 f01;
    u8 pad2[0x2];
    u8 f04;
    u8 f05;
    u8 pad6[0x5];
    u8 f0B;
    u8 padC[0x1];
    u8 f0D;
    u8 padE[0x5];
    u8 f13;
} SubWork;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x4];
    s32 f1AC;
    u8 pad1B0[0x68];
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[2];
    u8 val;
} TblEntry;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x104];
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
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part178 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad00[0xE];
            s16 f0E;
        } s;
    } f2B4;
} Work_u1;
typedef struct {
    u8 pad00[0x18324];
    void *f18324;
    u8 pad18328[0xFC];
    void *f18424;
    u8 pad18428[0x19A3C - 0x18428];
    u32 f19A3C;
} GState_u1;
typedef struct {
    u8 pad00[0x126];
    s16 f126;
    u8 pad128[0x50];
} Part;
typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x1E0];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u32 *f214;
    u8 pad218[0x1C];
    Part *f234;
    u8 pad238[0x38];
    s16 f270;
    s16 f272;
    u8 pad274[0x50];
    s8 f2C4;
    s8 f2C5;
    u8 pad2C6[3];
    s8 f2C9;
} Work_u1_2;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad1[0x1F2 - 0x2C];
    s16 f1F2;
} S_800e1130;
typedef struct {
    u8 f0;
    u8 pad1[3];
    u8 f4[2];
} Sub2B4;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u16 f6;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    Sub2B4 f2B4;
} Work_u4;
typedef struct {
    u8 f0;
    u8 pad1[1];
    s16 f2;
    u8 pad4[8];
    s8 fC;
    u8 padD[0xB];
    s8 f18;
    u8 f19;
} Sub2B4_u5;
typedef struct {
    s32 flags;
    u8 pad_04[0x34];
    u8 mtx[0x14];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_z;
    u8 pad_58[8];
    u32 tint_color;
    u8 pad_64[0xC0];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[6];
    s32 gib_param;
    s32 gib_tint;
    u8 pad_138[0x40];
} BirkinG3BodyPart;

typedef struct {
    u8 pad_00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x1BE];
    s16 hp;
} BirkinG3PlayerTarget;

typedef struct {
    u8 pad_00[0x1E9];
    u8 anim_frame;
} BirkinG3GrappleOwner;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_u;
            s16 step_half;
        } h;
        struct {
            u8 routine;
            s8 sub_s;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    s32 header_08;
    s32 header_0C;
    s32 header_10;
    u8 pad_14[0x14];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x144];
    u32 col_flags;
    u8 pad_1B0[0x30];
    s16 vel_z;
    s16 vel_y;
    u8 pad_1E4[4];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            s8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad_1EC[8];
    s16 timer;
    u8 pad_1F6[0x10];
    s8 side_flag;
    union {
        u8 u;
        s8 s;
    } loop_cnt;
    u8 pad_208[0xC];
    u32 *anim_flags_ptr;
    u8 pad_218[0xC];
    u32 motion_ptr_a;
    u32 motion_ptr_b;
    u8 pad_22C[8];
    BirkinG3BodyPart *parts;
    u8 pad_238[0x24];
    u8 render_flags;
    u8 pad_25D[0x11];
    u8 hit_zone;
    u8 status_flags;
    u8 pad_270[0x44];
    s8 combo_flag;
    u8 pad_2B5;
    union {
        u16 u;
        s16 s;
    } turn_val;
    s8 attack_cooldown;
    u8 pad_2B9[4];
    u8 fall_phase;
    u8 pad_2BE[6];
    s8 grapple_flag_a;
    s8 grapple_flag_b;
} BirkinG3Actor;

typedef struct {
    u8 pad0[5];
    s8 f5;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x57];
    Sub2B4_u5 f2B4;
} Work_u5;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
    u8 pad1[0x1BE];
    s16 unk19C72;
} S_800c76b0;
typedef struct {
    u8 pad00[2];
    s16 f02;
    u8 pad04[0x15];
    s8 f19;
} Sub;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x0A];
    s16 f1F6;
    u8 pad1F8[0x0E];
    s8 f206;
    s8 f207;
    u8 pad208[0x54];
    u8 f25C;
    u8 pad25D[0x57];
    Sub sub;
} Work_u8;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState_u1_2;
typedef struct {
    s16 f00;
    s16 f02;
} Entry4;
typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04[8];
    u8 f0C;
    u8 pad0D[6];
    s8 f13;
} Sub2B4_u9;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x9C];
    Sub2B4_u9 f2B4;
} Work_u9;
typedef union {
    s16 s[2];
    u8 b[4];
} Entry30;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u14;
typedef struct {
    u8 pad0[0x5];
    u8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    s32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x57];
    s8 f2B4;
    u8 pad2B5[0x1];
    u16 f2B6;
    s8 f2B8;
    u8 pad2B9[0x14];
    s8 f2CD;
} Work_u14;
typedef struct {
    u8 pad0[5];
    u8 f5;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s8 f2B4;
    u8 pad2B5[3];
    s8 f2B8;
} Work_u16;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GlobalC76B0;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x1BC];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerE1130;
typedef struct {
    u8 pad0[0x60];
    u32 f60;
    u8 pad64[0x114];
} Part178_u1;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1B];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    s16 f2B6;
    u8 pad2B8[5];
    s8 f2BD;
    u8 pad2BE[0xF];
    s8 f2CD;
    s8 f2CE;
    s8 f2CF;
} Work_u22;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0_u23;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x27C];
        u8 *f27C;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} Player;
typedef struct {
    u32 f00;
    u8 pad04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x28 - 8];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x66 - 0x34];
    s16 f66;
    u8 pad68[0x1A2 - 0x68];
    s8 f1A2;
    u8 pad1A3[0x1AA - 0x1A3];
    u16 f1AA;
    u8 pad1AC[0x1E0 - 0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x206 - 0x1EC];
    s8 f206;
    s8 f207;
    u8 pad208[0x214 - 0x208];
    u32 *f214;
    u8 pad218[0x25E - 0x218];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x26F - 0x264];
    u8 f26F;
    u8 pad270[0x2B6 - 0x270];
    s16 f2B6;
    u8 pad2B8[0x2BD - 0x2B8];
    s8 f2BD;
    u8 pad2BE[0x2C7 - 0x2BE];
    u8 f2C7;
    u8 pad2C8[0x2CE - 0x2C8];
    s8 f2CE;
    s8 f2CF;
} Enemy30;
typedef struct {
    u8 pad0[0x19AAA];
    s16 unk19AAA;
    u8 pad1[6];
    s16 unk19AB2;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad1[0x19C72 - 0x19A40];
    s16 f19C72;
} S_800c76b0_u3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 f00;
    u8 pad01[5];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[4];
    s16 f0E;
    s8 f10;
    s8 f11;
    u8 pad12[0xA];
    u8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
} Sub2B4_u4;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xC];
    s16 f1F2;
    u8 pad1F4[0x7A];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4_u4 f2B4;
} Work_u4_2;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19C72 - 0x19A40];
    s16 f19C72;
} GState_u4;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x52];
    s16 f52;
    u8 pad54[0x124];
} Part30;
typedef struct {
    u8 pad0[0x28];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x200];
    Part30 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x69];
    u8 f2D8;
    u8 f2D9;
    s16 f2DA;
} Work30;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    s32 f19AAC;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
} GameState_u4;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u18;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0_u4;
typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad1[6];
    s16 unk32;
} S_800e1130_u4;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry30_u4;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u4;
typedef struct {
    u8 pad00[0x2A];
    s16 x;
    u8 pad2C[6];
    s16 z;
    u8 pad34[0x200];
    Part_u4 *parts;
} Work_u30;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} Entry6;
typedef struct { u8 pad[4]; s8 f4; s8 f5; s8 f6; s8 f7; } D_Struct;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x21C];
    s32 f224;
    s32 f228;
    u8 pad22c[0x24];
    void *f250;
} StructE1130;
typedef struct {
    u8 pad0[0x224];
    s32 f224;
    s32 f228;
} OtherS;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part_u34;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x1C2];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part_u34 *parts;
    u8 pad238[0x37];
    u8 f26F;
} Work_u34;
typedef struct { u8 pad[0x2A]; s16 f2A; u8 pad2[6]; s16 f32; u8 pad3[0x1C0]; s16 f1F4; } D_Struct_u5;
typedef struct {
    u8 pad[0x1F4];
    s16 f1F4;
} StructE1130_u5;
typedef struct {
    s8 b[3];
} Arr3;
typedef struct {
    s8 b[15];
} Arr15;
typedef struct {
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0_u5;

extern u8 k_birkin_g3_fx_part_id_tbl[];
extern void (*k_birkin_g3_main_state_tbl[])(Work *, s32, s32);
extern s8 g_birkin_g3_eye_uv_x;
extern s8 g_birkin_g3_eye_uv_y;
extern s16 g_birkin_g3_eye_uv_vel_x;
extern s16 g_birkin_g3_eye_uv_vel_y;
extern s8 g_birkin_g3_eye_uv_target_x;
extern s8 g_birkin_g3_eye_uv_target_y;
extern s32 k_birkin_g3_ai_state_tbl;
extern s32 k_birkin_g3_mutate_state_tbl;
extern u8 k_birkin_g3_mutate_morph_parts[];
extern u16 k_birkin_g3_zone_turn_yaw_tbl[];
extern void (*k_birkin_g3_claw_slash_tbl[])();
extern s32 k_birkin_g3_combo_attack_tbl;
extern s32 k_birkin_g3_grab_attack_tbl;
extern s32 k_birkin_g3_leap_attack_tbl;
extern s8 k_birkin_g3_leap_zone_target_tbl[];
extern s8 k_birkin_g3_leap_zone_mat_a[];
extern s8 k_birkin_g3_leap_zone_mat_b[];
extern u8 k_birkin_g3_weapon_fx_type_tbl[];
extern u8 k_birkin_g3_hit_zone_part_tbl[];
extern u8 k_birkin_g3_stagger_dmg_hi_hp[];
extern u8 k_birkin_g3_stagger_dmg_lo_hp[];
extern s32 k_gte_identity_mtx;
extern s32 k_birkin_g3_event_state_tbl;
extern void (*k_birkin_g3_pl_hit_state_tbl[])(void *, s32, s32);
extern u8 k_birkin_g3_pinned_part_tbl[];
extern void (*k_birkin_g3_eye_state_tbl[])(s32, void *);
extern s32 g_em_eyeball_tex_slot;
extern Arr3 k_birkin_g3_eye_uv_poly_ids;
extern Arr15 k_birkin_g3_eye_poly_ids;

extern void ik_update_head_yaw_only(Work *, s16);
extern void col_resolve_actor_all(Work *);
extern void col_check_actor_bg(Work *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 blk_path_update_enemy_route();
extern void actor_turn_toward_xz(Work_u9 *, s32, s32, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern void actor_set_defeated_flag(void *);
extern s32 actor_apply_grapple_offset();
extern s32 pad_rumble_add_ramp();
extern s32 morph_anim_eval_part_and_bones();
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 sca_check_actor_collision();
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
s32 birkin_g3_check_attack_range(Work_u4 *arg0);
void birkin_g3_check_turn_needed(void *arg0);
void birkin_g3_try_leap_attack(void *arg0);
void birkin_g3_damage_process(Work_u4_2 *arg0, s32 arg1, s32 arg2);
s32 birkin_g3_damage_recover(s32 arg0, s32 arg1, s32 arg2);
void birkin_g3_update_blood_spray(Work30 *arg0);
s32 birkin_g3_turn_toward_yaw(void *arg0, s32 arg1);
void birkin_g3_player_hit_dispatch(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_player_dead_exec(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_eye_dispatch(s32 arg0, void *arg1);
s32 birkin_g3_eye_add_x(s32 arg0);
s32 birkin_g3_eye_add_y(s32 arg0);
void birkin_g3_update_chest_morph(void *arg0, void *arg1);
void birkin_g3_spawn_part_fx(void *arg0, s32 arg1, u8 arg2);
void birkin_g3_spawn_part_fx_offset(Work_u30 *arg0, u8 arg1, u8 arg2, SVECTOR *arg3);
void birkin_g3_set_player_damage(s32 arg0);
void birkin_g3_set_player_dead(void);
s32 birkin_g3_check_claw_hit(Work_u34 *arg0, s32 arg1);
s32 birkin_g3_apply_slash_hit(void *arg0, s32 arg1);
s32 birkin_g3_apply_combo_hit(void *arg0, s32 arg1);
s32 birkin_g3_check_part_wall(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_update_eye_uv(s32 arg0, s32 arg1);
s32 birkin_g3_set_part_morph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void birkin_g3_update_screen_shake(s32 arg0);

void birkin_g3_main(Work *arg0) {
    extern s32 actor_rand_u8(void);

    extern GState g_game_state;

    SubWork *sub = &arg0->sub;
    s32 dx, dz;

    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (sub->f04 != 0) {
        sub->f04--;
    }
    if (sub->f05 != 0) {
        sub->f05--;
    }
    if (sub->f13 != 0) {
        sub->f13--;
    }
    if (sub->f0B != 0) {
        sub->f0B--;
    }
    k_birkin_g3_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ik_update_head_yaw_only(arg0, arg0->f66);
    if (sub->f01 != 0) {
        sub->f01--;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
    }
    birkin_g3_eye_dispatch(arg0, sub);
    birkin_g3_update_eye_uv(arg0, arg0->f234 + 0x1028);
    birkin_g3_update_chest_morph(arg0, sub);
    birkin_g3_update_blood_spray(arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
    dx = arg0->f28 - arg0->f34;
    if (dx < 0) {
        dx = -dx;
    }
    dz = arg0->f30 - arg0->f38;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 12 && dz < 12 && (arg0->f1AC & 1)) {
        arg0->sub.f0D++;
    } else {
        arg0->sub.f0D = 0;
    }
}

void birkin_g3_init(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;
    extern u16 g_birkin_g3_eye_uv_acc_x;
    extern u16 g_birkin_g3_eye_uv_acc_y;

    extern void skelanim_step_euler_keyframe(Work_u1 *, s32, s32, s32);
    extern GState_u1 g_game_state;

    u32 i;
    Part178 *p;
    void *ex = &arg0->f2B4;

    arg0->f04.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4.w[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->f1F2 = (g_game_state.f19A3C & 0x20) ? 0x2EE : 0x384;
    *(s16 *)((u8 *)ex + 0xE) = 0x28;
    arg0->f00 |= 0x1C000000;
    shadow_alloc_slot(arg0->f208, 0, 0x06400640, 0, arg0->f28);
    arg0->f250 = &g_player_actor;
    arg0->f25D = 3;
    arg0->f25C = 0;
    p = &arg0->f234[3];
    p->f134 = 0x40;
    p->f136 = 0x10;
    p->f138 = 0x100;
    p->f130 = 0;
    p->f132 = 0;
    p->f13A = 0x20;
    p = arg0->f234;
    for (i = 0; i < 0x1D; i++, p++) {
        p->f00 |= 0x8000;
    }
    arg0->f284 = 1;
    arg0->f134 = -0x7D0;
    arg0->f136 = 0x44C;
    arg0->f138 = 0x44C;
    arg0->f13A = 0x7D0;
    arg0->f12C = 0x4B0;
    arg0->f12E = 0x4B0;
    arg0->f28A = 0x384;
    g_birkin_g3_eye_uv_x = 0;
    g_birkin_g3_eye_uv_y = 0;
    g_birkin_g3_eye_uv_vel_x = 0;
    g_birkin_g3_eye_uv_vel_y = 0;
    g_birkin_g3_eye_uv_acc_x = 0;
    g_birkin_g3_eye_uv_acc_y = 0;
    g_birkin_g3_eye_uv_target_x = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    g_birkin_g3_eye_uv_target_y = 0;
    arg0->f1E8 = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    g_game_state.f18324 = birkin_g3_player_hit_dispatch;
    g_game_state.f18424 = birkin_g3_player_dead_exec;
    switch (arg0->f1AA) {
    case 1:
        arg0->f04.b.b1 = 1;
        break;
    case 0x6002:
        arg0->f04.w = 0x04000000;
        break;
    }
    birkin_g3_set_part_morph(arg0, 0xB, 0, 0);
}

void birkin_g3_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&k_birkin_g3_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    (*(u8 *)((s8 *)(temp_s1) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(temp_s1) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x22))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_mutate_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_mutate_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_mutate_setup(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 skelanim_step_euler_keyframe();

    u32 i;
    BirkinG3BodyPart *part;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x212))) = 0xD98;
        (*(s32 *)(arg0)) |= 0x800;
        for (i = 0; i < 8U; i++) {
            birkin_g3_set_part_morph(arg0, k_birkin_g3_mutate_morph_parts[i], 0, 0xFFF);
        }
        for (i = 0x14; i < 0x17U; i++) {
            part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[i];
            part->scale_x = 0x1000;
            part->scale_y = 0;
            part->scale_z = 0x1000;
            part->flags |= 0x400;
        }
        birkin_g3_set_part_morph(arg0, 0xBU, 0, 0xFFF);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

s32 birkin_g3_mutate_walk_in(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_trigger_anim_sfx();

    extern s32 skelanim_step_euler_keyframe();

    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_apply_local_vel_xz(arg0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return actor_trigger_anim_sfx(arg0);
}

s32 birkin_g3_mutate_morph_step(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - arg3;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    return (s32) *(*(u16 **)((s8 *)(arg0) + (0x214)));
}

void birkin_g3_mutate_morph_arms(void *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 0x200;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    birkin_g3_set_part_morph(arg0, 9, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
    birkin_g3_set_part_morph(arg0, 6, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
}

void birkin_g3_mutate_transform(Work_u1_2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_trigger_anim_sfx(Work_u1_2 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u1_2 *);
    extern s32 skelanim_step_euler_keyframe(Work_u1_2 *, s32, s32, s32);

    u32 i;
    s32 val;

    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f270 == 3) {
            arg0->f06.b.b1 = 1;
        }
        break;
    case 1:
        arg0->f06.b.b1 = 2;
        arg0->f2C4 = 1;
        arg0->f2C5 = 1;
        arg0->f1E8.w = 0x05000F00;
        arg0->f1F4 = 0x1F;
        arg0->f206 = 0;
    case 2:
        if (++arg0->f206 & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f1E8.b.b1 = 0;
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b1 = 3;
        }
        break;
    case 3:
        if (++arg0->f206 & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*arg0->f214 & 0x10000) {
            arg0->f06.b.b1 = 4;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 4:
        val = birkin_g3_mutate_morph_step(arg0, arg1, arg2, 0x180);
        birkin_g3_set_part_morph(arg0, 0x11, 0, arg0->f1F4);
        if (++arg0->f206 & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xE00);
        }
        if (val == 2) {
            arg0->f06.b.b1 = 5;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 5:
        val = birkin_g3_mutate_morph_step(arg0, arg1, arg2, 0x100);
        birkin_g3_set_part_morph(arg0, 0xA, 0, arg0->f1F4);
        if (val == 3) {
            arg0->f06.b.b1 = 6;
            arg0->f1F4 = 0xFFF;
            arg0->f1F6 = 0xFFF;
        }
        break;
    case 6:
        if (++arg0->f206 & 1) {
            birkin_g3_set_part_morph(arg0, 9, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 6, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 2, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 3, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x12, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x13, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 9, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 6, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 2, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 3, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 0x12, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 0x13, 0, 0xD00);
        }
        arg0->f1F6 -= 0x100;
        if (arg0->f1F6 < 0) {
            arg0->f06.b.b1 = 7;
            arg0->f1F6 = 0xFFF;
            arg0->f1F4 = 0xFFF;
            arg0->f207 = 4;
            birkin_g3_set_part_morph(arg0, 0xB, 0, 0);
        } else {
            birkin_g3_set_part_morph(arg0, 0xB, 0, arg0->f1F6);
        }
        break;
    case 7:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        arg0->f1F6 -= 0x400;
        if (arg0->f1F6 < 0) {
            arg0->f1F6 = 0;
        }
        birkin_g3_set_part_morph(arg0, 2, 0, arg0->f1F6);
        birkin_g3_set_part_morph(arg0, 3, 0, arg0->f1F6);
        birkin_g3_set_part_morph(arg0, 0x12, 0, arg0->f1F6);
        birkin_g3_set_part_morph(arg0, 0x13, 0, arg0->f1F6);
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--arg0->f207 == 0) {
            arg0->f06.b.b1 = 8;
        }
        break;
    case 8:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x40000) {
            arg0->f06.b.b1 = 9;
        }
        break;
    case 9:
        arg0->f212 += 0x1F4;
        if (arg0->f212 >= 0x1180) {
            arg0->f212 = 0x11FF;
            arg0->f06.b.b1 = 0xA;
        }
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 10:
        arg0->f212 -= 5;
        if (arg0->f212 < 0xFFF) {
            arg0->f212 = 0xFFF;
        }
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xB;
            arg0->f2C9 = 0;
            arg0->f1E8.w = 0x06000F00;
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        break;
    case 11:
        for (i = 0x14; i < 0x17; i++) {
            Part *p = &arg0->f234[i];
            if ((p->f126 += 0x100) >= 0x1000) {
                p->f126 = 0xFFF;
            }
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xC;
            arg0->f1F4 = 0x1E;
        }
        break;
    case 12:
        if (--arg0->f1F4 == 0) {
            arg0->f272 = 1;
            arg0->f06.h = 0x300;
        }
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_mutate_finish(void *arg0) {

    u32 i;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        return;
    }
    *(s16 *)((u8 *)arg0 + 0x1AA) = *(u8 *)((u8 *)arg0 + 0x1AB);
    *(s32 *)arg0 &= ~0x800;
    *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFE;
    for (i = 0; i < 8; i++) {
        birkin_g3_set_part_morph(arg0, k_birkin_g3_mutate_morph_parts[i], 0, 0);
    }
    for (i = 0x14; i < 0x17; i++) {
        u8 *p = *(u8 **)((u8 *)arg0 + 0x234) + i * 0x178;
        *(s32 *)p &= ~0x400;
    }
    *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
    *(s8 *)((u8 *)arg0 + 0x2C5) = 1;
    *(s8 *)((u8 *)arg0 + 5) = 1;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(u8 *)((u8 *)arg0 + 0x26F) &= 0x7F;
}

void birkin_g3_idle_taunt(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        sndmgr_queue_actor_sfx(0xA, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_walk_chase(void *arg0, s32 arg1, s32 arg2) {
    extern s32 blk_path_find_zone_at_pos();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800e1130 g_player_actor;

    S_800e1130 *p = &g_player_actor;
    s32 var_a3;
    s32 var_s1;
    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2B4))) + 1) << 0x18) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
    case 1:
        blk_path_update_enemy_route(arg0, &p->f28, 0, 0);
        var_a3 = 0x18;
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0x1389U) {
            var_a3 = 0x20;
        }
        if (p->f1F2 >= 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) += actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), var_a3);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x2C1))) >= 0x15U) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        {
            u8 idx = blk_path_find_zone_at_pos((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))));
            temp_v1_2 = k_birkin_g3_zone_turn_yaw_tbl[idx];
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x2DU;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = temp_v1_2;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        var_s1 = 0;
        if ((birkin_g3_turn_toward_yaw(arg0, 0x10) != 0) || (temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1, (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0, ((temp_v0 << 0x10) == 0))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if (birkin_g3_check_attack_range(arg0) == -1) {
        sndmgr_queue_actor_sfx(0xA, arg0);
    }
    birkin_g3_check_turn_needed(arg0);
    birkin_g3_try_leap_attack(arg0);
}

s32 birkin_g3_check_attack_range(Work_u4 *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_same_facing_hemi(void *, void *);
    extern u32 actor_rand_u8(void);
    extern Work_u4 g_player_actor;

    Sub2B4 *s0 = &arg0->f2B4;
    Work_u4 *p = &g_player_actor;
    s16 dir;
    u32 range;
    u8 flg;

    dir = actor_calc_turn_step_xz(arg0, p->f28, p->f30, 0x300);
    if (p->f1F2 < 0) {
        return 0;
    }
    if (p->f1F2 < 20 && (actor_same_facing_hemi(arg0, p) & 0xFF) == 0) {
        if (s0->f4[0] == 0 && dir == 0) {
            if (arg0->f28C < 3500) {
                arg0->f5 = 6;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f0 == 0) {
        if (s0->f4[0] != 0 && s0->f4[1] != 0) {
            s0->f4[actor_rand_u8() & 1] = 0;
            return -1;
        }
        if (actor_calc_turn_step_xz(arg0, p->f28, p->f30, 1) >= 0) {
            range = 4000;
            flg = s0->f4[0];
        } else {
            range = 3000;
            flg = s0->f4[1];
        }
        if (flg == 0 && dir == 0) {
            if (arg0->f28C < range) {
                arg0->f5 = 4;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f4[0] == 0 && dir == 0) {
        if (arg0->f28C < 3000) {
            arg0->f5 = 5;
            arg0->f6 = 0;
            return 1;
        }
    }
    return 0;
}

void birkin_g3_turn_in_place(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern Work_u5 g_player_actor;

    Work_u5 *p = &g_player_actor;
    Sub2B4_u5 *s0 = &arg0->f2B4;
    s16 dir;
    s16 r;

    if (arg0->step_state.b.step == 0) {
        arg0->step_state.b.step = 1;
        arg0->f1E8 = ((arg0->f2B4.f0 + 1) << 24) + 0xF00;
        s0->f2 = actor_calc_turn_step_xz(arg0, p->f28, p->f30, 0x40);
        dir = (s0->f2 > 0) ? 1 : -1;
        if (s0->f18 == dir) {
            if (++s0->f19 >= 3) {
                s0->f19 = 0;
                s0->f2 = -s0->f2;
            }
        }
        s0->f18 = dir;
        arg0->f1F4 = 32;
        s0->fC = 0;
        arg0->f25C &= ~1;
    }
    arg0->f66 += s0->f2;
    r = actor_calc_turn_step_xz(arg0, p->f28, p->f30, 0x40);
    if (--arg0->f1F4 == 0 || r == 0 || arg0->f2B4.f2 == 0) {
        arg0->f5 = 2;
        arg0->step_state.half = 0;
        birkin_g3_check_attack_range(arg0);
        birkin_g3_try_leap_attack(arg0);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_check_turn_needed(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8();
    extern S_800c76b0 g_game_state;

    if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1194U) && (g_game_state.unk19C72 >= 0) && (actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400) != 0) && (((0x1558 >> (actor_rand_u8() & 0xF)) & 1) || ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_claw_slash_dispatch(void *arg0) {
    extern s16 k_birkin_g3_claw_hit_part_tbl[][2];

    s32 temp_s1;

    k_birkin_g3_claw_slash_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0);
    do {
        temp_s1 = k_birkin_g3_claw_hit_part_tbl[(*(s16 *)((s8 *)(arg0) + (0x2B6)))][0];
    } while (0);
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        u8 a = temp_s1 + 1;
        birkin_g3_spawn_part_fx(arg0, a, 1);
        birkin_g3_spawn_part_fx(arg0, (temp_s1 + 3) & 0xFF, 1);
        do {
            do {
                do {
                    do {
                        (*(s8 *)((s8 *)(arg0) + (0x207)))--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}

void birkin_g3_claw_slash_start(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(Work_u8 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u8 *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work_u8 *, s32, s32, s32);
    extern GState_u1_2 g_game_state;

    Sub *s;

    arg0->f06 = 1;
    s = &arg0->sub;
    if (arg0->f07 == 0) {
        if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 1) >= 0) {
            s->f02 = 0;
        } else {
            s->f02 = 1;
        }
        arg0->f1F6 = (1 << (actor_rand_u8() & 0xF)) & 0x5A0;
    }
    arg0->f1E8 = ((s->f02 + 7) << 24) + 0xF00;
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->f206 = 0;
    arg0->f207 = 0;
    arg0->f25C |= 1;
    s->f19 = 0;
}

void birkin_g3_claw_slash_swing(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void birkin_g3_check_player_dead(void *arg0);

    extern void actor_apply_local_vel_xz(Work_u9 *, s32);
    extern s32 actor_calc_turn_step_xz(Work_u9 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u9 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(Work_u9 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u9 *);
    extern s32 skelanim_step_euler_keyframe(Work_u9 *, s32, s32, s32);
    extern s32 birkin_g3_check_claw_wall_spark();
    extern Work_u9 g_player_actor;
    extern Entry4 k_birkin_g3_claw_hit_part_tbl[];

    Sub2B4_u9 *sub = &arg0->f2B4;
    Work_u9 *player = &g_player_actor;
    u32 flags;
    s32 flg;

    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        flags = *arg0->f214;
        arg0->f05 = 2;
        arg0->f06.h = 0;
        if (sub->f0C == 0) {
            sub->f04[sub->f02] = (u8)arg0->f206 + 0xA + (actor_rand_u8() & 7);
        }
        birkin_g3_check_turn_needed(arg0);
        birkin_g3_check_player_dead(arg0);
        sub->f0C = 0;
        sub->f13 = ((u8)arg0->f206 * 4) + 0x3C;
    } else {
        flags = *arg0->f214;
        if (arg0->f06.b.b1 == 0 && arg0->f1F6 != 0) {
            flg = 0;
            if (flags & 0x20000) {
                if (actor_calc_turn_step_xz(arg0, player->f28, player->f30, 0x440) != 0) {
                    if (((0x5A0 >> (actor_rand_u8() & 0xF)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    arg0->f06.b.b1 = 1;
                    sub->f0C = 1;
                } else {
                    actor_turn_toward_xz(arg0, player->f28, player->f30, 0x40);
                    arg0->f06.h = 1;
                    sub->f02 ^= 1;
                }
            }
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if ((flags & 0x10000) && arg0->f206 == 0) {
        if (birkin_g3_apply_slash_hit(arg0, sub->f02) != 0) {
            sndmgr_queue_actor_sfx(3, arg0);
            arg0->f206 = 0xF;
            arg0->f207 = 3;
            birkin_g3_spawn_part_fx(&g_player_actor, 8, 0);
        }
    }
    birkin_g3_check_claw_wall_spark(arg0, (k_birkin_g3_claw_hit_part_tbl[sub->f02].f00 + 1) & 0xFF);
}

s32 birkin_g3_check_claw_wall_spark(arg0, arg1)
    void *arg0;

u8 arg1;

{
    u16 temp_v1_2;
    BirkinG3BodyPart *part;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x01000000) {
        if (birkin_g3_check_part_wall(arg0, (u8) arg1, 0x64) != 0) {
            part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[(u8) arg1];
            temp_v1_2 = part->pos_z.u.lo;
            if ((u32) ((part->pos_x.u.lo + 0xE73) & 0xFFFF) < 0x4A9BU) {
                if ((s16) temp_v1_2 >= -0x55EF) {
                    if ((s16) temp_v1_2 < -0x2AF8) {
                        sndmgr_queue_actor_sfx(5, arg0);
                        birkin_g3_spawn_part_fx(arg0, (u8) (arg1 - 1), 6);
                        birkin_g3_spawn_part_fx(arg0, (u8) arg1, 6);
                        birkin_g3_spawn_part_fx(arg0, (u8) (arg1 + 1), 6);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
    }
    return 0;
}

void birkin_g3_claw_slash_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern Entry30 k_birkin_g3_claw_hit_part_tbl[];

    s32 temp_a1;
    s16 temp_s0;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        temp_a1 = (*(s16 *)((s8 *)(temp_s2) + (2)));
        if (temp_a1 == 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x072E0F00;
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08260F00;
        }
        temp_s0 = k_birkin_g3_claw_hit_part_tbl[temp_a1].s[0];
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 1) & 0xFF, 6);
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 2) & 0xFF, 6);
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 3) & 0xFF, 6);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(((unsigned char *)(temp_s2) + (*(s16 *)((s8 *)(temp_s2) + (2))))) + (4))) = 0x1E;
        birkin_g3_check_turn_needed(arg0);
        (*(s8 *)((s8 *)(temp_s2) + (0xC))) = 0;
    }
}

void birkin_g3_check_player_dead(void *arg0) {
    extern S_800c76b0_u12 g_game_state;

    if (g_game_state.f19C72 < 0) {
        *(s8 *)((u8 *)arg0 + 5) = 1;
        *(s16 *)((u8 *)arg0 + 6) = 0;
        *(s32 *)arg0 |= 0x4A;
    }
}

void birkin_g3_combo_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_combo_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_combo_lunge(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u14 *, s32);
    extern u16 actor_calc_turn_step_xz(Work_u14 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u14 *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(Work_u14 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u14 *);
    extern s32 skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern s32 birkin_g3_apply_combo_hit(void *, s32);
    extern GState_u14 g_game_state;

    switch (arg0->f06.b.b1) {
    case 0:
        arg0->f06.b.b1 = 1;
        arg0->f1E8 = 0x09000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f2B6 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f66 += arg0->f2B6;
        if ((*arg0->f214 & 0x70000) && birkin_g3_apply_combo_hit(arg0, 3) != 0) {
            sndmgr_queue_actor_sfx(0xD, arg0);
            arg0->f06.s = 0x100;
        } else if (*arg0->f214 & 0x80000) {
            arg0->f06.b.b1 = 2;
            arg0->f1E8 = 0x0C000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.s = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 0x1E;
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_combo_flurry(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 birkin_g3_check_claw_wall_spark();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern s32 birkin_g3_apply_combo_hit(void *, s32);
    extern Entry30 k_birkin_g3_claw_hit_part_tbl[];

    s32 var_a0;
    s32 temp_s0_2;
    s32 var_a1;
    s8 temp_a0;
    u32 temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 4;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    temp_s0 = *(*(u16 **)((s8 *)(arg0) + (0x214))) & 7;
    if ((temp_s0 != 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) != temp_s0) && (birkin_g3_apply_combo_hit(arg0, temp_s0 - 1) != 0)) {
        var_a0 = 0xD;
        if (temp_s0 < 3U) {
            var_a0 = 3;
        }
        sndmgr_queue_actor_sfx(var_a0, arg0);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) temp_s0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
        temp_s0_2 = k_birkin_g3_claw_hit_part_tbl[temp_a0 - 1].s[0];
        if (temp_a0 < 3) {
            birkin_g3_spawn_part_fx(arg0, (temp_s0_2 + 1) & 0xFF, 1);
            birkin_g3_spawn_part_fx(arg0, (temp_s0_2 + 3) & 0xFF, 1);
        } else {
            birkin_g3_spawn_part_fx(arg0, temp_s0_2 & 0xFF, 1);
        }
        (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) - 1);
    }
    birkin_g3_check_claw_wall_spark(arg0, (k_birkin_g3_claw_hit_part_tbl[(*(s8 *)((s8 *)(arg0) + (0x206)))].b[1] + 1) & 0xFF);
}

void birkin_g3_combo_recover(Work_u16 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->step_state.b.sub_step) {
    case 0:
        arg0->step_state.b.sub_step = 1;
        arg0->f1E8 = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(11, arg0);
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->step_state.b.sub_step = 2;
            arg0->f1F4 = 31;
            arg0->f1E8 = 0x3F00;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F4 == 0) {
            arg0->f5 = 2;
            arg0->step_state.half = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 60;
            birkin_g3_check_player_dead(arg0);
        }
        break;
    }
}

void birkin_g3_grab_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_grab_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_grab_attempt(BirkinG3Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(void *, void *);
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern s32 g_player_actor;

    BirkinG3PlayerTarget *pl = (BirkinG3PlayerTarget *)&g_player_actor;

    switch (arg0->state.b.sub_step) {
    case 0:
        arg0->state.b.sub_step = 1;
        arg0->anim.word = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->render_flags |= 1;
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.sub_step = 2;
            arg0->turn_val.u = 0;
            if (actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 0x40) != 0) {
                arg0->turn_val.u = actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 0x10);
            }
        }
        break;
    case 2:
        arg0->state.b.sub_step = 3;
        arg0->anim.word = 0x0B000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        arg0->yaw += arg0->turn_val.u;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*arg0->anim_flags_ptr & 0x10000) && (birkin_g3_check_claw_hit(arg0, 4) != 0)) {
            if (pl->hp < 0x14) {
                if (!(actor_same_facing_hemi(arg0, pl) & 0xFF)) {
                    arg0->state.h.step_half = 0x100;
                    sndmgr_queue_actor_sfx(4, arg0);
                    return;
                }
            }
            if (pl_apply_damage(0xA, 0) != 2) {
                birkin_g3_set_player_damage(actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_dead();
            }
            sndmgr_queue_actor_sfx(0xD, arg0);
            birkin_g3_spawn_part_fx(arg0, 6, 1);
        }
        if (*arg0->anim_flags_ptr & 0x20000) {
            arg0->state.b.sub_step = 4;
        }
        break;
    case 4:
        arg0->state.b.sub_step = 5;
        arg0->anim.word = 0x0C000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 5:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.sub_s = 2;
            arg0->state.h.step_half = 0;
            arg0->combo_flag = 0;
            arg0->attack_cooldown = 0x3C;
            sndmgr_queue_actor_sfx(0xA, arg0);
            birkin_g3_check_player_dead(arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g3_grab_execute(u8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(void *);
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern GlobalC76B0 g_game_state;
    extern PlayerE1130 g_player_actor;

    BirkinG3Actor *actor = (BirkinG3Actor *)arg0;
    u32 flags;
    u32 i;

    if (actor->state.b.sub_step == 0) {
        actor->flags |= 2;
        actor->status_flags |= 0x80;
        actor->state.b.sub_step = 1;
        g_player_actor.f250 = actor;
        g_player_actor.f224 = actor->motion_ptr_a;
        g_player_actor.f04 = 0x06000000;
        g_player_actor.f228 = actor->motion_ptr_b;
        g_player_actor.f26F |= 0x80;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_actor.f66 = actor->yaw + 0x800;
        g_player_actor.f00 |= 0x4A;
        actor->grapple_flag_a = 1;
        actor->grapple_flag_b = 1;
        actor->parts[6].tint_color = 0xF0F3F;
        g_game_state.f19A3C |= 0x04000100;
    }
    actor_extract_anim_root_delta(actor, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100) != 0) {
        actor->state.h.step_half = 0x200;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    flags = *actor->anim_flags_ptr;
    if (flags & 0x100000) {
        if ((0x5FFA >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(actor, 6, actor_rand_u8() & 1);
        }
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(actor, 6, 9);
        }
    }
    if (flags & 0x400000) {
        for (i = 0xE; i < 0x11; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
        for (i = 0x14; i < 0x17; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
    }
    if (flags & 0x200000) {
        birkin_g3_spawn_part_fx(arg0, 0xF, 1);
        birkin_g3_spawn_part_fx(arg0, 0x15, 1);
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(arg0, 0xE, 0);
            birkin_g3_spawn_part_fx(arg0, 0x10, 0);
            birkin_g3_spawn_part_fx(arg0, 0x14, 0);
            birkin_g3_spawn_part_fx(arg0, 0x16, 0);
        }
    }
}

void birkin_g3_grab_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xA, arg0);
        return;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xFF00;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0xF);
        return;
    }
}

void birkin_g3_leap_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_leap_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_leap_ascend(Work_u22 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, Work_u22 *);
    extern s32 skelanim_step_euler_keyframe(Work_u22 *, s32, s32, s32);
    extern s32 birkin_g3_turn_toward_yaw(void *, s32);

    s32 dx, dz;

    switch (arg0->f04.b.b3) {
    case 0:
        dx = 0x1388 - arg0->f28;
        dz = -0x40D8 - arg0->f30;
        {
            s32 dist2 = dx * dx + dz * dz;
            arg0->f04.b.b3 = 1;
            arg0->f1E8 = 0x0D000F00;
            arg0->f1E0 = gte_sqrt_u32(dist2) / 17;
        }
        arg0->f1E2 = -0x54A;
        arg0->f1E4 = 0;
        arg0->f2B6 = actor_atan2_xz((s16)arg0->f28, (s16)arg0->f30, 0x1388, -0x40D8);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
    case 1:
        birkin_g3_turn_toward_yaw(arg0, 0x80);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x10000) {
            arg0->f04.b.b3 = 2;
            arg0->f2BD = 1;
            arg0->f207 = 0;
            arg0->f00 |= 8;
            arg0->f26F |= 0x80;
            sndmgr_queue_actor_sfx(6, arg0);
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    case 2:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->f207 == 0 && skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f207 = 1;
            arg0->f00 |= 0x400;
        }
        arg0->f1E2 += 0x50;
        if (arg0->f1E2 >= 0 && arg0->f2C >= -0x1770) {
            arg0->f04.h.h2 = 0x100;
            arg0->f28 = 0x1388;
            arg0->f2C = -0x1770;
            arg0->f30 = -0x40D8;
            sndmgr_queue_actor_sfx(7, arg0);
            arg0->f2CF = 0x1C;
            arg0->f2CE = 7;
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    }
    arg0->f1A2 = arg0->f2C / 1800;
}

void birkin_g3_leap_perch_wait(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0_u23 g_game_state;

    s32 dx;
    s32 dz;
    s32 v;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        dx = 0x1388 - g_game_state.f_19AA8;
        dz = -0x40D8 - g_game_state.f_19AB0;
        *(u16 *)((u8 *)arg0 + 0x1F4) = gte_sqrt_u32(dx * dx + dz * dz) >> 4;
        *(u16 *)((u8 *)arg0 + 0x1AA) |= 0x4400;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    v = *(s16 *)((u8 *)arg0 + 0x1E0);
    if (v < 0) {
        v = -v;
    }
    *(s16 *)((u8 *)arg0 + 0x1F4) -= v;
    if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}

void birkin_g3_leap_drop_slam(Enemy30 *arg0, s32 arg1, s32 arg2) {
    extern Player g_player_actor;
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(void *);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern s32 birkin_g3_check_claw_wall_spark(void *, s32);
    extern void birkin_g3_check_player_dead(void *);

    extern s32 blk_path_find_zone_at_pos(s32, s32);
    extern GameState g_game_state;

    s16 *p;
    s32 dx, dz;
    Player *pl = &g_player_actor;
    s8 *tbl;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8 = 0x0D000F00;
        tbl = k_birkin_g3_leap_zone_target_tbl;
        {
            s32 idx = tbl[blk_path_find_zone_at_pos(pl->f2A, pl->f32) & 0xFF];
            p = (s16 *)(*(u8 **)(g_game_state.s18000.f27C + 0x38) + idx * 0xC + 4);
        }
        arg0->f260 = (p[0] + p[2]) >> 1;
        arg0->f262 = (p[1] + p[3]) >> 1;
        dx = arg0->f260 - arg0->f28;
        dz = arg0->f262 - arg0->f30;
        arg0->f1E0 = gte_sqrt_u32(dx * dx + dz * dz) / 22;
        arg0->f1E2 = -0x354;
        arg0->f1E4 = 0;
        arg0->f66 = arg0->f2B6 = actor_atan2_xz(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), arg0->f260, arg0->f262);
        arg0->f00 |= 4;
        /* fallthrough */
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x10000) {
            arg0->f07 = 2;
            arg0->f207 = 0;
            sndmgr_queue_actor_sfx(6, arg0);
        }
        break;
    case 2:
        actor_apply_local_vel_yz(arg0, arg0->f2B6 - arg0->f66, 0);
        if (arg0->f207 == 0) {
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->f207 = 1;
            }
        }
        {
            s16 v = arg0->f1E2 + 0x50;
            arg0->f1E2 = v;
            arg0->f1A2 = arg0->f2C / 1800;
            if (v >= 0x354 && arg0->f1E0 != 0) {
                arg0->f1E0 = 0;
                arg0->f00 &= ~0x40C;
                arg0->f66 = actor_atan2_xz(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), pl->f2A, pl->f32);
                arg0->f1AA &= 0xBBFF;
            }
        }
        if (arg0->f2C + 0xC8 >= arg0->f25E) {
            arg0->f07 = 3;
            arg0->f1E8 = 0x0E000300;
            arg0->f206 = 1;
            arg0->f2BD = 0;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            arg0->f28 = arg0->f260;
            arg0->f2C = arg0->f25E;
            arg0->f1A2 = 0;
            arg0->f207 = 0;
            arg0->f30 = arg0->f262;
            arg0->f26F &= 0x7F;
            arg0->f1AA &= 0xBBFF;
            pad_rumble_add_large(8, 0x8C, 0);
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2BD = 0;
            arg0->f05 = 2;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            arg0->f2C7 = 0x3C;
            if ((0x57EA >> (actor_rand_u8() & 0xF)) & 1) {
                arg0->f2C7 += 0x3C;
            }
            birkin_g3_check_player_dead(arg0);
        }
        actor_trigger_anim_sfx(arg0);
        if ((*arg0->f214 & 0x10000) && (arg0->f206 == 0) && (birkin_g3_apply_slash_hit(arg0, 0) != 0)) {
            arg0->f206 = 1;
            arg0->f207 = 3;
            sndmgr_queue_actor_sfx(3, arg0);
            birkin_g3_spawn_part_fx(&g_player_actor, 8, 0);
        }
        if (*arg0->f214 & 0x08000000) {
            arg0->f2CF = 0x1D;
            arg0->f2CE = 7;
        }
        birkin_g3_check_claw_wall_spark(arg0, 0xE);
        if (arg0->f207 != 0) {
            birkin_g3_spawn_part_fx(arg0, 0xE, 1);
            birkin_g3_spawn_part_fx(arg0, 0x10, 1);
            arg0->f207--;
        }
        break;
    }
}

s32 birkin_g3_check_leap_zone(void *arg0, s32 arg1) {
    extern s32 blk_path_find_zone_at_pos();
    extern S_800c76b0_u2 g_game_state;

    s8 *var_a0;
    s32 temp_s0;
    s32 temp_v1;

    temp_s0 = blk_path_find_zone_at_pos(g_game_state.unk19AAA, g_game_state.unk19AB2) & 0xFF;
    temp_v1 = blk_path_find_zone_at_pos((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) & 0xFF;
    if (arg1 == 0) {
        var_a0 = k_birkin_g3_leap_zone_mat_a;
    } else {
        var_a0 = k_birkin_g3_leap_zone_mat_b;
    }
    return (var_a0 + (temp_v1 * 0xB))[temp_s0];
}

void birkin_g3_try_leap_attack(void *arg0) {
    extern S_800c76b0_u3 g_game_state;
    extern s32 actor_rand_u8(void);

    u32 var_v1;

    if (g_game_state.f19C72 >= 0) {
        var_v1 = 0x1C2;
        if (g_game_state.f19A3C & 0x20) {
            var_v1 = 0x177;
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) && (birkin_g3_check_leap_zone(arg0, (u32) (*(s16 *)((s8 *)(arg0) + (0x1F2))) < var_v1) == 0) && ((0x1A0 >> (actor_rand_u8() & 0xF)) & 1)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
}

void birkin_g3_stagger_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern f32 sndmgr_queue_actor_sfx();

    u8 *temp_s3 = (u8 *)arg0 + 0x2B4;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x04000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xA, arg0);
        return;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((u8 *)arg0 + 0x214)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x26F)) &= 0x7F;
            if (birkin_g3_check_leap_zone(arg0, 1) == 0) {
                temp_s3[0x1C] = 0;
                (*(s32 *)((u8 *)arg0 + 4)) = 0x01070000;
            } else {
                (*(u16 *)((u8 *)arg0 + 6)) = 0x200;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
            temp_s3[0x1C] = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g3_enrage_roar(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern void sndmgr_queue_actor_sfx();

    u8 *p = (u8 *)arg0 + 0x2B4;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xB, arg0);
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        p[0x1C] = 0;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void birkin_g3_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        birkin_g3_damage_process(arg0, arg1, arg2);
    } else {
        birkin_g3_damage_recover((s32)arg0, arg1, arg2);
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_damage_process(Work_u4_2 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, Work_u4_2 *);
    extern GState_u4 g_game_state;
    extern void (*k_birkin_g3_hit_fx_weapon_tbl[])(Work_u4_2 *, s32, s32);

    SVECTOR sv;
    Sub2B4_u4 *sub = &arg0->f2B4;

    k_birkin_g3_hit_fx_weapon_tbl[arg0->f04.b.b1 - 1](arg0, arg1, arg2);
    sub->f10 = 2;
    sub->f11 = 0;
    if (arg0->f04.b.b1 != 0x10) {
        sndmgr_queue_actor_sfx(2, arg0);
    }
    if (arg0->f04.b.b1 != 1) {
        u8 a = k_birkin_g3_hit_zone_part_tbl[(u8)(arg0->f26E % 3)];
        u8 b = k_birkin_g3_weapon_fx_type_tbl[arg0->f04.b.b1 - 1];
        sv.vx = 0x12C;
        sv.vy = 0;
        sv.vz = 0;
        birkin_g3_spawn_part_fx_offset(arg0, a, b, &sv);
        sv.vx = -0x64;
        birkin_g3_spawn_part_fx_offset(arg0, a, b, &sv);
    }
    if (g_game_state.f19C72 < 0x14) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    if (sub->f09 != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    if (sub->f1C != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    {
        s32 thresh = (g_game_state.f19A3C & 0x20) ? 0x1F4 : 0x258;
        if (arg0->f1F2 >= thresh) {
            sub->f0E -= k_birkin_g3_stagger_dmg_hi_hp[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                sub->f1C = 1;
                arg0->f04.w = 0x01080000;
                arg0->f1E0 = sub->f1E;
                arg0->f1E2 = sub->f20;
                arg0->f1E4 = sub->f22;
                sub->f06 = arg0->f04.b.b1;
                sub->f07 = arg0->f04.b.b2;
                sub->f08 = arg0->f04.b.b3;
                return;
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            birkin_g3_ai_dispatch(arg0, arg1, arg2);
            return;
        } else {
            sub->f0E -= k_birkin_g3_stagger_dmg_lo_hp[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                if (arg0->f2B4.f00 == 0) {
                    sub->f1C = 1;
                    arg0->f04.w = 0x01090000;
                    arg0->f1E0 = sub->f1E;
                    arg0->f1E2 = sub->f20;
                    arg0->f1E4 = sub->f22;
                    sub->f06 = arg0->f04.b.b1;
                    sub->f07 = arg0->f04.b.b2;
                    sub->f08 = arg0->f04.b.b3;
                    return;
                }
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            birkin_g3_ai_dispatch(arg0, arg1, arg2);
            return;
        }
    }
}

s32 birkin_g3_damage_recover(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s3;

    temp_s3 = arg0 + 0x2B4;
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(u8 *)((s8 *)(temp_s3) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s3) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s3) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    }
    return actor_apply_local_vel_xz(arg0, 0);
}

void birkin_g3_hit_fx_noop(void) {

}

void birkin_g3_hit_fx_shotgun(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 1;
}

void birkin_g3_hit_fx_bullet(void *arg0) {
    extern s32 actor_rand_u8(void);

    u8 *p = k_birkin_g3_fx_part_id_tbl;
    u32 r = actor_rand_u8() & 3;
    u32 idx = ((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) * 4) + r;
    birkin_g3_spawn_part_fx(
        arg0,
        p[idx],
        k_birkin_g3_weapon_fx_type_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]
    );
}

void birkin_g3_hit_fx_heavy(void *arg0) {
    extern s32 actor_rand_u8();

    s32 temp_s3;
    u32 var_s0;
    u32 var_s1;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_a1 == 0x10) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BF))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0x1EU;
            goto spawn_heavy_fx;
        }
    } else {
spawn_heavy_fx:
        temp_s3 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
        if ((temp_a1 == 0xA) || (var_s1 = 3, (temp_a1 == 0x10))) {
            var_s1 = 6;
        }
        var_s0 = 0;
        if (var_s1 != 0) {
            do {
                var_s0 += 1;
                birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(temp_s3 + (actor_rand_u8() & 0xFF)) & 7], 2);
            } while (var_s0 < var_s1);
        }
    }
}

void birkin_g3_hit_fx_acid(void *arg0) {
    extern s32 actor_rand_u8();

    s32 temp_s1;
    u32 i;

    temp_s1 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 2) {
        for (i = 0; i < 3U; i++) {
            birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[temp_s1 + (actor_rand_u8() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4U; i++) {
            birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[temp_s1 + (actor_rand_u8() & 7)], 5);
        }
    }
}

void birkin_g3_hit_fx_rocket(void *arg0) {
    extern s32 actor_rand_u8();

    if (*(u8 *)((u8 *)arg0 + 4) == 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0xF;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
    } else {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0x2D;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 8);
    }
}

void birkin_g3_update_blood_spray(Work30 *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR *);
    extern GameState_u4 g_game_state;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (arg0->f2D8) {
    case 0:
        break;
    case 1:
        arg0->f2D8 = 2;
        arg0->f2D9 = 0;
        arg0->f2DA = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
    case 2:
        sv0.vx = 0;
        ang = arg0->f2DA;
        sv0.vz = 0;
        sv0.vy = ang;
        gte_rot_matrix_yxz(&sv0, &mtx);
        sv0.vx = -(arg0->f2D9 * 100);
        sv0.vy = 200;
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv1);

        sv0.vx = -100;
        sv0.vy = -500;
        sv0.vz = 0;
        if ((u8)(arg0->f26E % 3) == 0) {
            sv0.vy = 500;
        }
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv2);

        {
            Part30 *p = arg0->f234;
            sv0.vx = arg0->f28.h.lo + sv1.vx;
            sv0.vy = p[9].f52 + sv1.vy;
            sv0.vz = arg0->f30.h.lo + sv1.vz;
        }
        esp_spawn_basic(((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->f2D9++;

        sv0.vx = (sv2.vx + (arg0->f28.h.lo + sv1.vx)) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (sv2.vz + (arg0->f30.h.lo + sv1.vz)) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (arg0->f2D9 == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &sv0);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 2;
        esp_spawn_basic(((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 4;
        esp_spawn_basic(((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = arg0->f30.h.lo + sv1.vz + sv2.vz * 6;
        esp_spawn_basic(((0x65C - (arg0->f2D9 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x1E)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (arg0->f2D9++ >= 0x11) {
            arg0->f2D8 = 0;
        }
        break;
    }
}

s32 birkin_g3_turn_toward_yaw(void *arg0, s32 arg1) {
    s16 temp_a3;
    s32 var_a2;
    s16 var_t0;
    s32 var_v0;
    u16 temp_t1;
    s32 cur;
    s32 step;

    temp_t1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a3 = (*(u16 *)((s8 *)(arg0) + (0x2B6))) - (temp_t1 & 0xFFF);
    var_t0 = temp_a3;
    var_a2 = temp_a3;
    if (temp_a3 < 0) {
        var_a2 = -temp_a3;
    }
    step = (s16)arg1;
    if (var_a2 >= step) {
        var_v0 = temp_a3;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 >= 0x800) {
            var_t0 = -temp_a3;
        }
        cur = (s16)temp_t1;
        if (var_t0 > 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur + step;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur - step;
        }
        return 0;
    }
    return 1;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
void birkin_g3_death_sequence(BirkinG3Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 blk_path_find_zone_at_pos();

    extern s32 actor_apply_local_vel_xz(void *, s32);
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 actor_trigger_anim_sfx(void *);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void (*k_birkin_g3_hit_fx_weapon_tbl[])(BirkinG3Actor *, s32, s32);

    switch (arg0->state.b.step) {
    case 0: {
        s32 idx;
        u16 val;
        arg0->state.b.step = 1;
        arg0->anim.word = 0x04000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        idx = blk_path_find_zone_at_pos(arg0->pos_x_lo, arg0->pos_z_lo);
        val = k_birkin_g3_zone_turn_yaw_tbl[idx & 0xFF];
        arg0->timer = 0x2D;
        arg0->loop_cnt.u = 2;
        arg0->turn_val.u = val;
        arg0->side_flag = (val & 0x3FF) != 0;
        k_birkin_g3_hit_fx_weapon_tbl[(s32)arg0->state.h.sub_u - 1](arg0, arg1, arg2);
        arg0->fall_phase = 0;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->render_flags |= 1;
        break;
    }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.step = 2;
            arg0->anim.word = 0x02000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            arg0->flags |= 4;
        } else {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 2: {
        s32 diff, ad;
        birkin_g3_turn_toward_yaw(arg0, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        diff = arg0->turn_val.s - (arg0->yaw & 0xFFF);
        if ((arg0->col_flags & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = arg0->state.word; s32 t1 = arg0->header_08; s32 t2 = arg0->header_0C; s32 t3 = arg0->header_10; arg0->anim.word = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < 0x400)) {
            arg0->state.b.step = 3;
            arg0->anim.word = 0x11000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            sndmgr_queue_actor_sfx(0xC, arg0);
        } else {
            actor_trigger_anim_sfx(arg0);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
    case 3:
        birkin_g3_turn_toward_yaw(arg0, 0x18);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.step = 4;
            arg0->anim.word = 0x12000F00;
        }
        break;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim.b.blend = 0xF;
        }
        if (*arg0->anim_flags_ptr & 0x10000) {
            if (--arg0->loop_cnt.s == 0) {
                arg0->state.b.step = 5;
                arg0->anim.word = 0x13000F00;
                arg0->flags |= 0x4A;
            }
        }
        break;
    case 5:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.step = 6;
            arg0->vel_z = 0xDC;
            arg0->vel_y = -0x3E8;
            arg0->loop_cnt.u = 0;
            arg0->fall_phase = 1;
            arg0->flags |= 0x400;
        }
        break;
    case 6: {
        s32 lim;
        if (arg0->loop_cnt.s == 0) {
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->loop_cnt.u = 1;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0xA0;
        lim = (arg0->side_flag != 0) ? -0x5DC : -0x640;
        if (arg0->vel_y > 0 && lim < arg0->pos_y) {
            arg0->state.b.step = 7;
            arg0->pos_y = lim;
            arg0->anim.word = 0x0F000100;
            sndmgr_queue_actor_sfx((arg0->side_flag != 0) ? 9 : 8, arg0);
        }
        break;
    }
    case 7:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x800) != 0) {
            arg0->state.b.step = 8;
            arg0->vel_y = -0x384;
            arg0->anim.word = 0x14000300;
            sndmgr_queue_actor_sfx(6, arg0);
            actor_set_defeated_flag(arg0);
        }
        break;
    case 8:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0xA0;
        if (arg0->vel_y >= 0) {
            arg0->state.b.step = 9;
            sndmgr_queue_actor_sfx(0xE, arg0);
        }
        break;
    case 9:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.b.step = 0xA;
        }
        break;
    case 10:
        arg0->pos_y -= 0xB4;
        if (arg0->pos_y < -0x32C8) {
            arg0->state.b.step = 0xB;
        }
        break;
    case 11:
        arg0->state.b.step = 0xC;
        break;
    }
    if (arg0->state.b.step < 0xCU) {
        if (arg0->fall_phase == 0) {
            if ((0x8000 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(arg0, k_birkin_g3_hit_zone_part_tbl[arg0->hit_zone % 3U], 0);
            }
        } else if (arg0->pos_y >= -0x270F && ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1)) {
            birkin_g3_spawn_part_fx(arg0, 1, 9);
            if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(arg0, 2, 9);
            }
        }
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_event_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g3_event_perch_wait(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2C4))) = 1;
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x10130F00;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)(arg0)) |= 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_event_drop_in(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v1_2;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0x2EE;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        *(s8 *)((u8 *)arg0 + 0x207) = 0;
        *(s32 *)arg0 &= ~0x400;
    case 1:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0x3B6) >= *(s16 *)((u8 *)arg0 + 0x25E) && *(s8 *)((u8 *)arg0 + 0x207) == 0) {
            sndmgr_queue_actor_sfx(8, arg0);
            *(s8 *)((u8 *)arg0 + 0x207) = 1;
            *(s8 *)((u8 *)arg0 + 0x2CF) = 0x1D;
            *(s8 *)((u8 *)arg0 + 0x2CE) = 0xA;
        }
        temp_v1_2 = *(s16 *)((u8 *)arg0 + 0x25E);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0xC8) >= temp_v1_2) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0E000000;
            *(s32 *)((u8 *)arg0 + 0x2C) = temp_v1_2;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 3:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((u8 *)arg0 + 0x270) == 2) {
            *(s8 *)((u8 *)arg0 + 5) = 2;
            *(u16 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_slash(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s16 k_birkin_g3_claw_hit_part_tbl;

    s32 temp_s1;
    s32 a1;
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        *(s8 *)((s8 *)arg0 + 5) = 3;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if ((**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) && (*(u8 *)((s8 *)arg0 + 7) == 0)) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        sndmgr_queue_actor_sfx(3, arg0);
        *(s8 *)((s8 *)arg0 + 0x207) = 0xF;
    }
    temp_s1 = k_birkin_g3_claw_hit_part_tbl;
    a1 = temp_s1 + 1;
    if (*(s8 *)((s8 *)arg0 + 0x207) != 0) {
        birkin_g3_spawn_part_fx(arg0, a1 & 0xFF, 1);
        birkin_g3_spawn_part_fx(arg0, (temp_s1 + 3) & 0xFF, 1);
        *(s8 *)((s8 *)arg0 + 0x207) -= 1;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_leap_away(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x2EE;
        
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 3) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000F00;
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2BD))) = 1;
            sndmgr_queue_actor_sfx(6, arg0);
        }
        break;
    case 3:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (((*(s8 *)((s8 *)(arg0) + (0x207))) == 0) && (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0)) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 1;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x400);
        }
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) < -0x2328) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_idle_end(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 1;
}

void birkin_g3_player_hit_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_birkin_g3_pl_hit_state_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg2, arg1);
}

void birkin_g3_player_hit_knockback(Work_u18 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u18 *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(Work_u18 *, s32, s32, s32);

    s32 s2 = arg0->f1A4;
    s32 s1 = arg0->f218;
    s32 a0;

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E0 = 600;
        a0 = ((u8 *)arg0)[5];
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f25C |= 1;
        arg0->f1E8 = ((a0 + 3) << 24) + 0xF00;
        if (a0 == 0) {
            arg0->f1F4 = 0x800;
        } else {
            arg0->f1F4 = 0;
        }
        sndmgr_queue_sfx_3d((((a0 & 1) + 1) << 16) | 0x04000001, &arg0->f28);
    case 1:
        if (skelanim_step_euler_keyframe(arg0, s2, s1, 0x100) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C &= ~1;
            arg0->f26F &= ~0x80;
        }
        actor_apply_local_vel_xz(arg0, arg0->f1F4 - arg0->rot_y);
        arg0->f1E0 -= 90;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    }
}

void birkin_g3_player_hit_pinned(void *arg0) {
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;
    void *temp_a0;
    u8 *temp_v1_2;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x1A4)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x218)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        if (skelanim_step_euler_keyframe(arg0, temp_a1, temp_a2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            return;
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((((*(u8 *)((s8 *)(arg0) + (5))) + 1) << 0x18) + 0xF00);
        skelanim_step_euler_keyframe(arg0, temp_a1, temp_a2, 0x100);
        sndmgr_queue_sfx_3d((((*(s16 *)((s8 *)(arg0) + (0x1F4))) + 1) << 0x10) | 0x04000001, (u8 *)arg0 + 0x28);
    }
    temp_a0 = (*(void **)((s8 *)(arg0) + (0x250)));
    temp_v1 = ((u32) *(*(u32 **)((s8 *)(temp_a0) + (0x214))) >> 0x14) & 0xF;
    if (temp_v1 != 0) {
        BirkinG3BodyPart *part = &(*(BirkinG3BodyPart **)((s8 *)(temp_a0) + (0x234)))[k_birkin_g3_pinned_part_tbl[temp_v1 - 1]];
        (*(s32 *)((s8 *)(arg0) + (0x28))) = part->pos_x.w;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = part->pos_z.w;
    }
}

void birkin_g3_player_dead_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();

    extern s32 skelanim_step_euler_keyframe();

    BirkinG3GrappleOwner *p250;
    u32 i;
    BirkinG3BodyPart *parts;
    BirkinG3BodyPart *part;
    p250 = *(BirkinG3GrappleOwner **)((s8 *)arg0 + 0x250);
    switch (*(u8 *)((s8 *)arg0 + 5)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
        *(u8 *)((s8 *)arg0 + 0x25C) |= 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((p250->anim_frame - 1) << 0x10) + 0x06000F00;
        pad_rumble_add_small(8, 0);
        pad_rumble_add_large(0x14, 0xFA, 4);
        pad_rumble_add_ramp(0x23, 0xFA, 0x3C, 0x18);
        pad_rumble_add_small(3, 0x1E);
        pad_rumble_add_small(2, 0x28);
        pad_rumble_add_small(3, 0x3C);
        pad_rumble_add_large(8, 0xFA, 0x3C);
        pad_rumble_add_large(0x23, 0x50, 0x44);
        pad_rumble_add_small(2, 0x44);
        pad_rumble_add_small(2, 0x4B);
        pad_rumble_add_small(3, 0x50);
        pad_rumble_add_small(3, 0x64);
        pad_rumble_add_large(6, 0xFA, 0x64);
        pad_rumble_add_small(2, 0x6A);
        pad_rumble_add_large(8, 0xFA, 0x6E);
        pad_rumble_add_ramp(0x3C, 0xFA, 0, 0x76);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u16 *)((s8 *)arg0 + 0x66) -= 0x800;
        *(u8 *)((s8 *)arg0 + 5) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    }
    if (**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) {
        birkin_g3_spawn_part_fx(arg0, 8, 0);
        parts = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
        parts[8].flags &= ~1;
        if (*(u8 *)((s8 *)arg0 + 8) & 1) {
            for (i = 15; i < 19U; i++) {
                part = &(*(BirkinG3BodyPart **)((s8 *)arg0 + 0x234))[i];
                part->flags &= ~1;
            }
        }
        part = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
        part->gib_param = 0x40;
        part->gib_tint = 0x101020;
        part->flags |= 0x80;
        {
            BirkinG3BodyPart *p1 = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
            part = &p1[9];
            p1[9].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
        {
            BirkinG3BodyPart *p2 = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
            part = &p2[13];
            p2[13].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
    }
}

void birkin_g3_corpse_noop(void) {

}

void birkin_g3_eye_dispatch(s32 arg0, void *arg1) {
    k_birkin_g3_eye_state_tbl[(*(u8 *)((s8 *)(arg1) + (0x10)))](arg0, arg1);
}

void birkin_g3_eye_track_player(s32 arg0, void *arg1) {
    extern s32 actor_calc_turn_step_xz();

    extern s32 actor_rand_u8();
    extern GlobalC76B0_u4 g_game_state;

    switch (*(u8 *)((u8 *)arg1 + 0x11)) {
    case 0:
        *(u8 *)((u8 *)arg1 + 0x11) = 1;
        g_birkin_g3_eye_uv_target_x = -7;
    case 1:
        if (birkin_g3_eye_add_x(actor_rand_u8() & 3) > 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 2;
        }
        break;
    case 2:
        if (birkin_g3_eye_add_x((s16)(-(actor_rand_u8() & 3))) < 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 3;
            *(u8 *)((u8 *)arg1 + 0x12) = (actor_rand_u8() & 3) * 0x1E + 1;
        }
        break;
    case 3:
        if (--(*(u8 *)((u8 *)arg1 + 0x12)) == 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 1;
        }
        break;
    }
    if (actor_calc_turn_step_xz(arg0, g_game_state.f_19AA8, g_game_state.f_19AB0, 1) > 0) {
        birkin_g3_eye_add_y(2);
    } else {
        birkin_g3_eye_add_y(-2);
    }
}

void birkin_g3_eye_twitch_random(s32 arg0, s32 arg1) {
    extern s32 actor_rand_u8();

    s16 temp_s1;
    s32 r;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)(arg1) + (0x12))) == 0) {
        temp_s1 = (actor_rand_u8() & 7) - 3;
        r = actor_rand_u8() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= 0xFF;
        temp_s0 = r;
        if (temp_s0 & 1) {
            birkin_g3_eye_add_x(temp_s1);
        }
        if (temp_s0 & 2) {
            birkin_g3_eye_add_y(temp_s1);
        }
        (*(u8 *)((s8 *)(arg1) + (0x12))) = (*(u8 *)((s8 *)(arg1) + (0x11))) * (actor_rand_u8() & 7);
    } else {
        (*(u8 *)((s8 *)(arg1) + (0x12))) -= 1;
    }
}

s32 birkin_g3_eye_blink_lid(s32 arg0, s32 arg1) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x11)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg1) + (0x11))) = 1U;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg1) + (0x12))) + 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0;
        if ((u32) temp_v0 >= 9U) {
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 2U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 8U;
        }
        break;
    case 2:
        temp_v0_2 = (*(u8 *)((s8 *)(arg1) + (0x12))) - 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0_2;
        if (!temp_v0_2) {
            (*(s8 *)((s8 *)(arg1) + (0x10))) = 0;
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 0U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        }
        break;
    }
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1028;
    (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0xC))) = (s16) ((*(u8 *)((s8 *)(arg1) + (0x12))) << 9);
    return morph_anim_eval_part_and_bones(arg0, (s32) temp_a1);
}

s32 birkin_g3_eye_add_x(s32 arg0) {
    g_birkin_g3_eye_uv_target_x += arg0;
    if (g_birkin_g3_eye_uv_target_x > 8) {
        g_birkin_g3_eye_uv_target_x = 8;
        return 1;
    }
    if (g_birkin_g3_eye_uv_target_x < -8) {
        g_birkin_g3_eye_uv_target_x = -8;
        return -1;
    }
    return 0;
}

s32 birkin_g3_eye_add_y(s32 arg0) {
    s8 temp_v0;

    temp_v0 = (u8) g_birkin_g3_eye_uv_target_y + arg0;
    g_birkin_g3_eye_uv_target_y = temp_v0;
    if (temp_v0 >= 9) {
        g_birkin_g3_eye_uv_target_y = 8;
        return 1;
    }
    if (temp_v0 < -8) {
        g_birkin_g3_eye_uv_target_y = -8;
        return -1;
    }
    return 0;
}

void birkin_g3_update_chest_morph(void *arg0, void *arg1) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    if ((*(u8 *)((s8 *)(arg1) + (0x15))) == 0) {
        temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x14)));
        switch (temp_v1) {                          
        case 0:
            (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
            break;
        case 1:
            temp_v0 = (*(u16 *)((s8 *)(arg1) + (0x16))) + 0x200;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0;
            if ((s16) temp_v0 >= 0x2801) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0x2800U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 2U;
            }
            break;
        case 2:
            temp_v0_2 = (*(u16 *)((s8 *)(arg1) + (0x16))) - 0x800;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0_2;
            if ((s16) temp_v0_2 < 0) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            }
            break;
        }
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
        if ((s16) (*(u16 *)((s8 *)(arg1) + (0x16))) < 0x1000) {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = 0;
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = (s16) (0x1000 - (*(u16 *)((s8 *)(arg1) + (0x16))));
        } else {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = (s16) ((*(u16 *)((s8 *)(arg1) + (0x16))) - 0x1000);
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = 0;
        }
        morph_anim_eval_part_and_bones(arg0, temp_a1, arg0);
    }
}

void birkin_g3_spawn_part_fx(void *arg0, s32 arg1, u8 arg2) {
    extern s32 actor_atan2_xz();
    extern s32 esp_spawn_basic();
    extern S_800e1130_u4 g_player_actor;
    extern Entry30_u4 k_birkin_g3_esp_def_tbl[];

    SVECTOR sv;
    s32 temp_a1;
    u32 temp_v1;
    u32 hi;
    BirkinG3BodyPart *part;
    Entry30_u4 *temp_s2;

    temp_s2 = &k_birkin_g3_esp_def_tbl[arg2];
    temp_a1 = (s16) actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g_player_actor.unk2A, g_player_actor.unk32);
    part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[arg1 & 0xFF];
    temp_v1 = temp_s2->b0;
    hi = temp_v1 & 0x7F;
    if (!(temp_v1 & 0x80)) {
        sv.vx = part->pos_x.s.lo;
        sv.vy = part->pos_y.s.lo;
        sv.vz = part->pos_z.s.lo;
        esp_spawn_basic((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, &k_gte_identity_mtx, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0x12C;
        esp_spawn_basic((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, part->mtx, &sv);
    }
}

void birkin_g3_spawn_part_fx_offset(Work_u30 *arg0, u8 arg1, u8 arg2, SVECTOR *arg3) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern Work_u30 g_player_actor;
    extern Entry6 k_birkin_g3_esp_def_tbl[];

    SVECTOR sv;
    Entry6 *e;
    s32 ang;
    Part_u4 *p;
    u8 f0;
    s32 id;

    e = &k_birkin_g3_esp_def_tbl[arg2];
    ang = (s16)actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z);
    p = &arg0->parts[arg1];
    f0 = e->a;
    id = f0 & 0x7F;
    if (!(f0 & 0x80)) {
        sv.vx = p->f4E + arg3->vx;
        sv.vy = p->f52 + arg3->vy;
        sv.vz = p->f56 + arg3->vz;
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &k_gte_identity_mtx, &sv);
    } else {
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->f38, arg3);
    }
}

void birkin_g3_set_player_damage(s32 arg0) {
    extern D_Struct g_player_actor;

    D_Struct *p = &g_player_actor;
    p->f4 = 2;
    p->f5 = (s8)(arg0 + 2);
    p->f6 = 0;
    p->f7 = 0;
}

void birkin_g3_set_player_special_hit(OtherS *arg0, s32 arg1, s32 arg2) {
    extern StructE1130 g_player_actor;

    s32 x;
    g_player_actor.f250 = arg0;
    x = arg0->f224;
    g_player_actor.f4 = 0x05000000;
    g_player_actor.f224 = x;
    g_player_actor.f228 = arg0->f228;
    ((u8 *)&g_player_actor)[5] = arg1 + arg2;
}

void birkin_g3_set_player_dead(void) {
    extern D_Struct g_player_actor;

    D_Struct *p = &g_player_actor;
    p->f4 = 3;
    p->f5 = 0;
    p->f6 = 0;
    p->f7 = 0;
}

s32 birkin_g3_check_claw_hit(Work_u34 *arg0, s32 arg1) {
    extern Work_u34 g_player_actor;
    extern s16 k_birkin_g3_claw_hit_part_tbl[];

    Work_u34 *pl;
    Part_u34 *p;
    s32 idx;
    s32 dy;

    pl = &g_player_actor;
    idx = arg1 * 2;
    p = &arg0->parts[k_birkin_g3_claw_hit_part_tbl[idx]];
    if (!(pl->f26F & 0x80) && pl->f1F2 >= 0) {
        if (actor_within_xz_dist(&pl->f28, &p->f4C, k_birkin_g3_claw_hit_part_tbl[idx + 1])) {
            dy = arg0->f2C - p->f50;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < 3300) {
                return 1;
            }
        }
    }
    return 0;
}

s32 birkin_g3_apply_slash_hit(void *arg0, s32 arg1) {
    extern s32 actor_atan2_xz();

    extern s32 actor_same_facing_hemi();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern D_Struct_u5 g_player_actor;

    void *temp_v0;

    if (birkin_g3_check_claw_hit(arg0, arg1) != 0) {
        if (pl_apply_damage(0x14, 0) != 2) {
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x468;
            g_player_actor.f1F4 = actor_atan2_xz((*(s16 *)((s8 *)(temp_v0) + (0x4E))), (*(s16 *)((s8 *)(temp_v0) + (0x56))), g_player_actor.f2A, g_player_actor.f32);
            if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) == 0) {
                birkin_g3_set_player_special_hit(arg0, 0, actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_damage(actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, 0xFA, 4);
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_apply_combo_hit(void *arg0, s32 arg1) {
    extern s32 actor_same_facing_hemi(void *, StructE1130_u5 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern StructE1130_u5 g_player_actor;

    if (birkin_g3_check_claw_hit(arg0, arg1) != 0) {
        if (pl_apply_damage((arg1 & 2) ? 0xA : 0x14, 0) != 2) {
            StructE1130_u5 *p = &g_player_actor;
            if (arg1 != 0) {
                birkin_g3_set_player_special_hit(arg0, 2, actor_same_facing_hemi(arg0, p) & 0xFF);
            } else {
                birkin_g3_set_player_damage((actor_same_facing_hemi(arg0, p) + 2) & 0xFF);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, 0xFA, 4);
            p->f1F4 = arg1 & 1;
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_check_part_wall(void *arg0, s32 arg1, s32 arg2) {
    return sca_check_actor_collision((*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178) + 0x4C, arg2, 1 << (*(u8 *)((s8 *)(arg0) + (0x1A2))), 0x400);
}

void birkin_g3_update_eye_uv(s32 arg0, s32 arg1) {
    extern s16 g_birkin_g3_eye_uv_acc_x;
    extern s16 g_birkin_g3_eye_uv_acc_y;

    s16 tmp1 = g_birkin_g3_eye_uv_acc_x;
    s16 tmp2 = g_birkin_g3_eye_uv_acc_y;
    Arr3 a3 = k_birkin_g3_eye_uv_poly_ids;
    Arr15 a15 = k_birkin_g3_eye_poly_ids;
    s32 v;

    if (g_birkin_g3_eye_uv_x > g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = -1;
    }
    if (g_birkin_g3_eye_uv_x < g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = 1;
    }
    if (g_birkin_g3_eye_uv_y > g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = -1;
    }
    if (g_birkin_g3_eye_uv_y < g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g3_eye_uv_acc_x == tmp1) {
        g_birkin_g3_eye_uv_vel_x = (g_birkin_g3_eye_uv_vel_x * 2) / 3;
    }
    if (-g_birkin_g3_eye_uv_acc_y == tmp2) {
        g_birkin_g3_eye_uv_vel_y = (g_birkin_g3_eye_uv_vel_y * 2) / 3;
    }
    if (g_birkin_g3_eye_uv_x == g_birkin_g3_eye_uv_target_x) {
        v = g_birkin_g3_eye_uv_vel_x;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_x = g_birkin_g3_eye_uv_target_x;
            g_birkin_g3_eye_uv_acc_x = 0;
            g_birkin_g3_eye_uv_vel_x = 0;
        }
    }
    if (g_birkin_g3_eye_uv_y == g_birkin_g3_eye_uv_target_y) {
        v = g_birkin_g3_eye_uv_vel_y;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_y = g_birkin_g3_eye_uv_target_y;
            g_birkin_g3_eye_uv_acc_y = 0;
            g_birkin_g3_eye_uv_vel_y = 0;
        }
    }
    tmp1 = g_birkin_g3_eye_uv_x;
    tmp2 = g_birkin_g3_eye_uv_y;
    g_birkin_g3_eye_uv_vel_x += g_birkin_g3_eye_uv_acc_x;
    g_birkin_g3_eye_uv_vel_y += g_birkin_g3_eye_uv_acc_y;
    g_birkin_g3_eye_uv_x += (s8)g_birkin_g3_eye_uv_vel_x;
    g_birkin_g3_eye_uv_y += (s8)g_birkin_g3_eye_uv_vel_y;
    if (g_birkin_g3_eye_uv_x >= 9) {
        g_birkin_g3_eye_uv_x = 8;
    }
    if (g_birkin_g3_eye_uv_x < -8) {
        g_birkin_g3_eye_uv_x = -8;
    }
    if (g_birkin_g3_eye_uv_y >= 9) {
        g_birkin_g3_eye_uv_y = 8;
    }
    if (g_birkin_g3_eye_uv_y < -8) {
        g_birkin_g3_eye_uv_y = -8;
    }
    {
        s16 dx = g_birkin_g3_eye_uv_x - tmp1;
        s16 dy = g_birkin_g3_eye_uv_y - tmp2;
        actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot);
    }
}

s32 birkin_g3_set_part_morph(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178);
    (*(s16 *)((s8 *)(((arg2 * 4) + (*(s32 *)((s8 *)(temp_a1) + (0x120))))) + (0xC))) = (s16) arg3;
    return morph_anim_eval_part_and_bones(arg0, (s32) temp_a1);
}

void birkin_g3_update_screen_shake(s32 arg0) {
    extern S_800c76b0_u5 g_game_state;

    u8 temp_v0;
    void *temp_a1;

    temp_a1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a1) + (0x1A))) != 0) {
        g_game_state.f19A5C |= (0x80000000U >> (*(u8 *)((s8 *)(temp_a1) + (0x1B))));
        temp_v0 = (*(u8 *)((s8 *)(temp_a1) + (0x1A))) - 1;
        (*(u8 *)((s8 *)(temp_a1) + (0x1A))) = temp_v0;
        if (!temp_v0) {
            g_game_state.f19A5C &= ~8;
            g_game_state.f19A5C &= ~4;
        }
    }
}
