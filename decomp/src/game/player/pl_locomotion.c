/* game/player/pl_locomotion.c (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Player arena, actor IDs, stats, and collision/shadow geometry */
#define PL_ARENA_START_OFF          0x17800
#define PL_ARENA_END_OFF            0x3B800
#define PL_ADA_SKIN_BUF_SIZE        0x2800
#define PL_ARENA_MAGIC              0xD2706CA4

#define PL_ACTOR_HAIR_ID_MAX        10
#define PL_ACTOR_TOFU               0xD
#define PL_ACTOR_ADA                0xE
#define PL_ACTOR_SHERRY             0xF
#define PL_RUN_TURN_RATE_FINE       56
#define PL_RUN_TURN_RATE_CAUTION    48
#define PL_RUN_TURN_RATE_DANGER     24
#define PL_TYPE_PLAYER              0x80
#define PL_EQUIP_SLOT_NONE          0x80
#define PL_WPN_ID_MASK              0xFFF

#define PL_MAX_HP_STD               200
#define PL_MAX_HP_TOFU              400
#define PL_CHEAT_HEAL_HP            1000
#define PL_HP_CAUTION_MAX           100
#define PL_HP_CAUTION_THRESH        101
#define PL_HP_DANGER_MAX            20
#define PL_HP_DANGER_THRESH         21

#define PL_COL_HALF_W_STD           450
#define PL_COL_HEIGHT_STD           1530
#define PL_COL_HALF_W_FEMALE        350
#define PL_COL_HEIGHT_FEMALE        1350
#define PL_COL_HALF_W_SHERRY        250
#define PL_COL_HEIGHT_SHERRY        810

#define PL_SHADOW_W_STD             500
#define PL_SHADOW_H_STD             600
#define PL_SHADOW_W_FEMALE          420
#define PL_SHADOW_H_FEMALE          520
#define PL_SHADOW_W_SHERRY          370
#define PL_SHADOW_H_SHERRY          460

/* Part / IK / hair / coat constants */
#define PL_PART_BE_SKIN_OVERLAY     0x4000
#define PL_PART_BE_COAT_TAIL        0x40
#define PL_PART_BE_HAIR_CHAIN       0x41
#define PL_HEAD_IK_PITCH_LIMIT      0x60
#define PL_HEAD_IK_YAW_MAX          0x200
#define PL_HEAD_IK_YAW_LIMIT        0x138
#define PL_ADA_HOLSTER_OFS_X        0x42
#define PL_ADA_HOLSTER_OFS_Y        0x28E
#define PL_SHERRY_JACKET_OFS_Y      0x1AD
#define PL_HAIR_SEG0_OFS_X          0x28
#define PL_HAIR_SEG0_OFS_Y          0x170
#define PL_HAIR_SEG1_OFS_X          0x30
#define PL_HAIR_SEG1_OFS_Y          0x20
#define PL_HAIR_SEG2_OFS_X          0x5B
#define PL_HAIR_SEG2_OFS_Y          0x61
#define PL_HAIR_SEG3_OFS_Y          0x7F

/* Common / scenario / status / HUD / input flags */
#define PL_COMMON_FLAG_BANDAGE      0x3E
#define PL_COMMON_FLAG_SHERRY_COAT  0xFF
#define PL_SCENARIO_FLAG_ADA_HOLST  0x50

#define PL_STATUS_AIM_BIT           0x40
#define PL_STATUS_RECOIL_BIT        0x80
#define PL_STATUS_SLOW_ZONE         0x2000
#define PL_STATUS_ACTION_REQ        0x200000
#define PL_STATUS_NPC_PRESENT       0x10000000
#define PL_HUD_CLEAR_LOWER_BITS     0xFFE0
#define PL_COL_FLG_STAIRS           0x10

#define PL_KEY_FWD                  0x001
#define PL_KEY_RIGHT                0x002
#define PL_KEY_BACK                 0x004
#define PL_KEY_LEFT                 0x008
#define PL_KEY_TURN_LR              0x00A
#define PL_KEY_ACTION               0x080
#define PL_KEY_AIM                  0x100
#define PL_KEY_RUN                  0x200

/* Packed player routine words (r0=1, r1=substate) */
#define PL_RTN_IDLE                 RE2_RTN_MOVE_0
#define PL_RTN_WALK                 RE2_RTN_MOVE_1
#define PL_RTN_RUN                  RE2_RTN_MOVE_2
#define PL_RTN_WALK_BACK            0x01030000
#define PL_RTN_TURN                 0x01040000
#define PL_RTN_AIM                  0x01050000
#define PL_RTN_WALK_SLOW            0x010A0000

/* Animation, sound, water, tofu, and AI targeting constants */
#define PL_ANIM_INIT_POSE           0x02000000
#define PL_ANIM_STEP_INIT           0x100
#define PL_ANIM_STEP_NORMAL         0x200
#define PL_ANIM_STATE_FLAGS_STD     0x700
#define PL_ANIM_SND_FOOTSTEP_BIT    0x4000
#define PL_ANIM_SND_FOOT_SIDE_BIT   0x2000

#define PL_TOFU_BASE_BLUE           0x80
#define PL_TOFU_SPEC_MASK           0x800000FF
#define PL_TOFU_POISON_TINT_MAX     0x40
#define PL_TOFU_POISON_TINT_CAP     0x41
#define PL_POISON_TICK_FRAMES       30
#define PL_WATER_SPLASH_HAND_Y      300
#define PL_WATER_DEEP_THRESH        500
#define PL_RUN_SPD_DAMP             17
#define PL_RUN_TURN_MIN_SPD         51

#define PL_ESP_SPLASH_BASE          0x1A000000
#define PL_ESP_SPLASH_MIN_SCALE     0x60C
#define PL_ESP_TOFU_CRUMB           0x01262000
#define PL_TOFU_CRUMB_XY_BIAS       0x100
#define PL_TOFU_CRUMB_Y_BIAS        0x2E8
#define PL_TOFU_CRUMB_ANG_BIAS      0x900

#define PL_HEAD_LOOK_DIST           7000
#define PL_HEAD_LOOK_HALF_ANG       1500
#define PL_HEAD_LOOK_PERIOD         45
#define PL_BACK_SCAN_DIST           5000
#define PL_BACK_SCAN_HALF_ANG       800
#define PL_BACK_SCAN_COOLDOWN       15
#define PL_ENEMY_UNTARGETABLE_MASK  0xE000
#define PL_LOOK_IGNORE_MASK         0xC000
#define PL_LOOK_LOW_PRIO_BIT        0x2000
#define PL_LOS_SCA_MASK             0x2080

typedef enum PlAnimSubStep {
    PL_ANIM_STEP_ENTER = 0,
    PL_ANIM_STEP_LOOP  = 1
} PlAnimSubStep;

typedef struct {
    s32 be_flg;
    u8 pad04[0xB0];
    s32 mesh_b4;
    s32 mesh_b8;
    s32 mesh_bc;
    s32 mesh_c0;
    u8 padC4[0xB4];
} PlInitPart;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[0x6E];
    u8 tex_info[0x40];
    u8 tex_page_a[4];
    u8 tex_page_b[4];
    s32 model_ptr_a;
    s32 model_ptr_b;
    u8 padC8[0x14];
    s32 tex_slot;
    u8 padE0[0x4C];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_center_x;
    s16 col_center_z;
    s16 col_y_min;
    s16 col_half_w;
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x68];
    s32 anim_chunk_ptr;
    u8 pad1A8[2];
    union {
        u16 id;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } wpn_id;
    u8 pad1AC[0x44];
    u16 pl_flg;
    u8 pad1F2[0xC];
    s16 max_hp;
    u8 pad200[0x18];
    s32 anim_delta_ptr;
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    F5_PTR_CELL(PlInitPart) parts;
    u8 pad238[0x42];
    s16 scale;
    u8 pad27C[8];
    s32 shadow_enabled;
    u8 pad288[0x18];
    F5_PTR_CELL(void) pre_draw_cb;
    F5_PTR_CELL(void) post_draw_cb;
} PlInitWork;
typedef struct {
    u8 pad0[0x18270];
    u32 pl_arena_magic;
    s32 pl_parts_end;
    s32 pl_skel_end;
    u8 pad1827C[0x19AC];
    s16 pl_poison_cnt;
    u8 pad19C2A[0x79DE];
    s16 cur_pl_id;
} PlInitGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot;
    u8 pad09;
    u8 equip_wpn_id;
} PlStatWork;
typedef struct {
    u8 pad0[0xB4];
    s32 mesh_b4;
    s32 mesh_b8;
    s32 mesh_bc;
    s32 mesh_c0;
} PlHandPartData;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} PlHairSkirtActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 event_flg;
} PlHairSkirtGameState;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    s32 event_flg;
    u8 pad19A64[0x16];
    u16 hud_flg;
    u8 pad19A7C[0x2B8];
    u16 poison_flg;
    u8 poison_timer;
} PlMainGameState;
typedef struct {
    u8 pad0[0x60];
    s32 tint_rgb;
    u8 pad64[0x68];
    u32 spec_rgba;
} PlTofuParts;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 pad5[3];
    u8 actor_id;
    u8 pad9[0x5D];
    s16 cdir_y;
    u8 pad68[0x13C];
    s32 anim_chunk_ptr;
    u8 pad1A8[2];
    u16 wpn_id;
    u8 pad1AC[0x3D];
    u8 anim_frame;
    u8 pad1EA[8];
    s16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[0x18];
    s32 anim_delta_ptr;
    u8 pad21C[0x18];
    F5_PTR_CELL(PlTofuParts) parts;
    u8 pad238[0x37];
    u8 invuln_timer;
} PlMainWork;
typedef struct {
    s32 be_flg;
    u8 pad04[0x18];
    s32 ofs_x;
    s32 ofs_y;
    s32 ofs_z;
    u8 pad28[0x10];
    u8 world_mat[0x14];
    u8 world_pos[0xC];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    F5_PTR_CELL(void) parent_mat;
    u8 pad68[0xC4];
    F5_PTR_CELL(void) parent_part;
    s16 ik_angle_x;
    s16 ik_angle_y;
    s16 ik_min_x;
    s16 ik_max_x;
    s16 ik_max_y;
    s16 ik_limit_y;
    u8 pad13C[0x3C];
} PlPartWork;
typedef struct {
    u8 pad0[4];
    s8 routine_0;
    u8 pad05[3];
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_radius_x;
    s16 col_radius_z;
    u8 pad130[4];
    s16 col_y_min;
    s16 col_half_w;
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x6E];
    u16 wpn_id;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[0x1C];
    u8 shadow_work[0x14];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    F5_PTR_CELL(PlPartWork) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) aim_target;
    F5_PTR_CELL(void) look_target;
    u8 pad258[4];
    s8 ik_flg;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 neck_rot_x;
    u8 pad266[2];
    s16 neck_rot_y;
    u8 pad26A[2];
    s16 neck_rot_z;
    u8 pad26E;
    s8 invuln_timer;
} PlSetupWork;
typedef struct {
    u8 pad0[0x18572];
    u8 room_shadow_flg;
} PlSetupGameState;
typedef struct {
    u8 pad0[0x18264];
    s32 key_held;
    s32 key_trg;
} PlDispatchGameState;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad1[0x19E];
    s32 anim_chunk_ptr;
    u8 pad2[0x70];
    s32 anim_delta_ptr;
} PlDispatchWork;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 actor_id;
    u8 pad09[0x1A1];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x3F];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlIdleWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 anim_frame;
} PlIdleSubWork;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x184A];
    u32 status_flg;
    u8 pad19A60[0x2D4];
    u16 poison_flg;
    u8 pad19D36[0x7758];
    u8 analog_mode;
} PlInputGameState;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flg;
} PlAnimIdleGameState;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad1[0x1E1];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } anim_state;
    u8 pad2[1];
    s8 health_tier;
    u8 pad3[0x2E];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
} PlAnimIdleWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[0x5D];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x3B];
    u8 anim_frame;
    u8 pad1EA[3];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlWalkInputWork;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x184A];
    s32 status_flg;
    u8 pad19A60[0x2D4];
    u16 poison_flg;
    u8 pad19D36[0x7758];
    u8 analog_mode;
} PlWalkGameState;
typedef struct {
    u8 v[3];
} PlTurnRateTable;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlWalkAnimGameState;
typedef struct {
    u8 pad0[0x38];
    u8 world_mat[0x18];
    s32 pos_y;
    u8 pad54[0x124];
} PlWalkPart;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC;
    s8 health_tier;
    u8 pad1EE[0x26];
    F5_PTR_CELL(u32) anim_snd_flags;
    u8 pad218[4];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    F5_PTR_CELL(PlWalkPart) parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlWalkAnimWork;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[0x5D];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x32];
    s16 move_spd;
    u8 pad1E2[7];
    u8 anim_frame;
    u8 pad1EA[3];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlRunInputWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlRunAnimGameState;
typedef struct {
    u8 pad0[0x38];
    u8 world_mat[0x1028];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} PlRunParts;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 pad09[0x5D];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } anim_state;
    u8 pad1EC;
    s8 health_tier;
    u8 pad1EE[0x26];
    F5_PTR_CELL(u32) anim_snd_flags;
    u8 pad218[4];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    F5_PTR_CELL(PlRunParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlRunAnimWork;
typedef struct {
    u8 a[3];
} PlBackTurnRateTable;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 pad08[0x5E];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u8 pad1AC[0x41];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlWalkBackInputWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 anim_frame;
} PlWalkBackSubWork;
typedef struct {
    s16 x, y, z;
} PlVec3s;
typedef struct {
    u8 pad0[0x1060];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} PlWalkBackParts;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x5F];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } u1E8;
    u8 pad1EC[1];
    s8 health_tier;
    u8 pad1EE[0x18];
    s8 enemy_near_flg;
    s8 scan_cooldown;
    u8 pad208[0xC];
    F5_PTR_CELL(s32) anim_snd_flags;
    u8 pad218[0x1C];
    F5_PTR_CELL(PlWalkBackParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlWalkBackAnimWork;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlWalkBackGameState;
typedef struct {
    u8 pad0[0x4C];
    u8 world_pos[0x12C];
} PlConePart;
typedef struct {
    u32 be_flg;
    u8 pad4[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x176];
    u16 wpn_id;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x40];
    F5_PTR_CELL(PlConePart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) aim_target;
    u8 pad254[9];
    u8 head_part_idx;
} PlConeActor;
typedef F5_PTR_CELL(PlConeActor) PlConeActorPtrCell;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(PlConeActorPtrCell) end;
    u8 pad18290[0x17E6];
    u8 enemy_count;
} PlConeGameState;
typedef struct {
    u8 pad0[0x4C];
    u8 world_pos[0x178 - 0x4C];
} PlLookPart;
typedef struct {
    u32 be_flg;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 wpn_id;
    u8 pad1AC[0x234 - 0x1AC];
    F5_PTR_CELL(PlLookPart) parts;
    u8 pad238[0x254 - 0x238];
    F5_PTR_CELL(void) look_target;
    u8 pad258[4];
    u8 ik_flg;
    u8 head_part_idx;
    u8 pad25E[0x28C - 0x25E];
    u32 dist_to_pl;
} PlLookActor;
typedef F5_PTR_CELL(PlLookActor) PlLookActorPtrCell;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(PlLookActorPtrCell) enemy_list_end;
    u8 pad18290[0x19A5C - 0x18290];
    u32 status_flg;
    u8 pad19A60[0x19A76 - 0x19A60];
    u8 enemy_count;
} PlLookGameState;

extern s32 k_tag_pl;
extern s32 k_tag_pl_tm3;
extern s32 g_arena_asset_work_buf;
extern s32 g_common_flags;
extern u16 k_pl_anim_delta_rom_ids[];
extern u16 k_pl_anim_chunk_rom_ids[];
extern u16 k_pl_model_rom_ids[];
extern u16 k_pl_tex_set_ids[];
extern u8 g_pl_poison_tint_level;
extern s32 g_pl_hand_part_saved_b4;
extern s32 g_pl_hand_part_saved_bc;
extern s32 g_pl_hand_part_saved_b8;
extern s32 g_pl_hand_part_saved_c0;
extern PlStatWork g_stat_work;
typedef void (*k_pl_main_state_table_PcFn)(PlMainWork *, s32, s32);
extern F5_FPTR_CELL(k_pl_main_state_table_PcFn) k_pl_main_state_table[];
extern s32 g_pl_cheat_invincible_flag;
extern s32 g_scenario_flags;
typedef void (*k_pl_normal_input_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_pl_normal_input_table_PcFn) k_pl_normal_input_table[];
typedef void (*k_pl_normal_anim_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_pl_normal_anim_table_PcFn) k_pl_normal_anim_table[];
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern s8 k_analog_stick_run_thresh_y;
extern s32 g_analog_stick_mag;
extern s32 g_sca_last_hit_col_ptr;
extern u16 k_pl_idle_anim_ids[];
extern PlTurnRateTable k_pl_walk_turn_rates;
extern s16 k_pl_walk_anim_ids[];
extern u8 k_pl_run_anim_ids[];
extern PlBackTurnRateTable k_pl_walk_back_turn_rates;
extern u8 k_pl_walk_back_anim_ids[];
extern F5_PTR_CELL(PlConeActor) g_enemy_ptr_list[];
extern F5_PTR_CELL(PlLookActor) g_npc_enemy_ptr_list[];
extern u8 g_pl_head_look_timer;
extern u8 g_game_state[];

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u8 *rom_load_delta_stream(u16, u8 *);
extern u8 *rom_load_chunk_table(u16, u8 *);
extern void *skin_init_torso_limb_joints(PlInitWork *, void *);
extern void wpn_load_model_and_anim(PlInitWork *);
extern void bgm_ctrl_load_weapon_se_bank(u8);
extern void mdlutil_fixup_model_ptrs(void *);
extern s32 bitflag_test(void *, s32);
extern void t64rq_unregister_tex_range(void *, void *, const void *);
extern void *t64rq_load_texture_set(void *, void *, void *, s32, void *);
extern s32 t64rq_validate_mesh_tex_ids(void *, s32);
extern void t64rq_bind_secondary_tex_variant(PlInitWork *, void *, s32);
extern void *skelanim_assign_part_buffer(PlInitWork *, void *);
extern void *skelanim_init_skeleton_full(PlInitWork *, void *, void *, s32);
extern void arena_set_align_mode(s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void ik_update_hair_chain_all(PlHairSkirtActor *);
extern void ik_update_coat_tail_part(PlHairSkirtActor *);
extern void skin_update_and_draw_torso(PlHairSkirtActor *);
extern void ik_update_head_look_at(PlMainWork *, s32);
extern void pl_heal_hp(s32);
extern void wpn_update_ejected_part(PlMainWork *);
extern void wpn_update_grenade_break_anim(PlMainWork *);
extern void wpn_update_gatling_spin(PlMainWork *);
extern void wpn_bowgun_update_bolts(PlMainWork *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 wpn_bowgun_reset_bolts(PlSetupWork *);
extern f32 fmath_rsqrtf(f32);
extern s32 col_pl_check_climb_drop(s32);
extern void analog_cam_update_yaw(void);
extern u8 actor_same_facing_hemi(PlConeActor *, PlConeActor *);
extern u32 gte_sqrt_u32(s32);
extern s32 sca_raycast_los(void *, void *, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern s32 sca_trigger_stairs(void *, s32, void *);
extern void analog_pl_steer_heading(void *, u8);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
void pl_update_hair_and_skirt(PlHairSkirtActor *player);
void pl_post_draw_noop(void);
s32 pl_find_nearest_enemy_in_cone(PlConeActor *player, u32 max_dist, s16 half_angle);
void pl_update_head_look_target(PlLookActor *player, u32 max_dist, s16 half_angle);

void pl_init_model_and_state(PlInitWork *player) {
    s32 buf;
    s32 saved_buf;
    u16 id_val;
    s32 sz;
    PlInitPart *p;
    s32 a, b, c, d;

    buf = g_arena_asset_work_buf + PL_ARENA_START_OFF;
    t64rq_unregister_tex_range(F5_PTR(void, buf), F5_PTR(void, g_arena_asset_work_buf + PL_ARENA_END_OFF), &k_tag_pl);
    buf = (buf + 7) & ~7;
    arena_set_align_mode(2);
    player->anim_delta_ptr = buf;
    buf = (F5_PTR_ADDR(rom_load_delta_stream(k_pl_anim_delta_rom_ids[player->actor_id], F5_PTR(u8, buf))) + 7) & ~7;
    player->anim_chunk_ptr = buf;
    buf = (F5_PTR_ADDR(rom_load_chunk_table(k_pl_anim_chunk_rom_ids[player->actor_id], F5_PTR(u8, buf))) + 7) & ~7;
    player->wpn_anim_b = 0;
    player->wpn_anim_a = 0;
    player->model_ptr_b = 0;
    player->model_ptr_a = 0;
    player->model_ptr_b = buf;
    buf += rom_archive_load_entry(k_pl_model_rom_ids[player->actor_id], F5_PTR(void, buf), 1, &k_tag_pl_tm3);
    buf = (buf + 7) & ~7;
    mdlutil_fixup_model_ptrs(F5_PTR(void, player->model_ptr_b));
    id_val = k_pl_tex_set_ids[player->actor_id];
    t64rq_validate_mesh_tex_ids(player->tex_info, id_val);
    buf = F5_PTR_ADDR(t64rq_load_texture_set(F5_PTR(void, buf), player->tex_page_a, player->tex_page_b, id_val, player->tex_info));
    player->tex_slot = -1;
    if (player->actor_id == PL_ACTOR_ADA) {
        saved_buf = buf;
        buf += PL_ADA_SKIN_BUF_SIZE;
    }
    buf = F5_PTR_ADDR(skelanim_assign_part_buffer(player, F5_PTR(void, buf)));
    ((PlInitGameState *)g_game_state)->pl_parts_end = buf;
    buf = F5_PTR_ADDR(skelanim_init_skeleton_full(player, F5_PTR(void, buf), F5_PTR(void, player->anim_chunk_ptr), 1));
    if (player->actor_id == PL_ACTOR_ADA) {
        skin_init_torso_limb_joints(player, F5_PTR(void, saved_buf));
    }
    ((PlInitGameState *)g_game_state)->pl_skel_end = buf;
    ((PlInitGameState *)g_game_state)->pl_arena_magic = PL_ARENA_MAGIC;
    p = &F5_PTR_GET(player->parts, PlInitPart)[11];
    a = p->mesh_b4;
    b = p->mesh_bc;
    c = p->mesh_b8;
    d = p->mesh_c0;
    player->max_hp = PL_MAX_HP_STD;
    g_pl_hand_part_saved_b4 = a;
    g_pl_hand_part_saved_bc = b;
    g_pl_hand_part_saved_b8 = c;
    g_pl_hand_part_saved_c0 = d;
    if (player->actor_id == PL_ACTOR_TOFU) {
        player->max_hp = PL_MAX_HP_TOFU;
    }
    player->scale = FX_ONE;
    player->pl_flg = 0;
    if (g_stat_work.equip_slot != PL_EQUIP_SLOT_NONE) {
        player->wpn_id.id = g_stat_work.equip_wpn_id;
    } else {
        player->wpn_id.id = 0;
    }
    wpn_load_model_and_anim(player);
    player->actor_type = PL_TYPE_PLAYER;
    ((PlInitGameState *)g_game_state)->cur_pl_id = player->actor_id;
    ((PlInitGameState *)g_game_state)->pl_poison_cnt = 0;
    bgm_ctrl_load_weapon_se_bank(player->wpn_id.b.lo);
    player->shadow_enabled = 1;
    player->col_y_min = -PL_COL_HEIGHT_STD;
    player->col_half_w = PL_COL_HALF_W_STD;
    player->col_half_d = PL_COL_HALF_W_STD;
    player->col_y_max = PL_COL_HEIGHT_STD;
    player->col_radius_x = PL_COL_HALF_W_STD;
    player->col_radius_z = PL_COL_HALF_W_STD;
    F5_PTR_SET(player->pre_draw_cb, void, (void *)pl_update_hair_and_skirt);
    F5_PTR_SET(player->post_draw_cb, void, (void *)pl_post_draw_noop);
    player->col_center_x = 0;
    player->col_center_z = 0;
    if (player->actor_id == PL_ACTOR_ADA) {
        F5_PTR_GET(player->parts, PlInitPart)->be_flg |= PL_PART_BE_SKIN_OVERLAY;
    }
    g_pl_poison_tint_level = 0;
    if ((player->actor_id == 0 || player->actor_id == 2) && bitflag_test(&g_common_flags, PL_COMMON_FLAG_BANDAGE) != 0) {
        t64rq_bind_secondary_tex_variant(player, F5_PTR_GET(player->parts, PlInitPart), 1);
    }
    if (statmenu_has_weapon_ammo(player->wpn_id.id & PL_WPN_ID_MASK) != 0) {
        player->pl_flg |= 1;
    }
}

void pl_update_hair_and_skirt(PlHairSkirtActor *player) {
    if (((PlHairSkirtGameState *)g_game_state)->event_flg >= 0) {
        u8 v = player->actor_id;
        if (v < PL_ACTOR_HAIR_ID_MAX && (v & 1)) {
            ik_update_hair_chain_all(player);
            return;
        }
    }
    if (player->actor_id == PL_ACTOR_ADA) {
        skin_update_and_draw_torso(player);
    }
    if (player->actor_id == PL_ACTOR_SHERRY) {
        if (bitflag_test(&g_common_flags, PL_COMMON_FLAG_SHERRY_COAT) != 0) {
            ik_update_coat_tail_part(player);
        }
    }
}

void pl_post_draw_noop(void) {

}

void pl_main_update(PlMainWork *player) {
    s32 pad[2];
    (void)&pad;
    if (g_pl_cheat_invincible_flag != 0) {
        pl_heal_hp(PL_CHEAT_HEAL_HP);
    }
    if (((PlMainGameState *)g_game_state)->event_flg >= 0) {
        ((PlMainGameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((PlMainGameState *)g_game_state)->hud_flg &= PL_HUD_CLEAR_LOWER_BITS;
        if (player->invuln_timer & BIT_MASK_7) {
            player->invuln_timer--;
        }
        if (player->actor_id == PL_ACTOR_TOFU) {
            PlTofuParts *p = F5_PTR_GET(player->parts, PlTofuParts);
            u32 v = (u32)((player->hp << 15) / player->max_hp) >> 8;
            u32 rgb = (v << 16) | (v << 8);
            p->tint_rgb = rgb + PL_TOFU_BASE_BLUE;
            p->spec_rgba = rgb | PL_TOFU_SPEC_MASK;
            if (player->hp < 0) {
                p->tint_rgb = PL_TOFU_BASE_BLUE;
                p->spec_rgba = PL_TOFU_SPEC_MASK;
            }
            if (((PlMainGameState *)g_game_state)->poison_flg != 0) {
                if (!(player->anim_frame & 1)) {
                    g_pl_poison_tint_level++;
                }
                if (g_pl_poison_tint_level >= PL_TOFU_POISON_TINT_CAP) {
                    g_pl_poison_tint_level = PL_TOFU_POISON_TINT_MAX;
                }
            } else if (g_pl_poison_tint_level != 0 && !(player->anim_frame & 1)) {
                g_pl_poison_tint_level--;
            }
            p->tint_rgb += g_pl_poison_tint_level << 16;
        }
        if (((PlMainGameState *)g_game_state)->poison_flg != 0) {
            if (--((PlMainGameState *)g_game_state)->poison_timer == INVALID_IDX_U8) {
                ((PlMainGameState *)g_game_state)->poison_timer = PL_POISON_TICK_FRAMES;
                if (player->hp >= 2) {
                    player->hp--;
                }
            }
        }
        F5_FPTR_GET(k_pl_main_state_table[player->routine_0], k_pl_main_state_table_PcFn)(player, player->anim_chunk_ptr, player->anim_delta_ptr);
        pl_update_head_look_target((PlLookActor *)player, PL_HEAD_LOOK_DIST, PL_HEAD_LOOK_HALF_ANG);
        ik_update_head_look_at(player, player->cdir_y);
        if ((player->wpn_id & PL_WPN_ID_MASK) == WPN_BOWGUN) {
            wpn_bowgun_update_bolts(player);
        }
        wpn_update_grenade_break_anim(player);
        wpn_update_gatling_spin(player);
        wpn_update_ejected_part(player);
    }
}

void pl_state_init_setup(PlSetupWork *player) {
    s32 shadow_w;
    s32 shadow_h;
    PlPartWork *b;
    PlPartWork *base;
    u8 id;

    player->routine_0 = RE2_ROUTINE_MOVE;
    player->neck_rot_z = 0;
    player->neck_rot_y = 0;
    player->neck_rot_x = 0;
    player->invuln_timer = 0;
    F5_PTR_SET(player->aim_target, void, player);
    F5_PTR_SET(player->look_target, void, player);
    player->anim_state = PL_ANIM_INIT_POSE;
    skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), PL_ANIM_STEP_INIT);
    shadow_w = PL_SHADOW_W_STD;
    player->head_part_idx = 8;
    player->ik_flg = 0;
    b = &F5_PTR_GET(player->parts, PlPartWork)[8];
    b->ik_min_x = PL_HEAD_IK_PITCH_LIMIT;
    b->ik_max_x = PL_HEAD_IK_PITCH_LIMIT;
    b->ik_max_y = PL_HEAD_IK_YAW_MAX;
    b->ik_angle_x = 0;
    b->ik_angle_y = 0;
    b->ik_limit_y = PL_HEAD_IK_YAW_LIMIT;
    id = player->actor_id;
    shadow_h = PL_SHADOW_H_STD;
    if (id == 1 || id == 3 || id == 5 || id == 7 || id == 9) {
        shadow_w = PL_SHADOW_W_FEMALE;
        shadow_h = PL_SHADOW_H_FEMALE;
        player->col_y_min = -PL_COL_HEIGHT_FEMALE;
        player->col_half_w = PL_COL_HALF_W_FEMALE;
        player->col_y_max = PL_COL_HEIGHT_FEMALE;
        player->col_half_d = PL_COL_HALF_W_FEMALE;
        player->col_radius_x = PL_COL_HALF_W_FEMALE;
        player->col_radius_z = PL_COL_HALF_W_FEMALE;
    }
    if (player->actor_id == PL_ACTOR_ADA) {
        player->col_y_min = -PL_COL_HEIGHT_FEMALE;
        player->col_half_w = PL_COL_HALF_W_FEMALE;
        player->col_y_max = PL_COL_HEIGHT_FEMALE;
        player->col_half_d = PL_COL_HALF_W_FEMALE;
        player->col_radius_x = PL_COL_HALF_W_FEMALE;
        player->col_radius_z = PL_COL_HALF_W_FEMALE;
        b = &F5_PTR_GET(player->parts, PlPartWork)[15];
        base = F5_PTR_GET(player->parts, PlPartWork);
        base[15].be_flg = 0;
        if (bitflag_test(&g_scenario_flags, PL_SCENARIO_FLAG_ADA_HOLST) != 0) {
            base[15].be_flg = 1;
        }
        shadow_w = PL_SHADOW_W_FEMALE;
        shadow_h = PL_SHADOW_H_FEMALE;
        F5_PTR_SET(b->parent_mat, void, base->world_mat);
        b->ofs_x = PL_ADA_HOLSTER_OFS_X;
        F5_PTR_SET(b->parent_part, void, base);
        b->ofs_y = -PL_ADA_HOLSTER_OFS_Y;
        b->ofs_z = 0;
        b->rot_x = 0;
        b->rot_y = 0;
        b->rot_z = 0;
        b->ik_angle_x = 0;
        b->ik_angle_y = 0;
    }
    if (player->actor_id == PL_ACTOR_SHERRY) {
        player->col_y_min = -PL_COL_HEIGHT_SHERRY;
        player->col_half_w = PL_COL_HALF_W_SHERRY;
        player->col_y_max = PL_COL_HEIGHT_SHERRY;
        player->col_half_d = PL_COL_HALF_W_SHERRY;
        player->col_radius_x = PL_COL_HALF_W_SHERRY;
        player->col_radius_z = PL_COL_HALF_W_SHERRY;
        b = &F5_PTR_GET(player->parts, PlPartWork)[15];
        base = F5_PTR_GET(player->parts, PlPartWork);
        base[15].be_flg = 0;
        F5_PTR_SET(b->parent_mat, void, base->world_mat);
        b->ofs_x = 8;
        F5_PTR_SET(b->parent_part, void, base);
        b->ofs_y = -PL_SHERRY_JACKET_OFS_Y;
        b->ofs_z = 0;
        b->rot_x = 0;
        b->rot_y = 0;
        b->rot_z = 0;
        b->ik_angle_x = 0;
        b->ik_angle_y = 0;
        base[15].be_flg |= PL_PART_BE_COAT_TAIL;
        if (bitflag_test(&g_common_flags, PL_COMMON_FLAG_SHERRY_COAT) != 0) {
            base[15].be_flg |= 1;
        }
        shadow_w = PL_SHADOW_W_SHERRY;
        shadow_h = PL_SHADOW_H_SHERRY;
    }
    if (player->actor_id == 1 || player->actor_id == 3 || player->actor_id == 5 || player->actor_id == 7 || player->actor_id == 9) {
        PlPartWork *base = F5_PTR_GET(player->parts, PlPartWork);
        b = &F5_PTR_GET(player->parts, PlPartWork)[15];
        base = F5_PTR_GET(player->parts, PlPartWork);
        b[0].ofs_x = -PL_HAIR_SEG0_OFS_X;
        b[0].ofs_y = -PL_HAIR_SEG0_OFS_Y;
        b[0].ofs_z = 0;
        b[0].ik_angle_x = 0;
        b[0].ik_angle_y = 0;
        b[0].rot_y = 0;
        b[0].be_flg |= PL_PART_BE_HAIR_CHAIN;
        b[1].ofs_x = -PL_HAIR_SEG1_OFS_X;
        b[1].ofs_y = -PL_HAIR_SEG1_OFS_Y;
        b[2].ofs_x = -PL_HAIR_SEG2_OFS_X;
        b[2].ofs_y = PL_HAIR_SEG2_OFS_Y;
        b[3].ofs_x = -1;
        b[3].ofs_y = PL_HAIR_SEG3_OFS_Y;
        b[1].ofs_z = 0;
        b[1].ik_angle_x = 0;
        b[1].ik_angle_y = 0;
        b[1].rot_y = 0;
        b[2].ofs_z = 0;
        b[2].ik_angle_x = 0;
        b[2].ik_angle_y = 0;
        b[2].rot_y = 0;
        b[3].ofs_z = 0;
        b[3].ik_angle_x = 0;
        b[3].ik_angle_y = 0;
        b[3].rot_y = 0;
        b[1].be_flg |= PL_PART_BE_HAIR_CHAIN;
        b[2].be_flg |= PL_PART_BE_HAIR_CHAIN;
        b[3].be_flg |= PL_PART_BE_HAIR_CHAIN;
    }
    if (!(((PlSetupGameState *)g_game_state)->room_shadow_flg & 1)) {
        shadow_alloc_slot(player->shadow_work, 0, shadow_w | (shadow_h << 16), 0, F5_PTR_GET(player->parts, PlPartWork)->world_pos);
    }
    if ((player->wpn_id & PL_WPN_ID_MASK) == WPN_BOWGUN) {
        wpn_bowgun_reset_bolts(player);
    }
}

void pl_state_normal_dispatch(PlDispatchWork *player) {
    F5_FPTR_GET(k_pl_normal_input_table[player->routine_1], k_pl_normal_input_table_PcFn)(player, ((PlDispatchGameState *)g_game_state)->key_held, ((PlDispatchGameState *)g_game_state)->key_trg);
    F5_FPTR_GET(k_pl_normal_anim_table[player->routine_1], k_pl_normal_anim_table_PcFn)(player, player->anim_chunk_ptr, player->anim_delta_ptr);
}

void pl_input_idle(PlIdleWork *player, u32 key_held, u32 key_trg) {
    s32 stick_y;

    if (((PlIdleSubWork *)player)->routine_2 == 0 || ((PlIdleSubWork *)player)->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            ((PlIdleSubWork *)player)->routine_2 = 0;
        }
    }
    { s32 sx = ((PlInputGameState *)g_game_state)->stick_x; if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
        player->routine_word = PL_RTN_TURN;
    } }
    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if ((key_held & PL_KEY_BACK) || stick_y < k_analog_stick_deadzone_neg_y) {
        player->routine_word = PL_RTN_WALK_BACK;
    }
    if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < stick_y) {
        player->routine_word = PL_RTN_WALK;
        if ((key_held & PL_KEY_RUN) || k_analog_stick_run_thresh_y < stick_y) {
            if (!(((PlInputGameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE)) {
                player->routine_word = PL_RTN_RUN;
            }
        }
    }
    if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
        if (player->col_flg & PL_COL_FLG_STAIRS) {
            sca_trigger_stairs(player, PL_COL_HALF_W_STD, F5_PTR(void, g_sca_last_hit_col_ptr));
            return;
        }
        if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
            return;
        }
        if (key_trg & PL_KEY_ACTION) {
            ((PlInputGameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
        }
    }
    if ((key_held & PL_KEY_AIM) && (player->wpn_id & PL_WPN_ID_MASK)) {
        player->routine_word = PL_RTN_AIM;
    }
}

void pl_anim_idle(PlAnimIdleWork *player) {
    u32 v;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        v = k_pl_idle_anim_ids[player->health_tier];
        player->routine_2 = 1;
        player->anim_state.w = (v << 24) + PL_ANIM_STATE_FLAGS_STD;
        player->anim_state.b.hokan_flg = 7;
        ((PlAnimIdleGameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((PlAnimIdleGameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
    case PL_ANIM_STEP_LOOP:
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), PL_ANIM_STEP_NORMAL);
        break;
    }
}

void pl_input_walk(PlWalkInputWork *player, u32 key_held, u32 key_trg) {
    PlTurnRateTable tbl = k_pl_walk_turn_rates;
    s32 joy_y;

    if (player->routine.b.r2 == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp <= PL_HP_CAUTION_MAX) {
            player->health_tier = 1;
        }
        if (((PlWalkGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp <= PL_HP_DANGER_MAX) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.b.r2 = 0;
        }
    }
    if (((PlWalkGameState *)g_game_state)->analog_mode < 2) {
        joy_y = ((PlWalkGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlWalkGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        joy_y = ((PlWalkGameState *)g_game_state)->stick_y;
        f = (f32)(xx + joy_y * joy_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        joy_y = g_analog_stick_mag;
    }
    if (!(key_held & PL_KEY_FWD) && !(k_analog_stick_deadzone_pos_y < joy_y)) {
        s32 joy_x;
        analog_cam_update_yaw();
        player->routine.word = PL_RTN_IDLE;
        joy_x = ((PlWalkGameState *)g_game_state)->stick_x;
        if ((key_held & PL_KEY_TURN_LR) || (joy_x < k_analog_stick_deadzone_neg_x) || (k_analog_stick_deadzone_pos_x < joy_x)) {
            player->routine.word = PL_RTN_TURN;
        }
        if ((key_held & PL_KEY_BACK) || (joy_y < k_analog_stick_deadzone_neg_y)) {
            player->routine.word = PL_RTN_WALK_BACK;
        }
    } else {
        if (key_held & PL_KEY_RIGHT) {
            player->cdir_y += tbl.v[player->health_tier];
        } else if (key_held & PL_KEY_LEFT) {
            player->cdir_y -= tbl.v[player->health_tier];
        } else {
            analog_pl_steer_heading(player, tbl.v[player->health_tier]);
        }
        if ((key_held & PL_KEY_RUN) || (k_analog_stick_run_thresh_y < joy_y)) {
            if (!(((PlWalkGameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE)) {
                player->routine.word = PL_RTN_RUN;
            }
        }
        if (((PlWalkGameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE) {
            player->routine.word = PL_RTN_WALK_SLOW;
        }
        if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
            if (player->col_flg & PL_COL_FLG_STAIRS) {
                sca_trigger_stairs(player, PL_COL_HALF_W_STD, F5_PTR(void, g_sca_last_hit_col_ptr));
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & PL_KEY_ACTION) {
                ((PlWalkGameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
            }
        }
        if (key_held & PL_KEY_AIM) {
            if (player->wpn_id & PL_WPN_ID_MASK) {
                player->routine.word = PL_RTN_AIM;
            }
        }
    }
}

void pl_anim_walk(PlWalkAnimWork *player) {
    SVECTOR sv;
    u32 flags;
    PlWalkPart *p;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->anim_state.w = (k_pl_walk_anim_ids[player->health_tier] << 24) + PL_ANIM_STATE_FLAGS_STD;
        player->routine_2 = 1;
        player->anim_state.b.b2 = 7;
        ((PlWalkAnimGameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((PlWalkAnimGameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
        ((PlWalkAnimGameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        actor_extract_anim_root_delta(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), PL_ANIM_STEP_NORMAL);
        flags = *F5_PTR_GET(player->anim_snd_flags, u32);
        if (flags & PL_ANIM_SND_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((flags & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
            ((PlWalkAnimGameState *)g_game_state)->hud_flg |= 2;
        }
        if (player->water_y != 0 && (player->anim_state.b.b1 & 1)) {
            p = F5_PTR_GET(player->parts, PlWalkPart);
            sv.vx = 0;
            sv.vy = PL_WATER_SPLASH_HAND_Y;
            sv.vz = 0;
            if (player->water_y < p[11].pos_y + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, p[11].world_mat, &sv);
            }
            p = F5_PTR_GET(player->parts, PlWalkPart);
            if (player->water_y < p[14].pos_y + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, p[14].world_mat, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_run(PlRunInputWork *player, u32 key_held, u32 key_trg) {
    u8 sp[3] = { PL_RUN_TURN_RATE_FINE, PL_RUN_TURN_RATE_CAUTION, PL_RUN_TURN_RATE_DANGER };
    s32 mag;

    if (player->routine.b.r2 == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.b.r2 = 0;
        }
    }

    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        mag = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        f32 sq;
        mag = ((PlInputGameState *)g_game_state)->stick_y;
        sq = (f32)(x * x + mag * mag);
        g_analog_stick_mag = (s32)(sq * fmath_rsqrtf(sq));
        mag = g_analog_stick_mag;
    }

    if ((!(key_held & PL_KEY_RUN) && !(k_analog_stick_run_thresh_y < mag)) || (!(key_held & PL_KEY_FWD) && k_analog_stick_deadzone_pos_y >= mag)) {
        s32 sx;
        analog_cam_update_yaw();
        player->routine.word = PL_RTN_IDLE;
        sx = ((PlInputGameState *)g_game_state)->stick_x;
        if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
            player->routine.word = PL_RTN_TURN;
        }
        if ((key_held & PL_KEY_BACK) || mag < k_analog_stick_deadzone_neg_y) {
            player->routine.word = PL_RTN_WALK_BACK;
        }
        if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < mag) {
            player->routine.word = PL_RTN_WALK;
        }
    } else if (((PlInputGameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE) {
        player->routine.word = PL_RTN_WALK_SLOW;
    } else {
        if (player->move_spd >= PL_RUN_TURN_MIN_SPD) {
            if (key_held & PL_KEY_RIGHT) {
                player->cdir_y += sp[player->health_tier];
            } else if (key_held & PL_KEY_LEFT) {
                player->cdir_y -= sp[player->health_tier];
            } else {
                analog_pl_steer_heading(player, sp[player->health_tier]);
            }
        }
        if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
            if (player->col_flg & PL_COL_FLG_STAIRS) {
                sca_trigger_stairs(player, PL_COL_HALF_W_STD, F5_PTR(void, g_sca_last_hit_col_ptr));
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & PL_KEY_ACTION) {
                ((PlInputGameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
            }
        }
        if ((key_held & PL_KEY_AIM) && (player->wpn_id & PL_WPN_ID_MASK)) {
            player->routine.word = PL_RTN_AIM;
        }
    }
}

void pl_anim_run(PlRunAnimWork *player) {
    SVECTOR sv;
    u32 tmp;
    PlRunParts *sub2;

    switch (player->routine_2) {
        case PL_ANIM_STEP_ENTER:
            {
                u8 b = k_pl_run_anim_ids[player->health_tier];
                player->routine_2 = 1;
                player->anim_state.w = (b << 24) + PL_ANIM_STATE_FLAGS_STD;
            }
            player->anim_state.b.hokan_flg = 7;
            ((PlRunAnimGameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
            ((PlRunAnimGameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
            ((PlRunAnimGameState *)g_game_state)->hud_flg |= 4;
        case PL_ANIM_STEP_LOOP:
            actor_extract_anim_root_delta(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), 0);
            skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_a), F5_PTR(void, player->wpn_anim_b), PL_ANIM_STEP_NORMAL);
            tmp = *F5_PTR_GET(player->anim_snd_flags, u32);
            if (tmp & PL_ANIM_SND_FOOTSTEP_BIT) {
                sndmgr_play_footstep_sfx(1, (((tmp & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
                ((PlRunAnimGameState *)g_game_state)->hud_flg |= 4;
            }
            if (player->water_y != 0 && (player->anim_state.b.anim_frame & 1)) {
                PlRunParts *sub = F5_PTR_GET(player->parts, PlRunParts);
                sv.vx = 0;
                sv.vy = PL_WATER_SPLASH_HAND_Y;
                sv.vz = 0;
                if (player->water_y < sub->rhand_pos_y + PL_WATER_SPLASH_HAND_Y) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, sub->rhand_world, &sv);
                }
                sub = F5_PTR_GET(player->parts, PlRunParts);
                if (player->water_y < sub->lhand_pos_y + PL_WATER_SPLASH_HAND_Y) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, sub->lhand_world, &sv);
                }
            }
            if (player->actor_id == PL_ACTOR_TOFU && (player->anim_state.b.anim_frame & 7) == 7) {
                s32 ang;
                sub2 = F5_PTR_GET(player->parts, PlRunParts);
                sv.vx = PL_TOFU_CRUMB_XY_BIAS - actor_rand_u8() * 2;
                sv.vy = -PL_TOFU_CRUMB_Y_BIAS - actor_rand_u8() * 2;
                sv.vz = PL_TOFU_CRUMB_XY_BIAS - actor_rand_u8() * 2;
                ang = actor_rand_u8() * 2 - PL_TOFU_CRUMB_ANG_BIAS;
                esp_spawn_basic(PL_ESP_TOFU_CRUMB, (s16)(player->cdir_y - ang), sub2->world_mat, &sv);
                {
                    u32 p0 = F5_PTR_ADDR(player);
                    if ((p0 << 1) & 1U) {
                        sub2 = (PlRunParts *)((u8 *)sub2 + p0);
                        player->move_spd = (s16)F5_PTR_ADDR(sub2);
                    }
                }
            }
            break;
    }

    if (player->health_tier < 2) {
        player->move_spd -= PL_RUN_SPD_DAMP;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_walk_back(PlWalkBackInputWork *player, u32 key_held, u32 key_trg) {
    PlBackTurnRateTable tbl;
    s32 stick_y;

    tbl = k_pl_walk_back_turn_rates;
    if (((PlWalkBackSubWork *)player)->routine_2 == 0 || ((PlWalkBackSubWork *)player)->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            ((PlWalkBackSubWork *)player)->routine_2 = 0;
        }
    }
    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if (!(key_held & PL_KEY_BACK) && !(stick_y < k_analog_stick_deadzone_neg_y)) {
        analog_cam_update_yaw();
        player->routine_word = PL_RTN_IDLE;
        {
            s32 sx = ((PlInputGameState *)g_game_state)->stick_x;
            if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
                player->routine_word = PL_RTN_TURN;
            }
        }
        if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < stick_y) {
            player->routine_word = PL_RTN_WALK;
        }
    } else {
        if (key_held & PL_KEY_RIGHT) {
            player->cdir_y += tbl.a[player->health_tier];
        } else if (key_held & PL_KEY_LEFT) {
            player->cdir_y -= tbl.a[player->health_tier];
        } else {
            analog_pl_steer_heading(player, tbl.a[player->health_tier]);
        }
        if (key_trg & PL_KEY_ACTION) {
            ((PlInputGameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
        }
        if ((key_held & PL_KEY_AIM) && (player->wpn_id & PL_WPN_ID_MASK)) {
            player->routine_word = PL_RTN_AIM;
        }
    }
}

void pl_anim_walk_back(PlWalkBackAnimWork *player, s32 anim_chunk, s32 anim_delta) {
    u8 s0;
    s32 v1;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->u1E8.word = (k_pl_walk_back_anim_ids[player->health_tier] << 24) + PL_ANIM_STATE_FLAGS_STD;
        player->routine_2 = 1;
        ((PlWalkBackGameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((PlWalkBackGameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
        player->enemy_near_flg = 0;
        player->scan_cooldown = 0;
        ((PlWalkBackGameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        if (player->scan_cooldown == 0) {
            if (player->health_tier == 0) {
                if (pl_find_nearest_enemy_in_cone((PlConeActor *)player, PL_BACK_SCAN_DIST, PL_BACK_SCAN_HALF_ANG) != 0) {
                    if (player->enemy_near_flg == 0) {
                        s0 = player->u1E8.b.anim_frame;
                        player->u1E8.b.anim_id = 1;
                        player->enemy_near_flg = 1;
                        player->u1E8.b.hokan_flg = 7;
                        player->u1E8.b.anim_frame = 0;
                        actor_extract_anim_root_delta(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
                        player->u1E8.b.anim_frame = s0;
                        actor_extract_anim_root_delta(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
                    }
                } else if (player->enemy_near_flg != 0) {
                    player->u1E8.b.anim_id = 0;
                    player->enemy_near_flg = 0;
                    player->u1E8.b.anim_frame /= 7;
                    s0 = player->u1E8.b.anim_frame * 7;
                    player->u1E8.b.hokan_flg = 7;
                    player->u1E8.b.anim_frame = 0;
                    actor_extract_anim_root_delta(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
                    player->u1E8.b.anim_frame = s0;
                    actor_extract_anim_root_delta(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
                }
                player->scan_cooldown = PL_BACK_SCAN_COOLDOWN;
            }
        }
        player->scan_cooldown--;
        actor_extract_anim_root_delta(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), PL_ANIM_STEP_NORMAL);
        v1 = *F5_PTR_GET(player->anim_snd_flags, s32);
        if (v1 & PL_ANIM_SND_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((u32)(v1 & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
            ((PlWalkBackGameState *)g_game_state)->hud_flg |= 2;
        }
        if ((player->water_y != 0) && (player->u1E8.b.anim_frame & 1)) {
            PlVec3s sv;
            PlWalkBackParts *p;
            p = F5_PTR_GET(player->parts, PlWalkBackParts);
            sv.x = 0;
            sv.y = PL_WATER_SPLASH_HAND_Y;
            sv.z = 0;
            if (player->water_y < p->rhand_pos_y + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, p->rhand_world, &sv);
            }
            p = F5_PTR_GET(player->parts, PlWalkBackParts);
            if (player->water_y < p->lhand_pos_y + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->cdir_y, p->lhand_world, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

s32 pl_find_nearest_enemy_in_cone(PlConeActor *player, u32 max_dist, s16 half_angle) {
    PlConeActor *best = NULL;

    if (((PlConeGameState *)g_game_state)->enemy_count != 0) {
        u32 min_dist = max_dist;
        PlConeActorPtrCell *pp = g_enemy_ptr_list;
        do {
            PlConeActor *ent = F5_PTR_GET(*pp, PlConeActor);
            if ((ent->be_flg & 1) && !(ent->wpn_id & PL_ENEMY_UNTARGETABLE_MASK)) {
                s32 dx = player->x - ent->x;
                s32 dz = player->z - ent->z;
                u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
                s32 ok = 0;
                if (ent->hp >= 0) {
                    if (sca_raycast_los(F5_PTR_GET(player->parts, PlConePart)[player->head_part_idx].world_pos, F5_PTR_GET(ent->parts, PlConePart)[ent->head_part_idx].world_pos, PL_LOS_SCA_MASK, 1) == 0 &&
                        actor_calc_turn_step_xz(player, ent->x, ent->z, half_angle) == 0) {
                        ok = (actor_same_facing_hemi(player, ent) == 0);
                    }
                }
                if (ok != 0 && dist < min_dist) {
                    min_dist = dist;
                    best = ent;
                }
            }
            pp++;
            if (((u32)F5_PTR_ADDR(pp) << 1) & 1U) { F5_PTR_SET(*pp, PlConeActor, ent); }
        } while (pp != F5_PTR_GET(((PlConeGameState *)g_game_state)->end, PlConeActorPtrCell));
        if (best != NULL) {
            goto L_found;
        }
    }
    F5_PTR_SET(player->aim_target, void, player);
    return 0;
L_found:
    F5_PTR_SET(player->aim_target, void, best);
    return 1;
}

void pl_update_head_look_target(PlLookActor *player, u32 max_dist, s16 half_angle) {
    PlLookGameState *g = (PlLookGameState *)g_game_state;
    PlLookActor *best1 = NULL;
    u32 best2_dist = S32_MAX_VAL;
    PlLookActor *best2 = NULL;
    PlLookActorPtrCell *ep;
    u32 best1_dist;

    if (player->ik_flg & 1) {
        return;
    }
    if (--g_pl_head_look_timer != INVALID_IDX_U8) {
        return;
    }
    g_pl_head_look_timer = PL_HEAD_LOOK_PERIOD;
    if (g->enemy_count == 0 && !(g->status_flg & PL_STATUS_NPC_PRESENT)) {
        F5_PTR_SET(player->look_target, void, player);
        return;
    }
    best1_dist = max_dist;
    ep = g_npc_enemy_ptr_list;
    do {
        PlLookActor *e = F5_PTR_GET(*ep, PlLookActor);
        if (!(e->be_flg & 1)) {
            ep++;
            continue;
        }
        if (!(e->wpn_id & PL_LOOK_IGNORE_MASK)) {
            s32 ok = 0;
            u32 d = e->dist_to_pl;
            if (sca_raycast_los(F5_PTR_GET(player->parts, PlLookPart)[player->head_part_idx].world_pos, F5_PTR_GET(e->parts, PlLookPart)[e->head_part_idx].world_pos, PL_LOS_SCA_MASK, 1) == 0) {
                ok = (actor_calc_turn_step_xz(player, e->x, e->z, half_angle) == 0);
            }
            if (ok != 0) {
                if (!(e->wpn_id & PL_LOOK_LOW_PRIO_BIT)) {
                    if (d < best1_dist) {
                        best1_dist = d;
                        best1 = e;
                    }
                } else {
                    if (d < best2_dist) {
                        best2_dist = d;
                        best2 = e;
                    }
                }
            }
        }
        ep++;
    } while (ep != F5_PTR_GET(g->enemy_list_end, PlLookActorPtrCell));

    if (best1 != NULL) {
        F5_PTR_SET(player->look_target, void, best1);
        return;
    }
    if (best2 != NULL) {
        F5_PTR_SET(player->look_target, void, best2);
        return;
    }
    F5_PTR_SET(player->look_target, void, player);
}
