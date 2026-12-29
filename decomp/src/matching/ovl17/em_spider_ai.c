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
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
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
    u8 pad0[0x4E];
    s16 world_x;
    u8 pad50[6];
    s16 world_z;
} SpiderSplashPart;
typedef struct {
    u8 pad0[0x66];
    s16 yaw;
    u8 pad68[0x140];
    s16 ground_y;
    u8 pad1AA[0x8A];
    SpiderSplashPart *parts;
    u8 pad238[0x9A];
    u8 active_flag;
    u8 pad2D3[3];
    s8 splash_cooldown;
    u8 pad2D7[3];
    s8 splash_flag_a;
    s8 splash_flag_b;
} SpiderSplashActor;
typedef struct {
    u8 pad0[0xC];
    u32 height_limit;
} SpiderWallHit;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    u8 floor_mask_idx;
    u8 pad1A3[0x121];
    SpiderWallHit *cur_wall_hit;
} SpiderWallActor;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
} SpiderPosActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19AAC - 0x19A60];
    s32 f19AAC;
    u8 pad2[0x19D3C - 0x19AB0];
    SpiderPosActor *f19D3C;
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

extern Entry12 k_spider_floor_walk_params[];
extern Table16 k_spider_turn_step_tbl;
extern s32 k_spider_ceiling_state_tbl;
extern u16 k_spider_ceil_avoid_speed;
extern s32 k_spider_wall_state_tbl;
extern s16 k_spider_wall_descent_angles[];
extern s32 k_spider_wall_ambush_tbl;
extern s32 k_spider_damage_weapon_tbl[];
extern s32 k_spider_damage_light_tbl;
extern u8 k_spider_flinch_recover_tbl[];
extern s32 k_spider_damage_heavy_tbl;
extern s32 k_spider_damage_ceil_knock_tbl;
extern s32 k_spider_damage_wall_knock_tbl;
extern u8 k_spider_pierce_blood_parts[];
extern void (*k_spider_die_weapon_tbl[])(void *, s32, s32);
extern s32 k_spider_die_std_surface_tbl;
extern s32 k_spider_die_ceiling_tbl;
extern s32 k_gte_identity_mtx;
extern OffTbl k_spider_water_splash_offsets[];
extern s32 k_spider_die_wall_tbl;
extern s32 k_spider_die_abdomen_tbl;
extern s32 k_spider_die_wall_abdomen_tbl;
extern u8 k_spider_water_bob_offsets[];
extern Entry6 k_spider_fx_desc_tbl[];
extern u8 k_spider_footstep_se_tbl[];
extern u8 k_spider_spark_part_ids[];

extern void spider_idle_anim_step();
extern void actor_turn_toward_xz(Work_u4 *, s32, s32, s32);
extern s32 actor_trigger_anim_sfx();
extern s32 sca_check_actor_collision();
extern s32 spider_ai_dispatch();
extern s32 actor_set_defeated_flag();
extern void shadow_set_slot_color(SubWork *, u32);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, Obj *);
extern void sca_query_floor_ceil_y(void *, s32, s32, s32);
extern s32 actor_same_facing_hemi();
extern s32 pl_apply_damage();
extern s32 partner_ai_apply_damage();
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_large();
extern Work_u5 *em_mgr_spawn_enemy(s32);
extern u32 em_util_find_active_by_type(void *, s32, s32, s32);
s32 spider_spit_poison_exec(Work_u6 *arg0, s32 arg1, s32 arg2);
void spider_wall_idle(Work_u6_u1 *arg0, s32 arg1, s32 arg2);
s32 spider_calc_wall_spit_angle(void *arg0);
void spider_damage_ceiling_heavy_spawn(void *arg0, s32 arg1, s32 arg2);
void spider_spawn_water_splash_ring(SpiderSplashActor *actor);
s32 spider_die_burst_spawn_babies(s32 arg0, s32 arg1, s32 arg2);
s32 spider_die_abdomen_finish(s32 arg0, s32 arg1, s32 arg2);
void spider_burst_abdomen_part(Work17_u5_2 *arg0);
void spider_update_water_float(Work_u9_u5 *arg0);
void spider_calc_leg_stride(Work_u10_u5 *arg0, s8 arg1);
s32 spider_angle_diff_to_target(void *arg0, s16 arg1);
s32 spider_find_adjacent_wall(Work_u12 *arg0);
void spider_rotate_on_wall(s32 arg0, s32 arg1);
void spider_move_along_surface(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 spider_check_wall_margin(void *arg0, s16 arg1);
s32 spider_check_target_near_wall(Obj_ovl17_80166e18 *arg0, s32 arg1, s32 arg2);
s16 spider_wall_angle_diff_to_target(Obj_ovl17_80166f84 *arg0, s16 arg1);
void spider_spawn_fx(Work_u6_2 *arg0, u8 arg1, u8 arg2);
void spider_spawn_poison_spit(Work_u1 *arg0, s32 arg1, s16 arg2);
s32 spider_check_melee_targets(SpiderPosActor *actor, s32 arg1, s32 arg2);
s32 spider_sever_random_leg(Work17_u6 *arg0);
void spider_spawn_spiderlings(Work_u5 *arg0, u16 arg1, u8 arg2);
void spider_set_target_damage_state(s32 arg0, s32 arg1);
void spider_set_target_death_state(s32 arg0);
void spider_play_footstep_se(void *arg0);
void spider_tint_body_parts(void *arg0, s32 arg1);
s32 spider_check_surface_landing(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void spider_floor_idle(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern GlobalC76B0 g_game_state;

    s16 s2;
    u16 s1;

    spider_idle_anim_step(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = spider_angle_diff_to_target(arg0, 0x80);
    spider_angle_diff_to_target(arg0, 0x100);
    if ((s16)spider_angle_diff_to_target(arg0, 0x400) != 0 && s1 < 0x1F40U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
    }
    if (g_game_state.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (actor_rand_u8() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 < 0x1D4CU && s2 == 0 && s1 > 0xBB8U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
        }
        if (s1 < 0x1770U && s2 == 0 && s1 > 0x3E8U) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}

void spider_floor_walk(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        {
            s32 mot = k_spider_floor_walk_params[*((u8 *)arg0 + 5) - 1].f0;
            *((u8 *)arg0 + 6) = 1;
            arg0->f1E4 = 0;
            arg0->f1E8 = (mot << 24) + 0x300;
        }
        arg0->f1F4 = actor_rand_u8() & 0x2E;
    case 1:
        arg0->f66 += spider_angle_diff_to_target(arg0, k_spider_floor_walk_params[*((u8 *)arg0 + 5) - 1].f6);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        spider_play_footstep_se(arg0);
        spider_calc_leg_stride(arg0, 1);
        arg0->f1F6 = arg0->f1E0;
        arg0->f1E0 += k_spider_floor_walk_params[*((u8 *)arg0 + 5) - 1].fA;
        if (--arg0->f1F4 == -1 || (arg0->f2BE == 0 && (arg0->f2D3 ? (arg0->f290 & 0x3FFFFFFF) < 1500 : arg0->f28C < 1500))) {
            arg0->f4 = 0x01000000;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, arg0->f2B6);
}

void spider_turn_random(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((actor_rand_u8() & 0xFF) + 0xA) & 0x3F);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x18U;
        if (actor_rand_u8() & 1) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = -0x18U;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        spider_play_footstep_se(arg0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void spider_turn_toward_target(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work_u3 *, s32, s32, s32);

    Table16 tbl = k_spider_turn_step_tbl;
    s16 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = (tbl.e[arg0->f04.b.b1 - 5].f00 << 24) + 0x300;
        arg0->f04.b.b2 = 1;
        arg0->f1F6 = (actor_rand_u8() & 0x1F) + 0x3C;
    case 1:
        d = spider_angle_diff_to_target(arg0, tbl.e[arg0->f04.b.b1 - 5].f06);
        arg0->f66 += d;
        arg0->f1F6--;
        if (arg0->f1F6 == -1 || d == 0) {
            arg0->f04.b.b2 = 2;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        spider_play_footstep_se(arg0);
        break;
    case 2:
        arg0->f04.w = 0x01000000;
        break;
    }
}

void spider_floor_melee_attack(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(Work_u4 *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(Work_u4 *, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(Work_u4 *, s32, s32, s32);
    extern GState g_game_state;
    extern Work_u4 g_player_actor;

    Work_u4 *target;

    if (arg0->f2D3 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x04000300;
        arg0->f04.b.b2 = 1;
        arg0->f1E4 = 0;
    case 1:
        {
            s32 r = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            arg0->f1E0 = 0x64;
            arg0->f04.b.b2 += r;
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x14;
        arg0->f04.b.b2 = 3;
    case 3:
        {
            s16 d = actor_calc_turn_step_xz(arg0, target->f28, target->f30, 0x40);
            arg0->f66 += d;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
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
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0xA;
        arg0->f1E0 = 0x12C;
    case 5:
        {
            s32 flag = 0;
            actor_turn_toward_xz(arg0, target->f28, target->f30, 0x10);
            actor_apply_local_vel_xz(arg0, arg0->f2B6);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            if (--arg0->f1F4 == -1 || arg0->f0D != 0xFF || (arg0->f1AC & 1) ||
                actor_calc_turn_step_xz(arg0, target->f28, target->f30, 0x200) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                arg0->f04.b.b2 = 6;
            }
            if (spider_check_melee_targets(arg0, 0x5DC, 0x10CC) != 0) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 6:
        arg0->f1E8 = 0x07000300;
        arg0->f1E0 = 0x64;
        arg0->f04.b.b2 = 7;
    case 7:
        actor_apply_local_vel_xz(arg0, arg0->f2B6);
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 8:
        arg0->f04.w = 0x01000000;
        arg0->f2B4 = 0xF;
        break;
    }
    spider_play_footstep_se(arg0);
}

void spider_spit_poison_state(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 pad[4];
    u8 temp_v1;
    (void)pad;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000300;
        spider_spawn_poison_spit(arg0, (*(u8 *)((s8 *)(arg0) + (0x2BE))) + 8, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x2B6)))));
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400));
        break;
    case 3:
        if (spider_spit_poison_exec(arg0, arg1, arg2) != 0) {
finish_spit:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0xF;
        }
        break;
    case 2:
        goto finish_spit;
    }
    spider_play_footstep_se(arg0);
    actor_trigger_anim_sfx(arg0);
}

s32 spider_spit_poison_exec(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);

    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 id;

    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x0A000300;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        if (*arg0->f214 & 0x10000) {
            arg0->f7 = 2;
            sndmgr_queue_actor_sfx(3, arg0);
            if (arg0->f2BE < 2) {
                spider_spawn_poison_spit(arg0, arg0->f2BE + 8, (s16)(arg0->f66 + arg0->f2B6));
            } else {
                if ((arg0->f2D3 != 0) ? ((arg0->f290 & 0x3FFFFFFF) < 3000) : (arg0->f28C < 3000)) {
                    id = 0x89;
                } else {
                    id = 0x88;
                }
                spider_spawn_poison_spit(arg0, id, spider_calc_wall_spit_angle(arg0));
            }
        }
        break;
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f7 = 3;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

void spider_sidestep_evade(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_apply_matrix_sv_asm();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0_u7 g_game_state;
    extern s32 g_player_actor;

    MATRIX sp10;
    SVECTOR sp30;
    void *a3;
    s32 s0;

    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        a3 = g_game_state.unk_19D3C;
    } else {
        a3 = &g_player_actor;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x08000300;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        sp30.vy = actor_atan2_xz(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32));
        sp30.vx = 0;
        { s32 r1 = actor_rand_u8(); s32 r2 = actor_rand_u8(); s32 t = (r1 & 0xFF) + 0x380; sp30.vy += t + ((r2 & 1) << 0xB); }
        sp30.vz = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = sp30.vy;
        gte_rot_matrix_yxz(&sp30, &sp10);
        sp30.vx = (actor_rand_u8() & 0x3F) + 0x190;
        sp30.vy = 0;
        sp30.vz = 0;
        gte_apply_matrix_sv_asm(&sp10, &sp30, (s8 *)arg0 + 0x1E0);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += spider_angle_diff_to_target(arg0, 0x60);
        actor_apply_local_vel_xz(arg0, *(s16 *)((s8 *)arg0 + 0x2B6) + *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x2B6));
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s16 *)((s8 *)arg0 + 0x2BA) = 0;
        break;
    }
}

void spider_ceiling_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spider_ceiling_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void spider_ceiling_idle(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern GlobalC76B0 g_game_state;

    s16 s2;
    u16 s1;

    spider_idle_anim_step(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = spider_angle_diff_to_target(arg0, 0x80);
    spider_angle_diff_to_target(arg0, 0x100);
    spider_angle_diff_to_target(arg0, 0x400);
    if (g_game_state.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (actor_rand_u8() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 > 0xBB8U && s1 < 0x1D4CU) {
            if (s2 != 0) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            } else if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            }
        }
        if (s1 < 0xBB8U && s2 == 0) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}

void spider_ceiling_crawl(void *arg0, s32 arg1, s32 arg2) {
    extern s32 gte_sqrt_u32();
    extern GlobalC76B0_u1 g_game_state;

    void *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    spider_floor_walk(arg0, arg1, arg2);
    s1 = *(void **)((s8 *)arg0 + 0x2DC);
    s2 = 0x270F;
    if (s1 != NULL && *(u8 *)((s8 *)s1 + 4) != 7) {
        dx = *(s32 *)((s8 *)arg0 + 0x28) - *(s32 *)((s8 *)s1 + 0x28);
        dz = *(s32 *)((s8 *)arg0 + 0x30) - *(s32 *)((s8 *)s1 + 0x30);
        s2 = gte_sqrt_u32(dx * dx + dz * dz);
        if (*(u8 *)((s8 *)s1 + 0x2BE) < 2U) {
            s2 = 0x270F;
        }
    }
    if (sca_check_actor_collision((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x200) == 0 &&
        sca_check_actor_collision((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400) != 0) {
        if (s2 < 0x9C4) {
            *(s8 *)((s8 *)arg0 + 5) = (s1 != NULL) ? 0xB : 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        } else if (*(u8 *)((s8 *)arg0 + 0x2CE) == 0 && !(g_game_state.unk_19A78 & 0x20)) {
            *(u8 *)((s8 *)arg0 + 0x2CC) = spider_find_adjacent_wall(arg0);
            if (*(u8 *)((s8 *)arg0 + 0x2CC) != 0) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { *(u8 *)((s8 *)arg0 + 0x2CC) = 0; } }
                ok = 0;
                *(u8 *)((s8 *)arg0 + 0x2CC) -= 1;
                if (spider_check_wall_margin(arg0, 0x400) == 0) {
                    ok = spider_check_wall_margin(arg0, -0x400) == 0;
                }
                if (ok != 0 && spider_check_target_near_wall(arg0, *(s32 *)((s8 *)arg0 + 0x2C4), *(u8 *)((s8 *)arg0 + 0x2CC)) != 0) {
                    *(s8 *)((s8 *)arg0 + 5) = 0xA;
                    *(s16 *)((s8 *)arg0 + 6) = 0;
                    *(s8 *)((s8 *)arg0 + 0x2D2) = 1;
                    g_game_state.unk_19A78 |= 0x20;
                }
            }
        } else {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        }
    }
}

void spider_ceiling_spit_attack(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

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
        temp_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + temp_v0);
        actor_apply_local_vel_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0x1F) + 0x2D);
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        
    case 3:
        temp_v0_2 = spider_angle_diff_to_target(arg0, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0_2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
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
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0x1F) + 0xA);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
        
    case 5:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + spider_angle_diff_to_target(arg0, 0x10));
        actor_apply_local_vel_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        temp_v0_4 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0_4;
        if ((temp_v0_4 << 0x18) == 0) {
            sndmgr_queue_actor_sfx(3, arg0);
            spider_spawn_poison_spit(arg0, 0x8A, (s16) (*(u16 *)((s8 *)(arg0) + (0x66))));
            (*(u8 *)((s8 *)(arg0) + (0x206))) = 0xCU;
        }
        temp_v0_5 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_5;
        var_s0 = 0;
        if (((s16) temp_v0_5 == -1) || ((spider_angle_diff_to_target(arg0, 0x200) << 0x10) != 0)) {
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
        actor_apply_local_vel_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400));
        break;
    case 8:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0x3C;
        break;
    }
    spider_play_footstep_se(arg0);
}

void spider_ceiling_to_wall(Work_u1_2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u1_2 *, s16);
    extern s32 skelanim_step_euler_keyframe(Work_u1_2 *, s32, s32, s32);
    extern GState_u1 g_game_state;
    extern Chunk32 k_spider_surface_hitbox_tbl[];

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
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1E0 = 0x19;
        arg0->f1E4 = 0;
        arg0->f120 = k_spider_surface_hitbox_tbl[1];
        arg0->f1E8 = 0x0E000300;
    case 3:
        actor_apply_local_vel_xz(arg0, arg0->f2B6);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f2BE = 2;
            arg0->f1E0 = 0x1C2;
            actor_apply_local_vel_xz(arg0, arg0->f2B6);
            arg0->f2D2 = 0;
            arg0->f2C += 0x4E2;
            arg0->f2C8 = arg0->f2C;
            g_game_state.f19A78 &= ~0x20;
            spider_wall_idle(arg0, arg1, arg2);
        }
        break;
    }
    spider_play_footstep_se(arg0);
}

void spider_ceiling_avoid_peer(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz();

    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    void *temp_a2;

    temp_a2 = (*(s32 **)((s8 *)(arg0) + (0x2DC)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_a2) + (0x28))), (*(s32 *)((s8 *)(temp_a2) + (0x30))), 0x40);
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    spider_play_footstep_se(arg0);
    spider_calc_leg_stride(arg0, 1);
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) += k_spider_ceil_avoid_speed;
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
        actor_apply_local_vel_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
    }
}

void spider_wall_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spider_wall_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void spider_wall_init_pose(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern Block32 k_spider_surface_hitbox_tbl[];

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x64))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x64))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x400;
    }
    *(Block32 *)((u8 *)arg0 + 0x120) = k_spider_surface_hitbox_tbl[2];
    (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spider_wall_idle(Work_u6_u1 *arg0, s32 arg1, s32 arg2) {
    extern Work_u6_u1 g_player_actor;
    extern s32 aot_get_water_height_at(s32, s32);

    extern s32 actor_rand_u8(void);
    extern GState_u6 g_game_state;

    Work_u6_u1 *target;
    s32 dy;
    s32 h;

    spider_wall_init_pose(arg0, arg1, arg2);
    if (arg0->f2D3 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    dy = target->f2C - arg0->f2C;
    if (dy >= 0xDAD) {
        h = aot_get_water_height_at(arg0->f28, arg0->f30);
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
            s32 r = actor_rand_u8();
            arg0->f05 = 1;
            arg0->f2CD = 2;
            arg0->f06 = 0;
            arg0->f1F4 += r & 3;
            return;
        }
    }
    arg0->f05 = 2;
    arg0->f06 = 0x100;
    arg0->f1F4 = (actor_rand_u8() & 0xF) + 0x1E;
}

void spider_wall_crawl_forward(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        spider_move_along_surface(arg0, 0, 0, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    spider_play_footstep_se(arg0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((actor_rand_u8() & 0xF) + 0xF);
    }
}

void spider_wall_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0 ? ((u32) ((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) < 0xBB8U) : ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xBB8U)) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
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

void spider_wall_turn_to_target(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->sub_state.bytes.sub) {
    case 0:
        arg0->sub_state.bytes.sub = 1;
        arg0->f1F6 = spider_wall_angle_diff_to_target(arg0, 0x20);
        if (arg0->f1F6 == 0) {
            arg0->f5 = 7;
            arg0->sub_state.pair = 0;
            break;
        }
        arg0->f1F4 = (arg0->f1F6 > 0) ? 0x400 : -0x400;
        if (arg0->f2CC == 0) {
            arg0->f1F4 = -arg0->f1F4;
        }
    case 1:
        arg0->sub_state.bytes.sub = 2;
        arg0->f206 = (actor_rand_u8() & 0xF) + 0xF;
        arg0->f1E8 = 0x02000300;
    case 2:
        spider_rotate_on_wall(arg0, arg0->f1F6);
        if ((arg0->f2C2 & 0xFFF) == (arg0->f1F4 & 0xFFF)) {
            arg0->f5 = 6;
            arg0->sub_state.pair = 0;
        } else if (--arg0->f206 == 0) {
            arg0->sub_state.bytes.sub = 3;
            arg0->f206 = (actor_rand_u8() & 0xF) + 1;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->sub_state.bytes.sub = 1;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    spider_play_footstep_se(arg0);
}

void spider_wall_turn_for_descent(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work_u10 *, s32, s32, s32);
    extern GState_u10 g_game_state;

    s32 v;
    u16 av;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        if (arg0->f2CD == 0) {
            s16 *tbl = k_spider_wall_descent_angles;
            arg0->f1F6 = tbl[actor_rand_u8() & 7];
        } else {
            arg0->f1F6 = 0x40;
        }
        arg0->f2D2 = 1;
    case 1:
        arg0->f04.b.b2 = 2;
        if (arg0->f2CD == 0) {
            arg0->f206 = (actor_rand_u8() & 0xF) + 0xF;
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
        spider_rotate_on_wall(arg0, arg0->f1F6);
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
                if (g_game_state.f19A78 & 0x20) {
                    arg0->f04.b.b2 = 4;
                    arg0->f1E8 = 0x300;
                } else {
                    arg0->f04.b.b2 = 5;
                }
            }
        }
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f206 = (actor_rand_u8() & 0xF) + 0xF;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 4:
        if (g_game_state.f19A78 & 0x20) {
            break;
        }
    case 5:
        arg0->f04.b.b2 = 6;
        arg0->f2C2 = 0x800;
        arg0->f2D2 = 1;
        g_game_state.f19A78 |= 0x20;
        arg0->f1E0 = 0x64;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8 = 0x02000300;
        break;
    case 6:
        spider_move_along_surface(arg0, 0, 0, 0);
        if (arg0->f2C <= arg0->f2C8) {
            arg0->f2C = arg0->f2C8;
            arg0->f04.b.b1 = 5;
            arg0->f04.h.h2 = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    spider_play_footstep_se(arg0);
}

void spider_wall_to_floor(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(void *, s32, s32);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 gte_sqrt_u32(s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u11 g_game_state;
    extern Chunk32 k_spider_surface_hitbox_tbl[];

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
        arg0->f120 = k_spider_surface_hitbox_tbl[1];
        arg0->f1E8 = 0x300;
    case 1:
        s1 = arg0->f2DC;
        if (s1 != NULL && *((u8 *)s1 + 4) != 7) {
            dx = arg0->f28 - s1->f28;
            dz = arg0->f30 - s1->f30;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            if (s1->f2BE != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x0E000300;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        actor_apply_local_vel_yz(arg0, 0, arg0->f2C2);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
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
            actor_apply_local_vel_xz(arg0, arg0->f2B6);
            arg0->f120 = k_spider_surface_hitbox_tbl[0];
            *(s16 *)((u8 *)arg0 + 0x134) = 0;
            arg0->f4 = 0x01000000;
            arg0->f2D2 = 0;
            g_game_state.f19A78 &= ~0x20;
            arg0->f2C1 = 0;
        }
        break;
    }
    spider_play_footstep_se(arg0);
}

void spider_wall_rush_attack(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0xF) + 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000300;
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x05000300;
        }
        break;
    case 2:
        spider_move_along_surface(arg0, 0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        if ((spider_check_wall_margin(arg0, *(s16 *)((s8 *)arg0 + 0x2C2)) != 0)
            || (*(u8 *)((s8 *)arg0 + 0xD) != 0xFF)
            || (*(s32 *)((s8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        if (spider_check_melee_targets(arg0, 0x7D0, 0x10CC) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    spider_play_footstep_se(arg0);
}

void spider_wall_spit_attack(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v0;
    s32 var_s0;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x10;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000300;
    case 1:
        temp_v0 = spider_wall_angle_diff_to_target(arg0, 0x40);
        spider_rotate_on_wall(arg0, temp_v0);
        if (temp_v0 == 0 || --(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000300;
            if ((*(u8 *)((s8 *)arg0 + 0x2D3) != 0 ? (u32)(*(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF) : *(u32 *)((s8 *)arg0 + 0x28C)) < 0xBB8U) {
                var_s0 = 0x89;
            } else {
                var_s0 = 0x88;
            }
            spider_spawn_poison_spit(arg0, var_s0, spider_calc_wall_spit_angle(arg0));
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    case 3:
        if (spider_spit_poison_exec(arg0, arg1, arg2) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

s32 spider_calc_wall_spit_angle(void *arg0) {
    s16 var_v1;

    var_v1 = (*(s16 *)((s8 *)(arg0) + (0x2C2)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        var_v1 = -var_v1;
    }
    return (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) + (var_v1 - (var_v1 >> 2))) & 0xFFF;
}

void spider_wall_ambush_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spider_wall_ambush_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void spider_wall_ambush_init(void *arg0, s32 arg1, s32 arg2) {
    spider_wall_init_pose(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void spider_wall_ambush_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u32 var_v0;

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_v0 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((var_v0 < 0x1C20U) || (spider_check_target_near_wall(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(u8 *)((s8 *)(arg0) + (0x2CC)))) != 0)) {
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

void spider_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 aot_get_water_height_at();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = aot_get_water_height_at((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    ((s32 (*)(void *, s32, s32)) (k_spider_damage_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])(arg0, arg1, arg2);
}

void spider_damage_light_dispatch(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_spider_damage_light_tbl)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
}

void spider_damage_floor_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 actor_rand_u8();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            spider_spawn_fx(arg0, 0, 0);
        }
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400));
        return;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 1 || (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = (k_spider_flinch_recover_tbl[actor_rand_u8() & 7] << 0x10) + 0x01000000;
        }
        return;
    }
}

void spider_damage_ceiling_flinch(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a0) + (0x1E))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_a0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_a0) + (0x1C))) << 8) + (*(u8 *)((s8 *)(temp_a0) + (0x1D))) + 0x01000000);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            spider_spawn_fx(arg0, 0, 0);
        }
        spider_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    spider_damage_floor_flinch(arg0, arg1, arg2);
}

void spider_damage_wall_flinch(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
        spider_spawn_fx(arg0, 1, 0);
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        spider_ai_dispatch(arg0, arg1, arg2, temp_a3);
        return;
    }
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}

void spider_damage_heavy_dispatch(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_spider_damage_heavy_tbl)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
}

void spider_damage_floor_heavy(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        spider_sever_random_leg(arg0);
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        return;
    }
}

void spider_damage_ceiling_knock_dispatch(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        spider_sever_random_leg(arg0);
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        spider_ai_dispatch(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&k_spider_damage_ceil_knock_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    spider_damage_ceiling_heavy_spawn(arg0, arg1, arg2);
}

void spider_damage_ceiling_drop_init(s32 arg0) {
    extern s32 actor_rand_u8();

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
    spider_sever_random_leg(arg0);
    spider_spawn_spiderlings(arg0, 0x2004, (actor_rand_u8() & 1) + 1);
}

s32 spider_damage_ceiling_drop_fall(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();

    s16 temp_a0;
    s32 var_a0;

    actor_apply_local_vel_yz(arg0, 0, (s32) (*(s16 *)((s8 *)(arg0) + (0x1F4))));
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
        sndmgr_queue_actor_sfx(var_a0, arg0);
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spider_damage_drop_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        (*(s8 *)((s8 *)(temp_s1) + (0xB))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x0C000000);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void spider_damage_ceiling_heavy_spawn(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        spider_spawn_spiderlings(arg0, 0x2004, (actor_rand_u8() & 1) + 1);
    }
    spider_damage_floor_heavy(arg0, arg1, arg2);
}

void spider_damage_wall_knock_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        spider_sever_random_leg(arg0);
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        spider_ai_dispatch(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&k_spider_damage_wall_knock_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    spider_sever_random_leg(arg0);
    spider_spawn_spiderlings(arg0, 0x2004, (actor_rand_u8() & 1) + 1);
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}

void spider_damage_wall_drop_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    spider_damage_ceiling_drop_init(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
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

void spider_damage_wall_drop_fall(Work17 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    extern f32 sndmgr_queue_actor_sfx();
    extern S32B k_spider_surface_hitbox_tbl;

    s32 var_a0;
    s16 temp_v1;
    s32 temp_t0;

    spider_move_along_surface(arg0, arg0->f1F4, arg0->f1F6, 0);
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
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f120 = k_spider_surface_hitbox_tbl;
        var_a0 = 5;
        arg0->f2C1 = 0;
        if (arg0->f2D6 < 0) {
            var_a0 = 6;
        }
        sndmgr_queue_actor_sfx(var_a0, arg0);
    }
}

void spider_damage_pierce_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    s32 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        spider_spawn_fx(arg0, k_spider_pierce_blood_parts[actor_rand_u8() & 3], 3);
        temp_v0 = actor_rand_u8() & 7;
        if (!(((s32) (*(u8 *)((s8 *)(arg0) + (0x2BC))) >> temp_v0) & 1)) {
            spider_spawn_fx(arg0, (temp_v0 * 2) + 3, 3);
        }
        if (((*(s8 *)((s8 *)(arg0) + (0x1ED))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EE))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EF))) < 0)) {
            spider_sever_random_leg(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EE))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EF))) = 6;
        }
    }
    spider_damage_light_dispatch(arg0, arg1, arg2);
}

void spider_damage_blast_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    s32 temp_a1;
    u32 var_s0;

    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    spider_damage_heavy_dispatch(arg0, arg1, arg2);
    for (var_s0 = 0; var_s0 < (u32)(2 - (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF)); var_s0++) {
        temp_a1 = (actor_rand_u8() & 0xF) + 3;
        { u8 *p = *(u8 **)((s8 *)(arg0) + (0x234)); p += temp_a1 * 0x178; if (((*(s32 *)p) & 0x4B) == 1) { spider_spawn_fx(arg0, temp_a1, 5); } }
    }
}

void spider_damage_fire_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    s32 temp_a1;
    u32 var_s0;
    Entry178 *p;

    var_s0 = 0;
    do {
        temp_a1 = (actor_rand_u8() & 0xF) + 3;
        p = *(Entry178 **)((s8 *)(arg0) + (0x234));
        p += temp_a1;
        if ((p->f0 & 0x4B) == 1) {
            spider_spawn_fx(arg0, temp_a1, 5);
        }
        var_s0 += 1;
    } while (var_s0 < 5U);
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    spider_damage_light_dispatch(arg0, arg1, arg2);
}

void spider_damage_acid_limb_hit(Work17_u5 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern S_800c76b0 g_game_state;

    s32 temp_a0;
    s32 temp_s1;
    s32 var_v1;
    u8 temp_a1;
    Sub17 *temp_a0_2;
    Sub17 *temp_t0;
    u8 *temp_s0;

    temp_s0 = arg0->f2B4;
    temp_a0 = actor_rand_u8() & 7;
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
            if (g_game_state.unk21962 & 8) {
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
    spider_spawn_fx(arg0, temp_s1, 7);
    temp_t0 = &arg0->f234[temp_s1];
    temp_t0->f60 = 0x102F4F;
    arg0->f5 = 2;
    spider_damage_light_dispatch(arg0, arg1, arg2);
}

void spider_damage_spark_hit(void *arg0, s32 arg1, s32 arg2) {

    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x14;
    spider_spawn_fx(arg0, 0, 0xA);
    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    spider_damage_heavy_dispatch(arg0, arg1, arg2);
}

void spider_damage_flame_tick(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    s32 temp_a1;
    u32 var_s0;
    u8 temp_a3;
    void *temp_s1;
    u8 *p;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s1) + (0x25))) == 0) {
        var_s0 = 0;
        do {
            temp_a1 = (actor_rand_u8() & 0xF) + 3;
            p = (*(u8 **)((s8 *)(arg0) + (0x234)));
            p += temp_a1 * 0x178;
            if ((*(s32 *)p & 0x4B) == 1) {
                spider_spawn_fx(arg0, temp_a1, 5);
            }
            var_s0 += 1;
        } while (var_s0 < 5U);
        (*(u8 *)((s8 *)(temp_s1) + (0x25))) = 0x1EU;
    }
    temp_a3 = (*(u8 *)((s8 *)(temp_s1) + (0x1D)));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s1) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s1) + (0x1C))) << 8) + temp_a3 + 0x01000000);
    spider_ai_dispatch(arg0, arg1, arg2, temp_a3);
}

void spider_die_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 aot_get_water_height_at();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = aot_get_water_height_at((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    k_spider_die_weapon_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    spider_update_water_float(arg0);
    actor_set_defeated_flag(arg0);
}

void spider_die_std_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)(void *, s32, s32)) (&k_spider_die_std_surface_tbl)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
        return;
    }
    spider_die_burst_spawn_babies(arg0, arg1, arg2);
}

void spider_die_floor_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();


    s32 temp_v1;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            spider_spawn_fx(arg0, 0, 0);
        }
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x80000) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if (((s32) temp_v1 >= 9) && (((s32) temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                spider_spawn_fx(arg0, 0, 7);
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

void spider_die_ceiling_dispatch(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_spider_die_ceiling_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void spider_die_ceiling_init(void *arg0) {

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C090000;
    (*(s32 *)((s8 *)(arg0) + (0x2C))) += 0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) { spider_spawn_fx(arg0, 0, 0); }
}

void spider_die_ceiling_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 actor_apply_local_vel_yz();

    extern f32 sndmgr_queue_actor_sfx();

    s32 var_a1;
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    actor_apply_local_vel_yz(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if (spider_check_surface_landing(arg0, 0, 0, 0) != 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
        var_a1 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a1 = 6;
        }
        sndmgr_queue_actor_sfx(var_a1, arg0);
        spider_spawn_water_splash_ring(arg0);
        if ((*(s8 *)((s8 *)(temp_s1) + (0x22))) < 0) {
            switch ((*(u8 *)((s8 *)(temp_s1) + (0x24)))) {
            case 9:
            case 10:
            case 16:
                spider_spawn_fx(arg0, 0, 7);
                break;
            }
        }
    }
}

void spider_spawn_water_splash_ring(SpiderSplashActor *actor) {
    extern void esp_spawn_basic();

    extern GlobalC76B0_u3 g_game_state;

    SVECTOR sv;
    u32 i;
    SpiderSplashPart *p;

    if (actor->active_flag != 0) {
        g_game_state.f_19A78 &= ~0x20;
    }
    if (actor->splash_cooldown <= 0) {
        p = actor->parts;
        for (i = 0; i < 8; i++) {
            sv.vx = p->world_x + k_spider_water_splash_offsets[i].x;
            sv.vy = actor->ground_y;
            sv.vz = p->world_z + k_spider_water_splash_offsets[i].z;
            esp_spawn_basic(0x1A002000, actor->yaw, &k_gte_identity_mtx, &sv);
        }
        actor->splash_flag_a = 1;
        actor->splash_flag_b = 1;
    }
}

void spider_die_land_finish(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x80000) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D5))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 1;
            (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
        }
    }
}

void spider_die_wall_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spider_die_wall_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void spider_die_wall_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();


    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01090000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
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
        spider_spawn_fx(arg0, 0, 0);
    }
}

void spider_die_wall_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    extern s32 sndmgr_queue_actor_sfx();
    extern Copy32 k_spider_surface_hitbox_tbl;

    u8 *s1;
    s32 v0;
    s32 v1;

    s1 = (u8 *)arg0 + 0x2B4;
    spider_move_along_surface(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x1F6), 0);
    *(u16 *)((s8 *)arg0 + 0x1E0) += 0x28;
    if (spider_check_surface_landing(arg0, 0x190, 0, 0) != 0) {
        v0 = *(u8 *)((s8 *)arg0 + 0x2CC);
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s16 *)((s8 *)arg0 + 0x68) = 0;
        *(s8 *)((s8 *)arg0 + 6) = 2;
        *(s16 *)((s8 *)arg0 + 0x66) = -(*(u16 *)((s8 *)arg0 + 0x2C2) + ((v0 << 10) * (v0 & 1)));
        s1[0xA] = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0C090000;
        *(s32 *)arg0 |= 0x42;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        *(Copy32 *)((s8 *)arg0 + 0x120) = k_spider_surface_hitbox_tbl;
        s1[0xD] = 0;
        sndmgr_queue_actor_sfx((*(s8 *)((s8 *)arg0 + 0x2D6) < 0) ? 6 : 5, arg0);
        spider_spawn_water_splash_ring(arg0);
        if ((s8)s1[0x22] < 0) {
            v1 = s1[0x24];
            if (v1 >= 9 && (v1 < 0xB || v1 == 0x10)) {
                spider_spawn_fx(arg0, 0, 7);
            }
        }
    }
}

s32 spider_die_burst_spawn_babies(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    spider_spawn_spiderlings(arg0, 0x2002, (actor_rand_u8() & 3) + 1);
    spider_spawn_fx(arg0, 0, 0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}

void spider_die_abdomen_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)(void *, s32, s32)) (&k_spider_die_abdomen_tbl)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])(arg0, arg1, arg2);
        return;
    }
    spider_die_abdomen_finish(arg0, arg1, arg2);
}

void spider_die_floor_abdomen_burst(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        (*(s32 *)(arg0)) |= 2;
        spider_spawn_fx(arg0, 0x13, 1);
        spider_burst_abdomen_part(arg0);
        spider_spawn_spiderlings(arg0, 0x2002, (actor_rand_u8() & 3) + 6);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if ((temp_v1 >= 9) && ((temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                spider_spawn_fx(arg0, 0, 7);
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

void spider_die_ceiling_abdomen_burst(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        spider_spawn_fx(arg0, 0x13, 1);
        spider_burst_abdomen_part(arg0);
        spider_spawn_spiderlings(arg0, 0x2004, (actor_rand_u8() & 3) + 6);
    }
    spider_die_ceiling_dispatch(arg0, arg1, arg2);
}

void spider_die_wall_abdomen_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spider_die_wall_abdomen_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void spider_die_wall_abdomen_init(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01090000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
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
    spider_burst_abdomen_part(arg0);
    spider_spawn_fx(arg0, 0x13, 1);
    spider_spawn_spiderlings(arg0, 0x2004, (actor_rand_u8() & 3) + 6);
}

s32 spider_die_abdomen_finish(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();


    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    spider_spawn_spiderlings(arg0, 0x2002, (actor_rand_u8() & 3) + 6);
    spider_spawn_fx(arg0, 0x13, 1);
    spider_burst_abdomen_part(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}

void spider_burst_abdomen_part(Work17_u5_2 *arg0) {
    extern S_c76b0 g_game_state;

    Part178 *p;
    u32 flags;
    u32 i;
    arg0->f25C |= 1;
    p = &arg0->f234[0x13];
    flags = *(u32 *)p;
    if (g_game_state.f21962 & 8) {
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
    spider_spawn_fx(arg0, 0x13, 1);
    for (i = 0; i < 4U; i++) {
        spider_spawn_fx(arg0, 0x13, 2);
    }
}

void spider_die_explosive_burn(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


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
            spider_spawn_fx(arg0, 0, var_s3);
            var_s1 = 0;
            do {
                temp_s0 = (actor_rand_u8() & 0xF) + 3;
                p = *(Entry178 **)((s8 *)(arg0) + (0x234));
                p += temp_s0;
                if ((p->f0 & 0x4B) == 1) {
                    spider_spawn_fx(arg0, temp_s0, var_s3);
                    spider_spawn_fx(arg0, temp_s0, 5);
                }
                var_s1 += 1;
            } while (var_s1 < 3U);
        }
    }
    spider_die_abdomen_dispatch(arg0, arg1, arg2);
}

void spider_die_fire_char(Work_u5_2 *arg0, s32 arg1, s32 arg2) {
    extern GStateE7 g_game_state_save_hi;
    extern s32 actor_rand_u8(void);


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
            spider_spawn_fx(arg0, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (actor_rand_u8() & 0xF) + 3;
                p = arg0->parts;
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(g_game_state_save_hi.f1962 & 8) || !(flags & 0x4A))) {
                    spider_spawn_fx(arg0, id, kind);
                    spider_spawn_fx(arg0, id, 5);
                }
            }
            spider_tint_body_parts(arg0, 0x202F2F);
        }
    }
    spider_die_std_dispatch(arg0, arg1, arg2);
}

void spider_die_acid_dissolve(s32 arg0, s32 arg1, s32 arg2) {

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
        spider_tint_body_parts(arg0, 0x101F3F);
        spider_spawn_fx(arg0, 0x13, 7);
        spider_spawn_fx(arg0, 0, 6);
        spider_spawn_fx(arg0, 1, 6);
        (*(s8 *)((s8 *)(arg0) + (0x2D5))) = 1;
    }
    spider_die_std_dispatch((void *)arg0, arg1, arg2);
}

void spider_die_spark_electrocute(s32 arg0, s32 arg1, s32 arg2) {

    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        spider_tint_body_parts(arg0, 0x3F3F3F);
        (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x1E;
        spider_spawn_fx(arg0, 0x13, 0xA);
        spider_spawn_fx(arg0, 0, 0xA);
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    spider_die_std_dispatch((void *)arg0, arg1, arg2);
}

void spider_state4_noop(void) {

}

void spider_dead_corpse(M2cAutoStruct_ovl17_801666c8_arg0 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();

    extern S_800c76b0_u5 g_game_state;

    u8 temp_v0;

    if (arg0->f_0x5 == 0) {
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f_0x5 = 1U;
            arg0->f_0x206 = (u8) ((actor_rand_u8() & 0x1F) + 0x1E);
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
        spider_update_water_float(arg0);
    }
    arg0->f_0x0 |= 0x04000000;
    if (arg0->f_0x2C < g_game_state.unk19AAC) {
        arg0->f_0x0 |= 0x08000000;
    }
}

void spider_update_blood_pool(Work_u8 *arg0) {
    extern s32 aot_get_water_height_at(s32, s32);

    SubWork *sub = arg0->f208;

    switch (arg0->f2C1) {
    case 0:
        if (aot_get_water_height_at(arg0->f28, arg0->f30) == 0) {
            arg0->f00 &= ~0x400;
            break;
        }
    case 1:
        arg0->f00 |= 0x400;
        break;
    case 2:
        if (aot_get_water_height_at(arg0->f28, arg0->f30) != 0) {
            break;
        }
        arg0->f2C1 = 3;
        shadow_set_slot_color(sub, 0xBF10BF00);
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

void spider_update_water_float(Work_u9_u5 *arg0) {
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
                s32 y = k_spider_water_bob_offsets[(arg0->f1F6++ & 0x3F) >> 3] + 70;
                arg0->f2C = h + y;
            }
            break;
        }
    }
}

void spider_calc_leg_stride(Work_u10_u5 *arg0, s8 arg1) {
    extern s32 gte_sqrt_u32(s32);

    extern void gte_rot_matrix_yxz(void *, MATRIX *);

    MATRIX m;
    MATRIX *m0;
    Part_u10 *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = &arg0->mat;
    p = arg0->parts;
    gte_rot_matrix_yxz(&arg0->f64, m0);
    gte_comp_matrix_asm(m0, &p->mat, &m);
    a = arg1;
    p = &p[(a << 3) + 4];
    if ((arg0->f2BC >> (u8)(arg1 << 2)) & 1) {
        arg0->f1E0 = 0;
        return;
    }
    gte_comp_matrix_asm(&m, &(p - 1)->mat, &m);
    gte_comp_matrix_asm(&m, &p->mat, &m);
    dx = (s16)m.t[0] - p->f4E;
    dz = (s16)m.t[2] - p->f56;
    arg0->f1E0 = gte_sqrt_u32(dx * dx + dz * dz);
}

s32 spider_angle_diff_to_target(void *arg0, s16 arg1) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0_u11 g_game_state;
    extern s32 g_player_actor;

    s32 *var_a2;
    s32 ret;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_a2 = g_game_state.unk19D3C;
    } else {
        var_a2 = &g_player_actor;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
        ret = actor_calc_turn_step_xz(arg0,
            (*(s32 *)((s8 *)(arg0) + (0x28))) - ((*(s32 *)((s8 *)(var_a2) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)))),
            (*(s32 *)((s8 *)(arg0) + (0x30))) - ((*(s32 *)((s8 *)(var_a2) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)))),
            arg1);
    } else {
        ret = actor_calc_turn_step_xz(arg0,
            (*(s32 *)((s8 *)(var_a2) + (0x28))),
            (*(s32 *)((s8 *)(var_a2) + (0x30))),
            arg1);
    }
    return ret;
}

s32 spider_find_adjacent_wall(Work_u12 *arg0) {
    extern Obj *g_sca_hit_list[];

    Obj **p;
    Sub *s;
    s32 r;
    s32 ry;

    p = g_sca_hit_list;
    s = &arg0->sub;
    while (*p != NULL) {
        r = sca_get_box_edge_dir(&arg0->f28, *p);
        s->f10 = *p++;
        s->f0E = r << 10;
        ry = (arg0->rot_y + 0x200) & 0xC00;
        if (s->f0E == ry && s->f10->f0C >= (u32)(-arg0->f2C / 1800)) {
            return (u16)r + 1;
        }
    }
    return 0;
}

void spider_rotate_on_wall(s32 arg0, s32 arg1) {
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

void spider_move_along_surface(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 gte_apply_matrix_sv_asm();

    extern s32 gte_rot_matrix_yxz();

    SVECTOR sv;
    MATRIX mat;

    sv.vx = *(u16 *)((s8 *)arg0 + 0x64) + arg1;
    sv.vy = *(u16 *)((s8 *)arg0 + 0x66) + arg2;
    sv.vz = *(u16 *)((s8 *)arg0 + 0x68) + arg3;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, (s8 *)arg0 + 0x1E0, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) += sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) += sv.vz;
}

s32 spider_check_wall_margin(void *arg0, s16 arg1) {
    extern s32 sca_get_box_side_coord();

    s32 temp_a2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2CC)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x2C4)));
    if (temp_v1 & 1) {
        arg1 -= 0x400;
        if ((s16) (arg1 + (temp_v1 << 0xA)) == 0x400) {
            return sca_get_box_side_coord(2, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x28)));
        } else {
            return sca_get_box_side_coord(0, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x28)));
        }
    } else {
        if (arg1 == 0x400) {
            return sca_get_box_side_coord(3, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x30)));
        } else {
            return sca_get_box_side_coord(1, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x30)));
        }
    }
}

s32 spider_check_target_near_wall(Obj_ovl17_80166e18 *arg0, s32 arg1, s32 arg2) {
    extern s32 sca_get_box_side_coord(s32);
    extern GlobalC76B0_u5 g_game_state;
    extern PosObj g_player_actor;

    PosObj *target;
    s32 val;

    if (arg0->f2D3 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    val = sca_get_box_side_coord((s16)arg2);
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

s32 spider_check_other_wall_hit(SpiderWallActor *actor, s16 arg1) {
    extern SpiderWallHit *g_sca_hit_list[];

    SpiderWallHit **p;
    if (sca_check_actor_collision(&actor->pos_x, arg1, 1 << actor->floor_mask_idx, 0x400) != 0) {
        for (p = g_sca_hit_list; *p != NULL; p++) {
            if (*p != actor->cur_wall_hit) {
                if ((*p)->height_limit >= (u32)(-actor->pos_y / 1800)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s16 spider_wall_angle_diff_to_target(Obj_ovl17_80166f84 *arg0, s16 arg1) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern GlobalC76B0_u5 g_game_state;
    extern PosObj g_player_actor;

    PosObj *target;
    u16 s64, s66, s68;
    s16 ret;

    if (arg0->f2D3 != 0) {
        target = g_game_state.f19D3C;
    } else {
        target = &g_player_actor;
    }
    s64 = arg0->f64;
    s68 = arg0->f68;
    s66 = arg0->f66;
    arg0->f64 = 0;
    arg0->f68 = 0;
    arg0->f66 = (arg0->f2CC << 10) & 0xFFF;
    ret = actor_calc_turn_step_xz(arg0, target->f28, target->f30, arg1);
    arg0->f64 = s64;
    arg0->f66 = s66;
    arg0->f68 = s68;
    return ret;
}

void spider_spawn_fx(Work_u6_2 *arg0, u8 arg1, u8 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u6 *);
    extern void gte_rot_matrix_yxz(SVECTOR_u6 *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u6 *, SVECTOR_u6 *);

    SVECTOR_u6 sp10;
    SVECTOR_u6 sp18;
    MATRIX sp20;
    s32 dir;
    s32 tmp;
    Part_u6 *p;
    Entry6 *e;
    s32 id;

    e = &k_spider_fx_desc_tbl[arg2 & 0x7F];
    tmp = actor_atan2_xz(arg0->f2A, arg0->f32, arg0->f2A, arg0->f32);
    p = arg0->f234;
    p += arg1;
    dir = (s16)tmp;
    id = e->f0 & 0x7F;
    if (e->f0 & 0x80) {
        sp10.vx = 0;
        sp10.vy = -100;
        sp10.vz = 0;
        esp_spawn_basic((id << 24) | (e->f1 << 16) | e->f4, dir, &p->mat, &sp10);
    } else {
        sp10.vx = 0;
        sp10.vy = dir;
        sp10.vz = 0;
        gte_rot_matrix_yxz(&sp10, &sp20);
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
        gte_apply_matrix_sv_asm(&sp20, &sp18, &sp10);
        sp10.vx += *((u16 *)((u8 *)p + 0x4E));
        sp10.vy += *((u16 *)((u8 *)p + 0x52));
        sp10.vz += *((u16 *)((u8 *)p + 0x56));
        if (arg2 & 0x80) {
            sp10.vy = arg0->f1A8;
        }
        esp_spawn_basic((id << 24) | (e->f1 << 16) | e->f4, dir, &k_gte_identity_mtx, &sp10);
    }
}

void spider_spawn_poison_spit(Work_u1 *arg0, s32 arg1, s16 arg2) {
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u1 *);
    extern void gte_rot_matrix_yxz(SVECTOR_u1 *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u1 *, SVECTOR_u1 *);

    SVECTOR_u1 v1;
    SVECTOR_u1 v2;
    MATRIX mat;
    Part_u1 *p;

    p = arg0->f234;
    sca_query_floor_ceil_y(arg0->f28, 0x64, 0x400, 0);
    if (!(arg1 & 0x80)) {
        v1.x = 0x3E8;
        v1.y = 0;
        v1.z = -0x64;
        esp_spawn_basic((arg1 << 16) | 0x1D001000, arg2, p->f38, &v1);
    } else {
        v1.x = arg0->f64;
        v1.y = arg0->f66;
        v1.z = arg0->f68;
        gte_rot_matrix_yxz(&v1, &mat);
        v2.x = 0x3E8;
        v2.y = 0;
        v2.z = -0x64;
        gte_apply_matrix_sv_asm(&mat, &v2, &v1);
        v1.x += p->f4E;
        v1.y += p->f52;
        v1.z += p->f56;
        esp_spawn_basic(((arg1 & 0x7F) << 16) | 0x1D001000, arg2, &k_gte_identity_mtx, &v1);
    }
}

s32 spider_apply_melee_hit(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0_u6 g_game_state;
    extern s32 g_player_actor;

    s32 *var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;

    if (arg1 != 0) {
        var_s0 = g_game_state.unk19D3C;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s0 = &g_player_actor;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    var_v0 = 0;
    if (var_v0_2 < arg2) {
        var_v0 = 0;
        if (!((*(u8 *)((s8 *)(var_s0) + (0x26F))) & 0x80)) {
            if (arg1 != 0) {
                var_v1 = partner_ai_apply_damage(arg0, 0x14, 0);
            } else {
                var_v1 = pl_apply_damage(0x14, 0);
            }
            if (var_v1 != 2) {
                spider_set_target_damage_state(arg1, actor_same_facing_hemi(arg0, var_s0) & 0xFF);
                return 1;
            }
            spider_set_target_death_state(arg1);
            return 1;
        }
    }
    return var_v0;
}

s32 spider_check_melee_targets(SpiderPosActor *actor, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    extern S_c76b0_u6_2 g_game_state;

    s32 var_v0;
    s32 var_v0_2;

    var_v0 = actor->pos_y - g_game_state.f19AAC;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    if ((var_v0 < arg2) && (spider_apply_melee_hit(actor, 0, arg1) != 0)) {
        sndmgr_queue_actor_sfx(1, actor);
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(8, 0xC8, 0);
        return 1;
    }
    if (g_game_state.f19A5C & 0x10000000) {
        var_v0_2 = actor->pos_y - g_game_state.f19D3C->pos_y;
        if (var_v0_2 < 0) {
            var_v0_2 = -var_v0_2;
        }
        if ((var_v0_2 < arg2) && (spider_apply_melee_hit(actor, 1, arg1) != 0)) {
            sndmgr_queue_actor_sfx(1, actor);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 spider_sever_random_leg(Work17_u6 *arg0) {
    extern S_800e76b0 g_game_state_save_hi;
    extern s32 actor_rand_u8(void);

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
        temp_a2 = actor_rand_u8() & 7;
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
                    if (g_game_state_save_hi.unk1962 & 8) {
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
                spider_spawn_fx(arg0, temp_a1, 1);
                return 0;
            }
        }
        spider_spawn_fx(arg0, 0x13U, 1);
        return 1;
    }
    return 1;
}

void spider_spawn_spiderlings(Work_u5 *arg0, u16 arg1, u8 arg2) {
    extern S_80167d10 k_spider_surface_hitbox_tbl;
    extern s32 actor_rand_u8(void);

    Work_u5 *em;
    u32 n;

    if (arg0->f2D8 == 14) {
        return;
    }
    n = em_util_find_active_by_type(arg0, 0, 38, 0);
    if (n + arg2 >= 18) {
        if ((arg2 = 17 - n) == 0) {
            return;
        }
    }
    while (arg2--) {
        em = em_mgr_spawn_enemy(38);
        if (em == NULL) {
            break;
        }
        em->f1AA = arg1 | (arg0->f1A8 != 0);
        em->f28 = arg0->f28;
        em->f2C = arg0->f2C;
        em->f30 = arg0->f30;
        if (arg0->f2BE < 2) {
            em->f66 = (actor_rand_u8() & 0xFF) << 4;
        } else {
            s32 r = (actor_rand_u8() & 0xFF) << 2;
            s32 base = (arg0->f2CC << 10) - 0x200;
            em->f66 = base + r;
        }
        em->f284 = 1;
        em->f120 = k_spider_surface_hitbox_tbl.f60;
    }
}

void spider_set_target_damage_state(s32 arg0, s32 arg1) {
    extern S_c76b0_u6 g_game_state;
    extern u8 g_player_actor[];

    u8 *p;
    if (arg0 != 0) {
        p = g_game_state.f19D3C;
    } else {
        p = g_player_actor;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}

void spider_set_target_death_state(s32 arg0) {
    extern S_800c76b0_u6 g_game_state;
    extern s32 g_player_actor;

    s32 *var_v1;

    if (arg0 != 0) {
        var_v1 = g_game_state.unk19D3C;
    } else {
        var_v1 = &g_player_actor;
    }
    (*(s8 *)((s8 *)(var_v1) + (4))) = 3;
    (*(s8 *)((s8 *)(var_v1) + (5))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (6))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (7))) = 0;
}

s32 *spider_select_target(void *arg0) {
    extern S_800c76b0_u8 g_game_state;
    extern s32 g_player_actor;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &g_player_actor;
    (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 0;
    if (g_game_state.f19A5C & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = g_game_state.f19D3C;
            (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 1;
        }
    }
    return var_a2;
}

void spider_play_footstep_se(void *arg0) {
    extern f32 sndmgr_queue_actor_sfx();

    s32 var_a0;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x100000) {
        var_a0 = 0xA;
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
            var_a0 = k_spider_footstep_se_tbl[(*(u8 *)((s8 *)(arg0) + (0x2D4)))];
        }
        sndmgr_queue_actor_sfx(var_a0, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2D4))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2D4))) + 1) % 3);
    }
}

void spider_tint_body_parts(void *arg0, s32 arg1) {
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

s32 spider_check_surface_landing(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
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

void spider_update_spark_fx(void *arg0) {
    extern s32 actor_rand_u8(void);

    u32 var_s0;
    u8 temp_a1;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) != 0) {
        if ((--(*(u8 *)((s8 *)(arg0) + (0x2D7)))) & 1) {
            for (var_s0 = 0; var_s0 < 3U; var_s0++) {
                temp_a1 = k_spider_spark_part_ids[actor_rand_u8() & 7];
                p = (*(u8 **)((s8 *)(arg0) + (0x234)));
                p += temp_a1 * 0x178;
                if ((*(s32 *)p & 0x4B) == 1) {
                    spider_spawn_fx(arg0, temp_a1, 9);
                }
            }
        }
    }
}

void spider_set_height_aim_flags(void *arg0) {
    extern s32 g_player_actor;

    void *p = &g_player_actor;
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
