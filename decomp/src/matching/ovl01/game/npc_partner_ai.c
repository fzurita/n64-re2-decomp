/* Merged Pure-C TU: ovl01/game/ovl01_mod_093 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A60];
    u32 room_flags;
    u8 pad19A64[0x2D8];
    void *partner_actor;
} NpcUpdateGameView;
typedef struct {
    u8 pad0[4];
    u8 routine;
    u8 pad5[3];
    u8 em_id;
    u8 pad9[0x5D];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 anim_table;
    u8 pad1A8[0x70];
    s32 anim_data;
} NpcUpdateActor;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x1760];
    Mat32 dst;
} NpcIronsCopyParts;
typedef struct {
    u8 pad[0x234];
    NpcIronsCopyParts *parts;
} NpcIronsCopyActor;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x15E8];
    Mat32 dst;
} NpcBenCopyParts;
typedef struct {
    u8 pad[0x234];
    NpcBenCopyParts *parts;
} NpcBenCopyActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
} NpcInitGameView;
typedef struct {
    u8 pad0[0x130];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_half_x;
    s16 col_half_y;
    s16 col_half_z;
} NpcInitColPart;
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
    } routine;
    u8 em_id;
    u8 pad09[0x123];
    u16 col_rx;
    u16 col_rz;
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    u16 col_half_x;
    u16 col_half_y;
    s16 col_half_z;
    u8 pad13C[0x6E];
    u16 status_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[8];
    u8 shadow_slot[0x2C];
    u8 *parts;
    u8 pad238[0x18];
    void *lock_target;
    void *hit_col_ptr;
    u8 pad258[4];
    u8 action_flags;
    s8 aim_part_idx;
    u8 pad25E[6];
    s16 dmg_scale_a;
    u8 pad266[2];
    s16 dmg_scale_b;
    u8 pad26A[2];
    s16 dmg_scale_c;
    u8 pad26E;
    s8 invuln_flags;
    u8 pad270[8];
    s16 aux_timer;
    u16 init_scale;
    u8 pad27C[8];
    s32 ai_param;
} NpcInitActor;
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
    u8 opt_flags;
} NpcIronsInitGameView;
typedef struct {
    u8 pad0[0x10];
    s16 morph_weight;
} NpcIronsMorphData;
typedef struct {
    u32 be_flag;
    u8 pad4[4];
    u8 local_mtx[0x14];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    s32 parent_mtx;
    u8 pad68[0x40];
    s32 tex_param_0;
    s32 tex_param_1;
    s32 tex_param_2;
    s32 tex_param_3;
    u8 padB8[0xC];
    u16 clut_x;
    u16 clut_y;
    s32 vtx_ptr;
    s32 prim_ptr;
    u8 padD0[0x50];
    NpcIronsMorphData *morph_data;
    u8 pad124[8];
    s32 parent_part;
    u8 pad130[0x48];
} NpcIronsPart;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x88];
    NpcIronsPart *parts;
} NpcIronsInitActor;
typedef struct {
    u32 be_flag;
    u8 pad04[0xA4];
    s32 tex_param_0;
    s32 tex_param_1;
    s32 tex_param_2;
    s32 tex_param_3;
    u8 padB8[0xC];
    u16 clut_x;
    u16 clut_y;
    s32 vtx_ptr;
    s32 prim_ptr;
} PartCopy;
typedef struct {
    u32 be_flag;
    u8 pad04[0x18];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    void *parent_mtx;
    u8 pad68[0x12C - 0x68];
    void *parent_part;
    s16 attach_ofs_x;
    s16 attach_ofs_y;
} NpcAdaExtraPart;
typedef struct {
    u32 be_flag;
    u8 pad04[0x34];
    u8 world_mtx[0x1028 - 0x38];
    PartCopy part_hand_r;
    u8 pad10F8[0x1608 - 0x10F8];
    PartCopy part_weapon;
    u8 pad16D8[0x1780 - 0x16D8];
    NpcAdaExtraPart part_extra;
} NpcAdaPartsBuf;
typedef struct {
    u8 pad0[4];
    u8 routine;
    u8 r_no_1;
    u8 pad06[0x1AA - 6];
    u16 status_flags;
    u8 pad1AC[0x1ED - 0x1AC];
    u8 anim_slot;
    u8 pad1EE[4];
    u16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[0x34];
    NpcAdaPartsBuf *parts;
    u8 pad238[0x1C];
    void *hit_col_ptr;
    u8 pad258[4];
    u8 action_flags;
    u8 pad25D[0x2A0 - 0x25D];
    void (*pre_render_cb)(void);
    void (*post_render_cb)(void);
    u8 pad2A8[0x10];
    s16 partner_flags;
    s16 pad2BA;
    s16 evade_angle;
    u8 pad2BE;
    u8 ai_sub_id;
    s16 combat_timer;
    u8 pad2C2[4];
    u8 shoot_cooldown;
} NpcAdaInitActor;
typedef struct {
    u8 pad0[0x18284];
    s32 heap_cur;
    u8 pad18288[0x19A5C - 0x18288];
    u32 game_flags;
    u8 pad19A60[0x21960 - 0x19A60];
    u16 extra_flags;
} NpcAdaInitGameView;
typedef struct {
    u8 pad0[0xC];
    s16 morph_weight;
} NpcBenMorphData;
typedef struct {
    s32 be_flag;
    u8 pad04[4];
    s32 local_mtx[5];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    s32 parent_mtx;
    u8 pad68[0xB8];
    NpcBenMorphData *morph_data;
    u8 pad124[8];
    s32 parent_part;
    u8 pad130[0x48];
} NpcBenPart;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x88];
    NpcBenPart *parts;
} NpcBenInitActor;
typedef struct {
    u8 pad0[0x21962];
    u8 opt_flags;
} NpcBenInitGameView;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u8 pad19A60[0x7F00];
    u16 extra_flags;
} NpcSherryInitGameView;
typedef struct {
    u32 be_flag;
    u8 pad4[4];
    u8 local_mtx[0x14];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u16 pad5E;
    u8 pad60[4];
    void *parent_mtx;
    u8 pad68[0xC4];
    void *parent_part;
    s16 attach_ofs_x;
    s16 attach_ofs_y;
} NpcSherryExtraPart;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x15D0];
    NpcSherryExtraPart part_weapon;
} NpcSherryPartsBuf;
typedef struct {
    u8 pad0[4];
    u8 routine;
    u8 r_no_1;
    u8 pad6[0x1E7];
    u8 anim_slot;
    u8 pad1EE[4];
    u16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[0x34];
    NpcSherryPartsBuf *parts;
    u8 pad238[0x1C];
    void *hit_col_ptr;
    u8 pad258[4];
    u8 action_flags;
    u8 pad25D[0x5B];
    s16 partner_flags;
    u16 pad2BA;
    s16 evade_angle;
    u8 pad2BE;
    u8 ai_sub_id;
    s16 combat_timer;
    u8 pad2C2[4];
    u8 shoot_cooldown;
} NpcSherryInitActor;
typedef struct {
    u8 part_idx;
    u8 pair_flags;
} Pair2;
typedef struct {
    s32 be_flag;
    s32 part_sub_flags;
    u8 pad08[0x58];
    s32 part_scale;
    u8 pad64[0x44];
    s32 tex_param_0;
    s32 tex_param_1;
    s32 tex_param_2;
    s32 tex_param_3;
    u8 padB8[0xC];
    u16 clut_x;
    u16 clut_y;
    s32 vtx_ptr;
    s32 prim_ptr;
    u8 padD0[0x4C];
    s16 part_alpha;
    u8 pad11E[0x5A];
} NpcFadePart;
typedef struct {
    u8 pad0[0xE];
    s8 shadow_alpha;
} NpcShadowWork;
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
    NpcShadowWork *shadow_slot;
    u8 pad20C[0x28];
    NpcFadePart *parts;
} NpcFadeActor;
typedef struct {
    u8 pad[0x18284];
    s32 heap_cur;
} NpcPropInitGameView;
typedef struct {
    u8 pad[0x19E80];
    void (*npc_handler_ptrs[28])(void);
} NpcRegisterGameView;
typedef struct {
    s32 be_flag;
    u8 pad04[0xA4];
    s32 tex_param_0; s32 tex_param_1; s32 tex_param_2; s32 tex_param_3;
    u8 padb8[0xC];
    u16 clut_x; u16 clut_y; s32 vtx_ptr; s32 prim_ptr;
    u8 padd0[0x178 - 0xD0];
} NpcIronsBloodyPart;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1ac[0x88];
    NpcIronsBloodyPart *parts;
} NpcIronsBloodyActor;
typedef struct {
    u8 pad[0x21962];
    u8 opt_flags;
} NpcGoreSwapGameView;
typedef struct {
    u8 pad[0x234];
    u8 *parts;
} NpcGoreSwapActor;
typedef struct {
    u8 pad0[5];
    u8 r_no_1;
    u8 pad6[2];
    u8 em_id;
} NpcSpecialEventActor;
typedef struct {
    u8 pad0[0x10];
    s16 morph_weight;
} NpcIronsBurstMorph;
typedef struct {
    u32 be_flag;
    u8 pad4[0x34];
    u8 world_mtx[0xE8];
    NpcIronsBurstMorph *morph_data;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x5F];
    s16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        u8 b[4];
    } anim_state;
    u8 pad1EC[8];
    s16 target_yaw;
    u8 pad1F6[0x10];
    s8 step_cnt;
    s8 step_timer;
    u8 pad208[0x24];
    s32 saved_pos_x;
    s32 saved_pos_z;
    Part178 *parts;
} NpcIronsBurstActor;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
} NpcBurstEventActor;
typedef struct {
    u8 pad0[0x19D44];
    NpcBurstEventActor *event_actor;
    u8 pad19D48[0x7C1A];
    u8 opt_flags;
} NpcIronsBurstGameView;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    s16 x, y, z;
} Vec16;
typedef struct {
    u8 pad_0[0xC];
    s16 morph_weight;
} NpcBenBurstMorph;
typedef struct {
    s32 be_flag;
    u8 pad_4[0x34];
    u8 world_mtx[0xE8];
    NpcBenBurstMorph *morph_data;
    u8 pad_124[0x54];
} NpcBenBurstPart;
typedef struct {
    u8 pad_0[6];
    u8 r_no_2;
    u8 pad_7[0x5F];
    s16 rot_y;
    u8 pad_68[0x180];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 anim_blend;
            u8 anim_mode;
        } b;
    } u1E8;
    u8 pad_1EC[8];
    s16 target_yaw;
    u8 pad_1F6[0x10];
    s8 step_cnt;
    s8 step_timer;
    u8 pad_208[0x24];
    s32 saved_pos_x;
    s32 saved_pos_z;
    NpcBenBurstPart *parts;
} NpcBenBurstActor;
typedef struct {
    u8 pad_0[0x19D44];
    NpcBenBurstActor *event_actor;
    u8 pad_19D48[0x21962 - 0x19D48];
    u8 opt_flags;
} NpcBenBurstGameView;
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
} NpcFollowOffsetEntry;
typedef struct {
    u8 pad0[8];
    u8 em_id;
    u8 pad09[0x28 - 9];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x254 - 0x34];
    void *hit_col_ptr;
    u8 pad258[0x274 - 0x258];
    s16 follow_x;
    s16 follow_z;
    u8 pad278[0x2B4 - 0x278];
    s16 follow_goal_x;
    s16 follow_goal_z;
    u16 partner_flags;
    s16 tactic_state;
} NpcFollowActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u8 pad19A60[0x19AA8 - 0x19A60];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x19D3C - 0x19AB4];
    NpcFollowActor *partner_actor;
} NpcFollowGameView;
typedef struct {
    u8 pad0[0x1AA];
    union { u16 h; struct { u8 hi; u8 lo; } b; } status_flags;
    u8 pad1AC[0x10C];
    u16 partner_flags;
} AdaTacticEvalActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaNoEnemyActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaOneNearFrontActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaOneFarFrontActor;
typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaMultiNearFrontActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaMultiFarFrontActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaMultiNearBothActor;
typedef struct {
    u8 pad[5];
    u8 r_no_1;
} AdaMultiFarBothActor;
typedef struct AdaElevatedTargetActor {
    u8 pad0[4];
    s32 routine;
    u8 pad8[0x26];
    u16 pos_y_lo;
    u8 pad30[0x1C0];
    u16 target_dist;
    s16 hp;
    u8 pad1F4[0x5C];
    struct AdaElevatedTargetActor *lock_target;
} AdaElevatedTargetActor;
typedef struct AdaElevatedPairActor {
    u8 pad0[4];
    s32 routine;
    u8 pad8[0x26];
    s16 pos_y_lo;
    u8 pad30[0x17A];
    u16 status_flags;
    u8 pad1AC[0x44];
    u16 target_dist;
    s16 hp;
    u8 pad1F4[0x5C];
    struct AdaElevatedPairActor *lock_target;
} AdaElevatedPairActor;
typedef struct {
    u8 pad0[4];
    u32 routine;
    u8 pad08[0x1A2];
    u16 status_flags;
    u8 pad1AC[0x41];
    u8 anim_slot;
    u8 pad1EE[4];
    s16 hp;
    u8 pad1F4[10];
    s16 max_hp;
    u8 pad200[0x8C];
    u32 tactic_timer;
    u8 pad290[0x24];
    s16 follow_goal_x;
    s16 follow_goal_z;
    u16 partner_flags;
    u16 tactic_state;
} AdaIdleCautiousActor;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
} AdaIdleCautiousStepView;
typedef struct {
    u8 pad0[8];
    u8 em_id;
} AdaEnemyIdView;
typedef struct {
    u8 pad0[0x19A7A];
    u16 partner_ctrl_flags;
    u8 pad19A7C[9];
    u8 pl_r_no_1;
    u8 pad19A86[0x22];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x7EAB];
    u8 partner_ai_mode;
} AdaIdleCautiousGameView;
typedef struct {
    u8 pad0[0x2195F];
    u8 partner_ai_mode;
} AdaIdleAlertGameView;
typedef struct {
    u8 pad0[8];
    u8 em_id;
} AdaAlertEnemyIdView;
typedef struct {
    u32 be_flag;
    u32 routine;
    u8 pad8[0x1A2];
    u16 status_flags;
    u8 pad1AC[0x41];
    u8 anim_slot;
    u8 pad1EE[4];
    s16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[0xB4];
    s16 follow_goal_x;
    s16 follow_goal_z;
    s16 partner_flags;
    u16 tactic_state;
} AdaIdleAlertActor;
typedef struct {
    u16 a[3];
} AdaIdleAnimIdTbl;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad1[0x1E1];
    s32 anim_state;
    u8 pad2[1];
    s8 anim_slot;
    u8 pad3[0x2E];
    s32 goal_x;
    s32 goal_z;
} AdaIdleAnimActor;
typedef struct {
    u32 be_flag;
    s32 routine;
    u8 pad8[0x1A2];
    u16 status_flags;
    u8 pad1AC[0x44];
    u16 target_dist;
    s16 hp;
    u8 pad1F4[0x5C];
    void *lock_target;
    u8 pad254[0x72];
    u8 shoot_cooldown;
} AdaCloseTargetActor;
typedef struct AdaCloseElevatedActor {
    u8 pad0[4];
    s32 routine;
    u8 pad8[0x26];
    s16 pos_y_lo;
    u8 pad30[0x17A];
    u16 status_flags;
    u8 pad1AC[0x44];
    u16 target_dist;
    s16 hp;
    u8 pad1F4[0x5C];
    struct AdaCloseElevatedActor *lock_target;
} AdaCloseElevatedActor;
typedef struct {
    u8 pad0[0x19A85];
    u8 pl_r_no_1;
} AdaWalkEvadeGameView;
typedef struct {
    u8 pad0[8];
    u8 em_id;
    u8 pad9[0x1F];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
} AdaEvadeEnemyPosView;
typedef struct {
    u8 pad0[4];
    u32 routine;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x142];
    u16 status_flags;
    u32 combat_flags;
    u8 pad1B0[0x3D];
    s8 anim_slot;
    u8 pad1EE[0x72];
    s16 aim_yaw_lo;
    s16 aim_yaw_hi;
    u8 pad264[0x28];
    u32 tactic_timer;
    u8 pad290[0x28];
    u16 partner_flags;
    u16 tactic_state;
    s16 evade_angle;
    u16 pad2BE;
    s16 combat_timer;
} AdaWalkEvadeActor;
typedef struct {
    u8 pad_0[0x4];
    s32 routine;
    u8 pad_1[0x5E];
    u16 rot_y;
    u8 pad_2[0x144];
    s32 combat_flags;
    u8 pad_3[0xB0];
    s16 aim_yaw_lo;
    s16 aim_yaw_hi;
    u8 pad_4[0x54];
    u16 partner_flags;
    u16 tactic_state;
    s16 evade_angle;
    u8 pad_5[0x2];
    u16 combat_timer;
} AdaWalkFollowActor;
typedef struct {
    u8 pad[0x19A85];
    u8 pl_r_no_1;
} AdaWalkStepGameView;
typedef struct {
    s16 a[3];
} S16x3;
typedef struct {
    u8 pad0[4];
    u32 routine;
    u8 pad08[0x1A0];
    s16 floor_y;
    u8 pad1AA[2];
    u32 combat_flags;
    u8 pad1B0[0x30];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[1];
    s8 anim_slot;
    u8 pad1EE[6];
    s16 target_yaw;
    s16 turn_step;
    u8 pad1F8[0x1C];
    s32 *anim_event_ptr;
    u8 pad218[4];
    s32 goal_x;
    s32 goal_z;
    u8 pad224[0x3A];
    s16 move_timer;
    u8 pad260[0x2C];
    u32 tactic_timer;
    u8 pad290[0x2A];
    u16 tactic_state;
} AdaWalkStepActor;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
} AdaWalkStepSubView;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} TargetObj;
typedef struct {
    u8 pad0[4];
    s32 routine;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x144];
    u32 combat_flags;
    u8 pad1B0[0xB0];
    s16 aim_yaw_lo;
    s16 aim_yaw_hi;
    u8 pad264[0x54];
    u16 partner_flags;
    u16 tactic_state;
    s16 evade_angle;
    s16 pad2BE;
    s16 combat_timer;
} AdaRunEvadeActor;
typedef struct AdaRunFollowActor { u8 pad_0[0x4]; s32 routine; u8 pad_1[0x5E]; u16 rot_y; u8 pad_2[0x144]; s32 combat_flags; u8 pad_3[0xB0]; s16 aim_yaw_lo; s16 aim_yaw_hi; u8 pad_4[0x54]; u16 partner_flags; u16 tactic_state; s16 evade_angle; u8 pad_5[0x2]; u16 combat_timer; } AdaRunFollowActor;
typedef struct {
    s8 a[3];
} AdaRunAnimIdTbl;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x1A1];
    s16 floor_y;
    u8 pad1AA[0x36];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[0];
    u8 pad1EC_x[0];
} AdaRunStepDummyView;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x1A1];
    s16 floor_y;
    u8 pad1AA[0x36];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC;
    s8 anim_slot;
    u8 pad1EE[0x26];
    s32 *anim_event_ptr;
    u8 pad218[4];
    s32 goal_x;
    s32 goal_z;
    u8 pad224[0x3A];
    s16 move_timer;
} AdaRunStepAltAView;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x1A1];
    s16 floor_y;
    u8 pad1AA[0x36];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC;
    s8 anim_slot;
    u8 pad1EE[0x26];
    s32 *anim_event_ptr;
    u8 pad218[4];
    s32 goal_x;
    s32 goal_z;
    u8 pad224[0x3A];
    s16 move_timer;
} AdaRunStepAltBView;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x1A1];
    s16 floor_y;
    u8 pad1AA[0x36];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[1];
    s8 anim_slot;
    u8 pad1EE[0x26];
    u32 *anim_event_ptr;
    u8 pad218[4];
    s32 goal_x;
    s32 goal_z;
    u8 pad224[0x3A];
    s16 move_timer;
} AdaRunStepAltCView;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad7[0x1A1];
    s16 floor_y;
    u8 pad1AA[0x36];
    s16 move_speed;
    u8 pad1E2[6];
    union {
        s32 anim_state;
        struct {
            u8 b0;
            u8 b1;
            u8 anim_blend;
            u8 b3;
        } bytes;
    } u1E8;
    u8 pad1EC;
    s8 anim_slot;
    u8 pad1EE[0x26];
    u32 *anim_event_ptr;
    u8 pad218[4];
    s32 goal_x;
    s32 goal_z;
    u8 pad224[0x3A];
    s16 move_timer;
} AdaRunStepActor;
typedef struct {
    u8 pad[0x19AE6];
    s16 pl_rot_y;
} AdaSidestepGameView;
typedef struct {
    u8 a[3];
} Byte3;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 move_speed;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[1];
    s8 anim_slot;
    u8 pad1EE[6];
    s16 target_yaw;
    s16 turn_step;
    u8 pad1F8[0xE];
    u8 step_cnt;
    u8 pad207[0xD];
    s32 *anim_event_ptr;
} AdaSidestepActor;
typedef struct {
    u8 pad0[0x1EA];
    u8 anim_blend;
} AdaSidestepBlendView;
typedef struct {
    u8 pad[0x19AA8];
    s32 pl_pos_x;
    s32 pad19AAC;
    s32 pl_pos_z;
} AdaTurnGameView;
typedef struct {
    s16 a[3];
} AdaTurnAnimIdTbl;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
    u8 pad1[0x1E0 - 7];
    s32 move_speed;
    s16 turn_speed;
    u8 pad2[2];
    s32 anim_state;
    u8 pad3[1];
    s8 anim_slot;
    u8 pad4[0x214 - 0x1EE];
    s32 *anim_event_ptr;
    u8 pad5[4];
    s32 goal_x;
    s32 goal_z;
} AdaTurnActor;

extern void (*k_npcai_main_state_table[])(void *, s32, s32);
extern void (*k_npcai_post_update_table[])(void *);
extern s32 g_common_flags;
extern s32 g_ex_costume_event_flags;
extern const Arr28 k_npc_init_scale_table;
extern const Arr2x28u k_npc_init_speed_table;
extern const Arr2x28s k_npc_init_radius_table;
extern void (*k_npcai_init_actor_table[])(NpcInitActor *);
extern s32 g_player_actor;
extern s32 g_scenario_flags;
extern Pair2 k_npcai_fade_part_pairs[];
extern s32 g_npcai_fade_prim_alpha;
extern s32 k_npcai_damage_state_table;
extern s32 k_npcai_death_state_table;
extern s32 k_npcai_dead_loop_state_table;
extern s32 (*k_npcai_special_event_table[][8])(NpcSpecialEventActor *, s32, s32);
extern NpcFollowOffsetEntry k_npcai_follow_goal_offsets[];
extern void (*k_adaai_tactic_dispatch_table[])(void *, s32, s32);
extern u8 k_adaai_tactic_flags_table[];
extern u8 g_partner_ai_tactic_eval_timer;
extern void (*k_adaai_act_no_enemy_table[])(AdaNoEnemyActor *);
extern void (*k_adaai_act_one_near_front_table[])(AdaOneNearFrontActor *);
extern void (*k_adaai_act_one_far_pl_front_table[])(AdaOneFarFrontActor *);
extern Fn1 k_adaai_act_one_near_back_table[];
extern void (*k_adaai_act_one_far_pl_back_table[])(void *);
extern void (*k_adaai_act_multi_near_front_table[])(AdaMultiNearFrontActor *);
extern void (*k_adaai_act_multi_far_pl_front_table[])(AdaMultiFarFrontActor *);
extern Fn1 k_adaai_act_multi_near_back_table[];
extern void (*k_adaai_act_multi_far_pl_back_table[])(void *);
extern void (*k_adaai_act_multi_near_both_table[])(AdaMultiNearBothActor *);
extern void (*k_adaai_act_multi_far_pl_both_table[])(AdaMultiFarBothActor *);
extern u16 g_partner_ai_second_enemy_dist;
extern u16 g_partner_ai_nearest_dists;
extern u8 k_adaai_enemy_class_table[];
extern void (*k_adaai_idle_cautious_aim_table[])(void *, u16);
extern void (*k_adaai_idle_alert_aim_table[])(AdaIdleAlertActor *, u16);
extern AdaIdleAnimIdTbl k_partner_idle_anim_ids;
extern void (*k_adaai_walk_evade_aim_table[])(void *, u16);
extern AdaRunAnimIdTbl k_partner_run_anim_ids;
extern Byte3 k_partner_sidestep_anim_ids;
extern void (*k_adaai_aim_substate_table[])(void *);

extern void ik_update_head_look_at(void *, s32);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern s32 ik_update_coat_tail_part();
extern s32 ik_update_hair_chain_all();
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 skin_init_torso_limb_joints(NpcAdaInitActor *, s32);
extern void partner_ai_pre_render_hook(void);
extern void partner_ai_post_render_noop(void);
extern void mirror_post_pass_noop(void *, s32);
extern s32 skin_init_passthrough();
extern s32 skin_draw_with_mirror_check();
extern s32 gte_sqrt_u32(s32);
extern void blk_path_update_enemy_route(NpcFollowActor *, Vec32 *, s32, s32);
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
void npcai_irons_alt_bloody_swap(NpcIronsBloodyActor *arg0);
void npcai_ben_bloody_tex_swap(void *arg0);
void npcai_annette_bloody_tex_swap(void *arg0);
void npcai_marvin_bloody_tex_swap(void *arg0);
void npcai_irons_gore_tex_swap(NpcGoreSwapActor *arg0);
void npcai_ada_tex_swap_flag100(void *arg0);
void npcai_ada_tex_swap_flag200(void *arg0);
void npcai_update_follow_goal(NpcFollowActor *arg0);
void adaai_eval_tactics_and_run(AdaTacticEvalActor *arg0, s32 arg1, s32 arg2);

void npcai_update_actor(NpcUpdateActor *arg0) {
    extern NpcUpdateGameView g_game_state;

    u8 pad[24];
    npcai_update_follow_goal(arg0);
    if (arg0 == g_game_state.partner_actor) {
        if (g_game_state.room_flags & 0x40000000) {
            return;
        }
    } else {
        if (g_game_state.room_flags & 0x20000000) {
            return;
        }
    }
    k_npcai_main_state_table[arg0->routine](arg0, arg0->anim_table, arg0->anim_data);
    ik_update_head_look_at(arg0, arg0->rot_y);
    k_npcai_post_update_table[arg0->em_id - 0x40](arg0);
    col_resolve_actor_all(arg0);
    if (arg0->em_id == 0x45 || arg0->em_id == 0x4F) {
        col_check_actor_bg(arg0, 0x800);
    } else {
        col_check_actor_bg(arg0, 0x1000);
    }
}

void npcai_post_irons_copy_part(NpcIronsCopyActor *arg0) {
    NpcIronsCopyParts *p = arg0->parts;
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

void npcai_post_ben_copy_part(NpcBenCopyActor *arg0) {
    NpcBenCopyParts *p = arg0->parts;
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

void npcai_init_actor(NpcInitActor *e, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(NpcInitActor *, s32, s32, s32);

    extern NpcInitGameView g_game_state;

    Arr28 t1 = k_npc_init_scale_table;
    Arr2x28u t2 = k_npc_init_speed_table;
    Arr2x28s t3 = k_npc_init_radius_table;
    u16 hp;

    e->routine.w = 0x01000000;
    hp = t1.v[e->em_id - 0x40];
    e->dmg_scale_c = 0;
    e->dmg_scale_b = 0;
    e->aux_timer = 0;
    e->dmg_scale_a = 0;
    e->invuln_flags = 0;
    e->lock_target = e;
    e->hit_col_ptr = e;
    e->anim_state = 0;
    e->init_scale = hp;
    skelanim_step_euler_keyframe(e, arg1, arg2, 0x100);
    if (e->em_id != 0x4B) {
        NpcInitColPart *sub;
        e->aim_part_idx = 8;
        e->action_flags = 0;
        sub = (NpcInitColPart *)(e->parts + 0xBC0);
        sub->col_ofs_z = 0x60;
        sub->col_half_x = 0x60;
        sub->col_half_y = 0x200;
        sub->col_ofs_x = 0;
        sub->col_ofs_y = 0;
        sub->col_half_z = 0x138;
        e->action_flags |= 0x92;
    }
    e->ai_param = 1;
    e->col_ofs_x = 0;
    {
        s32 w = t2.v[0][e->em_id - 0x40];
        e->col_ofs_y = 0;
        e->col_ofs_z = -w * 0x12;
    }
    e->col_half_x = t2.v[1][e->em_id - 0x40];
    e->col_half_z = t2.v[0][e->em_id - 0x40] * 0x12;
    e->col_half_y = t2.v[1][e->em_id - 0x40];
    e->col_rx = t2.v[1][e->em_id - 0x40];
    e->col_rz = t2.v[1][e->em_id - 0x40];
    shadow_alloc_slot(e->shadow_slot, 0, t3.v[0][e->em_id - 0x40] | (t3.v[1][e->em_id - 0x40] << 16), 0, e->parts + 0x4C);
    e->status_flags |= 0x1000;
    if (e->status_flags & 0x400) {
        g_game_state.game_flags |= 0x10000000;
        e->status_flags &= ~0x1000;
    } else {
        e->status_flags |= 0x4000;
        e->hp = -1;
        e->max_hp = -1;
        if (e->em_id == 0x41 || e->em_id == 0x43 || e->em_id == 0x45 || e->em_id == 0x4F) {
            g_game_state.game_flags &= ~0x10000000;
        }
    }
    if (e->status_flags & 0x4000) {
        e->routine.b.b0 = 4;
        e->routine.b.b1 = 6;
    }
    k_npcai_init_actor_table[e->em_id - 0x40](e);
}

void npcai_init_irons(NpcIronsInitActor *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void morph_anim_eval_part_and_bones(NpcIronsInitActor *, NpcIronsPart *);
    extern void t64rq_bind_secondary_tex_variant(NpcIronsInitActor *, NpcIronsPart *, s32);
    extern NpcIronsInitGameView g_game_state;

    NpcIronsPart *p;

    arg0->parts[15].be_flag = 0;
    if (arg0->status_flags & 0x800) {
        NpcIronsPart *base = arg0->parts;
        NpcIronsPart *src = &base[15];
        p = &base[11];
        p->tex_param_0 = src->tex_param_0;
        p->tex_param_1 = src->tex_param_1;
        p->tex_param_2 = src->tex_param_2;
        p->tex_param_3 = src->tex_param_3;
        p->clut_x = src->clut_x;
        p->clut_y = src->clut_y;
        p->prim_ptr = src->prim_ptr;
        p->vtx_ptr = src->vtx_ptr;
        base[15].be_flag = 0;
        base[11].be_flag = 1;
    }
    {
        NpcIronsPart *base = arg0->parts;
        p = &base[16];
        base[16].be_flag = 0;
        p->parent_mtx = base->parent_mtx;
        p->parent_part = base->parent_part;
        p->local_tx = base->local_tx;
        p->local_ty = base->local_ty;
        p->local_tz = base->local_tz;
        p->rot_x = 0;
        p->rot_y = 0;
        p->rot_z = 0;
        gte_rot_matrix_yxz(&base[16].rot_x, &base[16].local_mtx);
    }
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[0], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[10], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[13], 0);
    p = &arg0->parts[0];
    p->morph_data->morph_weight = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->parts[16];
    p->morph_data->morph_weight = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    if (arg0->status_flags & 0x200) {
        if (g_game_state.opt_flags & 8) {
            p = &arg0->parts[0];
            p->morph_data->morph_weight = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
            {
                NpcIronsPart *base = arg0->parts;
                base[16].be_flag |= 1;
                p = &base[16];
                p->morph_data->morph_weight = 0x1000;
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

void npcai_init_ada(NpcAdaInitActor *arg0) {
    extern s32 bitflag_test(void *, s32);
    extern NpcAdaInitGameView g_game_state;

    u8 *s;
    u8 *p;

    if (arg0->status_flags & 0x400) {
        arg0->status_flags |= 0x800;
    }
    arg0->parts->part_weapon.be_flag = 0;
    if (arg0->status_flags & 0x800) {
        NpcAdaPartsBuf *v = arg0->parts;
        arg0->status_flags &= ~0x800;
        s = (u8 *)&v->part_weapon;
        p = (u8 *)&v->part_hand_r;
        ((PartCopy *)p)->tex_param_0 = ((PartCopy *)s)->tex_param_0;
        ((PartCopy *)p)->tex_param_1 = ((PartCopy *)s)->tex_param_1;
        ((PartCopy *)p)->tex_param_2 = ((PartCopy *)s)->tex_param_2;
        ((PartCopy *)p)->tex_param_3 = ((PartCopy *)s)->tex_param_3;
        ((PartCopy *)p)->clut_x = ((PartCopy *)s)->clut_x;
        ((PartCopy *)p)->clut_y = ((PartCopy *)s)->clut_y;
        ((PartCopy *)p)->prim_ptr = ((PartCopy *)s)->prim_ptr;
        ((PartCopy *)p)->vtx_ptr = ((PartCopy *)s)->vtx_ptr;
        v->part_hand_r.be_flag = 1;
        v->part_weapon.be_flag = 0;
    }
    p = (u8 *)&arg0->parts->part_extra;
    s = (u8 *)arg0->parts;
    ((NpcAdaPartsBuf *)s)->part_extra.be_flag = 0;
    ((NpcAdaExtraPart *)p)->parent_mtx = ((NpcAdaPartsBuf *)s)->world_mtx;
    ((NpcAdaExtraPart *)p)->local_tx = 0x42;
    ((NpcAdaExtraPart *)p)->parent_part = s;
    ((NpcAdaExtraPart *)p)->local_ty = -0x28E;
    ((NpcAdaExtraPart *)p)->local_tz = 0;
    ((NpcAdaExtraPart *)p)->rot_x = 0;
    ((NpcAdaExtraPart *)p)->rot_y = 0;
    ((NpcAdaExtraPart *)p)->rot_z = 0;
    ((NpcAdaExtraPart *)p)->attach_ofs_x = 0;
    ((NpcAdaExtraPart *)p)->attach_ofs_y = 0;
    if (bitflag_test(&g_scenario_flags, 0x50) != 0) {
        ((NpcAdaPartsBuf *)s)->part_extra.be_flag = 1;
    }
    arg0->parts->be_flag |= 0x4000;
    arg0->pre_render_cb = partner_ai_pre_render_hook;
    arg0->post_render_cb = partner_ai_post_render_noop;
    if (!(arg0->status_flags & 0x80)) {
        g_game_state.heap_cur = skin_init_torso_limb_joints(arg0, g_game_state.heap_cur);
    }
    arg0->status_flags |= 0x80;
    if (g_game_state.game_flags & 0x10000000) {
        arg0->hit_col_ptr = &g_player_actor;
        arg0->routine = 1;
        arg0->action_flags = 0;
        arg0->r_no_1 = 0;
        arg0->hp = g_game_state.extra_flags;
        arg0->max_hp = 200;
    }
    arg0->partner_flags = 0;
    arg0->combat_timer = 0;
    arg0->evade_angle = 0;
    arg0->ai_sub_id = 0;
    arg0->shoot_cooldown = 0;
    arg0->anim_slot = 0;
}

void npcai_init_ben(NpcBenInitActor *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void morph_anim_eval_part_and_bones(NpcBenInitActor *, NpcBenPart *);
    extern void t64rq_bind_secondary_tex_variant(NpcBenInitActor *, NpcBenPart *, s32);
    extern NpcBenInitGameView g_game_state;

    NpcBenPart *base = arg0->parts;
    NpcBenPart *p = &base[15];
    NpcBenMorphData *sub;

    p->be_flag = 0;
    p->parent_mtx = base->parent_mtx;
    p->parent_part = base->parent_part;
    p->local_tx = base->local_tx;
    p->local_ty = base->local_ty;
    p->local_tz = base->local_tz;
    p->rot_x = 0;
    p->rot_y = 0;
    p->rot_z = 0;
    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    t64rq_bind_secondary_tex_variant(arg0, arg0->parts, 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], 0);
    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], 0);
    p = arg0->parts;
    sub = p->morph_data;
    sub->morph_weight = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->parts[15];
    sub = p->morph_data;
    sub->morph_weight = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    if (arg0->status_flags & 0x200) {
        if (g_game_state.opt_flags & 8) {
            p = arg0->parts;
            sub = p->morph_data;
            sub->morph_weight = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->parts[15];
            p->be_flag |= 1;
            sub = p->morph_data;
            sub->morph_weight = 0x1000;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        arg0->status_flags |= 0x100;
    }
}

void npcai_init_sherry(NpcSherryInitActor *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 bitflag_test(void *, s32);
    extern NpcSherryInitGameView g_game_state;

    NpcSherryPartsBuf *s1;
    NpcSherryExtraPart *s0;

    if (g_game_state.game_flags & 0x10000000) {
        u16 hp;
        arg0->hit_col_ptr = &g_player_actor;
        arg0->routine = 1;
        arg0->action_flags = 0;
        arg0->r_no_1 = 0;
        hp = g_game_state.extra_flags;
        arg0->max_hp = 0xC8;
        arg0->hp = hp;
    }
    s1 = arg0->parts;
    arg0->partner_flags = 0;
    arg0->combat_timer = 0;
    arg0->evade_angle = 0;
    arg0->ai_sub_id = 0;
    arg0->shoot_cooldown = 0;
    arg0->anim_slot = 0;
    s0 = &s1->part_weapon;
    s1->part_weapon.be_flag = 0;
    s0->parent_mtx = s1->world_mtx;
    s0->local_tx = 8;
    s0->parent_part = s1;
    s0->local_ty = -0x1AD;
    s0->local_tz = 0;
    s0->rot_x = 0;
    s0->rot_y = 0;
    s0->rot_z = 0;
    gte_rot_matrix_yxz(&s1->part_weapon.rot_x, s1->part_weapon.local_mtx);
    s0->attach_ofs_x = 0;
    s0->attach_ofs_y = 0;
    s1->part_weapon.be_flag |= 0x40;
    if (bitflag_test(&g_common_flags, 0xFF) != 0) {
        s1->part_weapon.be_flag |= 1;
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

void npcai_init_fade_npc(NpcFadeActor *arg0) {
    s32 i;
    NpcFadePart *p;

    g_npcai_fade_prim_alpha = 0xFF;
    arg0->shadow_slot->shadow_alpha = 0;
    if (arg0->status.fields.status_flags & 0x800) {
        NpcFadePart *base = arg0->parts;
        NpcFadePart *src = &base[15];
        p = &base[11];
        p->tex_param_0 = src->tex_param_0;
        p->tex_param_1 = src->tex_param_1;
        p->tex_param_2 = src->tex_param_2;
        p->tex_param_3 = src->tex_param_3;
        p->clut_x = src->clut_x;
        p->clut_y = src->clut_y;
        p->prim_ptr = src->prim_ptr;
        p->vtx_ptr = src->vtx_ptr;
        src->be_flag = 0;
        p->be_flag = 1;
    }
    i = 7;
    if (arg0->status.status_word & 0x300) {
        g_npcai_fade_prim_alpha = 0;
        arg0->status.fields.status_flags &= 0xFCFF;
        return;
    }
    do {
        p = &arg0->parts[k_npcai_fade_part_pairs[i - 1].part_idx];
        mirror_post_pass_noop(&p->part_sub_flags, 1);
        p->part_alpha = 0;
        p->part_scale = 0;
        p->part_sub_flags |= 2;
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
    extern NpcPropInitGameView g_game_state;

    s32 *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    *temp_v1 |= 0x4000;
    (*(s32 **)((s8 *)(arg0) + (0x2A0))) = (s32 *)&skin_draw_with_mirror_check;
    (*(s32 **)((s8 *)(arg0) + (0x2A4))) = (s32 *)&partner_ai_post_render_noop;
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x80)) {
        g_game_state.heap_cur = skin_init_passthrough(arg0, g_game_state.heap_cur);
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
    extern NpcRegisterGameView g_game_state;

    g_game_state.npc_handler_ptrs[0] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[1] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[2] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[3] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[4] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[5] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[6] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[7] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[8] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[9] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[10] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[11] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[12] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[13] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[14] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[15] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[16] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[17] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[18] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[19] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[20] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[21] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[22] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[23] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[24] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[25] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[26] = npcai_update_actor;
    g_game_state.npc_handler_ptrs[27] = npcai_update_actor;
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
            temp_v1 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + (k_npcai_fade_part_pairs[var_a2 - 1].part_idx * 0x178));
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

void npcai_irons_alt_bloody_swap(NpcIronsBloodyActor *arg0) {
    extern s32 t64rq_bind_secondary_tex_variant();

    if (arg0->status_flags & 0x100) {
        NpcIronsBloodyPart *arr = arg0->parts;
        NpcIronsBloodyPart *src = &arr[16];
        NpcIronsBloodyPart *dst = &arr[1];
        arg0->status_flags &= 0xFEFF;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        if (((u32)dst << 1) & 1U) { dst->be_flag = 0; }
        arr[16].be_flag = 0;
        arg0->parts[2].be_flag = 0;
        arg0->parts[3].be_flag = 0;
        arg0->parts[4].be_flag = 0;
        arg0->parts[5].be_flag = 0;
        do { arg0->parts[6].be_flag = 0; } while (0);
        arg0->parts[7].be_flag = 0;
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[8], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[0], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[10], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], 1);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[13], 1);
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

void npcai_irons_gore_tex_swap(NpcGoreSwapActor *arg0) {
    extern NpcGoreSwapGameView g_game_state;

    extern void t64rq_bind_secondary_tex_variant(NpcGoreSwapActor *, void *, s32);

    if (g_game_state.opt_flags & 0xC) {
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts + 0xBC0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts + 0xD38, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts + 0xEB0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts + 0x11A0, 1);
        t64rq_bind_secondary_tex_variant(arg0, arg0->parts + 0x1318, 1);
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

s32 npcai_dispatch_special_event(NpcSpecialEventActor *arg0, s32 arg1, s32 arg2) {
    return k_npcai_special_event_table[arg0->em_id - 0x40][arg0->r_no_1](arg0, arg1, arg2);
}

extern __inline__ void call_66288(NpcIronsBurstActor *arg0, Part178 *p) {
    call_66288(arg0, p);
}

enum NpcChestburstStep {
    NPC_CHESTBURST_INIT      = 0,
    NPC_CHESTBURST_PLAY_ANIM = 1,
    NPC_CHESTBURST_HOLD_INIT = 2,
    NPC_CHESTBURST_HOLD_WAIT = 3,
    NPC_CHESTBURST_DONE      = 4
};

void npcai_irons_chestburst_seq(NpcIronsBurstActor *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, Vec3s *);
    extern void t64rq_bind_secondary_tex_variant(NpcIronsBurstActor *, Part178 *, s32);
    extern s32 skelanim_step_euler_keyframe(NpcIronsBurstActor *, s32, s32, s32);
    extern NpcIronsBurstGameView g_game_state;

    Vec3s sp10;
    s32 s3 = arg0->saved_pos_x;
    s32 s4 = arg0->saved_pos_z;
    Part178 *p;

    switch (arg0->r_no_2) {
        case NPC_CHESTBURST_INIT:
            arg0->anim_state.w = 0xF00;
            arg0->r_no_2 = 1;
            if (g_game_state.opt_flags & 8) {
                arg0->parts[16].be_flag |= 1;
                p = &arg0->parts[0];
                p->morph_data->morph_weight = 0x200;
                call_66288(arg0, p);
                p = &arg0->parts[16];
                p->morph_data->morph_weight = 0x200;
                call_66288(arg0, p);
            }
            {
                void *pos;
                p = arg0->parts;
                sp10.x = 0xC8;
                sp10.y = -0x190;
                sp10.z = -0xC8;
                pos = p->world_mtx;
                esp_spawn_basic(0x1770, arg0->rot_y, pos, &sp10);
                sp10.x = 0x96;
                sp10.y = -0x15E;
                sp10.z = -0xC8;
                esp_spawn_basic(0x1770, arg0->rot_y + 0x800, pos, &sp10);
            }
            arg0->target_yaw = 0;
            arg0->step_cnt = 5;
            arg0->step_timer = 0;
            arg0->parts[9].be_flag |= 0x8000;
            arg0->parts[10].be_flag |= 0x8000;
            arg0->parts[11].be_flag |= 0x8000;
        case NPC_CHESTBURST_PLAY_ANIM:
            if (arg0->anim_state.b[1] < 0x2AU) {
                if (!(arg0->anim_state.b[1] & 3)) {
                    void *pos;
                    p = arg0->parts;
                    sp10.x = 0xC8;
                    sp10.y = arg0->target_yaw * 0x1E - 0x190;
                    sp10.z = arg0->target_yaw * 0xF - 0xC8;
                    pos = p->world_mtx;
                    esp_spawn_basic(0x10BB8, arg0->rot_y, pos, &sp10);
                    sp10.x = 0x64;
                    sp10.y = arg0->target_yaw * 0x19 - 0x15E;
                    sp10.z = arg0->target_yaw * 0xF - 0xC8;
                    esp_spawn_basic(0x1388, arg0->rot_y + 0x800, pos, &sp10);
                    arg0->target_yaw++;
                }
                if (arg0->anim_state.b[1] < 0x2AU) {
                    if (g_game_state.opt_flags & 8) {
                        if (arg0->step_cnt >= 4) {
                            p = &arg0->parts[0];
                            p->morph_data->morph_weight += 0xC8;
                            call_66288(arg0, p);
                            p = &arg0->parts[16];
                            p->morph_data->morph_weight += 0xC8;
                            call_66288(arg0, p);
                        } else {
                            p = &arg0->parts[0];
                            p->morph_data->morph_weight -= 0x50;
                            call_66288(arg0, p);
                            p = &arg0->parts[16];
                            p->morph_data->morph_weight -= 0x50;
                            call_66288(arg0, p);
                        }
                    }
                    arg0->step_cnt--;
                    if (arg0->step_cnt == -1) {
                        arg0->step_cnt = 5;
                    }
                }
            }
            if (arg0->anim_state.b[1] == 0x28) {
                if (g_game_state.opt_flags & 0xC) {
                    t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[0], 1);
                }
            }
            if (arg0->anim_state.b[1] == 0x32 && (g_game_state.opt_flags & 0xC)) {
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[8], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[10], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[13], 1);
            }
            if (arg0->anim_state.b[1] >= 0x33U && arg0->step_timer == 0 && (g_game_state.opt_flags & 8)) {
                p = &arg0->parts[0];
                p->morph_data->morph_weight += 0xC8;
                if (p->morph_data->morph_weight >= 0x1001) {
                    p->morph_data->morph_weight = 0x1000;
                    arg0->step_timer = 1;
                }
                call_66288(arg0, p);
                p = &arg0->parts[16];
                p->morph_data->morph_weight += 0xC8;
                if (p->morph_data->morph_weight >= 0x1001) {
                    p->morph_data->morph_weight = 0x1000;
                }
                call_66288(arg0, p);
            }
            if (arg0->anim_state.b[1] >= 0x24U && arg0->anim_state.b[1] < 0x37U && !(arg0->anim_state.b[1] & 3)) {
                esp_spawn_basic(0x21770, arg0->rot_y, arg0->parts[0].world_mtx, NULL);
            }
            if (arg0->anim_state.b[1] == 0x46) {
                g_game_state.event_actor->r_no_2 = 5;
            }
            arg0->r_no_2 += skelanim_step_euler_keyframe(arg0, s3, s4, 0x100);
            break;
        case NPC_CHESTBURST_HOLD_INIT:
            arg0->target_yaw = 0x96;
            arg0->r_no_2 = 3;
        case NPC_CHESTBURST_HOLD_WAIT:
            if (arg0->target_yaw == 0x82) {
                g_game_state.event_actor->r_no_2++;
            }
            if (g_game_state.opt_flags & 8) {
                if (arg0->target_yaw >= 0x78 && arg0->target_yaw < 0x82) {
                    p = &arg0->parts[0];
                    p->morph_data->morph_weight += 0x64;
                    call_66288(arg0, p);
                    p = &arg0->parts[16];
                    p->morph_data->morph_weight += 0x64;
                    call_66288(arg0, p);
                }
                if (arg0->target_yaw >= 0x72 && arg0->target_yaw < 0x77) {
                    p = &arg0->parts[0];
                    p->morph_data->morph_weight -= 0xC8;
                    call_66288(arg0, p);
                    p = &arg0->parts[16];
                    p->morph_data->morph_weight -= 0xC8;
                    call_66288(arg0, p);
                }
                if (arg0->target_yaw >= 0x67 && arg0->target_yaw < 0x71) {
                    p = &arg0->parts[0];
                    p->morph_data->morph_weight += 0x50;
                    call_66288(arg0, p);
                    p = &arg0->parts[16];
                    p->morph_data->morph_weight += 0x50;
                    call_66288(arg0, p);
                }
                if (arg0->target_yaw >= 0x61 && arg0->target_yaw < 0x66) {
                    p = &arg0->parts[0];
                    p->morph_data->morph_weight -= 0xA0;
                    call_66288(arg0, p);
                    p = &arg0->parts[16];
                    p->morph_data->morph_weight -= 0xA0;
                    call_66288(arg0, p);
                }
            }
            if ((u16)arg0->target_yaw >= 0x74U && (u16)arg0->target_yaw < 0x8CU && !(arg0->target_yaw & 7)) {
                esp_spawn_basic(0x20FA0, arg0->rot_y, arg0->parts[0].world_mtx, NULL);
            }
            arg0->target_yaw--;
            if (arg0->target_yaw == -1) {
                arg0->r_no_2 = 4;
                g_game_state.event_actor->r_no_2++;
            }
            break;
        case NPC_CHESTBURST_DONE:
            break;
    }
}

void npcai_ben_chestburst_seq(NpcBenBurstActor *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, Vec16 *);
    extern void morph_anim_eval_part_and_bones(NpcBenBurstActor *, NpcBenBurstPart *);
    extern void t64rq_bind_secondary_tex_variant(NpcBenBurstActor *, NpcBenBurstPart *, s32);
    extern u8 skelanim_step_euler_keyframe(NpcBenBurstActor *, s32, s32, s32);
    extern NpcBenBurstGameView g_game_state;

    Vec16 v;
    s32 s3 = arg0->saved_pos_x;
    s32 s4 = arg0->saved_pos_z;
    NpcBenBurstPart *p;

    switch (arg0->r_no_2) {
    case NPC_CHESTBURST_INIT: {
        void *p38;
        arg0->u1E8.w = 0xF00;
        arg0->r_no_2 = 1;
        if (g_game_state.opt_flags & 8) {
            arg0->parts[15].be_flag |= 1;
            p = &arg0->parts[0];
            p->morph_data->morph_weight = 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->parts[15];
            p->morph_data->morph_weight = 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        p = arg0->parts;
        p38 = p->world_mtx;
        v.x = 0xC8;
        v.y = -0x190;
        v.z = -0xC8;
        esp_spawn_basic(0x1770, arg0->rot_y, p38, &v);
        v.x = 0x96;
        v.y = -0x15E;
        v.z = -0xC8;
        esp_spawn_basic(0x1770, arg0->rot_y + 0x800, p38, &v);
        arg0->target_yaw = 0;
        arg0->step_cnt = 5;
        arg0->step_timer = 0;
    }
    case NPC_CHESTBURST_PLAY_ANIM:
        if (arg0->u1E8.b.anim_frame < 0x2A) {
            if (!(arg0->u1E8.b.anim_frame & 3)) {
                void *p38;
                p = arg0->parts;
                p38 = p->world_mtx;
                v.x = 0xC8;
                v.y = arg0->target_yaw * 0x1E - 0x190;
                v.z = arg0->target_yaw * 0xF - 0xC8;
                esp_spawn_basic(0x10BB8, arg0->rot_y, p38, &v);
                v.x = 0x64;
                v.y = arg0->target_yaw * 0x19 - 0x15E;
                v.z = arg0->target_yaw * 0xF - 0xC8;
                esp_spawn_basic(0x1388, arg0->rot_y + 0x800, p38, &v);
                arg0->target_yaw++;
            }
            if (arg0->u1E8.b.anim_frame < 0x2A) {
                if (g_game_state.opt_flags & 8) {
                    if (arg0->step_cnt >= 4) {
                        NpcBenBurstMorph *s;
                        p = &arg0->parts[0];
                        p->morph_data->morph_weight += 0xC8;
                        morph_anim_eval_part_and_bones(arg0, p);
                        p = &arg0->parts[15];
                        s = p->morph_data;
                        s->morph_weight += 0xC8;
                        morph_anim_eval_part_and_bones(arg0, p);
                    } else {
                        NpcBenBurstMorph *s;
                        p = &arg0->parts[0];
                        p->morph_data->morph_weight -= 0x50;
                        morph_anim_eval_part_and_bones(arg0, p);
                        p = &arg0->parts[15];
                        s = p->morph_data;
                        s->morph_weight -= 0x50;
                        morph_anim_eval_part_and_bones(arg0, p);
                    }
                }
                if (--arg0->step_cnt == -1) {
                    arg0->step_cnt = 5;
                }
            }
        }
        if (arg0->u1E8.b.anim_frame == 0x28) {
            if (g_game_state.opt_flags & 0xC) {
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], 1);
                t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[0], 1);
            }
        }
        if (arg0->u1E8.b.anim_frame == 0x32 && (g_game_state.opt_flags & 0xC)) {
            t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[8], 1);
            t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], 1);
        }
        if (arg0->u1E8.b.anim_frame >= 0x33 && arg0->step_timer == 0 && (g_game_state.opt_flags & 8)) {
            p = &arg0->parts[0];
            p->morph_data->morph_weight += 0xC8;
            if (p->morph_data->morph_weight > 0x1000) {
                p->morph_data->morph_weight = 0x1000;
                arg0->step_timer = 1;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->parts[15];
            p->morph_data->morph_weight += 0xC8;
            if (p->morph_data->morph_weight > 0x1000) {
                p->morph_data->morph_weight = 0x1000;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->u1E8.b.anim_frame >= 0x24 && arg0->u1E8.b.anim_frame <= 0x36 && !(arg0->u1E8.b.anim_frame & 3)) {
            esp_spawn_basic(0x21770, arg0->rot_y, arg0->parts[0].world_mtx, NULL);
        }
        if (arg0->u1E8.b.anim_frame == 0x46) {
            g_game_state.event_actor->r_no_2 = 5;
        }
        arg0->r_no_2 += skelanim_step_euler_keyframe(arg0, s3, s4, 0x100);
        break;
    case NPC_CHESTBURST_HOLD_INIT:
        arg0->target_yaw = 0x96;
        arg0->r_no_2 = 3;
    case NPC_CHESTBURST_HOLD_WAIT:
    case NPC_CHESTBURST_DONE:
        break;
    }
}

enum NpcFollowGoalMode {
    NPC_FOLLOW_GOAL_NEAR_OFFSET = 0,
    NPC_FOLLOW_GOAL_KEEP_SAVED  = 1,
    NPC_FOLLOW_GOAL_ALT_OFFSET  = 2
};

void npcai_update_follow_goal(NpcFollowActor *arg0) {
    extern NpcFollowGameView g_game_state;

    Vec32 sp10;
    SVec4 sp20;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (arg0->em_id == 0x45 || arg0->em_id == 0x4F) {
        idx = 1;
    }
    if (!(g_game_state.game_flags & 0x10000000) || arg0 != g_game_state.partner_actor) {
        sp10.x = arg0->follow_x;
        sp10.z = arg0->follow_z;
        sp10.y = 0;
        blk_path_update_enemy_route(arg0, &sp10, 0, 0);
        return;
    }
    switch (arg0->partner_flags & 3) {
    case NPC_FOLLOW_GOAL_NEAR_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].a0, k_npcai_follow_goal_offsets[idx].a1, k_npcai_follow_goal_offsets[idx].a2, &sp20);
        arg0->follow_goal_x = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->follow_goal_z = sp10.z = sp20.z;
        break;
    case NPC_FOLLOW_GOAL_KEEP_SAVED:
        sp10.x = arg0->follow_goal_x;
        sp10.y = 0;
        sp10.z = arg0->follow_goal_z;
        break;
    case NPC_FOLLOW_GOAL_ALT_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].b0, k_npcai_follow_goal_offsets[idx].b1, k_npcai_follow_goal_offsets[idx].b2, &sp20);
        arg0->follow_goal_x = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->follow_goal_z = sp10.z = sp20.z;
        break;
    }
    if (blk_path_find_zone_at_pos((s16)sp10.x, (s16)sp10.z) == 0xFF) {
        arg0->follow_goal_x = g_game_state.pl_pos_x;
        arg0->follow_goal_z = g_game_state.pl_pos_z;
        sp10.x = g_game_state.pl_pos_x;
        sp10.z = g_game_state.pl_pos_z;
    }
    blk_path_update_enemy_route(arg0, &sp10, 0, 0);
    dx = arg0->x - arg0->follow_goal_x;
    dz = arg0->z - arg0->follow_goal_z;
    arg0->hit_col_ptr = &g_player_actor;
    arg0->tactic_state = gte_sqrt_u32(dx * dx + dz * dz);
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

void adaai_eval_tactics_and_run(AdaTacticEvalActor *arg0, s32 arg1, s32 arg2) {
    u8 prev;
    partner_ai_scan_nearest_enemies(arg0);
    if (g_partner_ai_tactic_eval_timer == 0) {
        prev = arg0->status_flags.b.lo & 0xF;
        arg0->status_flags.h &= 0xFF00;
        arg0->status_flags.h |= partner_ai_classify_threat_state(arg0, 0xBB8);
        arg0->partner_flags &= 0x7FFF;
        if (prev != (arg0->status_flags.h & 0xF)) {
            arg0->partner_flags &= 0x7FFC;
            arg0->partner_flags = (arg0->partner_flags | k_adaai_tactic_flags_table[arg0->status_flags.h & 0xF]) | 0x8000;
        }
        g_partner_ai_tactic_eval_timer = 0xF;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    k_adaai_tactic_dispatch_table[arg0->status_flags.h & 0xF](arg0, arg1, arg2);
}

void adaai_tactic_no_enemy(AdaNoEnemyActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaNoEnemyActor *, s32, s32);

    k_adaai_act_no_enemy_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
}

void adaai_tactic_one_near_front(AdaOneNearFrontActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaOneNearFrontActor *, s32, s32);

    k_adaai_act_one_near_front_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
}

void adaai_tactic_one_far_pl_front(AdaOneFarFrontActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaOneFarFrontActor *, s32, s32);

    k_adaai_act_one_far_pl_front_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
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

void adaai_tactic_multi_near_front(AdaMultiNearFrontActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaMultiNearFrontActor *, s32, s32);

    k_adaai_act_multi_near_front_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
}

void adaai_tactic_multi_far_pl_front(AdaMultiFarFrontActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaMultiFarFrontActor *, s32, s32);

    k_adaai_act_multi_far_pl_front_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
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

void adaai_tactic_multi_near_both(AdaMultiNearBothActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaMultiNearBothActor *, s32, s32);

    k_adaai_act_multi_near_both_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
}

void adaai_tactic_multi_far_pl_both(AdaMultiFarBothActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(AdaMultiFarBothActor *, s32, s32);

    k_adaai_act_multi_far_pl_both_table[arg0->r_no_1](arg0);
    k_partner_ai_anim_state_table[arg0->r_no_1](arg0, arg1, arg2);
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

void adaai_try_aim_elevated_target(AdaElevatedTargetActor *arg0, s32 arg1) {
    extern AdaElevatedTargetActor *partner_ai_pick_best_front_enemy(AdaElevatedTargetActor *);
    extern AdaElevatedTargetActor *partner_ai_pick_alternate_enemy(AdaElevatedTargetActor *, AdaElevatedTargetActor *);
    extern AdaElevatedTargetActor *g_partner_ai_nearest_enemies;

    AdaElevatedTargetActor *target = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if ((arg1 & 0xF) == 10) {
        target = partner_ai_pick_best_front_enemy(arg0);
        if (target != NULL && target->hp < 0) {
            target = partner_ai_pick_alternate_enemy(arg0, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->pos_y_lo - arg0->pos_y_lo;
        if (target->hp >= 0 && dist < 1500) {
            if (dy > -5000) {
                if (dy < 2000) {
                    arg0->routine = 0x01050000;
                    arg0->lock_target = target;
                    arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x4000;
                    if (dy < -2000 && dy > -5000) {
                        arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x8000;
                    }
                    if (dy > -500 && dy < 2000) {
                        arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x2000;
                    }
                }
            }
        }
    }
}

void adaai_try_aim_elevated_pair(AdaElevatedPairActor *arg0) {
    extern AdaElevatedPairActor *g_partner_ai_nearest_enemies;
    extern AdaElevatedPairActor *g_partner_ai_second_enemy_ptr;

    AdaElevatedPairActor *p;
    s16 dy;
    u16 dist;

    p = g_partner_ai_nearest_enemies;
    if (p != (void *)0) {
        dy = p->pos_y_lo - arg0->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & 0x2000) && dy > -5000 && dy < 2000) {
            arg0->routine = 0x01050000;
            arg0->lock_target = p;
            arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x4000;
            dy = p->pos_y_lo - arg0->pos_y_lo;
            if (dy < -2000 && dy > -5000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x2000;
            }
            return;
        }
    }
    p = g_partner_ai_second_enemy_ptr;
    dist = g_partner_ai_second_enemy_dist;
    if (p != (void *)0) {
        dy = p->pos_y_lo - arg0->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & 0x2000) && dist < 2000 && dy > -5000 && dy < 2000) {
            arg0->routine = 0x01050000;
            arg0->lock_target = p;
            arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x2000;
            }
        }
    }
}

void adaai_target_noop_a(void) {

}

void adaai_target_noop_b(void) {

}

void adaai_decide_idle_cautious(AdaIdleCautiousActor *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_is_target_in_front(void *, void *);
    extern AdaIdleCautiousGameView g_game_state;
    extern AdaEnemyIdView *g_partner_ai_nearest_enemies;

    s32 res;
    s32 ok;

    if (((AdaIdleCautiousStepView *)arg0)->r_no_2 == 0) {
        s32 ratio;
        arg0->anim_slot = 0;
        ratio = (arg0->hp << 12) / arg0->max_hp;
        if (g_game_state.partner_ai_mode & 1) {
            arg0->anim_slot = 1;
        }
        if (ratio < 2000) {
            arg0->anim_slot = 1;
        }
        if (ratio < 800) {
            arg0->anim_slot = 2;
        }
    }
    if (g_partner_ai_nearest_enemies != NULL && (g_game_state.partner_ctrl_flags & 1)) {
        k_adaai_idle_cautious_aim_table[k_adaai_enemy_class_table[g_partner_ai_nearest_enemies->em_id - 16]](arg0, arg0->status_flags);
    }
    res = actor_calc_turn_step_xz(arg0, arg0->follow_goal_x, arg0->follow_goal_z, 0x400);
    if (arg0->partner_flags & 0x8000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->routine = cmd;
        return;
    }
    if ((arg0->status_flags & 0xF) == 10 && arg0->tactic_state > 500) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->routine = cmd;
        return;
    }
    if (arg0->tactic_state > 3000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->routine = cmd;
        return;
    }
    if (arg0->tactic_state > 6000) {
        u32 cmd = 0x01020000;
        if (res != 0) cmd = 0x010D0000;
        arg0->routine = cmd;
        return;
    }
    ok = 0;
    if (arg0->tactic_timer < 4000 && g_game_state.pl_r_no_1 == 2 && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
        ok = actor_calc_turn_step_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x200) == 0;
    }
    if (ok) {
        arg0->routine = 0x01030000;
        return;
    }
    {
        s32 ok2 = 0;
        if (arg0->tactic_timer < 1000 && g_game_state.pl_r_no_1 == 1 && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
            ok2 = actor_calc_turn_step_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x200) == 0;
        }
        if (ok2) {
            arg0->routine = 0x01030000;
        }
    }
}

void adaai_decide_idle_alert(AdaIdleAlertActor *arg0) {
    extern s32 actor_calc_turn_step_xz(AdaIdleAlertActor *, s32, s32, s32);
    extern AdaIdleAlertGameView g_game_state;
    extern AdaAlertEnemyIdView *g_partner_ai_nearest_enemies;

    AdaAlertEnemyIdView *p = g_partner_ai_nearest_enemies;
    s32 res;
    u16 d;

    if (((u8 *)arg0)[6] == 0) {
        s32 val;
        arg0->anim_slot = 0;
        val = (arg0->hp << 12) / arg0->max_hp;
        if (g_game_state.partner_ai_mode & 1) {
            arg0->anim_slot = 1;
        }
        if (val < 2000) {
            arg0->anim_slot = 1;
        }
        if (val < 800) {
            arg0->anim_slot = 2;
        }
    }
    if (p != NULL) {
        k_adaai_idle_alert_aim_table[k_adaai_enemy_class_table[p->em_id - 16]](arg0, arg0->status_flags);
    }
    res = actor_calc_turn_step_xz(arg0, arg0->follow_goal_x, arg0->follow_goal_z, 0x400);
    d = arg0->tactic_state;
    if (d > 3000) {
        u32 val = 0x01010000;
        if (res != 0) {
            val = 0x010C0000;
        }
        arg0->routine = val;
    } else if (d > 6000) {
        if (res != 0) {
            arg0->routine = 0x010D0000;
        } else {
            arg0->routine = 0x01020000;
        }
    }
}

enum PartnerAnimStep {
    PARTNER_ANIM_INIT = 0,
    PARTNER_ANIM_STEP = 1
};

void adaai_anim_idle_stance(AdaIdleAnimActor *arg0) {
    extern void skelanim_step_euler_keyframe(AdaIdleAnimActor *, s32, s32, s32);

    AdaIdleAnimIdTbl sp10 = k_partner_idle_anim_ids;
    u32 v;

    switch (arg0->r_no_2) {
    case PARTNER_ANIM_INIT:
        v = sp10.a[arg0->anim_slot];
        arg0->r_no_2 = 1;
        arg0->anim_state = (v << 24) + 0x700;
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(arg0, arg0->goal_x, arg0->goal_z, 0x200);
        break;
    }
}

void adaai_try_aim_close_target(AdaCloseTargetActor *arg0) {
    extern AdaCloseTargetActor *g_partner_ai_nearest_enemies;

    AdaCloseTargetActor *p = g_partner_ai_nearest_enemies;
    u16 dist = g_partner_ai_nearest_dists;
    if (arg0->shoot_cooldown != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->hp >= 0 && !(p->status_flags & 0x2000) && dist < 2500) {
        arg0->routine = 0x01050000;
        arg0->lock_target = p;
        arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x4000;
        return;
    }
    if (p->hp >= 0 && (p->status_flags & 1) && (p->be_flag & 0x04000000)) {
        arg0->routine = 0x01050000;
        arg0->lock_target = p;
        arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x2000;
    }
}

void adaai_try_aim_close_elevated(AdaCloseElevatedActor *arg0) {
    extern AdaCloseElevatedActor *g_partner_ai_nearest_enemies;

    AdaCloseElevatedActor *p = g_partner_ai_nearest_enemies;
    u16 dist = g_partner_ai_nearest_dists;
    s16 dy;

    if (p != (void *)0) {
        dy = p->pos_y_lo - arg0->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & 0x2000) && dist < 2500 && dy > -5000 && dy < 2000) {
            arg0->routine = 0x01050000;
            arg0->lock_target = p;
            arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->target_dist = (arg0->target_dist & 0x1FFF) | 0x2000;
            }
        }
    }
}

void adaai_unused_stub_e(void) {

}

void adaai_decide_walk_evade(AdaWalkEvadeActor *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_turn_toward_yaw(void *, s32, s32);
    extern u8 actor_is_target_in_front(void *, void *);
    extern u32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(void *);
    extern AdaWalkEvadeGameView g_game_state;
    extern AdaEvadeEnemyPosView *g_partner_ai_nearest_enemies;

    AdaEvadeEnemyPosView *p = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if (arg0->combat_flags & 1) {
        if (!(arg0->partner_flags & 0x1000)) {
            if (++arg0->combat_timer > 60) {
                s32 r1;
                s32 r2;
                s32 off;
                arg0->partner_flags |= 0x1000;
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                off = ((((s32)(r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
                arg0->combat_timer = 30;
                arg0->evade_angle = arg0->rot_y - off;
                return;
            }
        }
    }
    if (!(arg0->combat_flags & 1) && !(arg0->partner_flags & 0x1000)) {
        arg0->combat_timer = 0;
    }
    if ((arg0->partner_flags & 0x1000) && arg0->combat_timer != 0) {
        actor_turn_toward_yaw(arg0, arg0->evade_angle, 40);
        if (--arg0->combat_timer == 0) {
            arg0->partner_flags &= ~0x1000;
        }
        return;
    }
    if (p != NULL) {
        if (arg0->anim_slot != 0) {
            k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->em_id - 16]](arg0, arg0->status_flags);
        }
        if (dist < 2000 && dist < arg0->tactic_timer) {
            k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->em_id - 16]](arg0, arg0->status_flags);
        }
    }
    if (arg0->tactic_state < 300) {
        arg0->routine = 0x010B0000;
        return;
    }
    if (arg0->tactic_state > 5000) {
        arg0->routine = 0x01020000;
        return;
    }
    if (arg0->tactic_state < 2000 && g_game_state.pl_r_no_1 == 2 && !actor_is_target_in_front(arg0, &g_player_actor)) {
        arg0->routine = 0x01030000;
        return;
    }
    if (dist < 1500 && actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 1200) == 0 && !(arg0->combat_flags & 1)) {
        actor_turn_toward_xz(arg0, p->pos_x, p->pos_z, -40);
    } else {
        actor_turn_toward_xz(arg0, arg0->aim_yaw_lo, arg0->aim_yaw_hi, 40);
    }
    col_em_check_climb_drop(arg0);
}

void adaai_decide_walk_follow(AdaWalkFollowActor *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_is_target_in_front();
    extern s32 actor_rand_u8();
    extern s32 col_em_check_climb_drop();
    extern AdaWalkStepGameView g_game_state;

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;

    if (arg0->combat_flags & 1) {
        if (!(arg0->partner_flags & 0x1000)) {
            temp_v0 = arg0->combat_timer + 1;
            arg0->combat_timer = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->partner_flags = (u16) (arg0->partner_flags | 0x1000);
                temp_s0 = actor_rand_u8();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
                arg0->combat_timer = 0x1EU;
                arg0->evade_angle = (s16) (arg0->rot_y - temp_s0_2);
                return;
            }
        }
        if (!(arg0->combat_flags & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(arg0->partner_flags & 0x1000)) {
        arg0->combat_timer = 0U;
check_evade_mode:
        if (arg0->partner_flags & 0x1000) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) arg0->combat_timer != 0) {
        actor_turn_toward_yaw(arg0, arg0->evade_angle, 0x28);
        temp_v0_2 = arg0->combat_timer - 1;
        arg0->combat_timer = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->partner_flags = (u16) (arg0->partner_flags & 0xEFFF);
        }
    } else {
follow_player:
        temp_v1 = arg0->tactic_state;
        if (temp_v1 < 0x12CU) {
            arg0->routine = 0x010B0000;
            return;
        }
        if (temp_v1 >= 0x1389U) {
            arg0->routine = 0x01020000;
            return;
        }
        if (temp_v1 < 0x7D0U) {
            if ((g_game_state.pl_r_no_1 == 2) && !(actor_is_target_in_front(arg0, &g_player_actor) & 0xFF)) {
                arg0->routine = 0x01030000;
                return;
            }
        }
        actor_turn_toward_xz(arg0, arg0->aim_yaw_lo, arg0->aim_yaw_hi, 0x28);
        col_em_check_climb_drop(arg0);
    }
}

void adaai_anim_walk_step(AdaWalkStepActor *arg0) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S16x3 k_partner_walk_anim_ids;

    S16x3 tbl;
    s32 flags;

    tbl = k_partner_walk_anim_ids;
    switch (((AdaWalkStepSubView *)arg0)->r_no_2) {
    case PARTNER_ANIM_INIT:
        arg0->anim_state = (tbl.a[arg0->anim_slot] << 24) + 0x700;
        ((AdaWalkStepSubView *)arg0)->r_no_2 = 1;
        arg0->target_yaw = 60;
        arg0->turn_step = 60;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(arg0, arg0->goal_x, arg0->goal_z, 0);
        skelanim_step_euler_keyframe(arg0, arg0->goal_x, arg0->goal_z, 0x200);
        flags = *arg0->anim_event_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        if (arg0->tactic_state < 1500 && (arg0->combat_flags & 1)) {
            if (--arg0->target_yaw == 0) {
                arg0->routine = 0x01040000;
            }
        } else {
            arg0->target_yaw = 60;
        }
        if (arg0->tactic_timer < 1500) {
            if (--arg0->turn_step == 0) {
                arg0->routine = 0x01040000;
            }
        } else {
            arg0->turn_step = 60;
        }
        break;
    }
    if (arg0->floor_y < arg0->move_timer - 500) {
        arg0->move_speed -= arg0->move_speed / 3;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_run_evade(AdaRunEvadeActor *arg0) {
    extern void actor_turn_toward_xz(AdaRunEvadeActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(AdaRunEvadeActor *, s32, s32, s32);
    extern void actor_turn_toward_yaw(AdaRunEvadeActor *, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(AdaRunEvadeActor *);
    extern TargetObj *g_partner_ai_nearest_enemies;

    TargetObj *tgt = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if ((arg0->combat_flags & 1) && !(arg0->partner_flags & 0x1000)) {
        arg0->combat_timer++;
        if (arg0->combat_timer >= 61) {
            s32 r1, r2, d;
            arg0->partner_flags |= 0x1000;
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            d = ((((r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
            arg0->combat_timer = 15;
            arg0->evade_angle = arg0->rot_y - d;
            return;
        }
    }
    if (!(arg0->combat_flags & 1) && !(arg0->partner_flags & 0x1000)) {
        arg0->combat_timer = 0;
    }
    if ((arg0->partner_flags & 0x1000) && arg0->combat_timer != 0) {
        actor_turn_toward_yaw(arg0, arg0->evade_angle, 80);
        if (--arg0->combat_timer == 0) {
            arg0->partner_flags &= ~0x1000;
        }
        return;
    }
    if (arg0->tactic_state < 3000) {
        arg0->routine = 0x01010000;
        return;
    }
    if (dist < 2000 && actor_calc_turn_step_xz(arg0, tgt->pos_x, tgt->pos_z, 0x400) == 0 && !(arg0->combat_flags & 1)) {
        actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, -56);
    } else {
        actor_turn_toward_xz(arg0, arg0->aim_yaw_lo, arg0->aim_yaw_hi, 56);
    }
    col_em_check_climb_drop(arg0);
}

void adaai_decide_run_follow(AdaRunFollowActor *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_rand_u8();
    extern s32 col_em_check_climb_drop();

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if (arg0->combat_flags & 1) {
        if (!(arg0->partner_flags & 0x1000)) {
            temp_v0 = arg0->combat_timer + 1;
            arg0->combat_timer = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->partner_flags = (u16) (arg0->partner_flags | 0x1000);
                temp_s0 = actor_rand_u8();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
                arg0->combat_timer = 0xFU;
                arg0->evade_angle = (s16) (arg0->rot_y - temp_s0_2);
                return;
            }
        }
        if (!(arg0->combat_flags & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(arg0->partner_flags & 0x1000)) {
        arg0->combat_timer = 0U;
check_evade_mode:
        if (arg0->partner_flags & 0x1000) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) arg0->combat_timer != 0) {
        actor_turn_toward_yaw(arg0, arg0->evade_angle, 0x50);
        temp_v0_2 = arg0->combat_timer - 1;
        arg0->combat_timer = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->partner_flags = (u16) (arg0->partner_flags & 0xEFFF);
        }
    } else {
follow_player:
        if ((u16) arg0->tactic_state < 0xBB8U) {
            arg0->routine = 0x01010000;
            return;
        }
        actor_turn_toward_xz(arg0, arg0->aim_yaw_lo, arg0->aim_yaw_hi, 0x38);
        col_em_check_climb_drop(arg0);
    }
}

void adaai_anim_run_step(AdaRunStepActor *arg0) {
    extern void actor_apply_local_vel_xz(AdaRunStepActor *, s32);
    extern void actor_extract_anim_root_delta(AdaRunStepActor *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, AdaRunStepActor *);
    extern void skelanim_step_euler_keyframe(AdaRunStepActor *, s32, s32, s32);

    AdaRunAnimIdTbl tab = k_partner_run_anim_ids;
    u32 flags;

    switch (arg0->r_no_2) {
    case PARTNER_ANIM_INIT: {
        u8 b = tab.a[arg0->anim_slot];
        arg0->r_no_2 = 1;
        arg0->u1E8.anim_state = (b << 24) + 0x700;
    }
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(arg0, arg0->goal_x, arg0->goal_z, 0);
        skelanim_step_euler_keyframe(arg0, arg0->goal_x, arg0->goal_z, 0x200);
        flags = *arg0->anim_event_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
    if (arg0->u1E8.bytes.anim_blend != 0) {
        arg0->move_speed >>= 1;
    }
    if (arg0->floor_y < arg0->move_timer - 500) {
        arg0->move_speed -= arg0->move_speed / 3;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_sidestep_turn(s32 arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern AdaSidestepGameView g_game_state;

    s32 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        temp_v0_2 = actor_calc_turn_step_xz((s32) &g_player_actor, (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 1);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (temp_v0_2 * 0x60);
        if ((temp_v0_2 * 0x600000) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x60U;
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    }
    if ((actor_calc_turn_step_yaw(arg0, (s32) g_game_state.pl_rot_y, 0x200) == 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 6)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 0x79) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
}

void adaai_anim_sidestep_step(AdaSidestepActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = k_partner_sidestep_anim_ids;
    switch (arg0->r_no_2) {
    case PARTNER_ANIM_INIT:
        arg0->anim_state = ((u32)tbl.a[arg0->anim_slot] << 24) + 0x700;
        arg0->r_no_2 = 1;
        arg0->step_cnt = 0;
        v = actor_calc_turn_step_xz(&g_player_actor, arg0->pos_x, arg0->pos_z, 1);
        arg0->turn_step = (s16)(v << 7);
        if (arg0->turn_step == 0) {
            arg0->turn_step = 0x80;
        }
        arg0->target_yaw = 0x3C;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        flags = *arg0->anim_event_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        arg0->step_cnt++;
        break;
    }
    if (((AdaSidestepBlendView *)arg0)->anim_blend != 0) {
        arg0->move_speed >>= 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void adaai_decide_face_player(void *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern AdaTurnGameView g_game_state;

    if (actor_calc_turn_step_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x50);
    }
}

void adaai_anim_turn_in_place(AdaTurnActor *arg0) {
    extern void sndmgr_play_footstep_sfx(s32, s32, AdaTurnActor *);
    extern void skelanim_step_euler_keyframe(AdaTurnActor *, s32, s32, s32);
    extern AdaTurnAnimIdTbl k_partner_walk_anim_ids;

    AdaTurnAnimIdTbl tbl = k_partner_walk_anim_ids;
    s32 flags;
    s32 v;

    switch (arg0->r_no_2) {
    case PARTNER_ANIM_INIT:
        v = tbl.a[arg0->anim_slot];
        arg0->r_no_2 = 1;
        arg0->move_speed = 0;
        arg0->turn_speed = 0;
        arg0->anim_state = (v << 24) + 0x700;
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(arg0, arg0->goal_x, arg0->goal_z, 0x200);
        flags = *arg0->anim_event_ptr;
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
