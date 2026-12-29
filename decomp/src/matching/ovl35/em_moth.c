/* Merged Pure-C TU: ovl35/ovl35_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x8];
    u8 f11;
    u8 pad12[0x8];
    u8 f1A;
    u8 f1B;
    u8 pad1C[0x6];
    s8 f22;
} SubWork;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad5[0x19F];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x18340];
    void *f18340;
    u8 pad18344[0x16F8];
    s32 f19A3C;
} GState_u1;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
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
    u8 pad1EC[0x1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[0x2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[0x6];
    s16 f264;
    u8 pad266[0x2];
    s16 f268;
    u8 pad26A[0x2];
    s16 f26C;
    u8 pad26E[0x2];
    s16 f270;
    u8 pad272[0x12];
    s32 f284;
    u8 pad288[0x2];
    s16 f28A;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad0[0x8];
            s8 f08;
            s8 f09;
            u8 padA[0x7];
            s8 f11;
            u8 pad12[0x3];
            s8 f15;
            u8 pad16[0x1];
            s8 f17;
        } s;
    } f2B4;
} Work_u1;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_c76b0;
typedef struct {
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[1];
    u8 f2C6;
    u8 f2C7;
} Work_u9;
typedef struct {
    u8 pad[0x19D3C];
    Work_u9 *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0_u11;
typedef struct Work_u13 Work_u13;
struct Work_u13 {
    u32 flags;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u13 *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[0x29];
    u8 f2DE;
};
typedef struct {
    u8 pad00[4];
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
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    s8 f207;
    u8 pad208[0xB5];
    u8 f2BD;
} Work_u14;
typedef struct {
    u8 pad00[0x19A85];
    s8 f19A85;
    s8 f19A86;
    u8 pad19A87[0x21];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u14;
typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} U32Parts;
typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x24];
    /* 0x02C */ s32 f2C;
    /* 0x030 */ u8 pad30[0x36];
    /* 0x066 */ s16 f66;
    /* 0x068 */ u8 pad68[0x178];
    /* 0x1E0 */ s16 f1E0;
    /* 0x1E2 */ s16 f1E2;
    /* 0x1E4 */ u8 pad1E4[0x4];
    /* 0x1E8 */ u32 f1E8;
    /* 0x1EC */ u8 pad1EC[0x8];
    /* 0x1F4 */ s16 f1F4;
    /* 0x1F6 */ u8 pad1F6[0x10];
    /* 0x206 */ s8 f206;
    /* 0x207 */ u8 pad207[0x57];
    /* 0x25E */ s16 f25E;
    /* 0x260 */ u8 pad260[0xF];
    /* 0x26F */ u8 f26F;
    /* 0x270 */ u8 pad270[0x4C];
    /* 0x2BC */ u8 f2BC;
    /* 0x2BD */ u8 f2BD;
    /* 0x2BE */ u8 pad2BE[0xA];
    /* 0x2C8 */ u8 f2C8;
} Work_u15;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState_u15;
typedef struct Work_u16 {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0x8];
    u8 f2BD;
    u8 pad2BE[0x1];
    s8 f2BF;
    u8 pad2C0[0x8];
    u8 f2C8;
} Work_u16;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad19C74[0xC8];
    Work_u16 *f19D3C;
} GState_u16;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[0x1C6];
    s16 f1F2;
} StructE1130;
typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA;
    s8 fB;
} Sub2B4;
typedef struct {
    u8 pad0[0x64];
    u16 f64;
    s16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x1E];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    Sub2B4 sub;
} Obj_ovl35_8016304c;
typedef struct {
    u8 f00;
    u8 pad01[9];
    u8 f0A;
    s8 f0B;
    u8 pad0C[6];
    u8 f12;
    s8 f13;
} Sub2B4_u1;
typedef struct {
    u8 pad00[5];
    u8 f05;
    union {
        u16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    Sub2B4_u1 f2B4;
} Work_u1_2;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 f00;
    u8 pad01[0xA];
    s8 f0B;
    u8 pad0C[8];
    u8 f14;
} SubWork_u1;
typedef struct {
    u8 pad00[0x28];
    s32 f28[3];
    u8 pad34[0x23B];
    u8 f26F;
} PlayerWork;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        u16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x5C];
    u16 f64;
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    SubWork_u1 sub;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState_u1_2;
typedef struct Work_u12 {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    s32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[0x1];
    u8 f2C6;
    u8 f2C7;
    u8 pad2C8[0x10];
    s16 f2D8;
} Work_u12;
typedef struct {
    u8 pad0[0x19D3C];
    Work_u12 *f19D3C;
} GState_u12;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0_u1;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u17;
typedef struct {
    u8 f00;
    u8 pad01[0x0F];
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 f13;
    u8 pad14[0x0A];
    s16 f1E;
    s16 f20;
} Sub;
typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x22];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub sub;
    u8 f2D6;
    u8 f2D7;
} Work_u20;
typedef struct {
    u8 pad00[0x19D3C];
    Work_u20 *f19D3C;
} GState_u20;
typedef struct M2cAutoStruct_ovl35_80164a38_arg0 {
    u8 pad_0[0x5];
    u8 f_0x5;
    s16 f_0x6;
    u8 pad_1[0x22C];
    u8 *f_0x234;
    u8 pad_2[0x37];
    u8 f_0x26F;
    u8 pad_3[0x4C];
    u8 f_0x2BC;
    u8 f_0x2BD;
    u8 pad_4[0x7];
    u8 f_0x2C5;
    u8 pad_5[0x5];
    s8 f_0x2CB;
    u8 pad_6[0xA];
    u8 f_0x2D6;
} M2cAutoStruct_ovl35_80164a38_arg0;
typedef struct {
    s32 f0;
    u8 pad4[0x50];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
} Sub60;
typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    Sub60 f60;
    u8 padC4[0x60];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part_u1;
typedef struct {
    u8 pad0[6];
    s8 f6;
    s8 f7;
    u8 pad8[1];
    u8 f9;
    u8 padA[2];
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF[8];
    s8 f17;
    s8 f18;
} Sub2B4_u26;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[0x48];
    Part_u1 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    Sub2B4_u26 f2B4;
} Work_u26;
typedef struct {
    u8 pad00[0x60];
    s32 f60;
    u8 pad64[0x114];
} Part_u2;
typedef struct {
    u8 pad00[5];
    u8 f05;
    s16 f06;
    u8 pad08[0x22C];
    Part_u2 *parts;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 f2BD;
    u8 pad2BE[7];
    u8 f2C5;
    u8 pad2C6[5];
    s8 f2CB;
    u8 pad2CC[2];
    u8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
    u8 f2D7;
} Work_u2;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GState_u3;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    u32 f60;
    u8 pad64[0xC0];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x6];
    u16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Part_u3;
typedef struct {
    u8 pad0[0x5];
    u8 f05;
    u8 f06;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x1CC];
    Part_u3 *f234;
    u8 pad238[0x36];
    u8 f26E;
} Work_u3;
typedef struct M2cAutoStruct_ovl35_80165898_arg0 {
    s32 f_0x0;
    u8 pad_0[0x1];
    u8 f_0x5;
} M2cAutoStruct_ovl35_80165898_arg0;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0_u3;
typedef struct {
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u9_u3;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x2DC];
    s32 *unk19D3C;
} S_800c76b0_u4_2;
typedef struct {
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19A80 - 0x19A60];
    s32 f19A80;
    u8 pad2[0x19D3C - 0x19A84];
    s32 f19D3C;
} S_c76b0_u4;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_c76b0_u5;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u16 unk_2;
    u16 unk_4;
} Entry6;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl35Tbl1;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry35;

extern void (*k_moth_main_state_tbl[])(Work *, s32, s32);
extern void (*k_moth_ai_state_tbl[])(void *, s32, s32);
extern u8 k_moth_far_action_tbl[];
extern u8 k_moth_close_action_tbl[];
extern s32 k_moth_swoop_state_tbl;
extern s16 k_moth_takeoff_param_tbl[];
extern s32 k_moth_grab_state_tbl;
extern u8 k_moth_grab_drain_part_tbl[];
extern u16 k_moth_crawl_wobble_pitch_tbl[];
extern s32 k_moth_wall_perch_state_tbl;
extern u8 k_moth_wall_perch_jitter_tbl[];
extern s32 k_moth_wall_ambush_state_tbl;
extern void (*k_moth_arc_fly_state_tbl[])(void *, s32, s32);
extern s32 k_moth_damage_weapon_tbl[];
extern u8 k_moth_weapon_fx_id_tbl[];
extern u8 k_moth_weapon_wing_fx_tbl[];
extern s32 k_moth_knockdown_state_tbl;
extern void (*k_moth_flame_dmg_state_tbl[])(void *, s32, s32);
extern s32 k_moth_scorch_tint_tbl[];
extern s32 k_moth_flamethrower_state_tbl;
extern s32 k_moth_death_weapon_tbl[];
extern s32 k_moth_death_flame_state_tbl;
extern u8 k_moth_pl_grab_fx_part_tbl[];
extern s32 k_moth_wing_state_tbl;
extern s32 k_gte_identity_mtx;
extern s16 k_moth_wing_fx_ofs_tbl[];

extern void col_resolve_actor_all(Work *);
extern void col_check_actor_bg(Work *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_check_struggle_input(void);
extern s32 actor_atan2_xz();
extern s32 actor_set_defeated_flag();
extern void shadow_set_slot_color();
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 gte_rot_matrix_yxz();
extern s32 partner_ai_apply_damage();
extern s32 gte_apply_matrix_sv_asm();
typedef struct {
    u8 reserved_a[0xC];
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 reserved_b[2];
    u8 perched_flag;
    u8 reserved_c[2];
    u8 attack_cooldown;
    u8 reserved_d[7];
    u16 saved_vel_x;
    u16 saved_vel_y;
    u16 saved_vel_z;
    u8 reserved_e;
    u8 sfx_suppress;
} MothAiExtra;

typedef struct {
    s32 flags;
    u8 routine_0;
    s8 routine_1;
    union {
        s16 pair;
        struct {
            u8 step;
            u8 sub;
        } parts;
    } routine_sub;
    u8 reserved_a[0x24];
    s32 pos_y;
    u8 reserved_b[0x36];
    union {
        s16 s;
        u16 u;
    } yaw;
    union {
        s16 s;
        u16 u;
    } roll;
    u8 reserved_c[0x176];
    s16 vel_x;
    s16 vel_y;
    u8 reserved_d[4];
    s32 anim_state;
    u8 reserved_e[8];
    union {
        s16 s;
        u16 u;
    } saved_yaw;
    u8 reserved_f[0x10];
    s8 spin_dir;
    u8 reserved_g[0x57];
    s16 floor_y;
    u8 reserved_h[0x5C];
    s8 air_flag;
    u8 reserved_i[6];
    s8 wing_flag_a;
    s8 wing_flag_b;
    s8 wall_perch_flag;
} MothActorWork;

typedef struct {
    s32 flags;
    u8 reserved_a[0x34];
    u8 world_mtx[0x14];
    s16 world_x_hi;
    s16 world_x_lo;
    s16 world_y_hi;
    s16 world_y_lo;
    s16 world_z_hi;
    s16 world_z_lo;
    u8 reserved_b[8];
    s32 tint_color;
    u8 reserved_c[0xC0];
    s16 scale_x;
    union {
        s16 s;
        u16 u;
    } scale_y;
    union {
        s16 s;
        u16 u;
    } scale_z;
    u8 reserved_d[6];
    s16 melt_ofs_x;
    s16 melt_ofs_y;
    s8 melt_rate_x;
    s8 melt_rate_y;
    s16 melt_rate_z;
    u8 reserved_e[0x40];
} MothPartWork;

typedef struct {
    u8 reserved_a[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 reserved_b[0x1BE];
    s16 life;
    u8 reserved_c[0x7B];
    u8 damage_cnt;
} MothTargetWork;

void moth_check_wall_flee(void *arg0);
void moth_spawn_wing_dust_burst(s32 arg0);
void moth_check_flee_threshold(void *arg0);
void moth_damage_fall_setup(Work_u20 *arg0, s32 arg1, s32 arg2);
void moth_death_ground_collapse(void *arg0, s32 arg1, s32 arg2);
void moth_corpse_blood_pool(void *arg0);
void moth_player_grabbed_cb(Work_u9_u3 *arg0, s32 arg1, s32 arg2);
void moth_update_wings(s32 arg0);
void moth_wing_flap_step(s32 arg0, void *arg1);
s32 *moth_select_target(void *arg0);
s32 moth_check_target_in_cone(void *arg0, s32 arg1, s32 arg2, s16 arg3);
s32 moth_apply_swoop_hit(s32 arg0);
void moth_set_target_damage(s32 arg0, s32 arg1);
void moth_set_target_dead(s32 arg0);
void moth_spawn_part_fx(void *arg0, s32 arg1, u8 arg2);
void moth_spawn_wing_fx(void *arg0, s32 arg1, s32 arg2);
void moth_spawn_rotated_fx(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3);
void moth_set_hitbox_mode(void *arg0, s32 arg1);

void moth_main(Work *arg0) {
    extern s32 actor_rand_u8(void);
    extern GState g_game_state;

    SubWork *sub = &arg0->sub;

    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    } else {
        sub->f22 = 0;
    }
    if (sub->f1A != 0) {
        sub->f1A--;
    }
    k_moth_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    moth_update_wings(arg0);
    if (sub->f1B != 0) {
        u8 r = actor_rand_u8() & 3;
        if (r != 0) {
            moth_spawn_part_fx(arg0, (u8)(r - 1), 0xA);
        } else {
            moth_spawn_wing_fx(arg0, 0xA, actor_rand_u8() & 3);
            moth_spawn_wing_fx(arg0, 0xA, (actor_rand_u8() & 3) | 4);
        }
        sub->f1B--;
    }
    arg0->f00 &= ~0x1C000000;
    arg0->f00 |= (sub->f08 != 0 || sub->f11 != 0) ? 0x18000000 : 0x0C000000;
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void moth_init(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Work_u1 *, s32, s32, s32);
    extern GState_u1 g_game_state;
    extern s32 g_player_actor;

    u32 i;
    s16 hp;
    s8 third;
    Part *p;

    arg0->state.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f00 |= 0xC00000;
    for (i = 0; i < 12; i++) {
        arg0->f2B4.w[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    hp = 0xFA;
    if (g_game_state.f19A3C & 0x20) {
        hp = 0xC8;
    }
    third = hp / 3;
    arg0->f1F2 = hp;
    arg0->f00 |= 0x0C000000;
    arg0->f1EF = third;
    arg0->f1EE = third;
    arg0->f1ED = third;
    shadow_alloc_slot(arg0->f208, 0, 0x057807D0, 0, &arg0->f28);
    arg0->f250 = &g_player_actor;
    arg0->f25C = 1;
    p = arg0->f234;
    arg0->f25D = 0;
    p->f134 = 8;
    p->f138 = 0x100;
    p->f130 = 0;
    p->f132 = 0;
    p->f136 = 0;
    p->f13A = 0;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f134 = -0x320;
    arg0->f136 = 0x320;
    arg0->f138 = 0x578;
    arg0->f13A = 0x3E8;
    arg0->f12C = 0x320;
    arg0->f12E = 0x578;
    arg0->f28A = 0x384;
    moth_set_hitbox_mode(arg0, 0);
    p = &arg0->f234[13];
    for (i = 0; i < 4; i++) {
        p->f00 |= 0x4000;
        p++;
    }
    arg0->f2B4.s.f09 = 1;
    arg0->f2B4.s.f15 = 2;
    arg0->f2B4.s.f17 = 0x1E;
    if (arg0->f1AA & 0x10) {
        arg0->state.b.b1 = 0xA;
        arg0->f1E8 = 0x08000000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f2B4.s.f11 = 1;
        arg0->f2B4.s.f08 = 1;
        arg0->f270 = 0;
    } else {
        arg0->f1E8 = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    g_game_state.f18340 = moth_player_grabbed_cb;
}

void moth_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern S_c76b0 g_game_state;

    MothAiExtra *extra = (MothAiExtra *)((u8 *)arg0 + 0x2B4);
    moth_select_target(arg0);
    if (extra->attack_cooldown != 0) {
        extra->attack_cooldown--;
    }
    k_moth_ai_state_tbl[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    extra->saved_r1 = *(u8 *)((u8 *)arg0 + 5);
    extra->saved_r2 = *(u8 *)((u8 *)arg0 + 6);
    extra->saved_r3 = *(u8 *)((u8 *)arg0 + 7);
    extra->saved_vel_x = *(u16 *)((u8 *)arg0 + 0x1E0);
    extra->saved_vel_y = *(u16 *)((u8 *)arg0 + 0x1E2);
    extra->saved_vel_z = *(u16 *)((u8 *)arg0 + 0x1E4);
    if (g_game_state.f19A78 & 0x20) {
        extra->attack_cooldown = 0x3C;
    }
}

void moth_idle_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u16 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        if ((*(u8 *)((s8 *)(arg0) + (0x2DF))) == 0) {
            var_v0 = (actor_rand_u8() & 0x1F) + 0x1E;
        } else {
            var_v0 = 0x14;
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = var_v0;
        (*(u8 *)((s8 *)(arg0) + (0x2DF))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void moth_choose_action(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v1;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if (var_v1 >= 0x2711) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else if ((var_v1 >= 0x1771) || ((*(u8 *)((s8 *)(temp_s0) + (0x14))) != 0)) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 1;
        (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 2;
        (*(u8 *)((s8 *)(arg0) + (5))) = 4U;
        if ((*(u8 *)((s8 *)(temp_s0) + (9))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_close_action_tbl[actor_rand_u8() & 7];
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_check_wall_flee(void *arg0) {
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) && ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0) && ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01060000;
    }
}

void moth_swoop_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    ((s32 (*)(void *, s32, s32)) (&k_moth_swoop_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_takeoff_ascend(void *arg0) {
    s32 s1;
    s32 s2;

    s2 = *(u8 *)((s8 *)arg0 + 0x2BE);
    s1 = s2 << 2;
    if (*(u8 *)((s8 *)arg0 + 7) == 0) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x14;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = k_moth_takeoff_param_tbl[s1 + 2];
        *(u16 *)((s8 *)arg0 + 0x2DA) = *(u16 *)((s8 *)arg0 + 0x2A);
        *(u16 *)((s8 *)arg0 + 0x2DC) = *(u16 *)((s8 *)arg0 + 0x32);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000700;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        moth_spawn_wing_dust_burst(arg0);
    }
    *(s16 *)((s8 *)arg0 + 0x1E2) -= 0x14;
    *(s32 *)((s8 *)arg0 + 0x2C) += (*(s16 *)((s8 *)arg0 + 0x1E2) >> 4) - 0x36;
    if (*(s16 *)((s8 *)arg0 + 0x1E2) < k_moth_takeoff_param_tbl[s1 + 1]) {
        s16 spd = k_moth_takeoff_param_tbl[s2 * 4];
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000700;
        *(s16 *)((s8 *)arg0 + 0x1E0) = spd;
    }
}

void moth_spawn_wing_dust_burst(s32 arg0) {

    moth_spawn_wing_fx(arg0, 0x86, 1);
    moth_spawn_wing_fx(arg0, 0x86, 8);
    moth_spawn_wing_fx(arg0, 0x86, 3);
    moth_spawn_wing_fx(arg0, 0x86, 0xA);
    moth_spawn_wing_fx(arg0, 0x86, 6);
    moth_spawn_wing_fx(arg0, 0x86, 7);
}

void moth_swoop_glide(Work_u9 *arg0) {
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern S_800c76b0 g_game_state;
    extern Work_u9 g_player_actor;

    Work_u9 *pl;
    s32 v;

    if (arg0->f2B4 != 0) {
        pl = g_game_state.f19D3C;
    } else {
        pl = &g_player_actor;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += actor_calc_turn_step_xz(arg0, pl->f28, pl->f30, 4);
        arg0->f207 = moth_apply_swoop_hit(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (actor_rand_u8() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    actor_apply_local_vel_yz(arg0, 0, 0);
    if (arg0->f1E2 >= 0 && arg0->f2C + 0x30F >= arg0->f25E) {
        arg0->f6 = 0x200;
        return;
    }
    v = arg0->f1E2;
    if (v < 0) {
        v = -v;
    }
    if (v < arg0->f1F4 * 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f5 = 7;
            arg0->f6 = 0;
        }
        if (arg0->f2C6 != 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f5 = 3;
            arg0->f6 = 0;
        }
    }
}

void moth_land_touchdown(void *arg0) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();

    s16 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        moth_spawn_wing_dust_burst(arg0);
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x50;
        sndmgr_queue_actor_sfx(7, arg0);
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA;
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) = temp_v0;
    if ((s16) temp_v0 < 0xB) {
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 5U;
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x1E;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) > 0) {
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
            (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 0;
            sndmgr_queue_actor_sfx(7, arg0);
        }
    }
}

void moth_land_recover(void *arg0) {
    extern s32 actor_rand_u8();
    extern S_800c76b0_u11 g_game_state;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0xF) + 0xF;
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        if (g_game_state.f19C72 < 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
        }
    }
    moth_check_wall_flee(arg0);
}

void moth_grab_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_grab_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_grab_start(Work_u13 *arg0) {
    extern u8 actor_same_facing_hemi(Work_u13 *, Work_u13 *);

    extern Work_u13 g_player_actor;

    s32 dist;
    s32 sub;

    *(s16 *)((u8 *)arg0 + 6) = 0x100;
    arg0->flags |= 2;
    arg0->f26F |= 0x80;
    g_player_actor.f250 = arg0;
    g_player_actor.f224 = arg0->f224;
    g_player_actor.f04 = 0x05000000;
    g_player_actor.f228 = arg0->f228;
    g_player_actor.f26F |= 0x80;
    arg0->f1E8 = 0x09000F00;
    if (arg0->f2B4 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (actor_same_facing_hemi(arg0, &g_player_actor)) {
        sub = 500;
    } else {
        sub = 1000;
    }
    arg0->f64 = 0;
    arg0->f2DE = 0;
    arg0->f1E0 = (dist - sub) / 26;
}

void moth_grab_latch_drain(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work_u14 *, s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);

    extern void actor_apply_local_vel_xz(Work_u14 *, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(Work_u14 *);
    extern s32 skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern GState_u14 g_game_state;

    if (arg0->f04.b.b3 == 0) {
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b3 = 1;
            arg0->f1F4 = 0x14;
            arg0->f207 = 0x14;
            arg0->f206 = 0;
            arg0->f1E8 = 0x0A000000;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            g_game_state.f19A86 = 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x18);
        if (!(arg0->f2BD & 1)) {
            arg0->f2C -= 0x37;
        }
        return;
    }
    arg0->f1F4 -= actor_check_struggle_input();
    if (arg0->f1F4 <= 0 || arg0->f207 <= 0) {
        arg0->f04.h.h2 = 0x200;
        g_game_state.f19A85 = 3;
        return;
    }
    if (!(actor_rand_u8() & 7)) {
        moth_spawn_part_fx(arg0, k_moth_grab_drain_part_tbl[actor_rand_u8() & 3], 2);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
    arg0->f2C += (arg0->f206++ & 2) ? 0x20 : -0x20;
    if (!(arg0->f206 & 3)) {
        arg0->f207 -= 3;
        if (pl_apply_damage(3, 0) == 2) {
            moth_set_target_dead(0);
            arg0->f04.h.h2 = 0x200;
        }
    }
}

void moth_grab_release_fall(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern GState_u15 g_game_state;
    extern void actor_apply_local_vel_yz(Work_u15 *, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, Work_u15 *);
    extern void skelanim_step_euler_keyframe(Work_u15 *, s32, s32, s32);

    switch (arg0->f04.b.f3) {
    case 0:
        arg0->f1E0 = -0x64;
        arg0->f1E2 = 0x28;
        arg0->f04.b.f3 = 1;
        arg0->f26F &= 0x7F;
        arg0->f1F4 = arg0->f66;
        arg0->f206 = (actor_rand_u8() & 1) ? 0x80 : -0x80;
        arg0->f1E8 = 0x04000F00;
    case 1:
        if (arg0->f1E2 < 0x1F4) {
            arg0->f1E2 += 0x28;
        }
        arg0->f66 += (s8)arg0->f206;
        actor_apply_local_vel_yz(arg0, arg0->f1F4 - arg0->f66, 0);
        if (arg0->f1E2 >= 0) {
            if (arg0->f2C + 0x30F >= arg0->f25E) {
                arg0->f2C = arg0->f25E;
                arg0->f2BC = 0;
                arg0->f00 &= ~2;
                sndmgr_queue_actor_sfx(7, arg0);
                g_game_state.f19A78 &= ~0x20;
                if (arg0->f2BD & 1) {
                    arg0->f04.b.f1 = 1;
                    arg0->f2C8 = 0x78;
                    arg0->f04.h.h1 = 0;
                    arg0->f1E8 = 0x04000000;
                } else {
                    arg0->f04.b.f3 = 2;
                    arg0->f1F4 = 0x1E;
                    arg0->f1E8 = 0;
                }
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.f1 = 1;
            arg0->f04.h.h1 = 0;
            arg0->f2C8 = 0x3C;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    }
}

void moth_turn_in_place(Work_u16 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(Work_u16 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(Work_u16 *);
    extern void skelanim_step_euler_keyframe(Work_u16 *, s32, s32, s32);
    extern GState_u16 g_game_state;
    extern Work_u16 g_player_actor;

    Work_u16 *target;
    s16 turn;

    if (arg0->f2B4 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    turn = actor_calc_turn_step_xz(arg0, target->f28, target->f30, 0x30);
    if (target->f1F2 < 0) {
        turn = -turn;
    }
    switch (arg0->f06.b.b0) {
    case 0:
        arg0->f06.b.b0 = 1;
        arg0->f2BF = turn;
        arg0->f1F6 = 0x3C;
        arg0->f64 = 0;
    case 1:
        arg0->f06.b.b0 = 2;
        arg0->f1F4 = (actor_rand_u8() & 0xF) + 0xF;
        arg0->f1E8 = 0x03000F00;
    case 2:
        arg0->f66 += arg0->f2BF;
        arg0->f64 = k_moth_crawl_wobble_pitch_tbl[arg0->f1F4 & 7];
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 3;
        }
        break;
    case 3:
        arg0->f06.b.b0 = 4;
        arg0->f1E8 = 0xF00;
        arg0->f1F4 = (actor_rand_u8() & 0xF) + 0xF;
        arg0->f64 = 0;
    case 4:
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 1;
        }
        break;
    }
    if (--arg0->f1F6 == 0 || turn == 0) {
        if ((arg0->f2BD & 1) && g_game_state.f19C72 >= 0) {
            arg0->f05 = 0xB;
        } else {
            arg0->f05 = 9;
        }
        arg0->f06.s = 0;
    }
    if (!(arg0->f2BD & 1) && arg0->f2C8 == 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
        arg0->f26F |= 0x80;
        target->f26F |= 0x80;
        arg0->f05 = 3;
        arg0->f06.s = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_crawl_step(Obj_ovl35_8016304c *arg0, s32 arg1, s32 arg2) {
    extern void blk_path_update_enemy_route(void *, void *, s32, s32);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern StructE1130 g_player_actor;

    StructE1130 *e1130 = &g_player_actor;
    Sub2B4 *sub = &arg0->sub;
    s32 v;
    s32 cur;
    u16 spd;

    blk_path_update_enemy_route(arg0, &e1130->f28, 0, 0);
    v = actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, sub->fB);
    cur = arg0->f66;
    { s32 res;
    if (e1130->f1F2 >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    arg0->f66 = res; }
    arg0->f64 = k_moth_crawl_wobble_pitch_tbl[(arg0->f1F4 & 0xE) >> 1];
    spd = (sub->f9 & 1) ? 0x32 : 0x4B;
    arg0->f1E0 = spd;
    if (!(*arg0->f214 & 0x10000)) {
        arg0->f1E0 = spd >> 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void moth_crawl_approach(Work_u1_2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_trigger_anim_sfx(Work_u1_2 *);
    extern void skelanim_step_euler_keyframe(Work_u1_2 *, s32, s32, s32);

    s32 dist;
    Sub2B4_u1 *sub = &arg0->f2B4;
    s16 uninit;

    if (arg0->f2B4.f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (arg0->f06.b.f06 == 0) {
        arg0->f06.b.f06 = 1;
        arg0->f1E8 = 0x02000F00;
        arg0->f1E0 = 0x32;
        arg0->f1F4 = (dist >> 1) / 50;
        sub->f0B = 0x10;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f64 = 0;
    }
    moth_crawl_step((void *)arg0, arg1, arg2);
    if (--arg0->f1F4 == 0 || uninit == 0) {
        arg0->f05 = 0xB;
        switch (sub->f0A) {
        case 0:
            if (dist > 10000) {
                arg0->f05 = 1;
            }
            break;
        case 1:
            if (dist > 6000) {
                arg0->f05 = 1;
            } else {
                sub->f13 = 0;
                sub->f12 = 1;
            }
            break;
        }
        sub->f0A++;
        arg0->f06.h = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_turn_toward_wall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0 g_game_state;
    extern s32 g_player_actor;

    void *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        a3 = g_game_state.unk_19D3C;
    } else {
        a3 = &g_player_actor;
    }
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x66) &= 0xFFF;
        v0 = actor_atan2_xz(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32)) + 0x800;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (v0 & 0xC00) + ((v0 & 0x200) * 2);
        diff = *(s16 *)((s8 *)arg0 + 0x66) - *(s16 *)((s8 *)arg0 + 0x1F4);
        if (diff < 0) {
            diff = -diff;
        }
        *(s16 *)((s8 *)arg0 + 0x1F6) = diff;
        step = -0x30;
        if (*(s16 *)((s8 *)arg0 + 0x66) < *(s16 *)((s8 *)arg0 + 0x1F4)) {
            step = 0x30;
        }
        *(s8 *)((s8 *)arg0 + 0x206) = step;
        if (*(u16 *)((s8 *)arg0 + 0x1F6) & 0x800) {
            *(s16 *)((s8 *)arg0 + 0x1F6) = 0xFFF - *(u16 *)((s8 *)arg0 + 0x1F6);
            *(s8 *)((s8 *)arg0 + 0x206) = -*(s8 *)((s8 *)arg0 + 0x206);
        }
        *(u8 *)((s8 *)arg0 + 0x207) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x03000F00;
    }
    *(u16 *)((s8 *)arg0 + 0x66) += *(s8 *)((s8 *)arg0 + 0x206);
    idx = (*(u8 *)((s8 *)arg0 + 0x207))++;
    *(u16 *)((s8 *)arg0 + 0x64) = k_moth_crawl_wobble_pitch_tbl[idx & 7];
    if ((*(s16 *)((s8 *)arg0 + 0x1F6) -= 0x30) <= 0) {
        *(s8 *)((s8 *)arg0 + 0x2C4) = 1;
        *(s8 *)((s8 *)arg0 + 5) = 0xB;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BE) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = *(s16 *)((s8 *)arg0 + 0x1F4);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_wall_perch_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_wall_perch_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 moth_wall_perch_cling(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        moth_set_hitbox_mode(arg0, 1);
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    }
    var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    if (var_v0 != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
        moth_set_hitbox_mode(arg0, 1);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
        actor_apply_local_vel_xz(arg0, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) - 0x400);
        var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void moth_wall_perch_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0_2;
    s32 r;
    u8 t;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        r = actor_rand_u8();
        t = k_moth_wall_perch_jitter_tbl[r & 7];
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((s8) t + 0x96);
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if (((temp_v0_2 << 0x10) == 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_wall_perch_drop(MothActorWork *work, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_rand_u8();
    extern s32 actor_trigger_anim_sfx();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 saved_roll;

    if (work->routine_sub.parts.sub == 0) {
        work->routine_sub.parts.sub = 1;
        work->vel_x = -0x46;
        work->vel_y = 0;
        work->saved_yaw.u = work->yaw.u;
        work->spin_dir = (actor_rand_u8() & 1) ? 0x40 : -0x40;
        work->anim_state = 0x04000F00;
    }
    if (work->roll.s < 0) {
        work->roll.s += 0x80;
    } else {
        work->roll.s = 0;
        work->wall_perch_flag = 0;
    }
    work->yaw.u += work->spin_dir;
    if (work->vel_y < 0x1F4) {
        work->vel_y += 0xA;
    }
    saved_roll = work->roll.u;
    work->roll.s = 0;
    actor_apply_local_vel_yz(work, work->saved_yaw.s - work->yaw.s, 0);
    work->roll.s = saved_roll;
    if ((work->pos_y + 0x30F) >= work->floor_y) {
        work->pos_y = work->floor_y - 0x30F;
        work->air_flag = 0;
        sndmgr_queue_actor_sfx(7, work);
        if (work->roll.s >= 0) {
            if (work->routine_0 == 1) {
                work->routine_1 = 0;
                work->routine_sub.pair = 0;
            } else {
                work->routine_sub.pair = 0x200;
            }
            work->flags &= ~4;
            moth_set_hitbox_mode(work, 0);
            work->wing_flag_b = 0;
            work->wing_flag_a = 0;
            work->anim_state = 0xF00;
            work->pos_y = work->floor_y;
        }
    }
    skelanim_step_euler_keyframe(work, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(work);
}

void moth_hover_poison_dust(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sv1;
    SVECTOR sv2;
    s32 pad[8];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F6) = 6;
        *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = -8;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        moth_spawn_wing_dust_burst(arg0);
    case 1:
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x2C) -= 0x6F;
            if (*(s32 *)((s8 *)arg0 + 0x2C) <= *(s16 *)((s8 *)arg0 + 0x25E) - 0x30F) {
                *(u8 *)((s8 *)arg0 + 7) = 1;
            }
        } else {
            *(s32 *)((s8 *)arg0 + 0x2C) += *(s8 *)((s8 *)arg0 + 0x207);
            if (*(s8 *)((s8 *)arg0 + 0x206) == 0xF || *(s8 *)((s8 *)arg0 + 0x206) == 7) {
                sndmgr_queue_actor_sfx(5, arg0);
            }
            if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
                *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
                {
                    s32 neg = *(s8 *)((s8 *)arg0 + 0x207);
                    *(s8 *)((s8 *)arg0 + 0x207) = -neg;
                }
                if (--(*(s16 *)((s8 *)arg0 + 0x1F6)) == 0) {
                    *(u8 *)((s8 *)arg0 + 6) = 2;
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
                }
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 6) {
            sv1.vx = *(s16 *)((s8 *)arg0 + 0x2A);
            sv1.vy = *(s16 *)((s8 *)arg0 + 0x2E);
            sv1.vz = *(s16 *)((s8 *)arg0 + 0x32);
            sv2.vx = 0x400 - ((actor_rand_u8() & 0xFF) * 0x10);
            {
                s32 off = ((actor_rand_u8() & 0x1F) * 8) + 0x32;
                sv2.vy = *(s16 *)((s8 *)arg0 + 0x25E) - off;
            }
            sv2.vz = ((actor_rand_u8() & 0xFF) * 0x10) - 0x600;
            moth_spawn_rotated_fx(arg0, 5, &sv1, &sv2);
        }
        break;
    case 2:
        if (*(s32 *)((s8 *)arg0 + 0x2C) < *(s16 *)((s8 *)arg0 + 0x25E)) {
            *(s32 *)((s8 *)arg0 + 0x2C) += 0x6F;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(s8 *)((s8 *)arg0 + 5) = 1;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
        }
        break;
    }
}

void moth_crawl_pursue(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void blk_path_update_enemy_route(EnemyWork *, void *, s32, s32);

    extern void actor_apply_local_vel_xz(EnemyWork *, s32);
    extern s32 actor_calc_turn_step_xz(EnemyWork *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(EnemyWork *);
    extern void skelanim_step_euler_keyframe(EnemyWork *, s32, s32, s32);
    extern GState_u1_2 g_game_state;
    extern PlayerWork g_player_actor;

    SubWork_u1 *sub;
    PlayerWork *pl;
    s32 dist;
    s32 turn;

    sub = &arg0->sub;
    pl = &g_player_actor;
    if (sub->f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    turn = actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, sub->f0B);
    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8 = 0x03000F00;
            arg0->state.b.f06 = 1;
            arg0->f1E0 = 75;
            arg0->f1F4 = dist / 75;
            arg0->f1F6 = (actor_rand_u8() & 0xF) + 31;
            sub->f0B = 24;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            arg0->f64 = 0;
        case 1:
            blk_path_update_enemy_route(arg0, pl->f28, 0, 0);
            arg0->f66 += turn;
            arg0->f64 = k_moth_crawl_wobble_pitch_tbl[(arg0->f1F4 >> 1) & 7];
            arg0->f1E0 = 75;
            if (!(*arg0->f214 & 0x10000)) {
                arg0->f1E0 = 37;
            }
            actor_apply_local_vel_xz(arg0, 0);
            if (--arg0->f1F6 == 0) {
                arg0->state.half = 0x200;
                arg0->f1F6 = (actor_rand_u8() & 0x1F) + 15;
                arg0->f64 = 0;
                arg0->f1E8 = 0xF00;
            }
            if (--arg0->f1F4 == 0) {
                arg0->f05 = 4;
                arg0->state.half = 0;
            }
            break;
        case 2:
            if (--arg0->f1F6 == 0 || dist < 3000) {
                arg0->state.half = 0x100;
                arg0->f1F6 = (actor_rand_u8() & 0x1F) + 15;
                arg0->f1E8 = 0x03000F00;
            }
            break;
    }
    if (sub->f14 == 0 && !(g_game_state.f19A78 & 0x20)) {
        if (moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->state.half = 0;
            g_game_state.f19A78 |= 0x20;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_wall_ambush_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_wall_ambush_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 moth_wall_ambush_setup(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
    moth_set_hitbox_mode(arg0, 1);
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    actor_apply_local_vel_xz(arg0, 0);
    (*(s16 *)((s8 *)(arg0) + (0x68))) = -0x400;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

s32 moth_wall_ambush_wait(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_arc_fly_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    k_moth_arc_fly_state_tbl[*(u8 *)((s8 *)(arg0) + 6)](arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    actor_trigger_anim_sfx(arg0);
}

void moth_arc_fly_glide(Work_u12 *arg0) {
    extern void actor_apply_local_vel_yz(Work_u12 *, s32, s32);
    extern s16 actor_calc_turn_step_xz(Work_u12 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern GState_u12 g_game_state;
    extern Work_u12 g_player_actor;

    Work_u12 *target;
    s32 vy;

    if (arg0->f2B4 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += actor_calc_turn_step_xz(arg0, target->f28, target->f30, 4);
        arg0->f207 = moth_apply_swoop_hit(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (actor_rand_u8() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    actor_apply_local_vel_yz(arg0, 0, 0);
    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f1E2 >= 0) {
            arg0->f06.b.b1 = 1;
            arg0->f2D8 = (arg0->f2C - arg0->f25E) >> 1;
        }
        break;
    case 1:
        if (arg0->f2C >= arg0->f2D8) {
            arg0->f06.b.b1 = 2;
            arg0->f1F4 = -arg0->f1F4;
        }
        break;
    case 2:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        if (arg0->f1E2 <= arg0->f1F4) {
            arg0->f06.b.b1 = 3;
            {
                s32 v = arg0->f1F4;
                if (v < 0) {
                    v = -v;
                }
                arg0->f1E2 = v;
            }
            arg0->f1F4 = 0;
        }
        break;
    case 3:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        break;
    }
    vy = arg0->f1E2;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < arg0->f1F4 * 2 && arg0->f06.b.b1 < 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f05 = 7;
            arg0->f06.s = 0;
        }
        if (arg0->f2C6 != 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            target->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->f06.s = 0;
        }
    }
}

void moth_arc_fly_recover(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 actor_trigger_anim_sfx();
    extern S_800c76b0_u1 g_game_state;

    s32 var_a2;
    s32 dx;
    s32 dz;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = 0xF;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        var_a2 = 0;
        dx = *(s32 *)((u8 *)arg0 + 0x28) - *(s16 *)((u8 *)arg0 + 0x2DA);
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < 0x320) {
            dz = *(s32 *)((u8 *)arg0 + 0x30) - *(s16 *)((u8 *)arg0 + 0x2DC);
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < 0x320) {
                var_a2 = 1;
            }
        }
        if (var_a2 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2DE) = 0;
        } else {
            if (++(*(u8 *)((u8 *)arg0 + 0x2DE)) >= 3) {
                *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
                return;
            }
        }
    case 1:
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x4B;
        if (!(**(s32 **)((u8 *)arg0 + 0x214) & 0x10000)) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x25;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((u8 *)arg0 + 7) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x700;
            *(u16 *)((u8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0xF) + 0xF;
        }
        actor_trigger_anim_sfx(arg0);
        break;
    case 2:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            if (g_game_state.f19C72 < 0) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
            }
        }
        break;
    }
    moth_check_wall_flee(arg0);
}

void moth_crawl_chase_long(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_s1;
    u16 temp_v0;
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1C2U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(temp_a0) + (0xB))) = 0x10;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
        (*(s8 *)((s8 *)(temp_a0) + (0x2A))) = 0;
    }
    moth_crawl_step((void *)arg0, arg1, arg2);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (((temp_v0 << 0x10) == 0) || (var_s1 < 0x6A4)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_damage_dispatch(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (k_moth_damage_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
}

void moth_damage_light(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    u8 val;
    MothAiExtra *p = (MothAiExtra *)((u8 *)arg0 + 0x2B4);

    val = k_moth_weapon_wing_fx_tbl[*(u8 *)((u8 *)arg0 + 5) - 1];
    if (val != 0 && p->perched_flag == 0) {
        moth_spawn_wing_fx(arg0, k_moth_weapon_fx_id_tbl[*(u8 *)((u8 *)arg0 + 5) - 1], val);
    } else {
        moth_spawn_part_fx(arg0, 0, k_moth_weapon_fx_id_tbl[*(u8 *)((u8 *)arg0 + 5) - 1]);
    }
    if (p->sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    p->sfx_suppress = 0;
    moth_check_flee_threshold(arg0);
    *(u8 *)((u8 *)arg0 + 0x2D6) = *(u8 *)((u8 *)arg0 + 5);
    *(s32 *)((u8 *)arg0 + 4) = (p->saved_r1 << 0x10) + (p->saved_r2 << 8) + p->saved_r3 + 0x01000000;
    *(u16 *)((u8 *)arg0 + 0x1E0) = p->saved_vel_x;
    *(u16 *)((u8 *)arg0 + 0x1E2) = p->saved_vel_y;
    *(u16 *)((u8 *)arg0 + 0x1E4) = p->saved_vel_z;
    k_moth_ai_state_tbl[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    p->saved_r1 = *(u8 *)((u8 *)arg0 + 5);
    p->saved_r2 = *(u8 *)((u8 *)arg0 + 6);
    p->saved_r3 = *(u8 *)((u8 *)arg0 + 7);
    p->saved_vel_x = *(u16 *)((u8 *)arg0 + 0x1E0);
    p->saved_vel_y = *(u16 *)((u8 *)arg0 + 0x1E2);
    p->saved_vel_z = *(u16 *)((u8 *)arg0 + 0x1E4);
}

void moth_check_flee_threshold(void *arg0) {
    extern S_800c76b0_u17 g_game_state;

    u32 var_v1;
    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[0x11] != 0) {
        p[0xF] = 1U;
    }
    var_v1 = 0xFA;
    if (g_game_state.f19A3C & 0x20) {
        var_v1 = 0xC8;
    }
    if ((p[0x15] != 0) && (p[0xF] == 0) && (p[9] & 1) && ((u32)(*(s16 *)((s8 *)(arg0) + (0x1F2))) < ((p[0x15] * var_v1) / 3U))) {
        p[0xF] = 1U;
        p[0x15]--;
    }
}

void moth_damage_knockdown_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(temp_s1) + (0x1C))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_knockdown_start(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    sndmgr_queue_actor_sfx(3, arg0);
    (*(s8 *)((s8 *)(temp_s1) + (0x2A))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000000;
        (*(u8 *)((s8 *)(arg0) + (0x2BD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2BD))) | 0x80);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s8 *)((s8 *)(temp_s1) + (0x2B))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x14))) = 0;
        (*(u8 *)((s8 *)(temp_s1) + (0xC))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s1) + (0xD))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s1) + (0xE))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        moth_damage_light(arg0, arg1, arg2);
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2D7))) = 0U;
    moth_spawn_part_fx(arg0, 0, k_moth_weapon_fx_id_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_damage_fall_setup(Work_u20 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work_u20 *, s32, s32, s32);

    extern void skelanim_step_euler_keyframe(Work_u20 *, s32, s32, s32);
    extern GState_u20 g_game_state;
    extern Work_u20 g_player_actor;

    Work_u20 *target;
    Sub *s;

    if (arg0->sub.f00 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    s = &arg0->sub;
    arg0->f1E0 = 0;
    arg0->f1E2 = s->f1E;
    arg0->f1E4 = s->f20;
    if (arg0->f1E2 < 0) {
        arg0->f1E2 = 40;
    }
    arg0->f1F4 = 40;
    actor_turn_toward_xz(arg0, target->f28, target->f30, -0x100);
    s->f13 = 0;
    s->f12 = 0;
    s->f10 = 0;
    moth_check_flee_threshold(arg0);
    arg0->f2D6 = arg0->f05;
    if (arg0->f1E8.b[0] != 4) {
        arg0->f1E8.w = 0x04000F00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->f2D7 = 0;
}

void moth_damage_bullet_blood(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    moth_spawn_part_fx(arg0, (actor_rand_u8() + 1) & 1, 0);
    moth_damage_light(arg0, arg1, arg2);
}

void moth_damage_heavy_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_part_fx(arg0, 0, 7);
        moth_damage_knockdown_start(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_flame_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    k_moth_flame_dmg_state_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_flame_scorch(M2cAutoStruct_ovl35_80164a38_arg0 *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    u32 var_a2;
    s32 off;

    sndmgr_queue_actor_sfx(3, arg0);
    arg0->f_0x2D6 = arg0->f_0x5;
    if (!(arg0->f_0x2BD & 1)) {
        arg0->f_0x5 = 7U;
        moth_spawn_part_fx(arg0, 0, 3);
        return;
    }
    arg0->f_0x26F |= 0x80;
    arg0->f_0x2CB -= 0xF;
    if (arg0->f_0x2CB < 0) {
        arg0->f_0x2CB = 0;
    }
    if (arg0->f_0x2CB == 0) {
        for (var_a2 = 3; var_a2 < 7U; var_a2++) {
            u8 *p = arg0->f_0x234 + 0x60;
            (*(s32 *)(p + (var_a2 * 0x178))) = k_moth_scorch_tint_tbl[(s8)(arg0->f_0x2CB / 10)];
        }
    }
    if (arg0->f_0x2BC == 0) {
        arg0->f_0x6 = 0x200;
        return;
    }
    if (arg0->f_0x2C5 != 0) {
        arg0->f_0x6 = 0x300;
        return;
    }
    arg0->f_0x6 = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_damage_burning_fall(s32 arg0) {
    extern s32 actor_rand_u8();

    moth_swoop_glide((void *)arg0);
    moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
}

void moth_damage_burn_wings_off(Work_u26 *arg0) {
    Sub2B4_u26 *t0 = &arg0->f2B4;
    u32 i;
    Part_u1 *p;

    switch (*((u8 *)arg0 + 7)) {
    case 0:
        *((u8 *)arg0 + 7) = 1;
        arg0->f1E8 = 0;
        arg0->f2C = arg0->f25E;
        t0->f6 = 1;
        t0->f7 = 0;
        t0->f9 |= 0x80;
        if (t0->f17 == 0) {
            for (i = 3; i < 7; i++) {
                p = &arg0->f234[i];
                p->f128 = 0xFFF;
                p->f126 = 0xFFF;
                p->f124 = 0xFFF;
                p->f0 |= 0x400;
            }
            t0->f18 = 0x20;
        }
    case 1:
        for (i = 3; i < 7; i++) {
            p = &arg0->f234[i];
            p->f124 -= 0x80;
            p->f126 -= 0x80;
            p->f128 -= 0x80;
        }
        if (p->f124 <= 0x400) {
            *((u8 *)arg0 + 7) = 2;
        }
        break;
    case 2:
        if (arg0->f2B4.f17 == 0) {
            Part_u1 *src = &arg0->f234[13];
            Part_u1 *dst = &arg0->f234[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->f0 &= ~0x400;
                dst->f60.f54 = src->f60.f54;
                dst->f60.f5C = src->f60.f5C;
                dst->f60.f58 = src->f60.f58;
                dst->f60.f60 = src->f60.f60;
                dst->f60.f0 = src->f60.f0;
            }
            arg0->f2B4.f9 = 0;
        } else {
            arg0->f2B4.f18 = 0x10;
        }
        arg0->f4 = 0x01010000;
        arg0->f2B4.f9 &= 0x7F;
        arg0->f26F &= 0x7F;
        t0->fC = *((u8 *)arg0 + 5);
        t0->fD = *((u8 *)arg0 + 6);
        t0->fE = *((u8 *)arg0 + 7);
        break;
    }
}

void moth_damage_burning_wall_drop(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    moth_wall_perch_drop((MothActorWork *)arg0, arg1, arg2);
    moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
}

void moth_damage_acid_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();


    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_wing_fx(arg0, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 8, (actor_rand_u8() & 3) | 4);
        moth_damage_knockdown_start(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_spark_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_damage_knockdown_start(arg0, arg1, arg2);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x14;
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_flamethrower_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    ((s32 (*)(void *, s32, s32)) (&k_moth_flamethrower_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_flamethrower_burn(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern void sndmgr_queue_actor_sfx(s32, Work_u2 *);

    u32 i;
    Part_u2 *p;

    if (arg0->f05 == arg0->f2D6) {
        arg0->f2D7 = 1;
    }
    arg0->f2CB -= 6;
    if (arg0->f2CB < 0) {
        arg0->f2CB = 0;
    }
    if (!(arg0->f2BD & 1) || arg0->f2CB != 0) {
        if (arg0->f2CE == 0) {
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
            arg0->f2CE = 15;
        }
        moth_damage_light(arg0, arg1, arg2);
        return;
    }
    arg0->f26F |= 0x80;
    arg0->f2D6 = arg0->f05;
    if (arg0->f2CB == 0) {
        for (i = 3; i < 7; i++) {
            p = (Part_u2 *)((u32)arg0->parts + (u32)(i * sizeof(Part_u2)));
            p->f60 = k_moth_scorch_tint_tbl[(s8)(arg0->f2CB / 10)];
        }
    }
    if (arg0->f2D7 == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    arg0->f2D7 = 0;
    if (arg0->f2BC == 0) {
        arg0->f06 = 0x200;
        return;
    }
    if (arg0->f2C5 != 0) {
        arg0->f06 = 0x300;
        return;
    }
    arg0->f06 = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_death_dispatch(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (k_moth_death_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
    actor_set_defeated_flag(arg0);
}

void moth_death_standard_dispatch(void *arg0) {
    extern s32 k_moth_death_std_state_tbl;

    ((s32 (*)()) (&k_moth_death_std_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_death_start(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    moth_spawn_part_fx(arg0, 0, (s32) k_moth_weapon_fx_id_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    sndmgr_queue_actor_sfx(6, arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        moth_death_ground_collapse(arg0, arg1, arg2);
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        moth_set_hitbox_mode(arg0, 0);
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_death_air_fall(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    moth_swoop_glide((void *)arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_death_ground_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000F00;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void moth_death_explosive(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern GState_u3 g_game_state;
    extern void (*k_moth_death_std_state_tbl[])(Work_u3 *, s32, s32);

    u32 i;
    u32 id = arg0->f05;
    Part_u3 *base;
    Part_u3 *p;

    if (arg0->f06 == 0) {
        if (id == 9) {
            moth_spawn_part_fx(arg0, 0, 4);
        }
        moth_spawn_part_fx(arg0, 2, 1);
        if (arg0->f26E < 3 || id != 9) {
            if (id == 9 || id == 0x11 || id == 0x13) {
                for (i = 0; i < 13; i++) {
                    p = &arg0->f234[i];
                    p->f60 = 0x502040;
                }
                moth_spawn_part_fx(arg0, 0, 13);
            }
            base = arg0->f234;
            p = &base[2];
            if (g_game_state.f21962 & 8) {
                u16 rot_y;
                base[2].f00 |= 0x44A;
                rot_y = arg0->f66;
                p->f134 = -0x1E;
                p->f132 = -0x14;
                p->f136 = 2;
                p->f13C = -5;
                p->f138 = 0;
                p->f60 = 0x101010;
                p->f124 = 0xC00;
                p->f126 = 0xC00;
                p->f128 = 0xC00;
                p->f130 = rot_y;
            }
            for (i = 14; i < 18; i++) {
                moth_spawn_wing_fx(arg0, 1, i);
                moth_spawn_wing_fx(arg0, 12, i);
            }
        }
        moth_death_start(arg0, arg1, arg2);
        return;
    }
    k_moth_death_std_state_tbl[arg0->f06](arg0, arg1, arg2);
}

void moth_death_flame_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_death_flame_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_death_flame_char(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    s32 var_v1;
    u32 var_s0;
    s32 col;

    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1) {
        var_s0 = 0;
        do {
            var_s0 += 1;
            moth_spawn_wing_fx(arg0, 4, actor_rand_u8() & 7);
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
        } while (var_s0 < 4U);
    }
    var_s0 = 0;
    do {
        moth_spawn_wing_fx(arg0, 4, var_s0 + 0xC);
        var_s0 += 1;
    } while (var_s0 < 4U);
    var_s0 = 0;
    col = 0x3F3F3F;
    var_v1 = 0;
    do {
        var_s0 += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
        var_v1 += 0x178;
    } while (var_s0 < 0xDU);
    moth_death_start(arg0, arg1, arg2);
}

void moth_death_acid_melt(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void (*k_moth_death_std_state_tbl[])(void *, s32, s32);

    u32 i;
    MothPartWork *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_wing_fx(arg0, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 8, (actor_rand_u8() & 3) | 4);
        moth_spawn_wing_fx(arg0, 9, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 9, (actor_rand_u8() & 3) | 4);
        for (i = 0; i < 13; i++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[i];
            p->tint_color = 0x301040;
            p->scale_x = 0x1000;
            p->scale_y.s = 0x1000;
            p->scale_z.s = 0x1000;
            p->flags |= 0x400;
        }
        p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[1];
        p->flags |= 0x10;
        p->melt_ofs_x = 0;
        p->melt_ofs_y = 0;
        p->melt_rate_z = 0x1E;
        p->melt_rate_x = 0x1E;
        p->melt_rate_y = 0x1E;
        moth_death_start(arg0, arg1, arg2);
    } else {
        k_moth_death_std_state_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) != 0) {
        for (i = 3; i < 7; i++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[i];
            if (p->scale_x >= 0xC01) {
                p->scale_x -= 0x40;
                p->scale_y.u -= 0x40;
                p->scale_z.u -= 0x40;
            }
        }
    }
}

void moth_death_spark_char(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 k_moth_death_std_state_tbl;

    u32 var_a0;
    MothPartWork *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_part_fx(arg0, 2, 0xB);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x2D;
        for (var_a0 = 0; var_a0 < 0xDU; var_a0++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[var_a0];
            p->tint_color = 0x3F3F4F;
        }
        moth_death_start((void *)arg0, arg1, arg2);
        return;
    }
    ((void (*)(s32, s32, s32)) (&k_moth_death_std_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void moth_attack_noop(void) {

}

void moth_corpse_idle(M2cAutoStruct_ovl35_80165898_arg0 *arg0) {
    extern S_800c76b0_u3 g_game_state;

    if (arg0->f_0x5 == 0) {
        arg0->f_0x5 = 1U;
        arg0->f_0x0 |= 0x42;
        g_game_state.unk19A78 &= 0xFFDF;
    }
    moth_corpse_blood_pool(arg0);
}

void moth_corpse_blood_pool(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);
    switch (*(u8 *)((u8 *)arg0 + 0x2CD)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x2CD)) = 1;
        shadow_set_slot_color(temp_s0, 0xAF4FAF00);
        (*(u8 *)((u8 *)arg0 + 0x207)) = 0x5A;
    case 1:
        (*(u16 *)((u8 *)temp_s0 + 4)) += 0xA;
        (*(u16 *)((u8 *)temp_s0 + 6)) += 0xE;
        (*(s8 *)((u8 *)arg0 + 0x207)) -= 1;
        if ((*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            (*(u8 *)((u8 *)arg0 + 0x2CD)) = 2;
        }
        break;
    case 2:
        break;
    }
}

void moth_player_grabbed_cb(Work_u9_u3 *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->f4.b.b1) {
    case 0:
        arg0->f4.b.b1 = 1;
        arg0->f1E8 = 0x01000F00;
        arg0->f25C |= 1;
        pad_rumble_add_small(10, 0);
        pad_rumble_add_large(30, 150, 0);
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.b.b1 = 2;
            arg0->f1E8 = 0x02000F00;
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if ((actor_rand_u8() & 7) == 0) {
            moth_spawn_part_fx(arg0, k_moth_pl_grab_fx_part_tbl[actor_rand_u8() & 3], 2);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, 250, actor_rand_u8() & 3);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, (actor_rand_u8() & 3) + 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, 250, (actor_rand_u8() & 3) + 3);
        }
        break;
    case 3:
        arg0->f4.b.b1 = 4;
        arg0->f1E8 = 0x03000F00;
        pad_rumble_add_large(3, 120, 0);
        pad_rumble_add_large(10, 120, 0);
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.w = 0x01000000;
            arg0->f25C &= 0xFE;
            arg0->f26F &= 0x7F;
            arg0->f0 &= ~0x42;
        }
        break;
    }
    if (arg0->f4.b.b2 != 0) {
        arg0->f4.b.b2 = 0;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
    }
}

void moth_set_wing_rot(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + ((arg1 & 0x3F) * 0x178);
    if (!(arg1 & 0x40)) {
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = (s16) -arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = (s16) -arg3;
        gte_rot_matrix_yxz((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
    if (!(arg1 & 0x80)) {
        temp_s0 = (unsigned char *)(temp_s0) + 0x2F0;
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = arg3;
        gte_rot_matrix_yxz((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
}

void moth_update_wings(s32 arg0) {
    extern s32 actor_rand_u8();

    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[0x18] != 0) {
        temp_s0[0x18]--;
        if ((temp_s0[9] & 1) && (temp_s0[0x18] & 1)) {
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
        }
    }
    if (temp_s0[9] & 0x80) {
        ((s32 (*)(s32, void *)) (&k_moth_wing_state_tbl)[temp_s0[6]])(arg0, temp_s0);
    }
}

void moth_wing_flap_burst(s32 arg0, void *arg1) {
    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg1) + (1))) = 0xCU;
    }
    moth_wing_flap_step(arg0, arg1);
    temp_v0 = (*(u8 *)((s8 *)(arg1) + (1))) - 1;
    (*(u8 *)((s8 *)(arg1) + (1))) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    moth_set_wing_rot(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_loop(s32 arg0, void *arg1) {
    moth_wing_flap_step(arg0, arg1);
    moth_set_wing_rot(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_single(s32 arg0, void *arg1) {
    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (1))) = 0;
    }
    moth_wing_flap_step(arg0, arg1);
    if ((*(s8 *)((s8 *)(arg1) + (1))) == 0) {
        if ((*(u8 *)((s8 *)(arg1) + (7))) == 2) {
            (*(s8 *)((s8 *)(arg1) + (1))) = 1;
        }
    } else if ((*(u8 *)((s8 *)(arg1) + (7))) == 1) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    moth_set_wing_rot(arg0, 0x83, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 0x84, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_step(s32 arg0, void *arg1) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        (*(s16 *)((s8 *)(arg1) + (4))) = -0x100;

    case 1:
        (*(s16 *)((s8 *)(arg1) + (2))) += 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) >= 0x300) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 2U;
            (*(s16 *)((s8 *)(arg1) + (2))) = 0x300;
        }
        break;
    case 2:
        (*(s16 *)((s8 *)(arg1) + (2))) -= 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) < -0xFF) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
            (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        }
        break;
    }
    (*(u16 *)((s8 *)(arg1) + (4))) = (*(u16 *)((s8 *)(arg1) + (2)));
}

s32 *moth_select_target(void *arg0) {
    extern S_800c76b0_u4_2 g_game_state;
    extern s32 g_player_actor;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &g_player_actor;
    (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
    if (g_game_state.unk19A5C & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = g_game_state.unk19D3C;
            (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 1;
        }
    }
    return var_a2;
}

s32 moth_check_target_in_cone(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    extern s32 actor_calc_turn_step_xz();

    extern S_800c76b0_u2 g_game_state;
    extern u8 g_player_actor[];

    MothTargetWork *target;
    s32 dist;
    s32 res;

    if (arg1 != 0) {
        target = (MothTargetWork *)g_game_state.f19D3C;
        dist = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        target = (MothTargetWork *)g_player_actor;
        dist = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    res = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, arg3);
    if ((dist < arg2) && (res == 0)) {
        if (target->life >= 0) {
            if (!(target->damage_cnt & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 moth_apply_swoop_hit(s32 arg0) {
    extern s32 actor_same_facing_hemi();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern f32 sndmgr_queue_actor_sfx();

    extern S_c76b0_u4 g_game_state;
    extern s32 g_player_actor;

    if (moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
        sndmgr_queue_actor_sfx(4, arg0);
        if (pl_apply_damage(0x14, 0) != 2) {
            moth_set_target_damage(0, actor_same_facing_hemi(arg0, (s32)&g_player_actor) & 0xFF);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFA, 0);
            return 1;
        }
        moth_set_target_dead(0);
        g_game_state.f19A80 |= 2;
        return 2;
    }
    if ((g_game_state.f19A5C & 0x10000000) && (moth_check_target_in_cone(arg0, 1, 0x73A, 0x180) != 0)) {
        sndmgr_queue_actor_sfx(4, arg0);
        if (partner_ai_apply_damage(0x14, 0, 0) != 2) {
            moth_set_target_damage(1, actor_same_facing_hemi(arg0, g_game_state.f19D3C) & 0xFF);
            return 1;
        }
        moth_set_target_dead(1);
        return 2;
    }
    return 0;
}

void moth_set_target_damage(s32 arg0, s32 arg1) {
    extern S_800c76b0_u4 g_game_state;
    extern s32 g_player_actor;

    s32 *var_a0;

    if (arg0 != 0) {
        var_a0 = g_game_state.unk19D3C;
    } else {
        var_a0 = &g_player_actor;
    }
    (*(s8 *)((s8 *)(var_a0) + (4))) = 2;
    (*(s8 *)((s8 *)(var_a0) + (5))) = arg1 + 2;
    (*(s8 *)((s8 *)(var_a0) + (6))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (7))) = 0;
    (*(u8 *)((s8 *)(var_a0) + (0x26F))) |= 0x80;
}

void moth_set_target_dead(s32 arg0) {
    extern S_c76b0_u5 g_game_state;
    extern u8 g_player_actor[];

    u8 *var_v1;
    if (arg0 != 0) {
        var_v1 = g_game_state.f19D3C;
    } else {
        var_v1 = g_player_actor;
    }
    var_v1[4] = 3;
    var_v1[5] = 0;
    var_v1[6] = 0;
    var_v1[7] = 0;
}

void moth_spawn_part_fx(void *arg0, s32 arg1, u8 arg2) {
    extern s32 esp_spawn_basic();
    extern GlobalC76B0 g_game_state;
    extern s32 g_player_actor;
    extern Entry6 k_moth_esp_def_tbl[];

    SVECTOR sp10;
    s32 a1;
    void *v0;
    MothPartWork *part;
    Entry6 *s0;
    u8 flag;
    u32 id;

    void *p;
    s0 = &k_moth_esp_def_tbl[arg2];
    p = (void *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (*(u8 *)((s8 *)p + 0x2B4) != 0) {
        v0 = g_game_state.unk_19D3C;
    } else {
        v0 = &g_player_actor;
    }
    a1 = (s16)actor_atan2_xz(
        *(s16 *)((s8 *)arg0 + 0x2A),
        *(s16 *)((s8 *)arg0 + 0x32),
        *(s16 *)((s8 *)v0 + 0x2A),
        *(s16 *)((s8 *)v0 + 0x32));
    part = &(*(MothPartWork **)((s8 *)p + 0x234))[arg1 & 0xFF];
    flag = s0->unk_0;
    id = flag & 0x7F;
    if (!(flag & 0x80)) {
        sp10.vx = part->world_x_lo;
        sp10.vy = part->world_y_lo;
        sp10.vz = part->world_z_lo;
        esp_spawn_basic((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, &k_gte_identity_mtx, &sp10);
    } else {
        sp10.vz = 0;
        sp10.vy = 0;
        sp10.vx = 0;
        esp_spawn_basic((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, part->world_mtx, &sp10);
    }
}

void moth_spawn_wing_fx(void *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic();
    extern Ovl35Tbl1 k_moth_esp_def_tbl[];

    SVECTOR sv1;
    SVECTOR sv2;
    s16 *q;
    s32 idx;
    Ovl35Tbl1 *t1;
    s32 id;
    MothPartWork *p;

    q = &k_moth_wing_fx_ofs_tbl[arg2 * 4];
    idx = *q++;
    id = arg1 & 0x7F;
    t1 = &k_moth_esp_def_tbl[id];
    p = &(*(MothPartWork **)((u8 *)arg0 + 0x234))[idx];
    if (!(arg1 & 0x80)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        esp_spawn_basic(((t1->b0 & 0x7F) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, *(s16 *)((u8 *)arg0 + 0x66), p->world_mtx, &sv1);
    } else {
        sv1.vx = p->world_x_lo;
        sv1.vy = *(s16 *)((u8 *)arg0 + 0x25E);
        sv1.vz = p->world_z_lo;
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        moth_spawn_rotated_fx(arg0, id, &sv1, &sv2);
    }
}

void moth_spawn_rotated_fx(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    extern s32 esp_spawn_basic();
    extern Entry35 k_moth_esp_def_tbl[];

    SVECTOR sv;
    MATRIX mat;
    Entry35 *temp_s0;

    temp_s0 = &k_moth_esp_def_tbl[arg1 & 0x7F];
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, &mat);
    gte_apply_matrix_sv_asm(&mat, arg3, &sv);
    sv.vx += arg2->vx;
    sv.vy += arg2->vy;
    sv.vz += arg2->vz;
    esp_spawn_basic(((temp_s0->b0 & 0x7F) << 0x18) | ((temp_s0->b1 + temp_s0->h2) << 0x10) | temp_s0->h4, (*(s16 *)((s8 *)(arg0) + (0x66))), &k_gte_identity_mtx, &sv);
}

void moth_set_hitbox_mode(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
        (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x578;
        return;
    }
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x7D0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 4;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 4;
}
