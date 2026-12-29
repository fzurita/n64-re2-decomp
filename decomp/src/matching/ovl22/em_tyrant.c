/* Merged Pure-C TU: ovl22/ovl22_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x178 - 0x58];
} Part178;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B5];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part178 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x28];
    s16 f2B8;
    s16 f2BA;
} Work;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } Work_u6;
typedef struct { u8 pad[4]; u32 f4; u8 pad2[0x248]; s32 f250; } D_Struct;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
} Work_u8;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[0x4E];
    s16 f4E;
    u8 pad50[6];
    s16 f56;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[6];
    u16 unk_6;
    s32 unk_8;
} Entry12;
typedef struct {
    u8 pad[0x18264];
    s32 f18264;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x26E];
    u8 f26E;
    u8 pad26F[0x4D];
    void (*f2BC)(void *);
    u8 pad2C0[4];
    u8 f2C4;
} Obj_ovl22_801626f0;
typedef struct {
    u8 pad[8];
    u16 f8;
    u16 fA;
} Item29;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} Rect;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x148];
    Rect *f1B0;
} Obj_ovl22_80162b88;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x23];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    s16 f34;
    u8 pad36[2];
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4C];
    void (*f2BC)(void *);
    u16 f2C0;
    s16 f2C2;
    u8 pad2C4[2];
    u8 f2C6;
    u8 f2C7;
    u8 f2C8;
    u8 f2C9;
} Work_u17;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
} GlobalC76B0_u17;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x284];
        s32 f284;
        u8 pad288[0x78];
        void (*f300)(void);
        u8 pad304[0x1738];
        u32 f1A3C;
        u8 pad1A40[0x264];
        s32 f1CA4;
        s32 f1CA8;
    } s18000;
    u8 pad19CAC[0x6354];
    struct {
        u8 pad00[0x15F8];
        s16 f15F8;
        s16 f15FA;
    } s20000;
} GameState;
typedef struct {
    u8 pad_00[0x130];
    s16 off_x;
    s16 off_z;
    s16 half_x;
    s16 half_z;
    s16 height;
    s16 depth;
} TyrantPartBounds;

typedef struct {
    u8 pad_00[5];
    u8 sub_routine;
} TyrantSelectSub;

typedef struct {
    u8 pad_00[4];
    s32 state_word;
    u8 pad_08[0x22];
    s16 pos_x_lo;
    u8 pad_2C[6];
    s16 pos_z_lo;
    u8 pad_34[0x176];
    u16 type_flags;
    u8 pad_1AC[0xB4];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad_264[0x28];
    u32 player_dist;
    u8 pad_290[0x30];
    u16 ai_flags;
    u8 pad_2C2[4];
    u8 punch_cooldown;
    u8 charge_cooldown;
    u8 grab_cooldown;
    u8 heavy_cooldown;
} TyrantSelectActor;

typedef struct {
    u8 pad_00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x102];
    u16 hit_radius;
} TyrantTargetPlayer;

typedef struct {
    u8 pad_00[0x11EE];
    u16 hand_x;
    u16 pad_11F0;
    u16 hand_y;
    u16 pad_11F4;
    u16 hand_z;
} TyrantHandParts;

typedef struct {
    u32 f00;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } bytes;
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
    u8 pad13C[0x68];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x10];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u32 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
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
    u8 pad28C[0x18];
    void (*f2A4)(void);
    u8 pad2A8[0x10];
    s16 f2B8;
    s16 f2BA;
    s32 f2BC;
    u16 f2C0;
    u8 pad2C2[2];
    s8 f2C4;
    u8 pad2C5[1];
    s8 f2C6;
    s8 f2C7;
    s8 f2C8;
    s8 f2C9;
} Work_u1;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
typedef struct {
    u8 pad0[0x19A84];
    u8 f19A84;
    u8 f19A85;
    u8 pad19A86[0x22];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x102];
    u16 f19BB6;
    u8 pad19BB8[0x6A];
    u8 f19C22;
    u8 pad19C23[0x4F];
    s16 f19C72;
} GlobalC76B0_u1;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[4];
    void *f1B0;
    u8 pad1B4[0x35];
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x68];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
} Obj_ovl22_80163778;
typedef struct {
    u8 pad0[0x19C72];
    s16 unk_19C72;
} GlobalC76B0_u9;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
} GState;
typedef struct {
    u8 pad00[4];
    s32 f04;
} Player;
typedef struct {
    u8 pad00[0x11EE];
    s16 f11EE;
    u8 pad11F0[2];
    s16 f11F2;
    u8 pad11F4[2];
    s16 f11F6;
} Parts;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } bytes;
    } state;
    u8 pad08[0x1E1];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x28];
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[0xD];
    s8 f2C9;
} Work_u11;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u13;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u15;
typedef struct {
    u8 pad0[0x1656];
    s16 f1656;
    u8 pad1658[2];
    s16 f165A;
    u8 pad165C[2];
    s16 f165E;
} Sub234;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x102];
    u16 f136;
    u8 pad138[0xBC];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[0xA];
    s8 f2C6;
} Work_u15;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u17;
typedef struct {
    u8 pad0[0x11EE];
    s16 f11EE;
    u8 pad11F0[2];
    s16 f11F2;
    u8 pad11F4[2];
    s16 f11F6;
} Sub234_u17;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Sub234_u17 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x68];
    s8 f2C8;
} Work_u17_u1;
typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0_u17_u1;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u19;
typedef struct {
    u8 pad00[0x1656];
    s16 f1656;
    u8 pad1658[2];
    s16 f165A;
    u8 pad165C[2];
    s16 f165E;
} Parts_u19;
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
    u8 pad34[0x1B4];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts_u19 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
    u16 f2BA;
    u8 pad2BC[4];
    u16 f2C0;
} Work_u19;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u21;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk_19AA8;
    s32 pad1;
    s32 unk_19AB0;
} GlobalC76B0_u21;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    s16 f272;
} Work_u23;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0_u23;
typedef struct {
    s32 f0;
    u8 pad4[2];
    u8 f6;
    u8 pad7[0x1E1];
    union {
        s32 w;
        u8 b;
    } f1E8;
    u8 pad1EC[0x40];
    s32 f22C;
    s32 f230;
    u8 pad234[0x28];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
} Obj_ovl22_80164780;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x36];
    s32 f22C;
    s32 f230;
    u8 pad234[0x3C];
    s16 f270;
} Work_u31;
typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
} U32Parts;
typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x5E];
    /* 0x066 */ u16 f66;
    /* 0x068 */ u8 pad68[0x180];
    /* 0x1E8 */ U32Parts f1E8;
    /* 0x1EC */ u8 pad1EC[0x40];
    /* 0x22C */ s32 f22C;
    /* 0x230 */ s32 f230;
    /* 0x234 */ u8 pad234[0x3C];
    /* 0x270 */ s16 f270;
} Work_u33;
typedef struct {
    s16 x, y, z, pad;
} SVec_u1;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
} EnemyWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u37;
typedef struct Work_u40 Work_u40;
struct Work_u40 {
    u32 f00;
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
    u8 pad34[0x1B4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x2E];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u40 *f250;
    u8 pad254[8];
    u8 f25C;
};
typedef struct {
    u8 pad00[0x18538];
    u8 f18538;
} GState_u40;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    u8 pad2[4];
    s32 unk19AB0;
} S_800c76b0;

extern s32 g_tyrant_coat_skin_joint_0;
extern s32 g_tyrant_coat_skin_joint_1;
extern s32 g_tyrant_coat_skin_joint_2;
extern s32 g_tyrant_coat_skin_joint_3;
extern s32 g_tyrant_coat_skin_joint_4;
extern s32 g_player_pos;
extern s32 g_player_state_word;
extern Entry12 k_tyrant_hit_blood_tbl[];
extern s32 g_tyrant_bleed_hit_zone_word;
extern u8 g_tyrant_bleed_hit_zone;
extern s32 g_tyrant_bleed_saved_zone;
extern s32 k_tyrant_flame_fx_tbl;
extern Item29 k_tyrant_spark_fx_tbl[];
extern Item29 *g_tyrant_spark_fx_cursor;
extern void (*k_tyrant_main_state_tbl[])(void *, s32, s32);
extern u16 k_tyrant_init_hp_tbl[];
extern u8 k_tyrant_init_substate_tbl[];
extern void (*k_tyrant_move_think_tbl[])(void *, s32, s32);
extern s32 k_gte_identity_mtx;
extern s32 g_tyrant_flinch_bag_rem;
extern s32 g_tyrant_flinch_bag_bits;
extern s32 k_tyrant_damage_react_tbl;
extern s32 k_tyrant_death_grab_tbl;

extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern s32 pl_apply_damage();
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void actor_trigger_anim_sfx(void *);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 em_util_reset_anim_on_state();
extern s32 sca_check_actor_collision();
extern void em_util_move_toward_xz(void *, Vec32 *, s32);
extern void em_util_approach_s32(s32 *, s32, s32);
extern s32 actor_set_defeated_flag();
void tyrant_spawn_hit_blood(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void tyrant_tick_bleed_fx(Obj_ovl22_801626f0 *arg0);
void tyrant_spawn_flame_fx(void *arg0);
void tyrant_tick_spark_fx(void *arg0);
void tyrant_player_grab_update(void *arg0);

s32 tyrant_register_coat_mesh(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_4, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_3, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_2, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_0, arg1)))));
}

void tyrant_draw_coat_mesh(s32 arg0) {
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_0);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_1);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_2);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_3);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_4);
    skin_submit_scaled_part_dl(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))));
}

s32 tyrant_check_punch_hit(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    extern s32 gte_sqrt_u32();

    s32 *p58 = &g_player_pos;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = (void *)((arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))));
    temp_v0 = p58[0] - (*(s32 *)((s8 *)(temp_s0) + (0x4C)));
    temp_v0_2 = p58[2] - (*(s32 *)((s8 *)(temp_s0) + (0x54)));
    temp_v0_3 = gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
    (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x4E)));
    (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x56)));
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
    if (temp_v1 >= (u32) (arg2 & 0xFFFF)) {
        if (((u32) (arg3 & 0xFFFF) >= temp_v1) && ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0)) {
            if (arg4 >= (u32) temp_v0_3) {
                (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 1;
                return 1;
            }
            goto hit_miss;
        }
        return 0;
    }
hit_miss:
    return 0;
}

s32 tyrant_check_sweep_hit(Work *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 gte_sqrt_u32(s32);
    extern Work g_player_actor;

    Part178 *part = (Part178 *)((u32)(arg1 * 0x178) + (u32)(arg0->f234));
    Work *pl = &g_player_actor;
    s16 ox = arg0->f2B8;
    s16 oz = arg0->f2BA;
    s32 dx1, dz1, dx2, dz2;
    u32 d, d1;
    s32 a1, a2, tmp;
    s32 ang;

    arg0->f2B8 = part->f4C;
    arg0->f2BA = part->f54;
    if (arg0->f1E9 >= arg2 && arg0->f1E9 <= arg3) {
        dx1 = arg0->f28 - part->f4C;
        dz1 = arg0->f30 - part->f54;
        d1 = gte_sqrt_u32(dx1 * dx1 + dz1 * dz1);
        dx2 = arg0->f28 - ox;
        dz2 = arg0->f30 - oz;
        { s32 d2 = gte_sqrt_u32(dx2 * dx2 + dz2 * dz2); s32 a5 = arg5 + 0x1F4; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (arg0->f1F4 == 0 && arg0->f28C < d) {
            a1 = actor_atan2_xz(arg0->f28, arg0->f30, ox, oz);
            a2 = actor_atan2_xz(arg0->f28, arg0->f30, part->f4C, part->f54);
            if (a2 < a1) {
                tmp = a1;
                a1 = a2;
                a2 = tmp;
            }
            a2 = (a2 - a1) & 0xFFF;
            if (a2 >= 0x800) {
                a1 = (a2 + a1) - 0x1000;
                a2 = 0x1000 - a2;
            }
            a1 -= arg4;
            a2 += arg4 * 2;
            ang = (actor_atan2_xz(arg0->f28, arg0->f30, pl->f28, pl->f30) - a1) & 0xFFF;
            if (ang > 0 && ang < a2) {
                arg0->f1F4 = 1;
                return 1;
            }
        }
    }
    return 0;
}

void tyrant_damage_player(void *arg0) {
    if (pl_apply_damage(arg0, 0) & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 tyrant_roll_flinch_bag(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 actor_rand_u8(void);

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

s32 tyrant_angle_to_player(Work_u6 *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern Work_u6 g_player_actor;

    s16 d;
    s16 r;

    d = (actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z) - arg0->rot_y) & 0xFFF;
    r = d;
    if (d > 0x800) {
        r = d | 0xF000;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return (s16)t;
    }
}

void tyrant_stagger_player(s32 arg0) {
    extern s32 actor_same_facing_hemi();

    extern D_Struct g_player_actor;

    s32 temp_v0;
    D_Struct *p = &g_player_actor;
    p->f4 = 0x02000000;
    temp_v0 = actor_same_facing_hemi(p, arg0);
    p->f250 = arg0;
    (*(u8 *)((s8 *)(p) + (5))) += temp_v0;
}

void tyrant_knockback_player(Work_u8 *arg0, SVec *arg1, s32 arg2) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern Work_u8 g_player_actor;

    Work_u8 *pl = &g_player_actor;
    s32 x = arg1->x;
    s32 z = arg1->z;
    Part *part;

    pl->f4 = 0x05000000;
    part = (Part *)(arg0->f234 + arg2 * 0x178);
    if (((actor_atan2_xz(x, z, pl->f34, pl->f38) - pl->f66 + 0x400) & 0xFFF) < 0x800) {
        actor_turn_toward_yaw(pl, arg0->f66, 0x200);
        arg1->x = pl->f2A + (part->f4E - arg1->x);
        arg1->z = pl->f32 + (part->f56 - arg1->z);
        *((u8 *)pl + 5) += 1;
    } else {
        actor_turn_toward_yaw(pl, arg0->f66 - 0x800, 0x200);
        arg1->x = pl->f2A - (part->f4E - arg1->x);
        arg1->z = pl->f32 - (part->f56 - arg1->z);
    }
    pl->f250 = arg0;
    pl->f224 = arg0->f224;
    pl->f228 = arg0->f228;
}

void tyrant_spawn_weapon_hit_fx(void *arg0) {
    s32 v0;

    v0 = *(u8 *)((s8 *)arg0 + 0x2C5);
    *(s8 *)((s8 *)arg0 + 0x2C4) = 0;
    switch (v0) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 5:
    case 6:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1600, 3);
        break;
    case 7:
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(arg0, 2, 0, 6, 0x1400, 2);
        break;
    case 8:
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1400, 2);
        break;
    case 9:
        tyrant_spawn_hit_blood(arg0, 5, 5, 4, 0x1000, 3);
        break;
    case 10:
        tyrant_spawn_flame_fx(arg0);
        break;
    case 11:
        tyrant_spawn_hit_blood(arg0, 5, 4, 9, 0x1500, 3);
        break;
    case 12:
        break;
    case 13:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 14:
        tyrant_tick_spark_fx(arg0);
        break;
    case 16:
        tyrant_spawn_hit_blood(arg0, 5, 5, 4, 0x1600, 3);
        break;
    case 15:
    case 18:
        tyrant_tick_bleed_fx(arg0);
        break;
    case 17:
    case 19:
        break;
    }
}

void tyrant_spawn_hit_blood(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8(void);
    extern s32 actor_same_facing_hemi();
    extern s32 esp_spawn_basic();

    extern s32 g_player_actor;

    s32 pad[2];
    u8 *s5;
    s32 s2;
    u32 s1;
    Entry12 *a3;

    s2 = 0;
    s5 = *(u8 **)((s8 *)arg0 + 0x234);
    s1 = 0x24;
    if (arg5 & 2) {
        if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
            s2 = 0x12;
        }
        s1 = 0x12;
    }
    if (arg5 & 1) {
        s1 = 6;
        s2 += ((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) * 6;
    }
    while (arg1-- != 0) {
        a3 = &k_tyrant_hit_blood_tbl[s2 + ((u32)(actor_rand_u8() & 0xFF) % s1)];
        esp_spawn_basic(
            (arg2 << 0x18) | (arg3 << 0x10) | arg4,
            (s16)(*(u16 *)((s8 *)arg0 + 0x66) + a3->unk_6),
            s5 + a3->unk_8 * 0x178 + 0x38,
            a3);
    }
}

void tyrant_tick_bleed_fx(Obj_ovl22_801626f0 *arg0) {
    extern GlobalC76B0 g_game_state;

    switch (arg0->f2C4) {
    case 0:
        g_tyrant_bleed_hit_zone_word = arg0->f26E;
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        arg0->f2BC = (void (*)(void *))tyrant_tick_bleed_fx;
        arg0->f2C4++;
        return;
    case 4:
    case 7:
    case 10:
        g_tyrant_bleed_saved_zone = arg0->f26E;
        arg0->f26E = g_tyrant_bleed_hit_zone;
        if (g_game_state.f18264 & 0x40) {
            tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        }
        arg0->f26E = ((u8 *)&g_tyrant_bleed_saved_zone)[3];
        if (arg0->f2C4 == 10) {
            arg0->f2BC = NULL;
        }
    default:
        arg0->f2C4++;
        return;
    }
}

void tyrant_spawn_esp_list(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 *arg5) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s6;

    temp_s6 = *(s32 *)((s8 *)arg0 + 0x234);
    while (arg1-- != 0) {
        s32 temp_s0 = temp_s6 + (*(s32 *)(arg5 + 8) * 0x178) + 0x38;
        s32 v = (arg2 << 0x18) | (arg3 << 0x10) | (arg4 + ((actor_rand_u8() & 0xFF) * 2));
        esp_spawn_basic(v, (s16)(*(u16 *)((s8 *)arg0 + 0x66) + *(u16 *)(arg5 + 6)), temp_s0, arg5);
        arg5 += 0xC;
    }
}

void tyrant_spawn_flame_fx(void *arg0) {
    extern s32 esp_spawn_basic();

    s32 temp_a0;
    s32 *temp_a3;
    s32 *var_s1;
    s32 temp_s4;
    s32 temp_v0;
    u32 var_s2;
    s32 mask;
    void *var_s0;

    var_s1 = &k_tyrant_flame_fx_tbl;
    var_s2 = 0;
    mask = 0x05040000;
    var_s0 = (s32 *)((unsigned char *)&k_tyrant_flame_fx_tbl + 6);
    temp_s4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    do {
        temp_v0 = (*(s32 *)((s8 *)(var_s0) + (2)));
        temp_a0 = (*(s16 *)(var_s0));
        var_s0 += 0xC;
        temp_a3 = var_s1;
        var_s1 += 3;
        var_s2 += 1;
        esp_spawn_basic(temp_a0 | mask, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s4 + (temp_v0 * 0x178) + 0x38, temp_a3);
    } while (var_s2 < 7U);
}

void tyrant_tick_spark_fx(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        g_tyrant_spark_fx_cursor = k_tyrant_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = tyrant_tick_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(g_tyrant_spark_fx_cursor->fA & 2)) {
            temp_s0 = temp_s3 + (g_tyrant_spark_fx_cursor->f8 * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_tyrant_spark_fx_cursor);
        }
    } while ((g_tyrant_spark_fx_cursor++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void tyrant_turn_away_from(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_atan2_xz();

    s16 var_s1;
    s32 temp_a0_2;
    u16 temp_a0;
    u16 temp_a1;
    u16 var_v1;
    s32 s;

    var_s1 = arg3;
    temp_a0 = (actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), (s16)arg1, (s16)arg2) + 0x800) & 0xFFF;
    s = (s16)arg3;
    var_v1 = temp_a0;
    if (s & 0x8000) {
        var_s1 = -s;
        var_v1 = (temp_a0 + 0x800) & 0xFFF;
    }
    temp_a1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a0_2 = (u16)(var_s1 + (var_v1 - temp_a1)) & 0xFFF;
    if (temp_a0_2 < (var_s1 * 2)) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) = var_v1;
    } else {
        u16 v = temp_a1 - var_s1;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = v;
        if ((u32) temp_a0_2 <= 0x800U) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = v + (var_s1 << 1);
        }
    }
}

s32 tyrant_get_avoid_turn_dir(Obj_ovl22_80162b88 *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    Rect *r = arg0->f1B0;
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (actor_atan2_xz(arg0->f2A, arg0->f32, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - arg0->f66) & 0xFFF;
    { s16 s = (d >= 0x801) ? (d | 0xF000) : d;
    if (s > 0) return -1;
    return 1; }
}

void tyrant_update(Work_u17 *arg0) {
    extern s32 gte_sqrt_u32(s32);
    extern GlobalC76B0_u17 g_game_state;

    s32 dx;
    s32 dz;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        k_tyrant_main_state_tbl[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        if (arg0->f2C6 != 0) {
            arg0->f2C6--;
        }
        if (arg0->f2C7 != 0) {
            arg0->f2C7--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2C9 != 0) {
            arg0->f2C9--;
        }
        if (arg0->f2BC != NULL) {
            arg0->f2BC(arg0);
        }
        if (!(arg0->f2C0 & 0x80)) {
            actor_trigger_anim_sfx(arg0);
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
        dx = arg0->f28 - arg0->f34;
        dz = arg0->f30 - arg0->f38;
        arg0->f2C2 = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void tyrant_render_cb(s32 arg0) {
    tyrant_draw_coat_mesh(arg0);
}

void tyrant_init(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Work_u1 *, s32, s32, s32);
    extern GameState g_game_state;
    extern s32 g_player_actor;

    s32 room;
    TyrantPartBounds *p2;
    u32 *parts;

    parts = arg0->f234;
    if ((arg0->f1AA & 0xF) != 7) {
        s32 tmp;
        tmp = arg0->f21C;
        arg0->f21C = arg0->f1A4;
        arg0->f1A4 = tmp;
        arg1 = tmp;
        tmp = arg0->f220;
        arg0->f220 = arg0->f218;
        arg0->f218 = tmp;
        arg2 = tmp;
    }

    g_game_state.s18000.f300 = tyrant_player_grab_update;
    arg0->state.word = 0x01010000;
    arg0->f2C0 = 0;
    arg0->f1E8 = 0xFF000000;
    if (arg0->f1AA & 0x4000) {
        arg0->state.bytes.sub_routine = k_tyrant_init_substate_tbl[arg0->f1AA & 0xF];
    }

    switch ((arg0->f1AA & 0x300) >> 8) {
    case 0:
        arg0->f1F2 = 0x4F1A;
        break;
    case 1:
        arg0->f2C0 |= 6;
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[10] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[0] + 0x4E20;
        }
        break;
    case 2:
        arg0->f2C0 |= 0x4B;
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[11] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[1] + 0x4E20;
        }
        break;
    case 3:
        arg0->f2C0 |= 0x1A;
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[12] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[2] + 0x4E20;
        }
        break;
    }

    room = ((g_game_state.s20000.f15F8 + 1) << 8) + g_game_state.s20000.f15FA;
    if (room == 0x117) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[13] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[3] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x10D) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[14] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[4] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x507) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[15] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[5] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x109) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[16] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[6] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x20D) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[17] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[7] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x20C) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[18] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[8] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x200;
    }
    if (room == 0x602) {
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->f1F2 = k_tyrant_init_hp_tbl[19] + 0x4E20;
        } else {
            arg0->f1F2 = k_tyrant_init_hp_tbl[9] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x200;
    }

    arg0->f00 = 1;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2BA = 0;
    arg0->f2B8 = 0;
    arg0->f2C4 = 0;
    arg0->f2BC = 0;
    arg0->f2C6 = 0;
    arg0->f2C7 = 0;
    arg0->f2C8 = 0;
    arg0->f2C9 = 0;
    g_game_state.s18000.f1CA4 = arg0->f224;
    g_game_state.s18000.f1CA8 = arg0->f228;
    arg0->f25D = 9;
    arg0->f254 = &g_player_actor;
    arg0->f25C = 0;
    p2 = (TyrantPartBounds *)((u8 *)arg0->f234 + 0x34E * 4);
    p2->half_x = 0x14;
    p2->half_z = 0x14;
    p2->height = 0x230;
    p2->depth = 0x138;
    p2->off_x = 0;
    p2->off_z = 0;
    arg0->f1E8 = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    *parts |= 0x4000;
    arg0->f2A4 = tyrant_render_cb;
    g_game_state.s18000.f284 = tyrant_register_coat_mesh(arg0, g_game_state.s18000.f284);
        arg0->f12C = 0x2BC;
    arg0->f134 = -0x6A4;
    arg0->f13A = 0x6A4;
        arg0->f284 = 1;
    arg0->f28A = 0x320;
    {
        u32 tmp = arg0->f00;
        arg0->f136 = 0x2BC;
        arg0->f12E = 0x2BC;
        arg0->f138 = 0x2BC;
        arg0->f130 = 0;
        arg0->f132 = 0;
        arg0->f00 = tmp | 0x1C000000;
    }
    shadow_alloc_slot(arg0->f208, 0, 0x02EE0226, 0, &arg0->f28);
}

void tyrant_move(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_tyrant_move_exec_tbl[])(void *, s32, s32);

    k_tyrant_move_think_tbl[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    k_tyrant_move_exec_tbl[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void tyrant_select_attack(TyrantSelectActor *arg0) {
    extern s32 actor_atan2_xz();
    extern s32 actor_turn_toward_xz();
    extern u32 actor_rand_u8(void);
    extern s32 camutil_rotate_vec_y();
    extern GlobalC76B0_u1 g_game_state;

    SVECTOR sp10;
    VECTOR sp18;
    s16 dir;
    s16 ang;

    if (g_game_state.f19A84 == 5) {
        if (g_game_state.f19A85 == 1) {
            return;
        }
    }
    if (g_game_state.f19C72 < 0) {
        return;
    }
    dir = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
    ang = tyrant_angle_to_player(arg0);
    if (iabs(ang) < 0x2AA && arg0->player_dist < 0x7D0U && g_game_state.f19C72 < 0x47) {
        sp10.vz = 0;
        sp10.vx = g_game_state.f19BB6 + 0x12C;
        camutil_rotate_vec_y(dir, &sp10, &sp10);
        sp18.vx = sp10.vx + g_game_state.f19AA8.w;
        sp18.vz = sp10.vz + g_game_state.f19AB0.w;
        if (sca_check_actor_collision(&sp18, 0, 1 << g_game_state.f19C22, 0x8000) != 0) {
            arg0->state_word = 0x01060000;
            return;
        }
    }
    if (g_game_state.f19C72 < 0x33 && arg0->heavy_cooldown == 0 && iabs(ang) < 0x2AA && arg0->player_dist < 0x898U) {
        arg0->state_word = 0x01030000;
        return;
    }
    if (arg0->punch_cooldown != 0 && arg0->grab_cooldown == 0 && iabs(ang) < 0x2AA && arg0->player_dist < 0x898U) {
        arg0->state_word = 0x01060000;
        return;
    }
    if (g_game_state.f19C72 >= 0x29) {
        if (arg0->punch_cooldown == 0 && arg0->player_dist < 0x898U) {
            s32 ok = 0;
            if (iabs(ang) < 0x320) {
                if (iabs(ang) >= 0x24 || arg0->player_dist < 0x640U) {
                    ok = 1;
                }
            }
            if (ok) {
                if ((arg0->ai_flags & 0x40) && (actor_rand_u8() & 2)) {
                    arg0->ai_flags &= 0xFFDF;
                } else {
                    arg0->ai_flags |= 0x20;
                }
                arg0->state_word = (ang > 0) ? 0x01040000 : 0x01050000;
                return;
            }
            actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x20);
        }
    } else if (arg0->punch_cooldown == 0 && arg0->player_dist < 0x7D0U) {
        if (iabs(ang) < 0x1F4) {
            s32 *state_ptr = &arg0->state_word;
            arg0->ai_flags |= 0x20;
            *state_ptr = (ang > 0) ? 0x01040000 : 0x01050000;
            return;
        }
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x20);
    }
    if (arg0->charge_cooldown == 0 &&
        (arg0->type_flags & 0x300) != 0x100 &&
        ((TyrantSelectSub *)arg0)->sub_routine != 2 &&
        g_game_state.f19C72 >= 0x51 &&
        (actor_rand_u8() & 0x1F) == 8 &&
        (arg0->player_dist > 0xC80U && arg0->player_dist < 0xE74U) &&
        iabs(ang) < 0xC8) {
        arg0->state_word = 0x01080000;
    }
}

void tyrant_idle_think(void) {

}

void tyrant_idle_exec(void) {

}

void tyrant_walk_think(void) {

}

void tyrant_walk_exec(Obj_ovl22_80163778 *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern u16 sca_get_box_edge_dir(void *, void *);

    s32 ok;

    tyrant_select_attack(arg0);
    if ((arg0->f1AA & 0x300) == 0x100) {
        ok = arg0->f28C < 0x1965U;
    } else {
        ok = arg0->f28C < 0x157DU;
    }
    if (!ok) {
        arg0->f4 = 0x01020000;
        return;
    }
    tyrant_angle_to_player(arg0);
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f1E9 = 0;
        (*((u8 *)arg0 + 6))++;
    case 1:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->f1B0 != NULL) {
            u16 dir = sca_get_box_edge_dir(&arg0->f28, arg0->f1B0);
            if (actor_calc_turn_step_yaw(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                arg0->f1F4++;
            } else if (arg0->f1F4 < 0x10) {
                arg0->f1F4 = 0;
            }
        }
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x30);
        if (arg0->f1B0 != NULL && arg0->f1F4 >= 0x3D) {
            arg0->f66 += tyrant_get_avoid_turn_dir(arg0) << 5;
            if (arg0->f1F4 >= 0x5D) {
                arg0->f1F4 = 0;
            }
        }
        break;
    }
}

void tyrant_approach_think(void) {

}

void tyrant_approach_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_yaw();
    extern s32 em_util_step_anim_move_xz();
    extern s32 sca_get_box_edge_dir();
    extern GlobalC76B0_u9 g_game_state;

    s32 a1;

    tyrant_select_attack(arg0);
    if (g_game_state.unk_19C72 >= 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0xED8U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        return;
    }
    tyrant_angle_to_player(arg0);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 1:
        em_util_step_anim_move_xz(arg0, 8, 0xF, 0);
        a1 = *(s32 *)((s8 *)arg0 + 0x1B0);
        if (a1 != 0) {
            u16 dir = sca_get_box_edge_dir((s8 *)arg0 + 0x28, a1);
            if (actor_calc_turn_step_yaw(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                *(s16 *)((s8 *)arg0 + 0x1F4) += 1;
            } else if (*(s16 *)((s8 *)arg0 + 0x1F4) < 0x10) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        actor_turn_toward_xz(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x20);
        if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x3D) {
            *(u16 *)((s8 *)arg0 + 0x66) += tyrant_get_avoid_turn_dir(arg0) << 5;
            if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x31) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        break;
    }
}

void tyrant_heavy_smash_think(void) {

}

void tyrant_heavy_smash_exec(Work_u11 *arg0) {
    extern void actor_turn_toward_xz(Work_u11 *, s32, s32, s32);
    extern void em_util_step_anim_primary(Work_u11 *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u11 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u11 *);
    extern GState g_game_state;
    extern Player g_player_actor;

    Parts *parts = arg0->f234;
    Player *pl = &g_player_actor;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 ang;

    switch (arg0->state.bytes.step) {
    case 0:
        arg0->state.bytes.step = 1;
        arg0->f1F4 = 0;
    case 1:
        ang = tyrant_angle_to_player(arg0);
        if ((u32)(arg0->f1E9 - 1) < 0x33U) {
            s32 a = ang;
            if (a < 0) {
                a = -a;
            }
            if (a >= 0x353 || arg0->f28C > 0x1068U) {
                arg0->state.bytes.step = 3;
                arg0->f2C9 = 0x1E;
                arg0->state.word = 0x01010000;
                return;
            }
        }
        arg0->state.bytes.step += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 4);
        sv1.vx = arg0->f2B8;
        sv1.vz = arg0->f2BA;
        if (tyrant_check_punch_hit(arg0, 0xC, 0x38, 0x3B, 0x352) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 0x28, 8);
            tyrant_knockback_player(arg0, &sv1, 0xC);
            sv2.vx = parts->f11EE;
            sv2.vy = parts->f11F2;
            sv2.vz = parts->f11F6;
            if (sv2.vy < arg0->f25E - 3000) {
                sv2.vy = arg0->f25E - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(0x32);
            if (g_game_state.f19C72 < 0) {
                g_game_state.f19C72 = -1;
                pl->f04 = 0x05020000;
                g_game_state.f19A3C |= 0x04000100;
                arg0->state.word = 0x01100000;
            }
        }
        break;
    case 3:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 4);
        arg0->f1E9 = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        if (--arg0->f1F4 == 0) {
            arg0->state.word = 0x01010000;
        }
        break;
    case 2:
        arg0->state.word = 0x01010000;
        break;
    }
}

void tyrant_right_hook_think(void) {

}

void tyrant_right_hook_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 em_util_step_anim_move_xz();
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 g_player_actor;

    SVECTOR_u13 sp18;
    SVECTOR_u13 sp20;
    void *s1;
    TyrantTargetPlayer *s2;

    s2 = (TyrantTargetPlayer *)&g_player_actor;
    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 1:
        if (em_util_step_anim_move_xz(arg0, 6, 3, 0) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2C6) = 0x23;
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        actor_turn_toward_xz(arg0, s2->pos_x, s2->pos_z, 8);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (tyrant_check_sweep_hit(arg0, 0xC, 5, 0xE, 0x258, s2->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 5);
            tyrant_knockback_player(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            if (sp20.vy < *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8) {
                sp20.vy = *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sp20);
            tyrant_damage_player(0x14);
        }
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0x64;
        break;
    }
}

void tyrant_left_hook_think(void) {

}

void tyrant_left_hook_exec(Work_u15 *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u15 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern Work_u15 g_player_actor;

    SVECTOR_u15 sv1;
    SVECTOR_u15 sv2;
    Sub234 *s1 = arg0->f234;
    Work_u15 *p = &g_player_actor;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        (*((u8 *)arg0 + 6))++;
    case 1:
        if (em_util_step_anim_move_xz(arg0, 7, 3, 0) != 0) {
            arg0->f2C6 = 35;
            arg0->f4 = 0x01010000;
        }
        actor_turn_toward_xz(arg0, p->f28, p->f30, 8);
        sv1.vx = arg0->f2B8;
        sv1.vz = arg0->f2BA;
        if (tyrant_check_sweep_hit(arg0, 15, 5, 14, 600, p->f136 * 2) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 220, 0);
            pad_rumble_add_ramp(4, 220, 40, 5);
            tyrant_knockback_player(arg0, &sv1, 15);
            sv2.vx = s1->f1656;
            sv2.vy = s1->f165A;
            sv2.vz = s1->f165E;
            if (sv2.vy < arg0->f25E - 3000) {
                sv2.vy = arg0->f25E - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(20);
        }
        break;
    }
}

void tyrant_corner_slam_think(void) {

}

void tyrant_corner_slam_exec(Work_u17_u1 *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(void *, void *);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u17 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern GlobalC76B0_u17_u1 g_game_state;
    extern Work_u17_u1 g_player_actor;

    SVECTOR_u17 sv;
    Sub234_u17 *s2 = arg0->f234;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->f0 |= 4;
    case 1:
        *((u8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 12, 15, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
        if (tyrant_check_punch_hit(arg0, 12, 47, 50, 550) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            g_player_state_word = 0x02000000;
            g_game_state.f19A85 += actor_same_facing_hemi(arg0, &g_player_actor);
            sv.vx = s2->f11EE;
            sv.vy = s2->f11F2;
            sv.vz = s2->f11F6;
            if (sv.vy < arg0->f25E - 3000) {
                sv.vy = arg0->f25E - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            sv.vy += 100;
            esp_spawn_basic(0x2B00, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 40, 8);
            tyrant_damage_player(40);
        }
        break;
    case 2:
        arg0->f2C8 = 50;
        arg0->f4 = 0x01010000;
        arg0->f0 &= ~4;
        break;
    }
}

void tyrant_combo_punch_think(void) {

}

void tyrant_combo_punch_exec(Work_u19 *arg0) {
    extern void actor_turn_toward_xz(Work_u19 *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u19 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u19 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u19 *);
    extern Work_u19 g_player_actor;

    SVECTOR_u19 sv2;
    SVECTOR_u19 sv;
    Parts_u19 *parts = arg0->f234;
    Work_u19 *pl = &g_player_actor;
    s16 vy;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f04.b.b2++;
    case 1:
        if (em_util_step_anim_move_xz(arg0, 0xF, 0xF, 0) != 0) {
            arg0->f04.w = 0x01010000;
        }
        actor_turn_toward_xz(arg0, pl->f28, pl->f30, 8);
        sv2.vx = arg0->f2B8;
        sv2.vz = arg0->f2BA;
        if (tyrant_check_punch_hit(arg0, 0xF, 0xE, 0x13, 0x3B6) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            actor_turn_toward_xz(pl, arg0->f28, arg0->f30, 0x100);
            do {
                s32 vy32;
                sv.vx = parts->f1656;
                vy = parts->f165A;
                sv.vy = vy;
                vy32 = vy;
                sv.vz = parts->f165E;
                pl->f04.w = 0x02000000;
                if (vy32 < arg0->f25E - 0xBB8) {
                    sv.vy = arg0->f25E - 0xBB8;
                }
            } while (0);
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(6, 0xDC, 0x28, 8);
            tyrant_damage_player(0xA);
            arg0->f2C0 |= 0x20;
        }
        break;
    case 2:
        arg0->f1E8 = 0xF;
        if (em_util_step_anim_move_xz(arg0, 0xF, 0, 1) != 0) {
            arg0->f04.w = 0x01010000;
        }
        actor_turn_toward_xz(arg0, pl->f28, pl->f30, 8);
        if (arg0->f1E9 == 0x16) {
            sndmgr_queue_actor_sfx(2, arg0);
            actor_turn_toward_xz(pl, arg0->f28, arg0->f30, 0x100);
            tyrant_stagger_player(arg0);
            sv.vx = parts->f1656;
            sv.vy = parts->f165A;
            sv.vz = parts->f165E;
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(0xC, 0xA0, 0x28, 0);
            tyrant_damage_player(0xA);
        }
        break;
    }
}

void tyrant_lunge_punch_think(void) {

}

void tyrant_lunge_punch_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 em_util_step_anim_move_xz();
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_actor_sfx();
    extern GlobalC76B0_u21 g_game_state;

    SVECTOR_u21 sp18;
    SVECTOR_u21 sp20;
    void *s1;

    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u8 *)((s8 *)arg0 + 0x2C7) = 0xC8;
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 3, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.unk_19AA8, g_game_state.unk_19AB0, 0x18);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (tyrant_check_punch_hit(arg0, 0xC, 0x15, 0x19, 0x2EE) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 8);
            tyrant_knockback_player(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sp20);
            tyrant_damage_player(0x1E);
        }
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

void tyrant_heli_drop_think(void) {

}

void tyrant_heli_drop_exec(Work_u23 *arg0) {
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern GlobalC76B0_u23 g_game_state;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 10;
        arg0->f270 = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->f0 |= 0x408;
    case 1:
        if (arg0->f270 != 0) {
            g_game_state.f19A5C |= 0x100;
            arg0->f28 = -23867;
            arg0->f2C = -11400;
            arg0->f30 = 504;
            arg0->f66 = 0x800;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case 2:
        if (em_util_step_anim_move_xz(arg0, 14, 0, 0) != 0) {
            arg0->f4 = 0x01010000;
            arg0->f0 &= ~0x408;
        }
        if (arg0->f1E9 == 51) {
            if (arg0->f1F4 != 0) {
                arg0->f1F4--;
                arg0->f2C -= 1000;
                if (arg0->f1F4 == 0) {
                    arg0->f272 = 1;
                }
                arg0->f1E9 = 50;
            } else {
                arg0->f28 = -25650;
                arg0->f2C = -14401;
                arg0->f30 = -4200;
                arg0->f66 = 3104;
                arg0->f1AA &= ~0x4000;
            }
        }
        break;
    }
}

void tyrant_script_walk_think(void) {

}

void tyrant_script_walk_exec(Obj_ovl22_80164780 *arg0) {
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->f6) {
    case 0:
        arg0->f270 = 0;
        arg0->f25C |= 4;
        arg0->f6++;
        arg0->f0 |= 8;
    case 1:
        if (!(arg0->f270 & 1)) {
            break;
        }
        arg0->f6++;
    case 2:
        em_util_step_anim_move_xz(arg0, 1, 0, 0);
        if (arg0->f270 & 2) {
            arg0->f1E8.w = 0x1F00;
            arg0->f6++;
        }
        break;
    case 3:
        arg0->f1E8.b = 0;
        skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x80);
        if (arg0->f270 & 4) {
            arg0->f6++;
        }
        break;
    case 4:
        em_util_step_anim_move_xz(arg0, 1, 0x1F, 0);
        break;
    }
}

void tyrant_ceiling_drop_think(void) {

}

void tyrant_ceiling_drop_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = -0xFA0;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0E330000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
descend_step:
            (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x33;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x3E8;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v0;
            if (temp_v0 == 0) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
                return;
            }
        } else {
            return;
        }
        break;
    case 2:
        goto descend_step;
    case 3:
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000));
        return;
    case 4:
        if ((*(s16 *)((s8 *)(arg0) + (0x272))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        break;
    default:
        return;
    }
}

void tyrant_script_smash_think(void) {

}

void tyrant_script_smash_exec(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 em_util_step_anim_move_xz();

    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x270)));
        if (temp_v1_2 & 8) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
            return;
        }
        if ((temp_v1_2 << 0x10) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_walk_step:
            em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
            if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_windup_step:
                em_util_step_anim_primary(arg0, 0xC, 0x1F, 0);
                (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 1;
                if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
                    (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_strike_step:
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_xz(arg0, 0xC, 0xF, 0));
                    return;
                }
            }
        } else {
            return;
        }
        break;
    case 2:
        goto smash_walk_step;
    case 3:
        goto smash_windup_step;
    case 4:
        goto smash_strike_step;
    case 5:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        }
        break;
    default:
        return;
    }
}

void tyrant_foundry_scene_a_think(void) {

}

void tyrant_foundry_scene_a_exec(Work_u31 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u31 *, s32);
    extern void actor_extract_anim_root_delta(Work_u31 *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u31 *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u31 *, s32, s32, s32);

    switch (arg0->f06) {
    case 0:
        arg0->f2C = -0x61A8;
        arg0->f270 = 0;
        arg0->f1F4 = 0;
        arg0->f00 |= 0xA;
        arg0->f06++;
    case 1:
        if (arg0->f270 != 1) {
            break;
        }
        arg0->f2C = -0x5DC0;
        arg0->f1E8.w = 0x0E330000;
        arg0->f06++;
    case 2:
        arg0->f1E8.b.b0 = 0xE;
        arg0->f1E8.b.b1 = 0x33;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->f2C += 0x3E8;
        if (arg0->f2C == -0x4650) {
            arg0->f06++;
        }
        break;
    case 3:
        arg0->f1E8.b.b0 = 0xE;
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 4:
        if (arg0->f270 != 2) {
            break;
        }
        arg0->f06++;
    case 5:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->f270 == 3) {
            arg0->f06++;
        }
        break;
    case 6:
        arg0->f06 += em_util_step_anim_move_xz(arg0, 9, 0xF, 0);
        break;
    case 7:
        if (arg0->f270 != 4) {
            break;
        }
        arg0->f1E8.w = 0x01000F00;
        arg0->f06++;
    case 8:
        arg0->f1E8.b.b0 = 1;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 9:
        if (arg0->f270 != 5) {
            break;
        }
        arg0->f1E8.w = 0x01000000;
        arg0->f66 += 0x800;
        arg0->f06++;
        skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000);
        break;
    case 10:
        em_util_step_anim_move_xz(arg0, 8, 3, 0);
        if (arg0->f270 != 6) {
            break;
        }
        arg0->f1E8.w = 0x02000300;
        arg0->f06++;
    case 11:
        arg0->f1E8.b.b0 = 2;
        if (arg0->f270 == 7) {
            arg0->f1E8.w = 0x03000300;
            arg0->f06++;
        }
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f1E8.b.b1 = 0x19;
        }
        break;
    case 12:
        arg0->f1E8.b.b0 = 3;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f06++;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 13:
        if (arg0->f270 != 8) {
            break;
        }
        arg0->f1E8.w = 0x04000000;
        arg0->f66 += 0x800;
        arg0->f06++;
    case 14:
        skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000);
        if (arg0->f270 == 8) {
            arg0->f1E8.w = 0x04000000;
            arg0->f06++;
        }
        break;
    case 15:
        arg0->f06++;
        break;
    case 16:
        arg0->f1E8.b.b0 = 4;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000) != 0) {
            arg0->f1E8.w = 0x300;
            arg0->f06++;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 17:
        arg0->f1E8.b.b0 = 0;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void tyrant_foundry_scene_b_think(void) {

}

void tyrant_foundry_scene_b_exec(Work_u33 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u33 *, s32);
    extern void actor_extract_anim_root_delta(Work_u33 *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u33 *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u33 *, s32, s32, s32);

    switch (arg0->f04.b.f2) {
    case 0:
        arg0->f270 = 0;
        arg0->f00 |= 0xA;
        arg0->f04.b.f2++;
    case 1:
        if (arg0->f270 != 1) {
            break;
        }
        arg0->f04.b.f2++;
    case 2:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->f270 != 2) {
            break;
        }
        arg0->f04.b.f2++;
    case 3:
        arg0->f04.b.f2 += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        break;
    case 4:
        if (arg0->f270 != 6) {
            break;
        }
        arg0->f04.b.f2++;
    case 5:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->f270 == 3) {
            arg0->f1E8.w = 0x01000700;
            arg0->f04.b.f2++;
        }
        break;
    case 6:
        arg0->f1E8.b.f0 = 1;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f04.b.f2 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200);
        actor_apply_local_vel_xz(arg0, 0);
    case 7:
        if (arg0->f270 == 4) {
            arg0->f1E8.w = 0x01000000;
            arg0->f66 += 0x800;
            arg0->f04.b.f2++;
            skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000);
        }
        break;
    case 8:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->f270 != 5) {
            break;
        }
        arg0->f1E8.w = 0x04000000;
        arg0->f04.b.f2++;
    case 9:
        arg0->f1E8.b.f0 = 4;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000) != 0) {
            arg0->f1E8.w = 0x000A0000;
            actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
            arg0->f04.b.f2++;
        } else {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 10:
        arg0->f66 += 0x400;
        arg0->f04.b.f2++;
    case 11:
        arg0->f1E8.b.f0 = 0;
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f04.b.f2 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x1000);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void tyrant_wall_burst_think(void) {

}

void tyrant_wall_burst_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x1A;
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
scene_move_step:
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_xz(arg0, 0x10, 7, 0));
            return;
        }
        return;
    case 2:
        goto scene_move_step;
    case 3:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        break;
    }
}

void tyrant_kill_finisher_think(void) {

}

void tyrant_kill_finisher_exec(EnemyWork *arg0) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_same_facing_hemi(void *, void *);
    extern u32 em_util_step_anim_primary(void *, s32, s32, s32);
    extern u32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVec_u1 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, SVec_u1 *, SVec_u1 *);
    extern GState_u37 g_game_state;
    extern s32 g_player_actor;

    SVec_u1 sp10;
    SVec_u1 sp18;
    Vec32 sp20;
    TyrantHandParts *p234;
    s32 ang;

    p234 = (TyrantHandParts *)arg0->f234;
    ang = actor_atan2_xz(arg0->f28, arg0->f30, g_game_state.f19AA8, g_game_state.f19AB0);
    if (actor_same_facing_hemi(&g_player_actor, arg0) & 0xFF) {
        sp10.x = 0x640;
        sp10.z = 0x12C;
    } else {
        sp10.x = 0x7D0;
        sp10.z = 0x10E;
        em_util_approach_s32(&arg0->f2C, g_game_state.f19AAC + 0x82, 1);
    }

    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f00 |= 0xA;
        arg0->f06++;
    case 1:
        arg0->f1E8 = 2;
        arg0->f06 += em_util_step_anim_move_xz(arg0, 2, 3, 0);
        camutil_rotate_vec_y(arg0->f66, &sp10, &sp10);
        sp20.x = arg0->f28 + sp10.x;
        sp20.z = arg0->f30 + sp10.z;
        em_util_move_toward_xz(&g_player_pos, &sp20, 0x12C);
        actor_turn_toward_yaw(arg0, ang + 0x60, 0x30);
        if (++arg0->f1F4 >= 7) {
            arg0->f1E9 = 9;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f1E8 = 0xC;
        arg0->f06 += em_util_step_anim_primary(arg0, 0xC, 3, 0);
        if (arg0->f1E9 == 0x3F) {
            arg0->f06++;
        }
        camutil_rotate_vec_y(arg0->f66, &sp10, &sp10);
        sp20.x = arg0->f28 + sp10.x;
        sp20.z = arg0->f30 + sp10.z;
        em_util_move_toward_xz(&g_player_pos, &sp20, 0xFA);
        if (arg0->f1E9 == 0x32) {
            sp18.x = p234->hand_x;
            sp18.y = p234->hand_y;
            sp18.z = p234->hand_z;
            esp_spawn_basic(0x2800, 0, &k_gte_identity_mtx, &sp18);
        }
        if (arg0->f1E9 == 0x2D) {
            pad_rumble_add_small(4, 0);
            pad_rumble_add_large(0xA, 0xFF, 0);
            pad_rumble_add_ramp(8, 0xFF, 0x28, 0xA);
            pad_rumble_add_small(3, 0x2E);
            pad_rumble_add_ramp(0x10, 0xC8, 0x5A, 0x2E);
            pad_rumble_add_ramp(0x28, 0x64, 0x28, 0x3E);
        }
        break;
    case 3:
        actor_turn_toward_yaw(arg0, ang + 0x60, 0x30);
        arg0->f06 += em_util_step_anim_primary(arg0, 0xD, 3, 0);
        if (arg0->f1E9 == 0x95) {
            arg0->f1E9 = 0x74;
        }
        break;
    }
}

void tyrant_script_stand_think(void) {

}

void tyrant_script_stand_exec(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x10))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x10))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        em_util_step_anim_move_xz(arg0, 0, 0, 0);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
stand_idle_step:
            em_util_step_anim_move_xz(arg0, 0, 0, 0);
            if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            }
        }
        return;
    case 2:
        goto stand_idle_step;
    }
}

void tyrant_player_finisher_death(Work_u40 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work_u40 *, s32, s32, s32);
    extern u8 actor_same_facing_hemi(Work_u40 *, Work_u40 *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(Work_u40 *, s32, s32, s32);
    extern GState_u40 g_game_state;

    Work_u40 *target = arg0->f250;
    s32 flag = actor_same_facing_hemi(arg0, target);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f1E8.w = (((arg0->f04.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->f00 |= 0xA;
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f25C |= 0x12;
    case 1:
        if (flag != 0) {
            tyrant_turn_away_from(arg0, target->f28, target->f30, 0x40);
        } else {
            actor_turn_toward_xz(arg0, target->f28, target->f30, 0x40);
        }
        if (arg0->f1E8.b.b1 < 6 || g_game_state.f18538 != 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        }
        if (arg0->f1E8.b.b1 == 0x1A) {
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f1E8.w = 0x00100300;
        arg0->f04.b.b2++;
    case 3:
        if (flag != 0) {
            tyrant_turn_away_from(arg0, target->f28, target->f30, 0x10);
        } else {
            actor_turn_toward_xz(arg0, target->f28, target->f30, 0x10);
        }
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        break;
    case 4:
        if (++arg0->f1F4 >= 0x24) {
            arg0->f04.b.b2++;
        }
        break;
    case 5:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f1E8.w = 0x05000300;
        arg0->f04.b.b2++;
    case 6:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        if (arg0->f1E8.b.b1 == 0xC) {
            arg0->f04.b.b2++;
        }
        break;
    }
}

void tyrant_select_damage_react(void *arg0) {
    s8 val;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x4E20) {
        val = 3;
    } else if (tyrant_roll_flinch_bag(4, &g_tyrant_flinch_bag_rem, &g_tyrant_flinch_bag_bits) == 0) {
        val = 4;
    } else if ((*(u16 *)((s8 *)(arg0) + (0x26C))) & 0x20) {
        val = 1;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = val;
}

void tyrant_damage(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = temp_v0;
        tyrant_spawn_weapon_hit_fx(arg0);
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        tyrant_select_damage_react(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&k_tyrant_damage_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void tyrant_damage_flinch_light(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_move_xz();
    extern S_800c76b0 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (actor_rand_u8() & 1);

    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))) + 4, 0xF, 0));
        actor_turn_toward_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 8);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void tyrant_damage_flinch_heavy(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, 9, 0xF, 0));
        return;
    case 1:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void tyrant_damage_kneel_down(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 em_util_step_anim_move_xz();

    switch (*(u8 *)((s8 *)arg0 + 7)) {
    case 0:
        actor_set_defeated_flag(arg0);
        *(s16 *)((s8 *)arg0 + 0x270) = 0;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        *(u8 *)((s8 *)arg0 + 7) += 1;
    case 1:
        *(u8 *)((s8 *)arg0 + 7) += em_util_step_anim_move_xz(arg0, 0xA, 0xF, 0);
        break;
    case 2:
        *(s32 *)arg0 |= 2;
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(s16 *)((s8 *)arg0 + 0x270) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 3;
        }
        break;
    case 3:
        *(s8 *)((s8 *)arg0 + 0x1E9) = 0;
        em_util_step_anim_primary(arg0, 0xB, 0, 0);
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(u8 *)((s8 *)arg0 + 7) += 1;
        }
        break;
    case 4:
        *(u8 *)((s8 *)arg0 + 7) += em_util_step_anim_primary(arg0, 0xB, 0, 0);
        break;
    case 5:
        break;
    }
}

void tyrant_damage_ignore(void *arg0) {
    extern s32 k_tyrant_move_exec_tbl;

    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&k_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void tyrant_select_death_react(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 tyrant_die(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        tyrant_select_death_react(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_tyrant_death_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void tyrant_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_tyrant_death_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void tyrant_player_knockback_front(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 r;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        sndmgr_queue_sfx_3d(0x04010001, (u8 *)arg0 + 0x28);
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = -0x258;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) == 0) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0x70;
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000300;
        *(u8 *)((u8 *)arg0 + 6) = 3;
    case 3:
        actor_apply_local_vel_xz(arg0, 0);
        r = skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(u8 *)((u8 *)arg0 + 6) += r;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case 4:
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        break;
    }
}

void tyrant_player_knockback_back(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        sndmgr_queue_sfx_3d(0x04020001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x1F4U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);
    case 1:
        actor_apply_local_vel_xz(arg0, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400));
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x1E;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x3C;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        }
        return;
    case 2:
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
    case 5:
        temp_s0 = skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        temp_s0 += skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000300;
        }
        return;
    case 6:
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x10400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        }
        break;
    default:
        return;
    }
}

void tyrant_event_noop(void) {

}

void tyrant_dead_noop(void) {

}
