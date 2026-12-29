/* enemies/em_g_adult.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Packed G-Adult routine and player reaction state words */
#define G_ADULT_RTN_SWIPE               0x01030000
#define G_ADULT_RTN_STEP_END            0x01050000
#define G_ADULT_RTN_SPIT                0x01060000
#define G_ADULT_RTN_BACKSTEP            0x01090000
#define G_ADULT_PL_RTN_GRAB             0x05000000

/* Packed animation command words, blend flags, and step speeds */
#define G_ADULT_ANIM_ID_SHIFT           24
#define G_ADULT_ANIM_BLEND_48           0x30
#define G_ADULT_ANIM_BLEND_63           0x3F
#define G_ADULT_ANIM_FLAGS_BLEND_3      0x0300
#define G_ADULT_ANIM_FLAGS_SMOOTH_63    0x3F00
#define G_ADULT_ANIM_IDLE               0x01000000
#define G_ADULT_ANIM_WALK               0x01003F00
#define G_ADULT_ANIM_SEVER_RECOIL       0x02001F00
#define G_ADULT_ANIM_STEP_START         0x02003F00
#define G_ADULT_ANIM_SEVER_RECOVER      0x03001F00
#define G_ADULT_ANIM_STEP_END           0x03003F00
#define G_ADULT_ANIM_SWIPE              0x04003F00
#define G_ADULT_ANIM_SPIT               0x05003F00
#define G_ADULT_ANIM_FLINCH             0x06000700
#define G_ADULT_ANIM_DIE_FALL           0x07003F00
#define G_ADULT_ANIM_TURN_AROUND        0x08001F00
#define G_ADULT_ANIM_SEVER_THRASH       0x09001F00
#define G_ADULT_ANIM_ROAR               0x0A003F00
#define G_ADULT_ANIM_SEVER_REGROW       0x0B001F00
#define G_ADULT_ANIM_EMERGE_COCOON      0x0C000000
#define G_ADULT_ANIM_EMERGE_WAIT        0x0C000700
#define G_ADULT_ANIM_EMERGE_BURST       0x0D003F00
#define G_ADULT_ANIM_DIE_MELT_A         0x0E003F00
#define G_ADULT_ANIM_DIE_MELT_B         0x0F003F00
#define G_ADULT_ANIM_DIE_MELT_C         0x10003F00
#define G_ADULT_PL_ANIM_SLAM_FLY        0x01060300
#define G_ADULT_PL_ANIM_SLAM_LAND       0x02000300
#define G_ADULT_SKEL_STEP_SLOW          0x0040
#define G_ADULT_SKEL_STEP_MED           0x0080
#define G_ADULT_SKEL_STEP_INIT          0x0100
#define G_ADULT_SKEL_STEP_FAST          0x0200
#define G_ADULT_SKEL_STEP_PL_ONCE       0x0400
#define G_ADULT_SKEL_STEP_REV_SLOW      0x10040
#define G_ADULT_SKEL_STEP_REV_INIT      0x10100

/* Actor, AI, status, and body-part flags */
#define G_ADULT_EVENT_PAUSE_FLAG        0x20000000
#define G_ADULT_ANIM_EVT_EYE_LOOK       0x08000000
#define G_ADULT_SYS_FLAG_EASY           0x20
#define G_ADULT_PL_STATUS_HIT_LOCK      0x40
#define G_ADULT_FLAG_BOSS_ACTIVE        0x400000
#define G_ADULT_FLAG_COL_LAYERS         0x0C000000
#define G_ADULT_COL_FLAG_CLEAR_LOCK     0xFD
#define G_ADULT_STATUS_MODE_MASK        0x0FFF
#define G_ADULT_STATUS_EMERGING         0x4000
#define G_ADULT_STATUS_EMERGING_CLEAR   0xBFFF
#define G_ADULT_AI_EMERGE_LEG_Y_DONE    0x0010
#define G_ADULT_AI_EMERGE_LEG_XZ_DONE   0x0020
#define G_ADULT_AI_EMERGE_TAIL_Y_DONE   0x0040
#define G_ADULT_AI_EMERGE_TAIL_XZ_DONE  0x0080
#define G_ADULT_AI_FLAG_PULSE           0x0100
#define G_ADULT_AI_FLAG_PULSE_CLEAR     0xFEFF
#define G_ADULT_AI_FLAG_MORPH_DONE_PULSE 0x0108
#define G_ADULT_AI_FLAG_ARM_SEVERED     0x0200
#define G_ADULT_AI_FLAG_ARM_SEVERED_CLR 0xFDFF
#define G_ADULT_AI_FLAG_SPAWN_FREED     0x0400
#define G_ADULT_AI_FLAG_FLINCHING       0x1000
#define G_ADULT_AI_FLAG_FLINCHING_CLEAR 0xEFFF
#define G_ADULT_AI_FLAG_TURNING         0x2000
#define G_ADULT_AI_FLAG_TURNING_CLEAR   0xDFFF
#define G_ADULT_AI_FLAG_NO_HEAD_IK      0x4000
#define G_ADULT_AI_CLEAR_SEVER_TRIG     0xFFFE
#define G_ADULT_FLINCH_SEVER_BITS       0x52
#define G_ADULT_FLINCH_ARMOR_BITS       0x82
#define G_ADULT_PART_FLAG_DETACH        0x0040
#define G_ADULT_PART_FLAG_HIDDEN_LIMB   0x0200
#define G_ADULT_PART_FLAG_SCALE_ROOT    0x0400
#define G_ADULT_PART_FLAG_SCALE_CHILD   0x0800
#define G_ADULT_PART_FLAG_SCALE_CHAIN   0x0C00
#define G_ADULT_PART_FLAG_MELT_SCALE    0x2000
#define G_ADULT_PART_FLAG_NO_DRAW       0x4000

/* Tint colors, shadow RGBA masks, SFX, and ESP particle IDs */
#define G_ADULT_TINT_REGROW_GREEN       0x508050
#define G_ADULT_TINT_EMERGE_GREEN       0x608060
#define G_ADULT_TINT_NEUTRAL            0x808080
#define G_ADULT_TINT_RB_STEP_1          0x010001
#define G_ADULT_TINT_RB_STEP_8          0x080008
#define G_ADULT_TINT_RB_DEC_1           0xFFFEFFFF
#define G_ADULT_TINT_GREEN_STEP         0x0100
#define G_ADULT_TINT_GREEN_INIT_DEC     0x2000
#define G_ADULT_TINT_GREEN_MASK         0xFF00
#define G_ADULT_MELT_TINT_B_MIN         0x40
#define G_ADULT_MELT_TINT_G_MIN         0x6000
#define G_ADULT_RGBA_RED_STEP           0x010000
#define G_ADULT_RGBA_RED_MIN            0x100000
#define G_ADULT_RGBA_RED_MASK           0xFF0000
#define G_ADULT_RGBA_GA_STEP            0x01000100
#define G_ADULT_SHADOW_SIZE_PACK        0x05140514
#define G_ADULT_SFX_MELT                12
#define G_ADULT_SFX3D_PL_HIT_A          0x04000001
#define G_ADULT_SFX3D_PL_HIT_B          0x04010001
#define G_ADULT_ESP_MELT_BUBBLE         0x0448
#define G_ADULT_ESP_SWIPE_BASE          0x0818
#define G_ADULT_ESP_SLIME_DRIP          0x0830
#define G_ADULT_ESP_SLIME_SMALL         0x0C18
#define G_ADULT_ESP_SIZE_1000           0x1000
#define G_ADULT_SPRAY_SCALE_BASE        0x1080
#define G_ADULT_ESP_SIZE_13E8           0x13E8
#define G_ADULT_ESP_BLOOD_HIT           0x17D0
#define G_ADULT_ESP_SPARK_MID           0x1BB8
#define G_ADULT_ESP_SIZE_1FA0           0x1FA0
#define G_ADULT_ESP_SIZE_2770           0x2770
#define G_ADULT_ESP_SIZE_3328           0x3328
#define G_ADULT_ESP_SIZE_3E58           0x3E58
#define G_ADULT_ESP_BANK_1              0x10000
#define G_ADULT_ESP_BANK_8              0x80000
#define G_ADULT_ESP_SLIME_MED           0x81000
#define G_ADULT_ESP_BANK_9              0x90000
#define G_ADULT_ESP_STUMP_BLOOD         0x91000
#define G_ADULT_ESP_SEVER_BURST         0x91F40
#define G_ADULT_ESP_SPRAY_SPLASH        0x000A1000
#define G_ADULT_ESP_BANK_10             0x100000
#define G_ADULT_ESP_BLOOD_EXTRA_A       0x1017D0
#define G_ADULT_ESP_BANK_11             0x110000
#define G_ADULT_ESP_SPIT_ACID           0x00151000
#define G_ADULT_ESP_ACID_BANK           0x040F0000
#define G_ADULT_ESP_FIRE_BANK           0x05040000
#define G_ADULT_ESP_SPARK_BANK          0x06000000
#define G_ADULT_ESP_BLOOD_EXTRA_B       0x1F0817D0

/* Combat stats, distances, geometry, scales, angles, and timers */
#define G_ADULT_ENEMY_ID_BASE           0x10
#define G_ADULT_ALT_EXEC_TBL_OFS        0x58
#define G_ADULT_PART_COUNT              23
#define G_ADULT_HP_NORMAL               600
#define G_ADULT_HP_EASY                 450
#define G_ADULT_ANIM_RATE_INIT          (-0x7E)
#define G_ADULT_EYE_SPRING_VEL          0x20
#define G_ADULT_EYE_SPRING_LIM_X        0x032C
#define G_ADULT_EYE_SPRING_LIM_Y        0x0138
#define G_ADULT_COL_HALF_H              1500
#define G_ADULT_COL_RAD_BODY            1300
#define G_ADULT_COL_RAD_LIMB            800
#define G_ADULT_BG_COL_MASK             0x0400
#define G_ADULT_FLOOR_HEIGHT_NEG        (-1800)
#define G_ADULT_SCALE_3_4               0x0C00
#define G_ADULT_SCALE_FULL_OVER         0x1001
#define G_ADULT_INIT_ATTACK_CD          10
#define G_ADULT_IDLE_TIMER_BASE         120
#define G_ADULT_IDLE_TURN_CONE          0x0320
#define G_ADULT_SWIPE_CONE              0x0338
#define G_ADULT_WALK_BACK_CONE          0x04C8
#define G_ADULT_BACKSTEP_BACK_CONE      1524
#define G_ADULT_TURN_AROUND_DIST_U      6000U
#define G_ADULT_TURN_AROUND_TICKS_U     61U
#define G_ADULT_BACKSTEP_TURN_DIST      5000
#define G_ADULT_BACKSTEP_TURN_TICKS     91
#define G_ADULT_SPIT_PROBE_DIST         2000
#define G_ADULT_SPIT_PROBE_RAD          400
#define G_ADULT_SWIPE_DIST              3500
#define G_ADULT_SWIPE_DIST_U            3500U
#define G_ADULT_BACKSTEP_DIST_U         2000U
#define G_ADULT_BACKSTEP_SWIPE_TIME     30
#define G_ADULT_BACKSTEP_TIME_BASE      130
#define G_ADULT_WALK_VEL_FAST           16
#define G_ADULT_WALK_VEL_MIN            11
#define G_ADULT_WALK_OUTSIDE_BOOST      50
#define G_ADULT_TURN_AROUND_SPEED       0x20
#define G_ADULT_SWIPE_CD_SHORT          15
#define G_ADULT_SWIPE_CD_LONG           30
#define G_ADULT_SWIPE_END_TURN          16
#define G_ADULT_SWIPE_CANCEL_WIN_U      24U
#define G_ADULT_SWIPE_CANCEL_DIST_U     4501U
#define G_ADULT_SWIPE_HIT_START_FRAME   54
#define G_ADULT_SWIPE_HIT_SPAN_U        22U
#define G_ADULT_SWIPE_TRACK_TURN        0x20
#define G_ADULT_SWIPE_HAND_RAD          800
#define G_ADULT_SWIPE_ELBOW_RAD         1000
#define G_ADULT_DMG_SWIPE               30
#define G_ADULT_RUMBLE_SWIPE_DUR        10
#define G_ADULT_RUMBLE_SWIPE_PWR        200
#define G_ADULT_ESP_SWIPE_SCALE_STEP    200
#define G_ADULT_SPIT_DURATION           120
#define G_ADULT_SPIT_SECOND_TICK        100
#define G_ADULT_SPIT_THIRD_TICK         90
#define G_ADULT_SPIT_DRIP_START         60
#define G_ADULT_SPIT_YAW_OFS_B          0x0880
#define G_ADULT_SPIT_YAW_OFS_C          0x0480
#define G_ADULT_SPIT_CD_BASE            300
#define G_ADULT_POST_SPIT_SWIPE_DIST_U  4000U
#define G_ADULT_EMERGE_BURST_SPAN_U     13U
#define G_ADULT_EMERGE_FX_X_BASE        0x03F4
#define G_ADULT_EMERGE_FX_Z_BASE        0x0200
#define G_ADULT_EMERGE_LARM_START       61
#define G_ADULT_EMERGE_RARM_START       101
#define G_ADULT_EMERGE_TORSO_START      161
#define G_ADULT_EMERGE_LEG_TINT_START   201
#define G_ADULT_EMERGE_HEAD_START       231
#define G_ADULT_GROW_STEP_10            10
#define G_ADULT_GROW_STEP_20            20
#define G_ADULT_GROW_JITTER_70          70
#define G_ADULT_GROW_JITTER_80          80
#define G_ADULT_GROW_JITTER_100         100
#define G_ADULT_FX_Y_OFS_200            200
#define G_ADULT_ESP_RAND_YAW_STEP       16
#define G_ADULT_SPARK_HIGH_Y_OFS        0xFC98
#define G_ADULT_SPRAY_STEP_DIST         200
#define G_ADULT_SPRAY_SCALE_DECAY       160
#define G_ADULT_HIT_FX_RAD_BODY         800
#define G_ADULT_HIT_FX_RAD_HEAD         500
#define G_ADULT_ARM_HIT_YAW_OFS         0x023E
#define G_ADULT_ARM_HIT_CONE            0x01C2
#define G_ADULT_FLAME_GUARD_CD          45
#define G_ADULT_SEVER_RUMBLE_FRAME      35
#define G_ADULT_RUMBLE_SEVER_PWR        150
#define G_ADULT_SEVER_THRASH_TIME       180
#define G_ADULT_THRASH_ROT_HALF         0x20
#define G_ADULT_THRASH_POS_HALF         0x10
#define G_ADULT_ARM_GIB_INIT_VEL_Y      100
#define G_ADULT_ARM_GIB_BLEED_FRAMES    90
#define G_ADULT_ARM_GIB_GRAVITY         30
#define G_ADULT_ARM_MELT_XZ_STEP        20
#define G_ADULT_ARM_MELT_Y_STEP         40
#define G_ADULT_ARM_REGROW_TINT_FRAME   61
#define G_ADULT_ARM_REGROW_STEP         0x00F0
#define G_ADULT_ARM_REGROW_PULSE        0x0078
#define G_ADULT_DIE_THUD_FRAME          49
#define G_ADULT_DIE_SEVERED_START_FRAME 50
#define G_ADULT_MELT_COL_MIN_U          301U
#define G_ADULT_DIE_MELT_B_TICK         60
#define G_ADULT_DIE_MELT_C_TICK         120
#define G_ADULT_MELT_SCALE_MIN          21
#define G_ADULT_MELT_WEIGHT_STEP        10
#define G_ADULT_MELT_PULSE_BASE         12
#define G_ADULT_CORPSE_PULSE_TIME       500
#define G_ADULT_CORPSE_PULSE_DELAY_BASE 16
#define G_ADULT_PL_SLAM_VEL_INIT        800
#define G_ADULT_PL_SLAM_DECEL_FAST      150
#define G_ADULT_PL_SLAM_VEL_MIN         300
#define G_ADULT_PL_SLAM_DECEL_SLOW      20
#define G_ADULT_EYE_LOOK_Y_MOD          14
#define G_ADULT_EYE_UV_Y_MAX            15
#define G_ADULT_EYE_UV_Y_SPAN           30
#define G_ADULT_EYE_UV_Y_SPAN_U         30U
#define G_ADULT_EYE_UV_DEAD_Y           10
#define G_ADULT_EMERGE_EYE_LOOK_BIT     16
#define G_ADULT_EMERGE_SLIME_PHASE_END  15
#define G_ADULT_FX_JITTER_HALF          64
#define G_ADULT_SPRAY_MAX_STEPS         13

/* Local curve & UV table initializers (copied onto stack to match original codegen) */
#define G_ADULT_EMERGE_PULSE_CURVE_INIT { \
    5, 14, 26, 37, 44, 48, 50, 48, \
    45, 40, 33, 26, 19, 14, 7, 0, \
    -5, -10, -15, -19, -23, -26, -28, -30, \
    -29, -27, -23, -19, -16, -11, -6, -1 \
}
#define G_ADULT_MELT_PULSE_CURVE_INIT   { 31, 40, 22, -20, -30, 10, 22, 0 }
#define G_ADULT_EYE_UV_PAD_TBL_A_INIT   { 16, 12, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60, 63, -110, -109, -102, -98 }
#define G_ADULT_EYE_UV_PAD_TBL_B_INIT   { 12, 1, 9, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 }

typedef void (*GAdultPlayerHookFn)(void *);

typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(u8)) enemy_list_end;
    u8 pad18290[0x17D0];
    s32 event_flg;
} GAdultUpdateGameState;
typedef struct {
    u8 pad0[8];
    u8 part_mat[0x44];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 rot_x_bytes[2];
    s16 rot_y;
    u8 pad5C[0xC4];
    F5_PTR_CELL(u8) morph_weights;
    u8 pad124[0x54];
} GAdultEyePart;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        s32 arena_cursor;
        u8 pad288[0x298 - 0x288];
        F5_FPTR_CELL(GAdultPlayerHookFn) saved_state[0x40];
        F5_FPTR_CELL(GAdultPlayerHookFn) em_main_tbl[0x40];
        u8 pad498[0x19A3C - 0x18498];
        u32 sys_flags;
    } s18000;
} GAdultInitGameState;
typedef struct {
    u32 be_flg;
    u8 pad04[0x5C];
    s32 tint_color;
    u8 pad64[0x120 - 0x64];
    F5_PTR_CELL(u8) morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[6];
    s16 stain_a0;
    s16 stain_a1;
    s16 stain_a2;
    s16 stain_a3;
    s16 stain_a4;
    s16 stain_a5;
    u8 pad13C[0x178 - 0x13C];
} GAdultInitPart;
typedef struct {
    u8 pad[0x19AA8];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
} GAdultIdleGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u32 be_flg;
    s32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    SVECTOR rot;
    u8 pad6A[0x1F4];
    s16 ground_y;
    u8 pad260[0x2C];
    u32 target_dist;
    u8 pad290[0x24];
    u16 boss_flags;
    u16 attack_timer;
    u8 spit_cooldown;
    u8 swipe_cooldown;
} GAdultMoveActor;
typedef struct {
    u8 pad0[0x19A76];
    u8 enemy_count;
    u8 pad19A77[0x31];
    s32 pl_pos_x;
    s32 pad19AAC;
    s32 pl_pos_z;
    u8 pad19AB4[0x23B];
    u8 pl_invuln_timer;
} GAdultMoveGameState;
typedef struct {
    u8 pad[0x18290];
    s32 room_work_ptr;
} GAdultWalkGameState;
typedef struct {
    u8 pad00[4];
    s32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} GAdultPlayerWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 pl_routine_1;
        u8 pad1A86[0x22];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        s32 pl_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
        u8 pad1AB4[0x32];
        s16 pl_cdir_y;
        u8 pad1AE8[0x1BC];
        s32 pl_grapple_data_a;
        s32 pl_grapple_data_b;
        u8 pad1CAC[0x24];
        F5_PTR_CELL(void) pl_target;
        u8 pad1CD4[0x1B];
        u8 pl_invuln_timer;
    } s18000;
} GAdultSwipeGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GAdultSpitVec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mat[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} GAdultSpitPart;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x20];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 cdir_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 ai_timer;
    s16 aux_counter;
    u8 pad1F8[0x2C];
    s32 grapple_data_a;
    s32 grapple_data_b;
    u8 pad22C[8];
    F5_PTR_CELL(GAdultSpitPart) parts;
    u8 pad238[0x24];
    u8 ik_flg;
    u8 pad25D[0x2F];
    u32 target_dist;
    u8 pad290[0x28];
    s8 spit_cooldown;
    s8 swipe_cooldown;
    u8 pad2BA[2];
    s8 flinch_accum;
    u8 pad2BD[1];
    s8 damage_stage;
} GAdultSwipeActor;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 routine_2;
            u8 routine_3;
        } b;
    } st;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x142];
    s16 type_flags;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[0x8];
    s16 ai_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(GAdultSpitPart) parts;
    u8 pad238[0x24];
    u8 ik_flg;
    u8 pad25D[0x2F];
    u32 target_dist;
    u8 pad290[0x24];
    u16 boss_flags;
    u8 pad2B6[0x4];
    u16 arm_flags;
    s8 flinch_accum;
    u8 pad2BD;
    s8 damage_stage;
} GAdultSpitActor;
typedef struct {
    u8 pad0[0x19A76];
    u8 enemy_count;
    u8 pad1[0x19CEF - 0x19A77];
    u8 pl_invuln_timer;
    u8 pad2[0x19D44 - 0x19CF0];
    F5_PTR_CELL(u32) actor_ptrs_3;
} GAdultSpitGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GAdultAcidVec;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad8[0x1EC];
    s16 ai_timer;
    u8 pad1F6[0x96];
    u32 target_dist;
    u8 pad290[0x26];
    u16 attack_timer;
    u8 pad2B8[1];
    u8 swipe_cooldown;
} GAdultChaseActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 pl_pos_x;
    u8 pad19AAC[4];
    s32 pl_pos_z;
    u8 pad19AB4[0x23B];
    u8 pl_invuln_timer;
} GAdultChaseGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 pl_pos_x;
    s32 pad2;
    s32 pl_pos_z;
} GAdultTurnGameState;
typedef struct {
    s16 x, y, z;
} GAdultVec3s;
typedef struct {
    u8 pad0[0x66];
    s16 cdir_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(GAdultSpitPart) parts;
} GAdultEmbryoActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GAdultDeathVec;
typedef struct {
    s32 m[8];
} GAdultDeathMatrix;
typedef struct {
    u8 pad00[0x50];
    s32 world_y;
} GAdultDeathPart;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x200];
    F5_PTR_CELL(GAdultDeathPart) parts;
    u8 pad238[0x87];
    u8 acid_timer;
    s8 death_phase;
    s16 death_timer;
} GAdultDeathActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 pl_pos_x;
    s32 pad1;
    s32 pl_pos_z;
} GAdultDeathGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} GAdultDmgVec;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        s32 pl_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
    } s18000;
} GAdultDmgGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x22];
    s16 pos_x_lo;
    s32 pos_y;
    u8 pad30[2];
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 cdir_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts;
    u8 pad238[0x36];
    u8 hit_part_idx;
    u8 pad26F[0x29];
    s32 saved_state;
    u8 pad29C[0x1E];
    u16 arm_flags;
    s8 flinch_accum;
    u8 pad2BD[1];
    s8 damage_stage;
    u8 acid_timer;
    u8 pad2C0[4];
    u8 guard_count;
} GAdultDmgActor;
typedef struct {
    u8 b0;
    u8 b1;
} DmgEntry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GAdultFlinchVec;
typedef struct {
    s16 vx, vy, vz, pad;
} GAdultArmVec;
typedef struct {
    u32 be_flg;
    u32 part_id;
    u8 pad08[0x16];
    s16 ofs_x_lo;
    u8 pad20[2];
    s16 ofs_y_lo;
    u8 pad24[2];
    s16 ofs_z_lo;
    u8 pad28[0x10];
    MATRIX world_mat;
    u8 pad58[8];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } tint_color;
    u8 pad64[0xAD];
    s8 gib_state;
    s8 gib_bounce_cnt;
    u8 pad113[9];
    s16 gib_vel_y;
    s16 gib_timer;
    u8 pad120[4];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[6];
    u8 stain_a0;
    u8 pad131[0x47];
} GAdultArmPart;
typedef struct {
    u8 pad00[0x66];
    s16 cdir_y;
    u8 pad68[0x19F];
    s8 arm_fx_timer;
    u8 pad208[0x2C];
    F5_PTR_CELL(GAdultArmPart) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x5A];
    u16 arm_flags;
} GAdultArmActor;
typedef struct {
    u32 be_flg;
    u8 pad4[0x56];
    u16 rot_y;
    u8 pad5C[0x11C];
} GAdultFlinchPart;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad8[0x5E];
    u16 cdir_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 mode;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 ai_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(GAdultFlinchPart) parts;
    u8 pad238[0x24];
    u8 ik_flg;
    u8 pad25D[0x5D];
    u16 arm_flags;
    u8 pad2BC[2];
    u8 damage_stage;
} GAdultFlinchActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GAdultKillVec;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A76];
        u8 enemy_count;
    } s18000;
} GAdultKillGameState;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flg;
} GAdultStunGameState;
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 substep;
        } bytes;
    } routine;
    u8 pad8[0x1D8];
    s16 move_spd;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x70];
    s8 ik_flg;
    u8 pad25D[0x12];
    u8 invuln_timer;
} GAdultStunActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
} GAdultEndGameState;

extern u8 g_player_actor[];
extern F5_PTR_CELL(u8) g_actor_ptr_list[];
typedef void (*GAdultMainStateFn)(u8 *, s32, s32);
extern F5_FPTR_CELL(GAdultMainStateFn) k_g_adult_main_state_tbl[];
extern s8 k_g_adult_body_pulse_curve[];
extern s8 g_g_adult_eye_uv_target_x;
extern s8 g_g_adult_eye_uv_target_y;
extern s8 g_g_adult_eye_uv_x;
extern s8 g_g_adult_eye_uv_y;
typedef union {
    s16 val;
    struct {
        s8 hi;
        s8 lo;
    } bytes;
} GAdultEyeUvVel;
extern GAdultEyeUvVel g_g_adult_eye_uv_vel_x;
extern GAdultEyeUvVel g_g_adult_eye_uv_vel_y;
typedef s32 (*GAdultNoArgFn)(void);
typedef s32 (*GAdultThinkFn)(void *);
typedef s32 (*GAdultExecFn)(void *, s32, s32);
typedef void (*GAdultReact1Fn)(void *);
typedef void (*GAdultReact3Fn)(GAdultDmgActor *, s32, s32);
typedef GAdultReact3Fn GAdultReactRow[9];
typedef void (*GAdultState3Fn)(void *, s32, s32);
extern F5_FPTR_CELL(GAdultThinkFn) k_g_adult_move_think_tbl[];
extern F5_FPTR_CELL(GAdultExecFn) k_g_adult_move_exec_tbl[];
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern DmgEntry k_g_adult_weapon_dmg_tbl[];
extern F5_FPTR_CELL(GAdultNoArgFn) k_g_adult_event_grab_tbl[];
extern F5_FPTR_CELL(GAdultNoArgFn) k_g_adult_pl_death_tbl[];
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx(void *);
extern void ik_calc_head_yaw_offset(void *, s16, s16 *);
extern s32 col_actor_vs_actor(void *, void *);
extern void col_update_actor_cylinders(void *, void *);
extern void col_check_actor_bg(void *, s32);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern void skin_update_and_draw_part(void *);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern void *skin_init_single_joint_part(void *, void *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 geom2d_point_in_quad(void *, void *);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern void gte_mul_matrix0_asm(void *, void *, void *);
extern void mirror_post_pass_noop(void);
extern void actor_set_defeated_flag(void *);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void actor_scroll_part_tex_uv(void *, s16, s16, s32);
typedef struct {
    u8 pad00[0x0C];
    union {
        s16 s;
        u16 u;
    } pulse_weight;
    u8 pad0E[2];
    union {
        s16 s;
        u16 u;
    } melt_weight;
} GAdultMorphCtrl;

typedef struct {
    u8 pad00[4];
    u16 radius_x;
    u16 radius_z;
    u8 pad08[0x10];
    u32 color_rgba;
} GAdultShadowSlot;

typedef struct {
    union {
        s16 s;
        u16 u;
    } radius_x;
    union {
        s16 s;
        u16 u;
    } radius_z;
    s16 off_x;
    s16 off_z;
    s16 off_y;
    union {
        s16 s;
        u16 u;
    } width_x;
    union {
        s16 s;
        u16 u;
    } width_z;
    s16 height;
    s32 pad10;
    s32 world_x;
    s32 world_y;
    s32 world_z;
} GAdultColCyl;

typedef struct {
    union {
        u32 u;
        s32 s;
    } flags;
    u8 pad04[4];
    union {
        u8 raw[0x20];
        struct {
            s16 m[3][3];
            s16 pad;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } tx;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } ty;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } tz;
        } mtx;
    } local;
    u8 pad28[0x10];
    u8 world_mtx[0x14];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_z;
    union {
        s16 arr[3];
        struct {
            s16 x;
            union {
                s16 s;
                u16 u;
            } y;
            s16 z;
        } axis;
    } rot;
    u8 pad5E[2];
    union {
        s32 s;
        u32 u;
    } tint_rgb;
    u8 pad64[0xB8];
    s16 blood_drip_timer;
    u8 pad11E[2];
    F5_PTR_CELL(GAdultMorphCtrl) morph;
    union {
        s16 s;
        u16 u;
    } scale_x;
    union {
        s16 s;
        u16 u;
    } scale_y;
    union {
        s16 s;
        u16 u;
    } scale_z;
    u8 pad12A[6];
    s16 spring_rot_x;
    s16 spring_rot_y;
    s16 spring_vel_x;
    s16 spring_vel_y;
    s16 spring_limit_x;
    s16 spring_limit_y;
    u8 pad13C[0x3C];
} GAdultPart;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 main;
            union {
                s8 s;
                u8 u;
            } sub;
            u8 step;
            u8 substep;
        } bytes;
    } state;
    u8 enemy_id;
    u8 pad09[4];
    u8 col_mask;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } rot_y;
    u8 pad68[0xC4];
    GAdultColCyl col_cyl[3];
    u8 pad18C[0x18];
    s32 anim_bank_a;
    u8 pad1A8[2];
    union {
        u16 u;
        s16 s;
    } status_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            s8 flags;
            u8 mode;
        } bytes;
    } anim_cmd;
    u8 pad1EC;
    s8 anim_rate_a;
    s8 anim_rate_b;
    s8 anim_rate_c;
    u8 pad1F0[2];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } timer_a;
    union {
        s16 s;
        u16 u;
    } timer_b;
    u8 pad1F8[0x0E];
    union {
        s8 s;
        u8 u;
    } step_cnt_a;
    union {
        s8 s;
        u8 u;
    } step_cnt_b;
    F5_PTR_CELL(GAdultShadowSlot) shadow_slot;
    u8 pad20C[8];
    F5_PTR_CELL(s32) anim_event_ptr;
    s32 anim_bank_b;
    u8 pad21C[0x18];
    F5_PTR_CELL(GAdultPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(u8) target_actor;
    u8 pad254[8];
    u8 col_flags;
    s8 sound_bank;
    s16 ground_y;
    s16 route_target_x;
    s16 route_target_z;
    s16 hit_off_x;
    u8 pad266[2];
    s16 hit_off_y;
    u8 pad26A[2];
    s16 hit_off_z;
    u8 pad26E;
    union {
        s8 s;
        u8 u;
    } invuln_timer;
    u16 spawn_flags;
    u8 pad272[0x12];
    s32 col_cyl_count;
    u8 pad288[2];
    s16 col_radius;
    u8 pad28C[0x0C];
    s32 saved_state;
    u8 pad29C[0x08];
    F5_PTR_CELL(void) render_cb;
    u8 pad2A8[0x0C];
    union {
        s16 s;
        u16 u;
    } attack_cooldown;
    s16 phase_timer;
    u8 idle_timer;
    union {
        s8 s;
        u8 u;
    } grab_cooldown;
    u16 ai_flags;
    s8 arm_hp;
    union {
        s8 s;
        u8 u;
    } pulse_phase;
    union {
        s8 s;
        u8 u;
    } flinch_timer;
    union {
        s8 s;
        u8 u;
    } acid_flag;
    u8 pad2C0[4];
    union {
        s8 s;
        u8 u;
    } fire_fx_timer;
} GAdultWork;

void g_adult_update_blood_spray(GAdultDeathActor *work);
void g_adult_arm_sever_react(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b);
void g_adult_update_severed_arm(GAdultArmActor *work, GAdultArmPart *arm_part);
void g_adult_die_melt(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b);
void g_adult_player_grab_update(GAdultWork *pl);
void g_adult_player_death_update(GAdultWork *pl);
void g_adult_update_eyeball_uv(s32 work, s32 eye_part);

extern u8 g_game_state[];
extern u8 g_player_pos[];
extern F5_FPTR_CELL(GAdultReact3Fn) k_g_adult_damage_react_tbl[][9];
extern u8 k_g_adult_move_mode_tbl[];
extern s16 g_g_adult_eye_uv_acc_x;
extern s16 g_g_adult_eye_uv_acc_y;
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void *em_mgr_spawn_enemy(s32);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_bones_only(void *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void g_adult_update(GAdultWork *work) {
    s32 pad[2];
    s16 head_yaw_ofs;
    GAdultPart *part;
    F5_PTR_CELL(u8) *p;

    blk_path_update_enemy_route(work, g_player_pos, 0, 0);
    if (((GAdultUpdateGameState *)g_game_state)->event_flg & G_ADULT_EVENT_PAUSE_FLAG) {
        return;
    }
    if (work->invuln_timer.u & BIT_MASK_7) {
        work->invuln_timer.u -= 1;
    }
    if (work->flinch_timer.u & BIT_MASK_7) {
        work->flinch_timer.u -= 1;
    }
    F5_FPTR_GET(k_g_adult_main_state_tbl[work->state.bytes.main], GAdultMainStateFn)((u8 *)work, work->anim_bank_a, work->anim_bank_b);
    if (work->attack_cooldown.u != 0) {
        work->attack_cooldown.u -= 1;
    }
    if (work->grab_cooldown.u != 0) {
        work->grab_cooldown.u -= 1;
    }
    if (work->fire_fx_timer.u != 0) {
        work->fire_fx_timer.u -= 1;
    }
    if (*F5_PTR_GET(work->anim_event_ptr, s32) & G_ADULT_ANIM_EVT_EYE_LOOK) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6);
        g_g_adult_eye_uv_target_y = 7 - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_LOOK_Y_MOD);
    }
    g_adult_update_eyeball_uv((s32)F5_PTR_ADDR(work), (s32)F5_PTR_ADDR(&F5_PTR_GET(work->parts, GAdultPart)[1]));
    if (work->ai_flags & G_ADULT_AI_FLAG_PULSE) {
        s16 saved;
        part = &F5_PTR_GET(work->parts, GAdultPart)[1];
        saved = F5_PTR_GET(part->morph, GAdultMorphCtrl)->pulse_weight.s;
        F5_PTR_GET(part->morph, GAdultMorphCtrl)->pulse_weight.s = saved - k_g_adult_body_pulse_curve[work->pulse_phase.u] * 5;
        work->pulse_phase.u = (work->pulse_phase.u + 1) & BIT_MASK_6;
        morph_anim_eval_part_and_bones(work, part);
        morph_anim_eval_bones_only(work, part);
        F5_PTR_GET(part->morph, GAdultMorphCtrl)->pulse_weight.s = saved;
    }
    g_adult_update_blood_spray((GAdultDeathActor *)work);
    g_adult_update_severed_arm((GAdultArmActor *)work, (GAdultArmPart *)&F5_PTR_GET(work->parts, GAdultPart)[9]);
    F5_PTR_SET(work->target_actor, u8, g_player_actor);
    if (!(work->ai_flags & G_ADULT_AI_FLAG_NO_HEAD_IK)) {
        GAdultPart *parts;
        ik_calc_head_yaw_offset(work, work->rot_y.s, &head_yaw_ofs);
        head_yaw_ofs &= ANGLE_MASK;
        if (head_yaw_ofs > ANGLE_180) {
            head_yaw_ofs -= ANGLE_MASK;
        }
        parts = F5_PTR_GET(work->parts, GAdultPart);
        part = &parts[2];
        head_yaw_ofs /= 3;
        part->rot.axis.y.s += head_yaw_ofs;
        gte_rot_matrix_yxz(parts[2].rot.arr, parts[2].local.raw);
        part->rot.axis.y.s -= head_yaw_ofs;
        part = &parts[3];
        part->rot.axis.y.s += head_yaw_ofs;
        gte_rot_matrix_yxz(parts[3].rot.arr, parts[3].local.raw);
        part->rot.axis.y.s -= head_yaw_ofs;
        part = &parts[4];
        part->rot.axis.y.s += head_yaw_ofs;
        gte_rot_matrix_yxz(parts[4].rot.arr, parts[4].local.raw);
        part->rot.axis.y.s -= head_yaw_ofs;
    }
    actor_trigger_anim_sfx(work);
    col_update_actor_cylinders(work, &work->pos_x);
    part = &F5_PTR_GET(work->parts, GAdultPart)[3];
    work->col_cyl[0].world_x = part->world_x.full;
    work->col_cyl[0].world_z = part->world_z.full;
    part = &F5_PTR_GET(work->parts, GAdultPart)[18];
    work->col_cyl[1].world_x = part->world_x.full;
    work->col_cyl[1].world_z = part->world_z.full;
    work->col_mask = INVALID_IDX_U8;
    for (p = g_actor_ptr_list; p != F5_PTR_GET(((GAdultUpdateGameState *)g_game_state)->enemy_list_end, F5_PTR_CELL(u8)); p++) {
        if ((u8 *)work != F5_PTR_GET(*p, u8) && (*(s32 *)F5_PTR_GET(*p, u8) & BE_FLAG_ALIVE)) {
            col_actor_vs_actor(F5_PTR_GET(*p, u8), work);
        }
    }
    col_check_actor_bg(work, G_ADULT_BG_COL_MASK);
}

void g_adult_render_cb(void *actor) {
    skin_update_and_draw_part(actor);
}

void g_adult_init(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 pad[2];
    GAdultPart *p;
    GAdultPart *base;

    work->state.word = RE2_RTN_MOVE_0;
    work->hp = G_ADULT_HP_NORMAL;
    work->hit_off_z = 0;
    work->hit_off_y = 0;
    work->hit_off_x = 0;
    work->invuln_timer.s = 0;
    if (((GAdultInitGameState *)g_game_state)->s18000.sys_flags & G_ADULT_SYS_FLAG_EASY) {
        work->hp = G_ADULT_HP_EASY;
    }
    work->anim_rate_a = G_ADULT_ANIM_RATE_INIT;
    work->anim_rate_b = G_ADULT_ANIM_RATE_INIT;
    work->anim_rate_c = G_ADULT_ANIM_RATE_INIT;
    work->sound_bank = 4;
    work->col_flags = 0;
    work->flags |= G_ADULT_FLAG_BOSS_ACTIVE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[4];
    p->spring_vel_x = G_ADULT_EYE_SPRING_VEL;
    p->spring_vel_y = G_ADULT_EYE_SPRING_VEL;
    p->spring_limit_x = G_ADULT_EYE_SPRING_LIM_X;
    p->spring_limit_y = G_ADULT_EYE_SPRING_LIM_Y;
    p->spring_rot_x = 0;
    p->spring_rot_y = 0;

    work->attack_cooldown.s = G_ADULT_INIT_ATTACK_CD;
    work->phase_timer = 0;
    work->idle_timer = ((actor_rand_u8() & BYTE_MASK) >> 1) + G_ADULT_IDLE_TIMER_BASE;
    work->arm_hp = 6;
    work->grab_cooldown.s = 0;
    work->pulse_phase.s = 0;
    work->flinch_timer.s = 0;
    work->acid_flag.s = 0;
    work->fire_fx_timer.s = 0;
    g_g_adult_eye_uv_x = 0;
    g_g_adult_eye_uv_y = 0;
    g_g_adult_eye_uv_vel_x.val = 0;
    g_g_adult_eye_uv_vel_y.val = 0;
    g_g_adult_eye_uv_acc_x = 0;
    g_g_adult_eye_uv_acc_y = 0;
    g_g_adult_eye_uv_target_x = 0;
    g_g_adult_eye_uv_target_y = 0;
    work->col_cyl_count = 3;
    work->ai_flags = 0;
    work->col_cyl[0].off_x = 0;
    work->col_cyl[0].off_y = -G_ADULT_COL_HALF_H;
    work->col_cyl[0].width_x.s = G_ADULT_COL_RAD_BODY;
    work->col_cyl[0].width_z.s = G_ADULT_COL_RAD_BODY;
    work->col_cyl[0].radius_x.s = G_ADULT_COL_RAD_BODY;
    work->col_cyl[0].radius_z.s = G_ADULT_COL_RAD_BODY;
    work->col_cyl[0].off_z = 0;
    work->col_cyl[0].height = G_ADULT_COL_HALF_H;
    work->col_cyl[1].width_x.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[1].height = G_ADULT_COL_HALF_H;
    work->col_cyl[1].width_z.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[1].radius_x.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[1].radius_z.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[1].off_x = 0;
    work->col_cyl[1].off_y = -G_ADULT_COL_HALF_H;
    work->col_cyl[1].off_z = 0;
    work->col_cyl[2].width_x.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[2].width_z.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[2].radius_x.s = G_ADULT_COL_RAD_LIMB;
    work->col_cyl[2].radius_z.s = G_ADULT_COL_RAD_LIMB;
    work->col_radius = G_ADULT_COL_RAD_LIMB;
    work->anim_cmd.word = G_ADULT_ANIM_IDLE;
    work->col_cyl[2].height = G_ADULT_COL_HALF_H;
    work->col_cyl[2].off_x = 0;
    work->col_cyl[2].off_y = -G_ADULT_COL_HALF_H;
    work->col_cyl[2].off_z = 0;
    work->flags |= G_ADULT_FLAG_COL_LAYERS;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_INIT);
    shadow_alloc_slot(&work->shadow_slot, 0, G_ADULT_SHADOW_SIZE_PACK, 0, &work->pos_x);
    F5_FPTR_SET(((GAdultInitGameState *)g_game_state)->s18000.saved_state[work->enemy_id - G_ADULT_ENEMY_ID_BASE], GAdultPlayerHookFn, (GAdultPlayerHookFn)g_adult_player_grab_update);
    F5_FPTR_SET(((GAdultInitGameState *)g_game_state)->s18000.em_main_tbl[work->enemy_id - G_ADULT_ENEMY_ID_BASE], GAdultPlayerHookFn, (GAdultPlayerHookFn)g_adult_player_death_update);
    work->flags |= BE_FLAG_COLLIDE;

    base = F5_PTR_GET(work->parts, GAdultPart);
    p = &base[9];
    p->flags.u &= ~G_ADULT_PART_FLAG_DETACH;
    p->flags.u &= ~G_ADULT_PART_FLAG_MELT_SCALE;
    p->tint_rgb.s = G_ADULT_TINT_NEUTRAL;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &base[10];
    p->flags.u &= ~G_ADULT_PART_FLAG_HIDDEN_LIMB;
    p->flags.u &= ~G_ADULT_PART_FLAG_MELT_SCALE;
    p->tint_rgb.s = G_ADULT_TINT_NEUTRAL;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &base[11];
    p->flags.u &= ~G_ADULT_PART_FLAG_HIDDEN_LIMB;
    p->flags.u &= ~G_ADULT_PART_FLAG_MELT_SCALE;
    p->tint_rgb.s = G_ADULT_TINT_NEUTRAL;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &base[12];
    p->flags.u &= ~G_ADULT_PART_FLAG_HIDDEN_LIMB;
    p->flags.u &= ~G_ADULT_PART_FLAG_MELT_SCALE;
    p->tint_rgb.s = G_ADULT_TINT_NEUTRAL;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    F5_PTR_GET(work->parts, GAdultPart)[2].flags.u |= G_ADULT_PART_FLAG_NO_DRAW;
    ((GAdultInitGameState *)g_game_state)->s18000.arena_cursor = F5_PTR_ADDR(skin_init_single_joint_part(work, F5_PTR(void, ((GAdultInitGameState *)g_game_state)->s18000.arena_cursor)));
    F5_PTR_SET(work->render_cb, void, (void *)&g_adult_render_cb);
    if ((work->status_flags.u & G_ADULT_STATUS_MODE_MASK) == 1) {
        work->state.bytes.sub.s = 1;
        work->status_flags.u = 0;
        work->ai_flags |= G_ADULT_AI_FLAG_PULSE;
        return;
    }
    work->status_flags.u |= G_ADULT_STATUS_EMERGING;
    p = &F5_PTR_GET(work->parts, GAdultPart)[1];
    F5_PTR_GET(p->morph, GAdultMorphCtrl)->pulse_weight.s = FX_ONE;
    F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.s = 0;
    morph_anim_eval_part_and_bones(work, p);
    morph_anim_eval_bones_only(work, p);
    work->anim_cmd.word = G_ADULT_ANIM_EMERGE_COCOON;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_REV_INIT);
    work->state.bytes.sub.s = 8;

    p = &F5_PTR_GET(work->parts, GAdultPart)[2];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_ROOT;
    p->scale_x.s = 0;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[3];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = 0;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[4];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = 0;
    p->scale_y.s = FX_ONE;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[9];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_ROOT;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[10];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[11];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[12];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[13];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_ROOT;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[14];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[15];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_ONE;
    p->scale_y.s = 0;
    p->scale_z.s = FX_ONE;

    p = &F5_PTR_GET(work->parts, GAdultPart)[16];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_ROOT;
    p->scale_x.s = FX_QUARTER;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_QUARTER;

    p = &F5_PTR_GET(work->parts, GAdultPart)[17];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_QUARTER;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_QUARTER;

    p = &F5_PTR_GET(work->parts, GAdultPart)[18];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_HALF;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_HALF;

    p = &F5_PTR_GET(work->parts, GAdultPart)[19];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_HALF;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_HALF;

    p = &F5_PTR_GET(work->parts, GAdultPart)[20];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_HALF;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_HALF;

    p = &F5_PTR_GET(work->parts, GAdultPart)[21];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_HALF;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_HALF;

    p = &F5_PTR_GET(work->parts, GAdultPart)[22];
    p->flags.u |= G_ADULT_PART_FLAG_SCALE_CHAIN;
    p->scale_x.s = FX_HALF;
    p->scale_y.s = G_ADULT_SCALE_3_4;
    p->scale_z.s = FX_HALF;

    work->col_flags |= 2;
}

void g_adult_move(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    F5_FPTR_GET(((F5_FPTR_CELL(GAdultNoArgFn) *)k_g_adult_move_mode_tbl)[work->status_flags.u & BIT_MASK_6], GAdultNoArgFn)();
}

void g_adult_move_normal(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    F5_FPTR_GET(k_g_adult_move_think_tbl[work->state.bytes.sub.u], GAdultThinkFn)(work);
    F5_FPTR_GET(k_g_adult_move_exec_tbl[work->state.bytes.sub.u], GAdultExecFn)(work, anim_bank_a, anim_bank_b);
}

void g_adult_move_alt(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    F5_FPTR_GET(((F5_FPTR_CELL(GAdultReact1Fn) *)k_g_adult_damage_react_tbl)[work->state.bytes.sub.u], GAdultReact1Fn)(work);
    F5_FPTR_GET(((F5_FPTR_CELL(GAdultState3Fn) *)(k_g_adult_move_mode_tbl + G_ADULT_ALT_EXEC_TBL_OFS))[work->state.bytes.sub.u], GAdultState3Fn)(work, anim_bank_a, anim_bank_b);
}

void g_adult_idle_think(GAdultWork *work) {
    actor_calc_turn_step_xz(work, ((GAdultIdleGameState *)g_game_state)->pl_pos_x, ((GAdultIdleGameState *)g_game_state)->pl_pos_z, ANGLE_90);
    actor_calc_turn_step_xz(work, ((GAdultIdleGameState *)g_game_state)->pl_pos_x, ((GAdultIdleGameState *)g_game_state)->pl_pos_z, G_ADULT_IDLE_TURN_CONE);
    work->state.word = RE2_RTN_MOVE_1;
}

enum GAdultAnimStep {
    G_ADULT_ANIM_INIT = 0,
    G_ADULT_ANIM_STEP = 1
};

enum GAdultSwipeStep {
    G_ADULT_SWIPE_INIT     = 0,
    G_ADULT_SWIPE_SWING    = 1,
    G_ADULT_SWIPE_COOLDOWN = 2
};

enum GAdultSpitStep {
    G_ADULT_SPIT_INIT = 0,
    G_ADULT_SPIT_LOOP = 1,
    G_ADULT_SPIT_END  = 2
};

enum GAdultEmergeStep {
    G_ADULT_EMERGE_SETUP      = 0,
    G_ADULT_EMERGE_PAUSE      = 1,
    G_ADULT_EMERGE_TWITCH     = 2,
    G_ADULT_EMERGE_SWELL      = 3,
    G_ADULT_EMERGE_BURST_ANIM = 4,
    G_ADULT_EMERGE_FINISH     = 5
};

enum GAdultBloodSprayStep {
    G_ADULT_BLOOD_IDLE = 0,
    G_ADULT_BLOOD_INIT = 1,
    G_ADULT_BLOOD_EMIT = 2
};

enum GAdultArmSeverStep {
    G_ADULT_SEVER_INIT        = 0,
    G_ADULT_SEVER_RECOIL      = 1,
    G_ADULT_SEVER_THRASH      = 2,
    G_ADULT_SEVER_REGROW_INIT = 3,
    G_ADULT_SEVER_REGROW_ANIM = 4,
    G_ADULT_SEVER_RECOVER     = 5
};

enum GAdultSeveredArmStep {
    G_ADULT_ARM_GIB_INIT        = 0,
    G_ADULT_ARM_GIB_FALL_BOUNCE = 1,
    G_ADULT_ARM_GIB_MELT_INIT   = 2,
    G_ADULT_ARM_GIB_MELT_SHRINK = 3,
    G_ADULT_ARM_GIB_FADE_INIT   = 4,
    G_ADULT_ARM_GIB_FADE_OUT    = 5,
    G_ADULT_ARM_REGROW_SETUP    = 6,
    G_ADULT_ARM_REGROW_WAIT     = 7,
    G_ADULT_ARM_REGROW_GROW     = 8,
    G_ADULT_ARM_REGROW_DONE     = 9
};

enum GAdultHeavyFlinchStep {
    G_ADULT_HEAVY_FLINCH_INIT    = 0,
    G_ADULT_HEAVY_FLINCH_STAGGER = 1,
    G_ADULT_HEAVY_FLINCH_ROAR    = 2
};

enum GAdultDieMeltStep {
    G_ADULT_DIE_INIT          = 0,
    G_ADULT_DIE_COLLAPSE      = 1,
    G_ADULT_DIE_MELT_BODY     = 2,
    G_ADULT_DIE_SPAWN_EMBRYOS = 3,
    G_ADULT_DIE_CORPSE_PULSE  = 4,
    G_ADULT_DIE_DONE          = 5
};

enum GAdultPlayerSlamStep {
    G_ADULT_PL_SLAM_INIT       = 0,
    G_ADULT_PL_SLAM_SLIDE_FAST = 1,
    G_ADULT_PL_SLAM_LAND_INIT  = 2,
    G_ADULT_PL_SLAM_SLIDE_SLOW = 3,
    G_ADULT_PL_SLAM_RECOVER    = 4
};

void g_adult_idle_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 step;

    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = (s32) (((actor_rand_u8() & BIT_MASK_5) << 16) + G_ADULT_ANIM_FLAGS_SMOOTH_63);
        work->state.bytes.step = 1U;
        work->col_flags = (u8) (work->col_flags & G_ADULT_COL_FLAG_CLEAR_LOCK);

    case G_ADULT_ANIM_STEP:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW);
        return;
    }
}

void g_adult_walk_think(GAdultMoveActor *work) {
    SVECTOR fwd_ofs;
    VECTOR probe_pos;
    MATRIX rot_mtx;
    u32 dist = work->target_dist;
    s16 d1 = actor_calc_turn_step_xz(work, ((GAdultMoveGameState *)g_game_state)->pl_pos_x, ((GAdultMoveGameState *)g_game_state)->pl_pos_z, G_ADULT_WALK_BACK_CONE);
    s16 d2 = actor_calc_turn_step_xz(work, ((GAdultMoveGameState *)g_game_state)->pl_pos_x, ((GAdultMoveGameState *)g_game_state)->pl_pos_z, G_ADULT_SWIPE_CONE);

    if ((s16)actor_calc_turn_step_xz(work, ((GAdultMoveGameState *)g_game_state)->pl_pos_x, ((GAdultMoveGameState *)g_game_state)->pl_pos_z, ANGLE_90) != 0) {
        work->attack_timer++;
    }
    if (work->spit_cooldown != 0) {
        work->spit_cooldown--;
    }
    if (d1 != 0 && dist < G_ADULT_TURN_AROUND_DIST_U && work->attack_timer >= G_ADULT_TURN_AROUND_TICKS_U) {
        work->routine_word = RE2_RTN_MOVE_2;
    }
    gte_rot_matrix_yxz(&work->rot, &rot_mtx);
    fwd_ofs.vx = G_ADULT_SPIT_PROBE_DIST;
    fwd_ofs.vy = 0;
    fwd_ofs.vz = 0;
    gte_apply_matrix_asm(&rot_mtx, &fwd_ofs, &probe_pos);
    probe_pos.vx += work->pos_x;
    probe_pos.vz += work->pos_z;
    if (((GAdultMoveGameState *)g_game_state)->enemy_count < 5U && work->boss_flags == 0 && sca_check_actor_collision(&probe_pos, G_ADULT_SPIT_PROBE_RAD, 1 << (s16)(work->ground_y / G_ADULT_FLOOR_HEIGHT_NEG), G_ADULT_BG_COL_MASK) == 0) {
        work->routine_word = G_ADULT_RTN_SPIT;
    }
    if (d2 == 0 && dist < G_ADULT_SWIPE_DIST_U && ((GAdultMoveGameState *)g_game_state)->pl_invuln_timer == 0 && work->swipe_cooldown == 0) {
        work->routine_word = G_ADULT_RTN_SWIPE;
    }
    if (d2 == 0 && dist < G_ADULT_BACKSTEP_DIST_U) {
        work->routine_word = G_ADULT_RTN_BACKSTEP;
    }
}

void g_adult_walk_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    switch (work->state.bytes.step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_WALK;
        work->state.bytes.step = 1;
        work->col_flags &= G_ADULT_COL_FLAG_CLEAR_LOCK;
    case G_ADULT_ANIM_STEP:
        if (work->vel_x >= G_ADULT_WALK_VEL_FAST) {
            actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, 8);
        }
        if (work->vel_x >= G_ADULT_WALK_VEL_MIN) {
            actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, 8);
        }
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW);
        if (geom2d_point_in_quad(&work->pos_x, F5_PTR(void, ((GAdultWalkGameState *)g_game_state)->room_work_ptr)) == 0) {
            work->vel_x += G_ADULT_WALK_OUTSIDE_BOOST;
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
}

void g_adult_turn_around_think(void) {

}

void g_adult_turn_around_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 step;

    if (work->flinch_timer.s < 3) {
        work->flinch_timer.s = (s8) ((u8) work->flinch_timer.s | G_ADULT_FLINCH_ARMOR_BITS);
    }
    if (work->arm_hp < 2) {
        work->arm_hp = 1;
    }
    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_TURN_AROUND;
        work->state.bytes.step = 1U;
        work->phase_timer = 0;
        work->col_flags = (u8) (work->col_flags | 2);
        work->ai_flags = (u16) (work->ai_flags | G_ADULT_AI_FLAG_TURNING);

    case G_ADULT_ANIM_STEP:
        actor_turn_toward_xz(work, ((GAdultIdleGameState *)g_game_state)->pl_pos_x, ((GAdultIdleGameState *)g_game_state)->pl_pos_z, -G_ADULT_TURN_AROUND_SPEED);
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_MED) != 0) {
            work->state.word = RE2_RTN_MOVE_1;
            work->rot_y.u = (u16) (work->rot_y.u + ANGLE_180);
            work->idle_timer = (s8) (((u32) (actor_rand_u8() & BYTE_MASK) >> 1) + G_ADULT_IDLE_TIMER_BASE);
            work->flinch_timer.s = (s8) ((u8) work->flinch_timer.s & BIT_MASK_7);
            work->ai_flags = (u16) (work->ai_flags & G_ADULT_AI_FLAG_TURNING_CLEAR);
            return;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    }
}

void g_adult_arm_swipe_think(void) {

}

void g_adult_arm_swipe_exec(GAdultSwipeActor *work, s32 anim_bank_a, s32 anim_bank_b) {

    if (work->damage_stage < 3) {
        work->damage_stage = (u8)work->damage_stage | G_ADULT_FLINCH_ARMOR_BITS;
    }
    if (work->flinch_accum < 2) {
        work->flinch_accum = 1;
    }
    work->swipe_cooldown = G_ADULT_SWIPE_CD_SHORT;

    switch (work->routine_word.b.b2) {
    case G_ADULT_SWIPE_INIT:
        work->anim_state.w = G_ADULT_ANIM_SWIPE;
        work->routine_word.b.b2 = 1;
        work->ai_timer = 0;
        work->aux_counter = 0;
        work->ik_flg |= 2;
    case G_ADULT_SWIPE_SWING:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            work->routine_word.w = RE2_RTN_MOVE_1;
            work->cdir_y += ANGLE_90;
            work->damage_stage = (u8)work->damage_stage & BIT_MASK_7;
            actor_turn_toward_xz(work, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.w, G_ADULT_SWIPE_END_TURN);
            work->spit_cooldown = ((actor_rand_u8() & BYTE_MASK) >> 1) + G_ADULT_IDLE_TIMER_BASE;
        }
        actor_apply_local_vel_xz(work, 0);
        if ((u32)(work->anim_state.b.b1 - 6) < G_ADULT_SWIPE_CANCEL_WIN_U) {
            actor_turn_toward_xz(work, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.w, 8);
            if (work->target_dist >= G_ADULT_SWIPE_CANCEL_DIST_U || actor_calc_turn_step_xz(work, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.w, G_ADULT_WALK_BACK_CONE) != 0) {
                work->routine_word.w = RE2_RTN_MOVE_1;
                work->swipe_cooldown = G_ADULT_SWIPE_CD_SHORT;
                work->damage_stage = (u8)work->damage_stage & BIT_MASK_7;
            }
        }
        work->cdir_y += ANGLE_45;
        actor_turn_toward_xz(work, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.w, 4);
        work->cdir_y -= ANGLE_45;
        if ((u32)(work->anim_state.b.b1 - G_ADULT_SWIPE_HIT_START_FRAME) < G_ADULT_SWIPE_HIT_SPAN_U) {
            work->cdir_y += ANGLE_45;
            actor_turn_toward_xz(work, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.w, G_ADULT_SWIPE_TRACK_TURN);
            work->cdir_y -= ANGLE_45;
            if (work->ai_timer == 0) {
                s32 hit = 0;
                GAdultSpitPart *parts = F5_PTR_GET(work->parts, GAdultSpitPart);
                if (actor_within_xz_dist(&parts[12].world_x, (s32 *)g_player_pos, G_ADULT_SWIPE_HAND_RAD) != 0 ||
                    actor_within_xz_dist(&parts[10].world_x, (s32 *)g_player_pos, G_ADULT_SWIPE_ELBOW_RAD) != 0) {
                    hit = 1;
                }
                if (hit != 0 && ((GAdultSwipeGameState *)g_game_state)->s18000.pl_invuln_timer == 0) {
                    if (pl_apply_damage(G_ADULT_DMG_SWIPE, 0) == 2) {
                        g_player_state_word = RE2_RTN_DEAD_0;
                    } else {
                        g_player_state_word = G_ADULT_PL_RTN_GRAB;
                        if (((((s16)(actor_atan2_xz(((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_x.h.lo,
                                                   ((GAdultSwipeGameState *)g_game_state)->s18000.pl_pos_z.h.lo,
                                                   work->pos_x_lo, work->pos_z_lo) - ANGLE_90) -
                               ((GAdultSwipeGameState *)g_game_state)->s18000.pl_cdir_y) + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
                            ((GAdultSwipeGameState *)g_game_state)->s18000.pl_routine_1++;
                        }
                    }
                    F5_PTR_SET(((GAdultSwipeGameState *)g_game_state)->s18000.pl_target, void, work);
                    ((GAdultSwipeGameState *)g_game_state)->s18000.pl_invuln_timer |= S8_SIGN_BIT;
                    ((GAdultSwipeGameState *)g_game_state)->s18000.pl_grapple_data_a = work->grapple_data_a;
                    ((GAdultSwipeGameState *)g_game_state)->s18000.pl_grapple_data_b = work->grapple_data_b;
                    work->ai_timer = 1;
                    work->aux_counter = 4;
                    pad_rumble_add_small(3, 0);
                    pad_rumble_add_large(G_ADULT_RUMBLE_SWIPE_DUR, G_ADULT_RUMBLE_SWIPE_PWR, 0);
                    sndmgr_queue_actor_sfx(6, work);
                }
            }
        }
        if (work->ai_timer != 0) {
            if (work->aux_counter != 0) {
                work->aux_counter--;
                esp_spawn_basic(((work->aux_counter * G_ADULT_ESP_SWIPE_SCALE_STEP) + G_ADULT_ESP_SWIPE_BASE) | G_ADULT_ESP_BANK_1, 0, F5_PTR_GET(work->parts, GAdultSpitPart)[12].world_mat, 0);
            }
        }
        break;
    case G_ADULT_SWIPE_COOLDOWN:
        work->swipe_cooldown = G_ADULT_SWIPE_CD_LONG;
        break;
    }
}

void g_adult_step_start_think(void) {

}

void g_adult_step_start_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 step;

    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_STEP_START;
        work->state.bytes.step = 1U;
        work->col_flags = (u8) (work->col_flags | 2);

    case G_ADULT_ANIM_STEP:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            work->state.word = G_ADULT_RTN_STEP_END;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    }
}

void g_adult_step_end_think(void) {

}

void g_adult_step_end_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 step;

    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_STEP_END;
        work->state.bytes.step = 1U;
        work->col_flags = (u8) (work->col_flags & G_ADULT_COL_FLAG_CLEAR_LOCK);

    case G_ADULT_ANIM_STEP:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            work->state.word = RE2_RTN_MOVE_1;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    }
}

void g_adult_spit_embryo_think(void) {

}

void g_adult_spit_embryo_exec(GAdultSpitActor *work, s32 anim_bank_a, s32 anim_bank_b) {

    GAdultSpitVec vec;
    GAdultSpitActor *sp;
    GAdultSpitPart *p;

    if (work->damage_stage < 3) {
        work->damage_stage |= G_ADULT_FLINCH_ARMOR_BITS;
    }
    if (work->flinch_accum < 2) {
        work->flinch_accum = 1;
    }

    switch (work->st.b.routine_2) {
    case G_ADULT_SPIT_INIT:
        work->anim_state.w = G_ADULT_ANIM_SPIT;
        work->st.b.routine_2 = 1;
        if (!(work->arm_flags & G_ADULT_AI_FLAG_SPAWN_FREED)) {
            *F5_PTR_GET(((GAdultSpitGameState *)g_game_state)->actor_ptrs_3, u32) = 0;
            work->arm_flags |= G_ADULT_AI_FLAG_SPAWN_FREED;
            ((GAdultSpitGameState *)g_game_state)->enemy_count--;
        }
        sp = em_mgr_spawn_enemy(EM_ID_G_EMBRYO);
        p = &F5_PTR_GET(work->parts, GAdultSpitPart)[4];
        sp->pos_x = p->world_x;
        sp->pos_y = work->pos_y;
        sp->pos_z = p->world_z;
        sp->cdir_y = work->cdir_y - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        sp->type_flags = 2;
        work->ai_timer = G_ADULT_SPIT_DURATION;
        work->ik_flg |= 2;
    case G_ADULT_SPIT_LOOP:
        if (work->ai_timer == G_ADULT_SPIT_SECOND_TICK && ((GAdultSpitGameState *)g_game_state)->enemy_count < 5) {
            sp = em_mgr_spawn_enemy(EM_ID_G_EMBRYO);
            p = &F5_PTR_GET(work->parts, GAdultSpitPart)[4];
            sp->pos_x = p->world_x;
            sp->pos_y = work->pos_y;
            sp->pos_z = p->world_z;
            sp->cdir_y = work->cdir_y - (actor_rand_u8() & BYTE_MASK) + G_ADULT_SPIT_YAW_OFS_B;
            sp->type_flags = 2;
        }
        if (work->ai_timer == G_ADULT_SPIT_THIRD_TICK && ((GAdultSpitGameState *)g_game_state)->enemy_count < 5 && (actor_rand_u8() & 1)) {
            sp = em_mgr_spawn_enemy(EM_ID_G_EMBRYO);
            p = &F5_PTR_GET(work->parts, GAdultSpitPart)[4];
            sp->pos_x = p->world_x;
            sp->pos_y = work->pos_y;
            sp->pos_z = p->world_z;
            sp->cdir_y = work->cdir_y - (actor_rand_u8() & BYTE_MASK) + G_ADULT_SPIT_YAW_OFS_C;
            sp->type_flags = 2;
        }
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW)) {
            work->anim_state.b.b2 = G_ADULT_ANIM_BLEND_63;
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6U);
            g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U);
        }
        if (work->ai_timer < G_ADULT_SPIT_DRIP_START && !(work->ai_timer & BIT_MASK_4)) {
            GAdultSpitPart *p2 = F5_PTR_GET(work->parts, GAdultSpitPart);
            vec.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            vec.vy = 0;
            vec.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(G_ADULT_ESP_SPIT_ACID, work->cdir_y, p2[4].world_mat, &vec);
        }
        if (--work->ai_timer == -1) {
            u32 t;
            work->st.w = RE2_RTN_MOVE_1;
            work->damage_stage &= BIT_MASK_7;
            t = (actor_rand_u8() & BYTE_MASK) + G_ADULT_SPIT_CD_BASE;
            work->boss_flags = t;
            if (((GAdultSpitGameState *)g_game_state)->enemy_count < 4) {
                work->boss_flags = t >> 1;
            }
            if (work->target_dist < G_ADULT_POST_SPIT_SWIPE_DIST_U && ((GAdultSpitGameState *)g_game_state)->pl_invuln_timer == 0) {
                work->st.w = G_ADULT_RTN_SWIPE;
            }
        }
        break;
    case G_ADULT_SPIT_END:
        break;
    }
}

void g_adult_roar_think(void) {

}

void g_adult_roar_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 step;

    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_ROAR;
        work->state.bytes.step = 1U;
        work->idle_timer = (s8) (((u32) (actor_rand_u8() & BYTE_MASK) >> 1) + G_ADULT_IDLE_TIMER_BASE);
        work->col_flags = (u8) (work->col_flags & G_ADULT_COL_FLAG_CLEAR_LOCK);

    case G_ADULT_ANIM_STEP:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            work->state.word = RE2_RTN_MOVE_1;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    }
}

void g_adult_emerge_think(void) {

}

void g_adult_emerge_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    GAdultAcidVec fx_ofs;
    s16 tbl[32] = G_ADULT_EMERGE_PULSE_CURVE_INIT;
    GAdultPart *p;

    switch (work->state.bytes.step) {
    case G_ADULT_EMERGE_SETUP: {
        GAdultPart *base;
        work->anim_cmd.word = G_ADULT_ANIM_EMERGE_WAIT;
        work->timer_a.u = 0;
        work->timer_b.s = 1;
        F5_PTR_GET(work->parts, GAdultPart)[4].scale_x.s = FX_EIGHTH;
        work->step_cnt_b.u = (actor_rand_u8() & 7) + 7;
        work->step_cnt_a.u = 5;
        base = F5_PTR_GET(work->parts, GAdultPart);
        base[13].flags.u |= G_ADULT_PART_FLAG_NO_DRAW;
        p = &base[13];
        p[1].flags.u |= G_ADULT_PART_FLAG_NO_DRAW;
        p[2].flags.u |= G_ADULT_PART_FLAG_NO_DRAW;
        F5_PTR_GET(work->parts, GAdultPart)[4].flags.u |= G_ADULT_PART_FLAG_NO_DRAW;
        if (work->spawn_flags & 1) {
            work->state.bytes.step = 1;
        }
        F5_PTR_GET(work->parts, GAdultPart)[2].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        F5_PTR_GET(work->parts, GAdultPart)[4].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p = &F5_PTR_GET(work->parts, GAdultPart)[9];
        p[0].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[1].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[2].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[3].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p = &F5_PTR_GET(work->parts, GAdultPart)[13];
        p[0].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[1].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[2].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p = &F5_PTR_GET(work->parts, GAdultPart)[16];
        p[0].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        p[1].tint_rgb.s = G_ADULT_TINT_EMERGE_GREEN;
        break;
    }
    case G_ADULT_EMERGE_PAUSE:
        work->step_cnt_b.s -= 1;
        if (work->step_cnt_b.s == -1) {
            work->state.bytes.step = 2;
            sndmgr_queue_actor_sfx(8, work);
            g_g_adult_eye_uv_target_x = 3 - (u32)(actor_rand_u8() & BYTE_MASK) % 6U;
            g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - (u32)(actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U;
        }
        break;
    case G_ADULT_EMERGE_TWITCH:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_FAST) != 0) {
            work->state.bytes.step = 1;
            work->step_cnt_b.u = (actor_rand_u8() & 7) + 7;
            work->step_cnt_a.s -= 1;
            if (work->step_cnt_a.s == -1) {
                work->state.bytes.step = 3;
                work->step_cnt_b.u = G_ADULT_IDLE_TIMER_BASE;
                work->step_cnt_a.u = 0;
                g_g_adult_eye_uv_target_x = 0;
                g_g_adult_eye_uv_target_y = 0;
                sndmgr_queue_actor_sfx(9, work);
            }
        }
        break;
    case G_ADULT_EMERGE_SWELL:
        work->anim_cmd.bytes.flags = G_ADULT_ANIM_BLEND_48;
        work->timer_a.u += 1;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW);
        work->step_cnt_b.s -= 1;
        if (work->step_cnt_b.s == -1) {
            work->state.bytes.step = 4;
            work->anim_cmd.word = G_ADULT_ANIM_EMERGE_BURST;
        }
        break;
    case G_ADULT_EMERGE_BURST_ANIM:
        work->timer_a.u += 1;
        work->state.bytes.step += skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW);
        if (work->timer_a.u & G_ADULT_EMERGE_EYE_LOOK_BIT) {
            g_g_adult_eye_uv_target_x = 3 - (u32)(actor_rand_u8() & BYTE_MASK) % 6U;
            g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - (u32)(actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U;
        }
        break;
    case G_ADULT_EMERGE_FINISH: {
        GAdultPart *base;
        s16 *pulse_ptr = &F5_PTR_GET(F5_PTR_GET(work->parts, GAdultPart)[1].morph, GAdultMorphCtrl)->pulse_weight.s;
        *pulse_ptr = 0;
        work->state.word = RE2_RTN_MOVE_1;
        g_g_adult_eye_uv_target_x = 0;
        g_g_adult_eye_uv_target_y = 0;
        work->status_flags.u &= G_ADULT_STATUS_EMERGING_CLEAR;
        base = F5_PTR_GET(work->parts, GAdultPart);
        base[16].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p = &base[16];
        p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p[3].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p[4].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p[5].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        p[6].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        break;
    }
    }

    work->timer_b.s *= -1;

    if ((u16)(work->timer_a.u - 2) < G_ADULT_EMERGE_BURST_SPAN_U) {
        GAdultPart *parts = F5_PTR_GET(work->parts, GAdultPart);
        fx_ofs.vx = G_ADULT_EMERGE_FX_X_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
        fx_ofs.vy = -G_ADULT_FX_Y_OFS_200;
        fx_ofs.vz = G_ADULT_EMERGE_FX_Z_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_BANK_8, (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, parts[1].world_mtx, &fx_ofs);
        fx_ofs.vx = G_ADULT_EMERGE_FX_X_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
        fx_ofs.vy = -G_ADULT_FX_Y_OFS_200;
        fx_ofs.vz = G_ADULT_EMERGE_FX_Z_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_BANK_10, (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, parts[1].world_mtx, &fx_ofs);
    }

    if (work->timer_a.s >= 2 && !(work->ai_flags & 8)) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        p = &base[1];
        F5_PTR_GET(p->morph, GAdultMorphCtrl)->pulse_weight.u -= tbl[work->step_cnt_a.s] * 3;
        work->step_cnt_a.u = (work->step_cnt_a.u + 1) & BIT_MASK_5;
        if (F5_PTR_GET(p->morph, GAdultMorphCtrl)->pulse_weight.s < 0) {
            F5_PTR_GET(p->morph, GAdultMorphCtrl)->pulse_weight.u = 0;
            work->ai_flags |= G_ADULT_AI_FLAG_MORPH_DONE_PULSE;
        }
        morph_anim_eval_part_and_bones(work, p);
        morph_anim_eval_bones_only(work, p);
        if (!(work->step_cnt_a.u & 1)) {
            fx_ofs.vx = G_ADULT_EMERGE_FX_X_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
            fx_ofs.vy = -G_ADULT_FX_Y_OFS_200;
            fx_ofs.vz = G_ADULT_EMERGE_FX_Z_BASE - ((actor_rand_u8() & BYTE_MASK) * 4);
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_SMALL), (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, base[1].world_mtx, &fx_ofs);
        }
    }

    if (work->timer_a.s >= G_ADULT_EMERGE_HEAD_START) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        s32 v;
        p = &base[4];
        v = p->scale_x.u;
        if (p->scale_x.s < FX_ONE) {
            s32 t = v - G_ADULT_GROW_STEP_10;
            p->scale_x.s = t + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_100);
            if (work->step_cnt_a.s < 5) {
                fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            }
            p = &F5_PTR_GET(work->parts, GAdultPart)[2];
            if ((p->tint_rgb.u & BYTE_MASK) != S8_SIGN_BIT) {
                p->tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p = &F5_PTR_GET(work->parts, GAdultPart)[4];
                p->tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
            }
        } else {
            base[4].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        }
    }

    if (work->timer_a.s >= G_ADULT_EMERGE_TORSO_START) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        p = &base[2];
        p[2].flags.u &= ~G_ADULT_PART_FLAG_NO_DRAW;
        if (p[0].scale_x.s < FX_ONE) {
            p[0].scale_x.s = (u16)p[0].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_70);
            p[1].scale_x.s = (u16)p[1].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_70);
            fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vy = G_ADULT_FX_JITTER_HALF;
            fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G_ADULT_ESP_SLIME_MED, (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, base[2].world_mtx, &fx_ofs);
            fx_ofs.vy = -G_ADULT_FX_JITTER_HALF;
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SLIME_SMALL), (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, base[2].world_mtx, &fx_ofs);
        } else {
            base[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            if (!(work->timer_a.u & 7)) {
                fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SLIME_SMALL), (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, base[2].world_mtx, &fx_ofs);
            }
        }
    }

    if (work->timer_a.s >= G_ADULT_EMERGE_RARM_START) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        p = &base[9];
        if (p[0].scale_y.s < FX_ONE) {
            p[0].scale_y.s += tbl[work->step_cnt_a.s] * 3;
            p[1].scale_y.u += tbl[work->step_cnt_a.s] * 3;
            p[2].scale_y.u += tbl[work->step_cnt_a.s] * 3;
            p[3].scale_y.u += tbl[work->step_cnt_a.s] * 3;
        } else {
            base[9].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[3].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            if ((p[0].tint_rgb.u & BYTE_MASK) != S8_SIGN_BIT) {
                p[0].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p[1].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p[2].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p[3].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
            }
        }
        if (work->step_cnt_a.s < G_ADULT_EMERGE_SLIME_PHASE_END || !(work->timer_a.u & 7)) {
            fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_DRIP) | G_ADULT_ESP_BANK_8, (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, p->world_mtx, &fx_ofs);
        }
    }

    if (work->timer_a.s >= G_ADULT_EMERGE_LARM_START) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        p = &base[13];
        base[13].flags.u &= ~G_ADULT_PART_FLAG_NO_DRAW;
        p[1].flags.u &= ~G_ADULT_PART_FLAG_NO_DRAW;
        p[2].flags.u &= ~G_ADULT_PART_FLAG_NO_DRAW;
        if (p[0].scale_y.s < FX_ONE) {
            p[0].scale_y.s = (u16)p[0].scale_y.s + G_ADULT_GROW_STEP_20 + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_80);
            p[1].scale_y.s = (u16)p[1].scale_y.s + G_ADULT_GROW_STEP_20 + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_80);
            p[2].scale_y.s = (u16)p[2].scale_y.s + G_ADULT_GROW_STEP_20 + ((work->timer_a.u & 1) * G_ADULT_GROW_JITTER_80);
            if (work->timer_a.u & 1) {
                fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            }
        } else {
            base[13].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            if ((p[0].tint_rgb.u & BYTE_MASK) != S8_SIGN_BIT) {
                p[0].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p[1].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                p[2].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
            }
        }
        if (work->step_cnt_a.s < G_ADULT_EMERGE_SLIME_PHASE_END) {
            fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
        }
    }

    if (work->timer_a.s >= 2) {
        GAdultPart *base = F5_PTR_GET(work->parts, GAdultPart);
        p = &base[16];
        if (p[0].scale_y.s < FX_ONE && !(work->ai_flags & G_ADULT_AI_EMERGE_LEG_Y_DONE)) {
            p[0].scale_y.s += tbl[work->step_cnt_a.s] * 3;
            p[1].scale_y.u += tbl[work->step_cnt_a.s] * 3;
            fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_SMALL), (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, base[16].world_mtx, &fx_ofs);
        } else {
            p[0].scale_y.s = FX_ONE;
            p[1].scale_y.u = FX_ONE;
            work->ai_flags |= G_ADULT_AI_EMERGE_LEG_Y_DONE;
            if (work->timer_a.s >= G_ADULT_EMERGE_LEG_TINT_START) {
                if ((p[0].tint_rgb.u & BYTE_MASK) != S8_SIGN_BIT) {
                    p[0].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                    p[1].tint_rgb.u += G_ADULT_TINT_RB_STEP_1;
                }
            }
        }
        if (work->step_cnt_a.s < G_ADULT_EMERGE_SLIME_PHASE_END || !(work->timer_a.u & 7)) {
            fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
        }
        if (p[0].scale_x.s < FX_ONE && !(work->ai_flags & G_ADULT_AI_EMERGE_LEG_XZ_DONE)) {
            p[0].scale_x.s += tbl[work->step_cnt_a.s] * 3;
            p[1].scale_x.u += tbl[work->step_cnt_a.s] * 3;
            p[0].scale_z.u += tbl[work->step_cnt_a.s] * 3;
            p[1].scale_z.u += tbl[work->step_cnt_a.s] * 3;
        } else {
            p[0].scale_x.s = FX_ONE;
            p[1].scale_x.u = FX_ONE;
            p[0].scale_z.u = FX_ONE;
            p[1].scale_z.u = FX_ONE;
            work->ai_flags |= G_ADULT_AI_EMERGE_LEG_XZ_DONE;
            p[0].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
        }
        if (work->timer_a.s >= 2) {
            p = &F5_PTR_GET(work->parts, GAdultPart)[18];
            if (p[0].scale_y.s < FX_ONE && !(work->ai_flags & G_ADULT_AI_EMERGE_TAIL_Y_DONE)) {
                p[0].scale_y.s += tbl[work->step_cnt_a.s] * 3;
                p[1].scale_y.u += tbl[work->step_cnt_a.s] * 3;
                p[2].scale_y.u += tbl[work->step_cnt_a.s] * 3;
                p[3].scale_y.u += tbl[work->step_cnt_a.s] * 3;
                p[4].scale_y.u += tbl[work->step_cnt_a.s] * 3;
                fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            } else {
                p[0].scale_y.s = FX_ONE;
                p[1].scale_y.u = FX_ONE;
                p[2].scale_y.u = FX_ONE;
                p[3].scale_y.u = FX_ONE;
                p[4].scale_y.u = FX_ONE;
                p[0].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[3].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[4].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                work->ai_flags |= G_ADULT_AI_EMERGE_TAIL_Y_DONE;
            }
            if (work->step_cnt_a.s < G_ADULT_EMERGE_SLIME_PHASE_END || !(work->timer_a.u & 7)) {
                fx_ofs.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                fx_ofs.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
            }
            if (p[0].scale_x.s < FX_ONE && !(work->ai_flags & G_ADULT_AI_EMERGE_TAIL_XZ_DONE)) {
                p[0].scale_x.s = (u16)p[0].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_20);
                p[1].scale_x.s = (u16)p[1].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[2].scale_x.s = (u16)p[2].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[3].scale_x.s = (u16)p[3].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[4].scale_x.s = (u16)p[4].scale_x.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[0].scale_z.s = (u16)p[0].scale_z.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_20);
                p[1].scale_z.s = (u16)p[1].scale_z.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[2].scale_z.s = (u16)p[2].scale_z.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[3].scale_z.s = (u16)p[3].scale_z.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
                p[4].scale_z.s = (u16)p[4].scale_z.s + G_ADULT_GROW_STEP_10 + ((work->timer_a.u & 1) * G_ADULT_GROW_STEP_10);
            } else {
                p[0].scale_x.s = FX_ONE;
                p[1].scale_x.u = FX_ONE;
                p[2].scale_x.u = FX_ONE;
                p[3].scale_x.u = FX_ONE;
                p[4].scale_x.u = FX_ONE;
                p[0].scale_z.u = FX_ONE;
                p[1].scale_z.u = FX_ONE;
                p[2].scale_z.u = FX_ONE;
                p[3].scale_z.u = FX_ONE;
                p[4].scale_z.u = FX_ONE;
                work->ai_flags |= G_ADULT_AI_EMERGE_TAIL_XZ_DONE;
                p[0].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[1].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[2].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[3].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
                p[4].flags.u &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            }
        }
    }
}

void g_adult_backstep_think(GAdultChaseActor *work) {
    s32 pad[14];
    u32 dist = work->target_dist;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(work, ((GAdultChaseGameState *)g_game_state)->pl_pos_x, ((GAdultChaseGameState *)g_game_state)->pl_pos_z, G_ADULT_BACKSTEP_BACK_CONE);
    r2 = actor_calc_turn_step_xz(work, ((GAdultChaseGameState *)g_game_state)->pl_pos_x, ((GAdultChaseGameState *)g_game_state)->pl_pos_z, G_ADULT_SWIPE_CONE);
    if ((s16)actor_calc_turn_step_xz(work, ((GAdultChaseGameState *)g_game_state)->pl_pos_x, ((GAdultChaseGameState *)g_game_state)->pl_pos_z, ANGLE_90) != 0) {
        work->attack_timer += 2;
    }
    if (r1 != 0 && dist < G_ADULT_BACKSTEP_TURN_DIST && work->attack_timer >= G_ADULT_BACKSTEP_TURN_TICKS) {
        work->routine_word = RE2_RTN_MOVE_2;
    }
    if (r2 == 0 && dist < G_ADULT_SWIPE_DIST && ((GAdultChaseGameState *)g_game_state)->pl_invuln_timer == 0 && work->swipe_cooldown == 0 && work->ai_timer < G_ADULT_BACKSTEP_SWIPE_TIME) {
        work->routine_word = G_ADULT_RTN_SWIPE;
    }
    if (dist > G_ADULT_SWIPE_DIST) {
        work->routine_word = RE2_RTN_MOVE_1;
    }
}

void g_adult_backstep_exec(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u16 next_timer;
    u8 step;

    step = work->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_WALK;
        work->state.bytes.step = 1U;
        work->col_flags &= G_ADULT_COL_FLAG_CLEAR_LOCK;
        work->timer_a.u = (actor_rand_u8() & BIT_MASK_5) + G_ADULT_BACKSTEP_TIME_BASE;
        work->vel_x = G_ADULT_GROW_STEP_10;
        work->vel_z = 0;
    case G_ADULT_ANIM_STEP:
        if (work->vel_x >= G_ADULT_WALK_VEL_FAST) {
            actor_turn_toward_xz(work, ((GAdultTurnGameState *)g_game_state)->pl_pos_x, ((GAdultTurnGameState *)g_game_state)->pl_pos_z, 4);
        }
        if (work->vel_x >= G_ADULT_WALK_VEL_MIN) {
            actor_turn_toward_xz(work, ((GAdultTurnGameState *)g_game_state)->pl_pos_x, ((GAdultTurnGameState *)g_game_state)->pl_pos_z, 4);
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_REV_SLOW);
        actor_apply_local_vel_xz(work, ANGLE_180);
        next_timer = work->timer_a.u - 1;
        work->timer_a.u = next_timer;
        if ((s16)next_timer == -1) {
            work->state.word = RE2_RTN_MOVE_1;
        }
        return;
    }
}

void g_adult_spawn_fire_fx(GAdultWork *work) {
    GAdultPart *parts_a;
    GAdultPart *parts_b;
    GAdultPart *parts_c;
    GAdultPart *parts_d;

    parts_a = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_a[2].world_mtx, 0);
    parts_b = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_b[0].world_mtx, 0);
    parts_c = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_c[5].world_mtx, 0);
    parts_d = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_d[16].world_mtx, 0);
}

void g_adult_spawn_acid_fx(GAdultWork *work) {
    GAdultPart *parts_a;
    GAdultPart *parts_b;
    GAdultPart *parts_c;
    GAdultPart *parts_d;

    parts_a = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_a[2].world_mtx, 0);
    parts_b = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_b[0].world_mtx, 0);
    parts_c = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_c[5].world_mtx, 0);
    parts_d = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_d[16].world_mtx, 0);
}

void g_adult_spawn_grenade_fx(GAdultWork *work) {
    GAdultPart *parts_a;
    GAdultPart *parts_b;
    GAdultPart *parts_c;
    GAdultPart *parts_d;
    GAdultPart *parts_e;
    GAdultPart *parts_f;

    parts_a = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_a[2].world_mtx, 0);
    parts_b = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_13E8) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_b[0].world_mtx, 0);
    parts_c = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_c[16].world_mtx, 0);
    parts_d = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_d[2].world_mtx, 0);
    parts_e = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_e[0].world_mtx, 0);
    parts_f = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SLIME_SMALL) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_f[13].world_mtx, 0);
}

void g_adult_spawn_rocket_fx(GAdultWork *work) {
    GAdultPart *parts_a;
    GAdultPart *parts_j;
    GAdultPart *parts_k;
    GAdultPart *parts_b;
    GAdultPart *parts_c;
    GAdultPart *parts_d;
    GAdultPart *parts_e;
    GAdultPart *parts_f;
    GAdultPart *parts_g;
    GAdultPart *parts_h;
    GAdultPart *parts_i;

    parts_a = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_3328) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_a[2].world_mtx, 0);
    parts_b = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_3E58) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_b[0].world_mtx, 0);
    parts_c = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_3328) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_c[16].world_mtx, 0);
    parts_d = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_2770) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_d[10].world_mtx, 0);
    parts_e = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_e[3].world_mtx, 0);
    parts_f = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_2770) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_f[9].world_mtx, 0);
    parts_g = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_2770) | G_ADULT_ESP_FIRE_BANK, work->rot_y.s, parts_g[5].world_mtx, 0);
    parts_h = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_h[2].world_mtx, 0);
    parts_i = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_i[0].world_mtx, 0);
    parts_j = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_j[13].world_mtx, 0);
    parts_k = F5_PTR_GET(work->parts, GAdultPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, parts_k[9].world_mtx, 0);
}

void g_adult_spawn_spark_fx(GAdultEmbryoActor *work, u8 spawn_smoke) {
    GAdultVec3s sv;
    GAdultSpitPart *p3;

    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = (s16)(G_ADULT_SPARK_HIGH_Y_OFS - (actor_rand_u8() & BYTE_MASK));
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[0].world_mat, &sv);
    }
    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[0].world_mat, &sv);
    }
    p3 = F5_PTR_GET(work->parts, GAdultSpitPart);
    sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    sv.y = (s16)(G_ADULT_SPARK_HIGH_Y_OFS - (actor_rand_u8() & BYTE_MASK));
    sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_SPARK_MID) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p3[1].world_mat, &sv);
    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_SPARK_MID) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[1].world_mat, &sv);
    }
    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_SIZE_13E8) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[9].world_mat, &sv);
    }
    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_SIZE_13E8) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[5].world_mat, &sv);
    }
    {
        GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
        sv.x = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.y = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        sv.z = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G_ADULT_ESP_SIZE_13E8) | G_ADULT_ESP_SPARK_BANK, work->cdir_y, p[3].world_mat, &sv);
    }

    if (spawn_smoke) {
        {
            GAdultSpitPart *p = F5_PTR_GET(work->parts, GAdultSpitPart);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->cdir_y, p[2].world_mat, NULL);
        }
        p3 = F5_PTR_GET(work->parts, GAdultSpitPart);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_ACID_BANK, work->cdir_y, p3[0].world_mat, NULL);
    }
}

void g_adult_update_blood_spray(GAdultDeathActor *work) {

    GAdultDeathVec v1;
    GAdultDeathVec v2;
    GAdultDeathVec v3;
    GAdultDeathMatrix mtx;
    s16 ang;

    switch (work->acid_timer) {
    case G_ADULT_BLOOD_IDLE:
        break;
    case G_ADULT_BLOOD_INIT:
        work->acid_timer = 2;
        work->death_phase = 0;
        work->death_timer = actor_atan2_xz((s16)work->pos_x, (s16)work->pos_z, (s16)((GAdultDeathGameState *)g_game_state)->pl_pos_x, (s16)((GAdultDeathGameState *)g_game_state)->pl_pos_z);
    case G_ADULT_BLOOD_EMIT:
        v1.vx = 0;
        ang = work->death_timer;
        v1.vy = ang;
        v1.vz = 0;
        gte_rot_matrix_yxz(&v1, &mtx);

        v1.vx = -(work->death_phase * G_ADULT_SPRAY_STEP_DIST) - G_ADULT_SPRAY_STEP_DIST;
        v1.vy = G_ADULT_SPRAY_STEP_DIST;
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);

        v1.vx = -G_ADULT_SPRAY_STEP_DIST;
        v1.vy = 0;
        v1.vz = 0;
        gte_apply_matrix_sv_asm(&mtx, &v1, &v3);

        {
            GAdultDeathPart *p = F5_PTR_GET(work->parts, GAdultDeathPart);
            v1.vx = work->pos_x + v2.vx;
            v1.vy = p->world_y;
            v1.vz = work->pos_z + v2.vz;
        }
        {
            s32 t = G_ADULT_SPRAY_SCALE_BASE - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((t - work->death_phase * G_ADULT_SPRAY_SCALE_DECAY) | G_ADULT_ESP_BANK_9, ang, &k_gte_identity_mtx, &v1);
        }

        work->death_phase++;
        v1.vx = work->pos_x + v2.vx + v3.vx - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        v1.vz = work->pos_z + v2.vz + v3.vz - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = G_ADULT_SPRAY_SCALE_BASE - (r1 & BYTE_MASK);
            esp_spawn_basic(hi | (t - work->death_phase * G_ADULT_SPRAY_SCALE_DECAY), ang, &k_gte_identity_mtx, &v1);
        }

        if (work->death_phase == 1) {
            esp_spawn_basic(G_ADULT_ESP_SPRAY_SPLASH, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &v1);
        }

        work->death_phase++;
        v1.vx = work->pos_x + v2.vx + (v3.vx << 1);
        v1.vz = work->pos_z + v2.vz + (v3.vz << 1);
        {
            s32 t = G_ADULT_SPRAY_SCALE_BASE - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((t - work->death_phase * G_ADULT_SPRAY_SCALE_DECAY) | G_ADULT_ESP_BANK_9, ang, &k_gte_identity_mtx, &v1);
        }

        work->death_phase++;
        v1.vx = work->pos_x + v2.vx + v3.vx * 3 - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        v1.vz = work->pos_z + v2.vz + v3.vz * 3 - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = G_ADULT_SPRAY_SCALE_BASE - (r1 & BYTE_MASK);
            esp_spawn_basic(hi | (t - work->death_phase * G_ADULT_SPRAY_SCALE_DECAY), ang, &k_gte_identity_mtx, &v1);
        }

        if (work->death_phase++ >= G_ADULT_SPRAY_MAX_STEPS) {
            work->acid_timer = 0;
        }
        break;
    }
}

void g_adult_damage(GAdultDmgActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    GAdultDmgVec sv;
    MATRIX mat;

    if (work->routine_word.b.b2 == 0) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6);
        g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN);
        if (work->routine_word.b.b1 != WPN_FLAMETHROWER) {
            GAdultPart *p = &((GAdultPart *)F5_PTR_GET(work->parts, u8))[1];
            s32 ang = actor_atan2_xz(work->pos_x_lo, work->pos_z_lo, ((GAdultDmgGameState *)g_game_state)->s18000.pl_pos_x.h.lo, ((GAdultDmgGameState *)g_game_state)->s18000.pl_pos_z.h.lo);
            sv.vx = 0;
            sv.vy = ang;
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            gte_rot_matrix_yxz(&sv, &mat);
            sv.vx = G_ADULT_HIT_FX_RAD_BODY;
            sv.vy = 0;
            if (work->hit_part_idx == 0) {
                sv.vx = G_ADULT_HIT_FX_RAD_HEAD;
                sv.vy = G_ADULT_FX_Y_OFS_200;
            }
            gte_apply_matrix_sv_asm(&mat, &sv, &sv);
            sv.vx += p->world_x.half.lo;
            sv.vy += p->world_y.half.lo;
            sv.vz += p->world_z.half.lo;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_BANK_9, (s16)ang, &k_gte_identity_mtx, &sv);
            if (k_g_adult_weapon_dmg_tbl[work->routine_word.b.b1 - 1].b0 >= 4) {
                sv.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G_ADULT_FX_JITTER_HALF;
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_BANK_8, (s16)ang, &k_gte_identity_mtx, &sv);
            }
            if (!(actor_rand_u8() & 3)) {
                esp_spawn_basic(G_ADULT_ESP_BLOOD_EXTRA_A, (s16)ang, &k_gte_identity_mtx, &sv);
                esp_spawn_basic(G_ADULT_ESP_BLOOD_EXTRA_B, (s16)(ang - (((actor_rand_u8() & BYTE_MASK) * 4) - ANGLE_45)), &k_gte_identity_mtx, &sv);
            }
        }
        if (work->flinch_accum != 0) {
            work->flinch_accum -= k_g_adult_weapon_dmg_tbl[work->routine_word.b.b1 - 1].b1;
            if (work->flinch_accum <= 0) {
                work->flinch_accum = 1;
            }
            work->cdir_y -= G_ADULT_ARM_HIT_YAW_OFS;
            {
                s16 chk = actor_calc_turn_step_xz(work, ((GAdultDmgGameState *)g_game_state)->s18000.pl_pos_x.w, ((GAdultDmgGameState *)g_game_state)->s18000.pl_pos_z.w, G_ADULT_ARM_HIT_CONE);
                work->cdir_y += G_ADULT_ARM_HIT_YAW_OFS;
                if (chk == 0 && work->flinch_accum == 1) {
                    work->flinch_accum = 0;
                }
            }
        }
        if (work->routine_word.b.b1 == WPN_GRENADE_EXPL) {
            g_adult_spawn_grenade_fx((GAdultWork *)work);
        }
        if (work->routine_word.b.b1 == WPN_ROCKET_LAUNCHER) {
            g_adult_spawn_rocket_fx((GAdultWork *)work);
        }
        if (work->routine_word.b.b1 == WPN_GRENADE_FLAME) {
            g_adult_spawn_fire_fx((GAdultWork *)work);
        }
        if (work->routine_word.b.b1 == WPN_GRENADE_ACID) {
            g_adult_spawn_acid_fx((GAdultWork *)work);
        }
        if (work->routine_word.b.b1 == WPN_SPARK_SHOT) {
            g_adult_spawn_spark_fx((GAdultEmbryoActor *)work, 1);
        }
        if (work->routine_word.b.b1 == WPN_FLAMETHROWER && work->guard_count == 0) {
            g_adult_spawn_fire_fx((GAdultWork *)work);
            work->guard_count = G_ADULT_FLAME_GUARD_CD;
        }
        if ((u32)(work->routine_word.b.b1 - WPN_MAGNUM) < 2U && work->acid_timer == 0) {
            work->acid_timer = 1;
        }
        work->arm_flags &= ~G_ADULT_AI_FLAG_TURNING;
        if (work->damage_stage != 0) {
            work->routine_word.w = work->saved_state;
            if (work->routine_word.b.b0 != RE2_ROUTINE_DAMAGE) {
                g_adult_move((GAdultWork *)work, anim_bank_a, anim_bank_b);
                return;
            }
            if ((work->arm_flags & G_ADULT_AI_FLAG_FLINCHING) && work->flinch_accum == 0) {
                work->flinch_accum = 1;
            }
        }
    }
    if (work->flinch_accum == 0) {
        g_adult_arm_sever_react((GAdultWork *)work, anim_bank_a, anim_bank_b);
        return;
    }
    F5_FPTR_GET(k_g_adult_damage_react_tbl[work->routine_word.b.b1 - 1][work->hit_part_idx], GAdultReact3Fn)(work, anim_bank_a, anim_bank_b);
}

void g_adult_arm_sever_react(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    GAdultFlinchVec blood_ofs;

    work->flinch_timer.u |= G_ADULT_FLINCH_SEVER_BITS;
    switch (work->state.bytes.step) {
    case G_ADULT_SEVER_INIT: {
        GAdultPart *p = F5_PTR_GET(work->parts, GAdultPart);
        work->anim_cmd.word = G_ADULT_ANIM_SEVER_RECOIL;
        work->state.bytes.step = 1;
        work->ai_flags |= 1;
        p[9].flags.s |= G_ADULT_PART_FLAG_DETACH;
        work->col_flags &= G_ADULT_COL_FLAG_CLEAR_LOCK;
        work->ai_flags |= G_ADULT_AI_FLAG_ARM_SEVERED;
    }
    case G_ADULT_SEVER_RECOIL:
        if (work->anim_cmd.bytes.frame == G_ADULT_SEVER_RUMBLE_FRAME) {
            pad_rumble_add_large(8, G_ADULT_RUMBLE_SEVER_PWR, 0);
        }
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_MED) != 0) {
            GAdultPart *p = F5_PTR_GET(work->parts, GAdultPart);
            work->state.bytes.step = 2;
            p[10].flags.s |= G_ADULT_PART_FLAG_HIDDEN_LIMB;
            p[11].flags.s |= G_ADULT_PART_FLAG_HIDDEN_LIMB;
            p[12].flags.s |= G_ADULT_PART_FLAG_HIDDEN_LIMB;
            work->anim_cmd.word = G_ADULT_ANIM_SEVER_THRASH;
            work->timer_a.u = G_ADULT_SEVER_THRASH_TIME;
            work->step_cnt_b.u = 0;
        }
        actor_apply_local_vel_xz(work, 0);
        {
            GAdultPart *p = F5_PTR_GET(work->parts, GAdultPart);
            gte_mul_matrix0_asm(p[1].world_mtx, p[9].local.raw, p[9].world_mtx);
        }
        break;
    case G_ADULT_SEVER_THRASH:
        if ((s8)(--work->step_cnt_b.s) == -1) {
            work->step_cnt_b.u = (actor_rand_u8() & 1) + 1;
            work->timer_b.s = G_ADULT_THRASH_ROT_HALF - (actor_rand_u8() & BIT_MASK_6);
            work->vel_x = G_ADULT_THRASH_POS_HALF - (actor_rand_u8() & BIT_MASK_5);
            work->vel_z = G_ADULT_THRASH_POS_HALF - (actor_rand_u8() & BIT_MASK_5);
        }
        work->rot_y.u += work->timer_b.u;
        work->pos_x += work->vel_x;
        work->pos_z += work->vel_z;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_MED);
        if ((s16)(--work->timer_a.s) == -1) {
            work->state.bytes.step = 3;
            F5_PTR_GET(work->parts, GAdultPart)[9].blood_drip_timer = INVALID_IDX_U8;
        }
        if (!(work->timer_a.u & 3)) {
            GAdultPart *p = F5_PTR_GET(work->parts, GAdultPart);
            GAdultPart *q = &p[9];
            s32 r;
            r = (actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF;
            blood_ofs.vx = q->local.mtx.tx.half.lo - r;
            r = (actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF;
            blood_ofs.vy = q->local.mtx.ty.half.lo - r;
            r = (actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF;
            blood_ofs.vz = q->local.mtx.tz.half.lo - r;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | G_ADULT_ESP_STUMP_BLOOD, (s16)(work->rot_y.u - ANGLE_90), p[1].world_mtx, &blood_ofs);
        }
        break;
    case G_ADULT_SEVER_REGROW_INIT:
        work->anim_cmd.word = G_ADULT_ANIM_SEVER_REGROW;
        work->state.bytes.step = 4;
    case G_ADULT_SEVER_REGROW_ANIM:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_MED) != 0) {
            work->state.bytes.step = 5;
            work->anim_cmd.word = G_ADULT_ANIM_SEVER_RECOVER;
        }
        break;
    case G_ADULT_SEVER_RECOVER:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_MED) != 0) {
            work->state.word = RE2_RTN_MOVE_1;
            work->arm_hp = 6;
            work->flinch_timer.u &= BIT_MASK_7;
            work->ai_flags &= G_ADULT_AI_FLAG_ARM_SEVERED_CLR;
        }
        break;
    }
    if (!(work->anim_cmd.bytes.frame & BIT_MASK_4)) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6U);
        g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U);
    }
}

void g_adult_update_severed_arm(GAdultArmActor *work, GAdultArmPart *arm_part) {

    GAdultArmVec sv;
    s32 i;
    GAdultArmPart *p;

    if (work->arm_flags & 1) {
        arm_part->be_flg |= G_ADULT_PART_FLAG_DETACH;
        work->arm_flags = (work->arm_flags | 2) & G_ADULT_AI_CLEAR_SEVER_TRIG;
        arm_part->stain_a0 = 0;
    }

    if (work->arm_flags & 2) {
        s32 *pos = arm_part->world_mat.t;
        p = &F5_PTR_GET(work->parts, GAdultArmPart)[1];
        switch (arm_part->stain_a0) {
        case G_ADULT_ARM_GIB_INIT:
            arm_part->stain_a0 = 1;
            arm_part->gib_vel_y = G_ADULT_ARM_GIB_INIT_VEL_Y;
            arm_part->gib_bounce_cnt = 4;
            arm_part->gib_state = 0;
            sv.vx = arm_part->ofs_x_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
            sv.vy = arm_part->ofs_y_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
            sv.vz = arm_part->ofs_z_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
            esp_spawn_basic(G_ADULT_ESP_SEVER_BURST, (s16)(work->cdir_y - ANGLE_90), &p->world_mat, &sv);
        case G_ADULT_ARM_GIB_FALL_BOUNCE:
            if (++arm_part->gib_state < G_ADULT_ARM_GIB_BLEED_FRAMES && !(arm_part->gib_state & 3)) {
                sv.vx = arm_part->ofs_x_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
                sv.vy = arm_part->ofs_y_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
                sv.vz = arm_part->ofs_z_lo - ((actor_rand_u8() & BIT_MASK_7) - G_ADULT_FX_JITTER_HALF);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_BANK_8, (s16)(work->cdir_y - ANGLE_90), &p->world_mat, &sv);
                sv.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                sv.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                sv.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_BANK_8, 0, &arm_part->world_mat, &sv);
            }
            pos[1] += (arm_part->gib_vel_y += G_ADULT_ARM_GIB_GRAVITY);
            if (work->ground_y - G_ADULT_FX_Y_OFS_200 < pos[1]) {
                pos[1] = work->ground_y - G_ADULT_FX_Y_OFS_200;
                arm_part->gib_bounce_cnt--;
                arm_part->gib_vel_y *= -1;
                arm_part->gib_vel_y >>= 1;
                sv.vx = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                sv.vy = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                sv.vz = G_ADULT_FX_JITTER_HALF - (actor_rand_u8() & BIT_MASK_7);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | G_ADULT_ESP_SLIME_MED, 0, &arm_part->world_mat, &sv);
                if (arm_part->gib_bounce_cnt == 0) {
                    arm_part->stain_a0 = 2;
                }
            }
            break;
        case G_ADULT_ARM_GIB_MELT_INIT:
            arm_part->stain_a0 = 3;
            for (i = 4; i != 0; i--) {
                p = &arm_part[i] - 1;
                p->be_flg |= G_ADULT_PART_FLAG_MELT_SCALE;
                p->scale_x = FX_ONE;
                p->scale_y = FX_ONE;
                p->scale_z = FX_ONE;
            }
            arm_part->gib_vel_y = 0;
        case G_ADULT_ARM_GIB_MELT_SHRINK:
            arm_part->gib_vel_y++;
            pos[1] += 2;
            for (i = 4; i != 0; i--) {
                p = &arm_part[i] - 1;
                p->be_flg |= G_ADULT_PART_FLAG_MELT_SCALE;
                p->scale_x += G_ADULT_ARM_MELT_XZ_STEP;
                p->scale_y -= G_ADULT_ARM_MELT_Y_STEP;
                p->scale_z += G_ADULT_ARM_MELT_XZ_STEP;
                p->tint_color.w += G_ADULT_TINT_RB_DEC_1;
            }
            if (!(arm_part->gib_vel_y & 1)) {
                sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_MELT_BUBBLE) | G_ADULT_ESP_BANK_8, 0, &arm_part[(actor_rand_u8() & 1) + 1].world_mat, &sv);
            }
            if (arm_part->scale_y < G_ADULT_ARM_MELT_Y_STEP) {
                arm_part->stain_a0 = 4;
            }
            break;
        case G_ADULT_ARM_GIB_FADE_INIT:
            for (i = 4; i != 0; i--) {
                p = &arm_part[i] - 1;
#if defined(__mips__) || defined(_MIPS_SZPTR)
                ((void (*)(void *, s32))mirror_post_pass_noop)(&p->part_id, 1);
#else
                mirror_post_pass_noop();
#endif
                p->part_id |= 2;
                p->tint_color.w -= G_ADULT_TINT_GREEN_INIT_DEC;
            }
            arm_part->stain_a0 = 5;
        case G_ADULT_ARM_GIB_FADE_OUT:
            if (arm_part->tint_color.b.b3 != 0) {
                for (i = 4; i != 0; i--) {
                    p = &arm_part[i] - 1;
                    p->tint_color.w += G_ADULT_TINT_RB_DEC_1;
                }
            }
            if (arm_part->tint_color.w & G_ADULT_TINT_GREEN_MASK) {
                for (i = 4; i != 0; i--) {
                    p = &arm_part[i] - 1;
                    p->tint_color.w -= G_ADULT_TINT_GREEN_STEP;
                }
            } else {
                arm_part->stain_a0 = 6;
            }
            break;
        case G_ADULT_ARM_REGROW_SETUP:
            for (i = 4; i != 0; i--) {
                p = &arm_part[i] - 1;
                p->part_id &= ~2;
                p->be_flg &= ~G_ADULT_PART_FLAG_MELT_SCALE;
                p->be_flg |= G_ADULT_PART_FLAG_SCALE_ROOT;
                p->be_flg &= ~G_ADULT_PART_FLAG_DETACH;
                p->be_flg &= ~G_ADULT_PART_FLAG_HIDDEN_LIMB;
                if (i != 1) {
                    p->be_flg |= G_ADULT_PART_FLAG_SCALE_CHILD;
                }
                p->tint_color.w = G_ADULT_TINT_REGROW_GREEN;
                p->scale_x = FX_ONE;
                p->scale_y = 0;
                p->scale_z = FX_ONE;
            }
            arm_part->stain_a0 = 7;
            arm_part->gib_vel_y = 0;
        case G_ADULT_ARM_REGROW_WAIT:
            if (arm_part->gib_vel_y == INVALID_IDX_U8) {
                arm_part->stain_a0 = 8;
                arm_part->gib_bounce_cnt = 4;
                arm_part->gib_vel_y = 0;
                arm_part->gib_state = 1;
                arm_part->gib_timer = 0;
            }
            break;
        case G_ADULT_ARM_REGROW_GROW:
            if (!(++arm_part->gib_vel_y & 3)) {
                sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_SMALL) | G_ADULT_ESP_BANK_8, (s16)(work->cdir_y - ANGLE_90), &arm_part->world_mat, &sv);
                sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_DRIP) | G_ADULT_ESP_BANK_11, (s16)(work->cdir_y - ANGLE_90), &arm_part->world_mat, &sv);
            }
            if (arm_part->gib_vel_y >= G_ADULT_ARM_REGROW_TINT_FRAME && arm_part->tint_color.b.b3 != S8_SIGN_BIT) {
                p = arm_part;
                for (i = 4; i != 0; i--) {
                    p->tint_color.w += G_ADULT_TINT_RB_STEP_8;
                    p++;
                }
            }
            p = &arm_part[arm_part->gib_bounce_cnt] - 1;
            p->scale_y += G_ADULT_ARM_REGROW_STEP + (arm_part->gib_state * G_ADULT_ARM_REGROW_PULSE);
            arm_part->gib_state *= -1;
            if (p->scale_y >= G_ADULT_SCALE_FULL_OVER) {
                p->scale_y = FX_ONE;
                p->be_flg &= ~G_ADULT_PART_FLAG_SCALE_ROOT;
                p[1].be_flg &= ~G_ADULT_PART_FLAG_SCALE_CHILD;
                arm_part->gib_bounce_cnt--;
                work->arm_fx_timer = 0;
                if (arm_part->gib_bounce_cnt == 0) {
                    arm_part->stain_a0 = 9;
                }
            }
            break;
        case G_ADULT_ARM_REGROW_DONE:
            break;
        }
    }
}

void g_adult_damage_flinch(GAdultFlinchActor *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 pad[10];
    GAdultFlinchPart *p;

    work->damage_stage |= G_ADULT_FLINCH_ARMOR_BITS;
    switch (work->routine_word.b.b2) {
    case G_ADULT_ANIM_INIT:
        p = F5_PTR_GET(work->parts, GAdultFlinchPart);
        work->anim_state.w = G_ADULT_ANIM_FLINCH;
        work->routine_word.b.b2 = 1;
        work->ai_timer = 0;
        work->ik_flg &= G_ADULT_COL_FLAG_CLEAR_LOCK;
        work->cdir_y += p->rot_y;
        p->rot_y = 0;
        work->arm_flags |= G_ADULT_AI_FLAG_FLINCHING;
    case G_ADULT_ANIM_STEP:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_FAST) != 0) {
            work->routine_word.w = RE2_RTN_MOVE_1;
            work->damage_stage &= BIT_MASK_7;
            p = &F5_PTR_GET(work->parts, GAdultFlinchPart)[2];
            p[0].be_flg &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            p[1].be_flg &= ~G_ADULT_PART_FLAG_SCALE_CHAIN;
            work->arm_flags &= G_ADULT_AI_FLAG_FLINCHING_CLEAR;
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
    if ((work->anim_state.b.frame & BIT_MASK_4) == 0) {
        g_g_adult_eye_uv_target_x = 3 - (actor_rand_u8() & BYTE_MASK) % 6U;
        g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - (actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U;
    }
}

void g_adult_damage_flinch_heavy(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 pad[2];

    work->flinch_timer.u |= G_ADULT_FLINCH_ARMOR_BITS;
    switch (work->state.bytes.step) {
    case G_ADULT_HEAVY_FLINCH_INIT: {
        GAdultPart *p = F5_PTR_GET(work->parts, GAdultPart);
        work->state.bytes.step = 1;
        work->anim_cmd.word = G_ADULT_ANIM_FLINCH;
        work->col_flags &= G_ADULT_COL_FLAG_CLEAR_LOCK;
        work->rot_y.u += p->rot.axis.y.u;
        p->rot.axis.y.u = 0;
        if (work->state.bytes.sub.u == WPN_ROCKET_LAUNCHER) {
            g_adult_spawn_acid_fx(work);
        }
        work->ai_flags |= G_ADULT_AI_FLAG_FLINCHING;
    }
    case G_ADULT_HEAVY_FLINCH_STAGGER:
        if (work->state.bytes.sub.u == WPN_SPARK_SHOT) {
            if (!(work->anim_cmd.bytes.frame & 3)) {
                g_adult_spawn_spark_fx((GAdultEmbryoActor *)work, 0);
            }
        }
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_FAST) != 0) {
            GAdultPart *p1, *p2, *p3, *p4;
            work->anim_cmd.word = G_ADULT_ANIM_ROAR;
            work->state.bytes.step = 2;
            work->col_flags &= G_ADULT_COL_FLAG_CLEAR_LOCK;
            p1 = F5_PTR_GET(work->parts, GAdultPart);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_BLOOD_HIT) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, p1[9].world_mtx, 0);
            p2 = F5_PTR_GET(work->parts, GAdultPart);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1FA0) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, p2[13].world_mtx, 0);
            p3 = F5_PTR_GET(work->parts, GAdultPart);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, p3[3].world_mtx, 0);
            p4 = F5_PTR_GET(work->parts, GAdultPart);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G_ADULT_ESP_SIZE_1000) | G_ADULT_ESP_ACID_BANK, work->rot_y.s, p4[1].world_mtx, 0);
            if (work->state.bytes.sub.u == WPN_SPARK_SHOT) {
                g_adult_spawn_spark_fx((GAdultEmbryoActor *)work, 1);
            }
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    case G_ADULT_HEAVY_FLINCH_ROAR:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            work->state.word = RE2_RTN_MOVE_1;
            work->flinch_timer.u &= BIT_MASK_7;
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
    if (!(work->anim_cmd.bytes.frame & 3)) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6U);
        g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U);
    }
}

void g_adult_die(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->ai_flags & G_ADULT_AI_FLAG_TURNING) {
        work->hp = 0;
        work->state.word = work->saved_state;
        g_adult_move(work, anim_bank_a, anim_bank_b);
        return;
    }
    g_adult_die_melt(work, anim_bank_a, anim_bank_b);
}

void g_adult_die_melt(GAdultWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    GAdultKillVec fx_ofs;
    s16 tbl[8] = G_ADULT_MELT_PULSE_CURVE_INIT;
    GAdultShadowSlot *p208 = F5_PTR_GET(work->shadow_slot, GAdultShadowSlot);
    GAdultPart *p;
    s32 cnt;

    switch (work->state.bytes.step) {
    case G_ADULT_DIE_INIT:
        actor_set_defeated_flag(work);
        work->anim_cmd.word = G_ADULT_ANIM_DIE_FALL;
        if (work->ai_flags & G_ADULT_AI_FLAG_ARM_SEVERED) {
            work->anim_cmd.bytes.frame = G_ADULT_DIE_SEVERED_START_FRAME;
            actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        }
        work->state.bytes.step = 1;
        work->step_cnt_b.s = 0;
        work->invuln_timer.u |= S8_SIGN_BIT;
        if (work->ai_flags & 2) {
            work->ai_flags &= ~2;
            work->step_cnt_b.s = 1;
        }
        if (work->state.bytes.sub.u == WPN_GRENADE_EXPL) {
            g_adult_spawn_grenade_fx(work);
        }
        if (work->state.bytes.sub.u == WPN_ROCKET_LAUNCHER) {
            g_adult_spawn_rocket_fx(work);
        }
        if (work->state.bytes.sub.u == WPN_GRENADE_FLAME) {
            g_adult_spawn_fire_fx(work);
        }
        if (work->state.bytes.sub.u == WPN_GRENADE_ACID) {
            g_adult_spawn_acid_fx(work);
        }
        if (work->state.bytes.sub.u == WPN_SPARK_SHOT) {
            g_adult_spawn_spark_fx((GAdultEmbryoActor *)work, 1);
        }
        if ((u32)(work->state.bytes.sub.u - WPN_MAGNUM) < 2U && work->acid_flag.u == 0) {
            work->acid_flag.u = 1;
        }
        if (work->state.bytes.sub.u == WPN_FLAMETHROWER) {
            g_adult_spawn_fire_fx(work);
        }
        work->ai_flags |= G_ADULT_AI_FLAG_NO_HEAD_IK;
    case G_ADULT_DIE_COLLAPSE:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW) != 0) {
            s32 i;
            work->state.bytes.step = 2;
            work->anim_cmd.word = G_ADULT_ANIM_DIE_MELT_A;
            work->timer_a.s = 0;
            work->step_cnt_a.s = (actor_rand_u8() & BIT_MASK_5) + 8;
            p = F5_PTR_GET(work->parts, GAdultPart);
            cnt = G_ADULT_PART_COUNT;
            i = 0;
            do {
                if (work->step_cnt_b.s == 0 || (u32)(i - 9) >= 4U) {
                    p->flags.u |= G_ADULT_PART_FLAG_MELT_SCALE;
                    p->scale_x.s = FX_ONE;
                    p->scale_y.s = FX_ONE;
                    p->scale_z.s = FX_ONE;
                }
                i++;
                p++;
            } while (--cnt != 0);
            F5_PTR_GET(work->parts, GAdultPart)[1].flags.u &= ~G_ADULT_PART_FLAG_MELT_SCALE;
            work->step_cnt_b.s = -1;
            sndmgr_queue_actor_sfx(G_ADULT_SFX_MELT, work);
        }
        actor_apply_local_vel_xz(work, 0);
        if (!(work->anim_cmd.bytes.frame & BIT_MASK_4)) {
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6U);
            g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U);
        }
        if (work->anim_cmd.bytes.frame == G_ADULT_DIE_THUD_FRAME) {
            pad_rumble_add_large(8, G_ADULT_RUMBLE_SEVER_PWR, 5);
        }
        break;
    case G_ADULT_DIE_MELT_BODY:
        skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_SLOW);
        if (work->col_cyl[0].width_x.u >= G_ADULT_MELT_COL_MIN_U) {
            work->col_cyl[0].width_x.u -= 6;
            work->col_cyl[0].width_z.u -= 6;
            work->col_cyl[0].radius_x.u -= 6;
            work->col_cyl[0].radius_z.u -= 6;
            work->col_cyl[1].width_x.u -= 3;
            work->col_cyl[1].width_z.u -= 3;
            work->col_cyl[1].radius_x.u -= 3;
            work->col_cyl[1].radius_z.u -= 3;
            work->col_cyl[2].width_x.u -= 3;
            work->col_cyl[2].width_z.u -= 3;
            work->col_cyl[2].radius_x.u -= 3;
            work->col_cyl[2].radius_z.u -= 3;
        }
        if (work->timer_a.s == G_ADULT_DIE_MELT_B_TICK) {
            work->anim_cmd.word = G_ADULT_ANIM_DIE_MELT_B;
        }
        if (work->timer_a.s == G_ADULT_DIE_MELT_C_TICK) {
            work->anim_cmd.word = G_ADULT_ANIM_DIE_MELT_C;
        }
        p = F5_PTR_GET(work->parts, GAdultPart);
        if (p->scale_y.s >= G_ADULT_MELT_SCALE_MIN) {
            cnt = G_ADULT_PART_COUNT;
            do {
                if (p->scale_y.s >= G_ADULT_MELT_SCALE_MIN) {
                    p->scale_y.s -= 7;
                    p->scale_x.u -= 4;
                    p->scale_z.u -= 4;
                }
                p++;
            } while (--cnt != 0);
        }
        p = &F5_PTR_GET(work->parts, GAdultPart)[1];
        F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.u += G_ADULT_MELT_WEIGHT_STEP;
        if (work->step_cnt_a.s == 0) {
            work->step_cnt_b.s = 0;
            work->step_cnt_a.s = (actor_rand_u8() & BIT_MASK_5) + G_ADULT_MELT_PULSE_BASE;
        } else {
            work->step_cnt_a.s -= 1;
        }
        {
            u8 idx = work->step_cnt_b.u;
            if (idx != INVALID_IDX_U8) {
                F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.u -= tbl[(s8)idx] * 2;
                work->step_cnt_b.s += 1;
                if (work->step_cnt_b.s >= 8) {
                    work->step_cnt_b.s = -1;
                }
            }
        }
        if ((p208->color_rgba & G_ADULT_RGBA_RED_MASK) != G_ADULT_RGBA_RED_MIN) {
            p208->color_rgba -= G_ADULT_RGBA_RED_STEP;
            p208->color_rgba += G_ADULT_RGBA_GA_STEP;
            p208->radius_x += 5;
            p208->radius_z += 5;
        }
        if (F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.s >= G_ADULT_SCALE_FULL_OVER) {
            F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.u = FX_ONE;
            work->state.bytes.step = 3;
        }
        if ((s16)(work->timer_a.s % 3) == 0) {
            if ((p[0].tint_rgb.u & BYTE_MASK) != G_ADULT_MELT_TINT_B_MIN) {
                p[0].tint_rgb.u += G_ADULT_TINT_RB_DEC_1;
            }
            if ((p[0].tint_rgb.u & G_ADULT_TINT_GREEN_MASK) != G_ADULT_MELT_TINT_G_MIN) {
                p[0].tint_rgb.u -= G_ADULT_TINT_GREEN_STEP;
            }
            if ((p[1].tint_rgb.u & BYTE_MASK) != G_ADULT_MELT_TINT_B_MIN) {
                p[1].tint_rgb.u += G_ADULT_TINT_RB_DEC_1;
            }
            if ((p[1].tint_rgb.u & G_ADULT_TINT_GREEN_MASK) != G_ADULT_MELT_TINT_G_MIN) {
                p[1].tint_rgb.u -= G_ADULT_TINT_GREEN_STEP;
            }
            if ((p[3].tint_rgb.u & BYTE_MASK) != G_ADULT_MELT_TINT_B_MIN) {
                p[3].tint_rgb.u += G_ADULT_TINT_RB_DEC_1;
            }
            if ((p[3].tint_rgb.u & G_ADULT_TINT_GREEN_MASK) != G_ADULT_MELT_TINT_G_MIN) {
                p[3].tint_rgb.u -= G_ADULT_TINT_GREEN_STEP;
            }
            fx_ofs.vx = ANGLE_90 - ((actor_rand_u8() & BYTE_MASK) * 8);
            fx_ofs.vy = -G_ADULT_FX_Y_OFS_200;
            fx_ofs.vz = ANGLE_90 - ((actor_rand_u8() & BYTE_MASK) * 8);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G_ADULT_ESP_SLIME_DRIP) | G_ADULT_ESP_BANK_9, (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP, p->world_mtx, &fx_ofs);
        }
        work->timer_a.s += 1;
        if ((F5_PTR_ADDR(work) << 1) & 1U) {
            work->timer_a.s = 0;
        }
        if (!(work->anim_cmd.bytes.frame & 7)) {
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & BYTE_MASK) % 6U);
            g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_Y_MAX - ((actor_rand_u8() & BYTE_MASK) % G_ADULT_EYE_UV_Y_SPAN_U);
        }
        break;
    case G_ADULT_DIE_SPAWN_EMBRYOS: {
        s32 n;
        s16 cnt16;
        u16 tmp;
        work->flags |= BE_FLAG_VISIBLE;
        p = F5_PTR_GET(work->parts, GAdultPart);
        cnt = G_ADULT_PART_COUNT;
        do {
            p->flags.s = 0;
            p++;
        } while (--cnt != 0);
        F5_PTR_GET(work->parts, GAdultPart)[1].flags.s = 1;
        n = 4 - ((GAdultKillGameState *)g_game_state)->s18000.enemy_count;
        if (n < 0) {
            cnt16 = 0;
        } else {
            cnt16 = n;
        }
        while (--cnt16 != -1) {
            GAdultWork *e = (GAdultWork *)em_mgr_spawn_enemy(EM_ID_G_EMBRYO);
            e->pos_x = work->pos_x;
            e->pos_y = work->pos_y;
            e->pos_z = work->pos_z;
            e->rot_y.s = (actor_rand_u8() & BYTE_MASK) * G_ADULT_ESP_RAND_YAW_STEP;
            e->status_flags.s = 3;
        }
        work->state.bytes.step = 4;
        work->timer_a.s = G_ADULT_CORPSE_PULSE_TIME;
        {
            u16 *melt_ptr = &F5_PTR_GET(F5_PTR_GET(work->parts, GAdultPart)[1].morph, GAdultMorphCtrl)->melt_weight.u;
            tmp = *melt_ptr;
        }
        g_g_adult_eye_uv_target_x = 0;
        g_g_adult_eye_uv_target_y = G_ADULT_EYE_UV_DEAD_Y;
        work->timer_b.u = tmp;
    }
    case G_ADULT_DIE_CORPSE_PULSE: {
        u8 idx;
        p = &F5_PTR_GET(work->parts, GAdultPart)[1];
        if (work->step_cnt_a.s == 0) {
            work->step_cnt_b.s = 0;
            work->step_cnt_a.s = (actor_rand_u8() & BIT_MASK_6) + G_ADULT_CORPSE_PULSE_DELAY_BASE;
        } else {
            work->step_cnt_a.s -= 1;
        }
        idx = work->step_cnt_b.u;
        if (idx != INVALID_IDX_U8) {
            F5_PTR_GET(p->morph, GAdultMorphCtrl)->melt_weight.s = work->timer_b.u + tbl[(s8)idx] * 3;
            work->step_cnt_b.s += 1;
            if (work->step_cnt_b.s >= 8) {
                work->step_cnt_b.s = -1;
            }
        }
        work->timer_a.s -= 1;
        if (work->timer_a.s == -1) {
            work->state.bytes.step = 5;
            work->ai_flags &= G_ADULT_AI_FLAG_PULSE_CLEAR;
        }
        break;
    }
    case G_ADULT_DIE_DONE:
        break;
    }
}

void g_adult_event(GAdultWork *work) {
    F5_FPTR_GET(k_g_adult_event_grab_tbl[work->state.bytes.sub.u], GAdultNoArgFn)();
}

void g_adult_stub_a(void) {

}

void g_adult_stub_b(void) {

}

void g_adult_player_grab_update(GAdultWork *pl) {
    F5_FPTR_GET(k_g_adult_event_grab_tbl[pl->state.bytes.sub.u], GAdultNoArgFn)();
}

void g_adult_player_hit_knockback(GAdultWork *pl, s32 anim_bank_a, s32 anim_bank_b) {

    u8 step;

    step = pl->state.bytes.step;
    switch (step) {
    case G_ADULT_ANIM_INIT:
        pl->state.bytes.step = 1U;
        pl->anim_cmd.word = (s32) ((pl->state.bytes.sub.u << G_ADULT_ANIM_ID_SHIFT) + G_ADULT_ANIM_FLAGS_BLEND_3);
        ((GAdultStunGameState *)g_game_state)->status_flg |= G_ADULT_PL_STATUS_HIT_LOCK;
        pl->col_flags = 1;
        pl->invuln_timer.u |= S8_SIGN_BIT;
        if (pl->state.bytes.sub.u == 0) {
            sndmgr_queue_sfx_3d(G_ADULT_SFX3D_PL_HIT_A, &pl->pos_x);
        } else {
            sndmgr_queue_sfx_3d(G_ADULT_SFX3D_PL_HIT_B, &pl->pos_x);
        }

    case G_ADULT_ANIM_STEP:
        actor_extract_anim_root_delta(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_PL_ONCE) != 0) {
            pl->state.word = RE2_RTN_MOVE_0;
            pl->col_flags = 0;
            pl->invuln_timer.u &= BIT_MASK_7;
            ((GAdultStunGameState *)g_game_state)->status_flg &= ~G_ADULT_PL_STATUS_HIT_LOCK;
        }
        actor_apply_local_vel_xz(pl, 0);
        return;
    }
}

void g_adult_player_slam_slide(GAdultStunActor *pl, s32 anim_bank_a, s32 anim_bank_b) {
    switch (pl->routine.bytes.step) {
    case G_ADULT_PL_SLAM_INIT:
        pl->anim_state = G_ADULT_PL_ANIM_SLAM_FLY;
        pl->routine.bytes.step = 1;
        pl->move_spd = G_ADULT_PL_SLAM_VEL_INIT;
        pl->vel_z = 0;
        ((GAdultEndGameState *)g_game_state)->status_flg |= G_ADULT_PL_STATUS_HIT_LOCK;
        pl->ik_flg = 1;
        pl->invuln_timer |= S8_SIGN_BIT;
    case G_ADULT_PL_SLAM_SLIDE_FAST:
        pl->routine.bytes.step += skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_PL_ONCE);
        pl->move_spd -= G_ADULT_PL_SLAM_DECEL_FAST;
        if (pl->move_spd < G_ADULT_PL_SLAM_VEL_MIN) {
            pl->move_spd = G_ADULT_PL_SLAM_VEL_MIN;
        }
        break;
    case G_ADULT_PL_SLAM_LAND_INIT:
        pl->anim_state = G_ADULT_PL_ANIM_SLAM_LAND;
        pl->routine.bytes.step = 3;
    case G_ADULT_PL_SLAM_SLIDE_SLOW:
        pl->routine.bytes.step += skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G_ADULT_SKEL_STEP_PL_ONCE);
        pl->move_spd -= G_ADULT_PL_SLAM_DECEL_SLOW;
        if (pl->move_spd < 0) {
            pl->move_spd = 0;
        }
        break;
    case G_ADULT_PL_SLAM_RECOVER:
        pl->routine.word = RE2_RTN_MOVE_0;
        pl->ik_flg = 1;
        pl->invuln_timer &= BIT_MASK_7;
        ((GAdultEndGameState *)g_game_state)->status_flg &= ~G_ADULT_PL_STATUS_HIT_LOCK;
        break;
    }
    actor_apply_local_vel_xz(pl, ANGLE_180);
}

void g_adult_player_death_update(GAdultWork *pl) {
    F5_FPTR_GET(k_g_adult_pl_death_tbl[pl->state.bytes.sub.u], GAdultNoArgFn)();
}

void g_adult_update_eyeball_uv(s32 work, s32 eye_part) {
    s8 arr1[17] = G_ADULT_EYE_UV_PAD_TBL_A_INIT;
    s8 arr2[13] = G_ADULT_EYE_UV_PAD_TBL_B_INIT;
    s16 old_x, old_y;
    s32 v;

    old_x = g_g_adult_eye_uv_acc_x;
    old_y = g_g_adult_eye_uv_acc_y;

    if (g_g_adult_eye_uv_x > g_g_adult_eye_uv_target_x) {
        g_g_adult_eye_uv_acc_x = -1;
    }
    if (g_g_adult_eye_uv_x < g_g_adult_eye_uv_target_x) {
        g_g_adult_eye_uv_acc_x = 1;
    }
    if (g_g_adult_eye_uv_y > g_g_adult_eye_uv_target_y) {
        g_g_adult_eye_uv_acc_y = -1;
    }
    if (g_g_adult_eye_uv_y < g_g_adult_eye_uv_target_y) {
        g_g_adult_eye_uv_acc_y = 1;
    }
    if (-g_g_adult_eye_uv_acc_x == old_x) {
        g_g_adult_eye_uv_vel_x.val = (g_g_adult_eye_uv_vel_x.val * 2) / 3;
    }
    if (-g_g_adult_eye_uv_acc_y == old_y) {
        g_g_adult_eye_uv_vel_y.val = (g_g_adult_eye_uv_vel_y.val * 2) / 3;
    }
    if (g_g_adult_eye_uv_x == g_g_adult_eye_uv_target_x) {
        v = g_g_adult_eye_uv_vel_x.val;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_g_adult_eye_uv_x = g_g_adult_eye_uv_target_x;
            g_g_adult_eye_uv_acc_x = 0;
            g_g_adult_eye_uv_vel_x.val = 0;
        }
    }
    if (g_g_adult_eye_uv_y == g_g_adult_eye_uv_target_y) {
        v = g_g_adult_eye_uv_vel_y.val;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_g_adult_eye_uv_y = g_g_adult_eye_uv_target_y;
            g_g_adult_eye_uv_acc_y = 0;
            g_g_adult_eye_uv_vel_y.val = 0;
        }
    }
    old_x = g_g_adult_eye_uv_x;
    old_y = g_g_adult_eye_uv_y;
    g_g_adult_eye_uv_vel_x.val += g_g_adult_eye_uv_acc_x;
    g_g_adult_eye_uv_vel_y.val += g_g_adult_eye_uv_acc_y;
    g_g_adult_eye_uv_x += g_g_adult_eye_uv_vel_x.bytes.lo;
    g_g_adult_eye_uv_y += g_g_adult_eye_uv_vel_y.bytes.lo;
    if (g_g_adult_eye_uv_x > 3) {
        g_g_adult_eye_uv_x = 3;
    }
    if (g_g_adult_eye_uv_x < -3) {
        g_g_adult_eye_uv_x = -3;
    }
    if (g_g_adult_eye_uv_y > G_ADULT_EYE_UV_Y_MAX) {
        g_g_adult_eye_uv_y = G_ADULT_EYE_UV_Y_MAX;
    }
    if (g_g_adult_eye_uv_y < -G_ADULT_EYE_UV_Y_MAX) {
        g_g_adult_eye_uv_y = -G_ADULT_EYE_UV_Y_MAX;
    }
    {
        s16 dx = g_g_adult_eye_uv_x - old_x;
        s16 dy = g_g_adult_eye_uv_y - old_y;
        actor_scroll_part_tex_uv(F5_PTR(void, eye_part), dy, dx, g_em_eyeball_tex_slot);
    }
}
