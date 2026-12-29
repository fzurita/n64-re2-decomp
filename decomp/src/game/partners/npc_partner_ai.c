/* game/partners/npc_partner_ai.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* NPC overlay IDs (em_id >= 0x40) */
#define NPC_EM_ID_BASE              0x40
#define NPC_EM_ID_ADA               0x41
#define NPC_EM_ID_ADA_ALT           0x43
#define NPC_EM_ID_SHERRY            0x45
#define NPC_EM_ID_PROP              0x4B
#define NPC_EM_ID_SHERRY_ALT        0x4F

/* Game, room, scenario, costume, and option bitflags */
#define NPC_ROOM_FLAG_ENEMY_PAUSE   0x20000000
#define NPC_ROOM_FLAG_PARTNER_PAUSE 0x40000000
#define NPC_GAME_FLAG_PARTNER_ACTIVE 0x10000000
#define NPC_COMMON_FLAG_PENDANT     0xFF
#define NPC_EX_COSTUME_FLAG_ALT     0xF
#define NPC_SCEN_FLAG_ADA_BADGE     0x50
#define NPC_OPT_GORE_TEX_MASK       0xC

/* NPC status, actor, and part flags */
#define NPC_STATUS_SKIN_INIT        0x80
#define NPC_STATUS_TEX_SWAP_A       0x100
#define NPC_STATUS_TEX_SWAP_A_CLR   0xFEFF
#define NPC_STATUS_TEX_SWAP_B       0x200
#define NPC_STATUS_TEX_SWAP_B_CLR   0xFDFF
#define NPC_STATUS_FADE_INIT_MASK   0x300
#define NPC_STATUS_FADE_INIT_CLR    0xFCFF
#define NPC_STATUS_IS_PARTNER       0x400
#define NPC_STATUS_WEAPON_SWAP      0x800
#define NPC_STATUS_WEAPON_SWAP_CLR  0xF7FF
#define NPC_STATUS_NO_COLLIDE       0x1000
#define NPC_STATUS_CUTSCENE_IDLE    0x4000
#define NPC_STATUS_TACTIC_CLR       0xFF00
#define NPC_TARGET_STATUS_PRONE     0x2000
#define NPC_TARGET_BE_FLAG_LOW      0x04000000
#define NPC_PART_FLAG_PENDANT_IK    0x40
#define NPC_PART_FLAG_HAIR_CHAIN    0x41
#define NPC_PART_FLAG_SKIN_ROOT     0x4000
#define NPC_PART_FLAG_BURST_LOCK    0x8000
#define NPC_PROP_BE_FLAG_INIT       0xA
#define NPC_PROP_SUB_IDLE           0x14
#define NPC_ACTION_FLAG_HEAD_COL    0x92
#define NPC_MOVE_FLAG_BLOCKED       0x8000
#define NPC_AI_SUB_STUCK_BIT        0x80
#define NPC_STUCK_COUNT_THRESH_U    0x3DU

/* Collision, attachment, and visual parameters */
#define NPC_BG_COL_RAD_SHERRY       0x800
#define NPC_BG_COL_RAD_DEFAULT      0x1000
#define NPC_HEAD_COL_SIZE           0x60
#define NPC_HEAD_COL_DEPTH          0x200
#define NPC_HEAD_COL_HEIGHT         0x138
#define NPC_COL_HEIGHT_SCALE        0x12
#define NPC_PARTNER_MAX_HP          200
#define NPC_ADA_EXTRA_PART_X        0x42
#define NPC_ADA_EXTRA_PART_Y        (-0x28E)
#define NPC_SHERRY_PENDANT_Y        (-0x1AD)
#define NPC_CLAIRE_TAIL0_X          (-0x28)
#define NPC_CLAIRE_TAIL0_Y          (-0x170)
#define NPC_CLAIRE_TAIL1_X          (-0x30)
#define NPC_CLAIRE_TAIL1_Y          (-0x20)
#define NPC_CLAIRE_TAIL2_X          (-0x5B)
#define NPC_CLAIRE_TAIL2_Y          0x61
#define NPC_CLAIRE_TAIL3_Y          0x7F
#define NPC_FADE_RGB_INC            0x10101
#define NPC_FADE_RGB_PEAK           0x404040
#define NPC_FADE_RGB_DEC            0xFFFEFEFF
#define NPC_FADE_RGB_MASK           0xFFFFFF

/* Animation speeds, flags, and event bits */
#define NPC_ANIM_SPEED_NORMAL       0x100
#define NPC_ANIM_SPEED_PARTNER      0x200
#define NPC_ANIM_FLAGS_NORMAL       0x700
#define NPC_ANIM_FLAGS_BLEND        0xF00
#define NPC_ANIM_EVT_FOOT_SIDE      0x2000
#define NPC_ANIM_EVT_FOOTSTEP       0x4000

/* Irons / Ben chestburst morph, ESP, and timing constants */
#define NPC_BURST_MORPH_INIT        0x200
#define NPC_BURST_MORPH_STEP_SUB    0x50
#define NPC_BURST_MORPH_HOLD_INC    0x64
#define NPC_BURST_MORPH_HOLD_DEC    0xA0
#define NPC_BURST_MORPH_STEP_BIG    0xC8
#define NPC_BURST_MORPH_OVER_MAX    0x1001
#define NPC_BURST_ESP_X_A           0xC8
#define NPC_BURST_ESP_Y_A           0x190
#define NPC_BURST_ESP_Z             0xC8
#define NPC_BURST_ESP_X_B           0x96
#define NPC_BURST_ESP_X_C           0x64
#define NPC_BURST_ESP_Y_B           0x15E
#define NPC_BURST_ESP_Y_STEP_A      0x1E
#define NPC_BURST_ESP_Y_STEP_B      0x19
#define NPC_BURST_ESP_Z_STEP        0xF
#define NPC_ESP_BURST_SPRAY_B       0x1388
#define NPC_ESP_BURST_BLOOD_A       0x1770
#define NPC_ESP_BURST_SPRAY_A       0x10BB8
#define NPC_ESP_BURST_DRIP          0x20FA0
#define NPC_ESP_BURST_GUSH          0x21770
#define NPC_BURST_FRAME_GUSH_START  0x24
#define NPC_BURST_FRAME_GUSH_START_U 0x24U
#define NPC_BURST_FRAME_TEX_TORSO   0x28
#define NPC_BURST_FRAME_SPRAY_END   0x2A
#define NPC_BURST_FRAME_SPRAY_END_U 0x2AU
#define NPC_BURST_FRAME_TEX_LIMBS   0x32
#define NPC_BURST_FRAME_MORPH_END   0x33
#define NPC_BURST_FRAME_MORPH_END_U 0x33U
#define NPC_BURST_FRAME_GUSH_LAST   0x36
#define NPC_BURST_FRAME_GUSH_END_U  0x37U
#define NPC_BURST_FRAME_EVT_ADV     0x46
#define NPC_BURST_HOLD_INIT         0x96
#define NPC_BURST_HOLD_EVT_TICK     0x82
#define NPC_BURST_HOLD_PULSE1_LO    0x78
#define NPC_BURST_HOLD_PULSE2_LO    0x72
#define NPC_BURST_HOLD_PULSE2_HI    0x77
#define NPC_BURST_HOLD_PULSE3_LO    0x67
#define NPC_BURST_HOLD_PULSE3_HI    0x71
#define NPC_BURST_HOLD_PULSE4_LO    0x61
#define NPC_BURST_HOLD_PULSE4_HI    0x66
#define NPC_BURST_HOLD_DRIP_LO_U    0x74U
#define NPC_BURST_HOLD_DRIP_HI_U    0x8CU

/* Ada partner AI tactic, routine, combat, and movement constants */
#define ADA_TACTIC_EVAL_INTERVAL    0xF
#define ADA_TACTIC_MULTI_FAR_BOTH   0xA
#define ADA_THREAT_SCAN_RANGE       0xBB8
#define ADA_THREAT_SCAN_RANGE_U     0xBB8U
#define ADA_PFLAG_EVADING           0x1000
#define ADA_PFLAG_EVADING_CLR       0xEFFF
#define ADA_PFLAG_GOAL_AND_CHG_CLR  0x7FFC
#define ADA_PFLAG_CHANGED_CLR       0x7FFF
#define ADA_PFLAG_TACTIC_CHANGED    0x8000
#define ADA_RTN_SIDESTEP            0x01030000
#define ADA_RTN_FACE_PLAYER         0x01040000
#define ADA_RTN_AIM_SHOOT           0x01050000
#define ADA_RTN_STOP_IDLE           0x010B0000
#define ADA_RTN_TURN_WALK           0x010C0000
#define ADA_RTN_TURN_RUN            0x010D0000
#define ADA_AIM_PITCH_MASK_CLR      0x1FFF
#define ADA_AIM_PITCH_DOWN          0x2000
#define ADA_AIM_PITCH_LEVEL         0x4000
#define ADA_AIM_PITCH_UP            0x8000
#define ADA_HP_RATIO_CAUTION        2000
#define ADA_HP_RATIO_DANGER         800
#define ADA_DIST_ARRIVED            300
#define ADA_DIST_ARRIVED_U          0x12CU
#define ADA_DIST_TIGHT_FOLLOW       500
#define ADA_DIST_PL_WALK_SIDESTEP   1000
#define ADA_DIST_EVADE_NEAR         1500
#define ADA_DIST_AIM_NEAR           2000
#define ADA_DIST_AIM_NEAR_U         0x7D0U
#define ADA_DIST_AIM_CLOSE          2500
#define ADA_DIST_FOLLOW_WALK        3000
#define ADA_DIST_PL_RUN_SIDESTEP    4000
#define ADA_DIST_FOLLOW_RUN         5000
#define ADA_DIST_FOLLOW_RUN_U       0x1389U
#define ADA_DIST_IDLE_RUN           6000
#define ADA_ELEV_DY_MIN             (-5000)
#define ADA_ELEV_DY_UP_MAX          (-2000)
#define ADA_ELEV_DY_DOWN_MIN        (-500)
#define ADA_ELEV_DY_MAX             2000
#define ADA_EVADE_CONE_ANGLE        1200
#define ADA_STUCK_EVADE_LIMIT       60
#define ADA_STUCK_EVADE_THRESH      0x3D
#define ADA_EVADE_ANGLE_BASE        0x880
#define ADA_WALK_EVADE_FRAMES       30
#define ADA_WALK_EVADE_FRAMES_U     0x1EU
#define ADA_RUN_EVADE_FRAMES        15
#define ADA_RUN_EVADE_FRAMES_U      0xFU
#define ADA_WALK_TURN_SPEED         0x28
#define ADA_RUN_TURN_SPEED          0x38
#define ADA_RUN_EVADE_TURN_SPEED    0x50
#define ADA_FACE_PL_TURN_SPEED      0x50
#define ADA_WALK_STOP_TIMEOUT       60
#define ADA_SLOPE_SLOW_DY           500
#define ADA_SIDESTEP_TURN_STEP      0x60
#define ADA_SIDESTEP_TURN_STEP_U    0x60U
#define ADA_SIDESTEP_TURN_CHECK     0x600000
#define ADA_SIDESTEP_MAX_STEPS      0x79
#define ADA_SIDESTEP_DEFAULT_TURN   0x80
#define ADA_SIDESTEP_TIMER_INIT     0x3C

typedef struct {
    u8 pad0[0x19A60];
    u32 room_flags;
    u8 pad19A64[0x2D8];
    F5_PTR_CELL(void) partner_actor;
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
    F5_PTR_CELL(NpcIronsCopyParts) parts;
} NpcIronsCopyActor;
typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x15E8];
    Mat32 dst;
} NpcBenCopyParts;
typedef struct {
    u8 pad[0x234];
    F5_PTR_CELL(NpcBenCopyParts) parts;
} NpcBenCopyActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
} NpcInitGameView;
typedef struct {
    u8 pad0[0x4C];
    u8 shadow_anchor[0xE4];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_half_x;
    s16 col_half_y;
    s16 col_half_z;
    u8 pad_13C[0x3C];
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
    F5_PTR_CELL(NpcInitColPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) lock_target;
    F5_PTR_CELL(void) hit_col_ptr;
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
    F5_PTR_CELL(NpcIronsMorphData) morph_data;
    u8 pad124[8];
    s32 parent_part;
    u8 pad130[0x48];
} NpcIronsPart;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x88];
    F5_PTR_CELL(NpcIronsPart) parts;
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
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0x12C - 0x68];
    F5_PTR_CELL(void) parent_part;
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
typedef void (*NpcRenderCbFn)(void);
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
    F5_PTR_CELL(NpcAdaPartsBuf) parts;
    u8 pad238[0x1C];
    F5_PTR_CELL(void) hit_col_ptr;
    u8 pad258[4];
    u8 action_flags;
    u8 pad25D[0x2A0 - 0x25D];
    F5_FPTR_CELL(NpcRenderCbFn) pre_render_cb;
    F5_FPTR_CELL(NpcRenderCbFn) post_render_cb;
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
    F5_PTR_CELL(NpcBenMorphData) morph_data;
    u8 pad124[8];
    s32 parent_part;
    u8 pad130[0x48];
} NpcBenPart;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x88];
    F5_PTR_CELL(NpcBenPart) parts;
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
    u8 pad60[4];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xC4];
    F5_PTR_CELL(void) parent_part;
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
    F5_PTR_CELL(NpcSherryPartsBuf) parts;
    u8 pad238[0x1C];
    F5_PTR_CELL(void) hit_col_ptr;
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
    F5_PTR_CELL(NpcShadowWork) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(NpcFadePart) parts;
} NpcFadeActor;
typedef struct {
    u8 pad[0x18284];
    s32 heap_cur;
} NpcPropInitGameView;
typedef void (*NpcUpdateHandlerFn)(NpcUpdateActor *);
typedef struct {
    u8 pad[0x19E80];
    F5_FPTR_CELL(NpcUpdateHandlerFn) npc_handler_ptrs[28];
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
    F5_PTR_CELL(NpcIronsBloodyPart) parts;
} NpcIronsBloodyActor;
typedef struct {
    u8 pad[0x21962];
    u8 opt_flags;
} NpcGoreSwapGameView;
typedef struct {
    u8 pad[0x234];
    F5_PTR_CELL(NpcIronsPart) parts;
} NpcGoreSwapActor;
typedef struct {
    u8 pad_00[4];
    u8 routine;
    u8 r_no_1;
    u8 r_no_2;
} NpcRoutineView;
typedef struct {
    u8 pad_00[0x20];
    s32 local_ty;
} NpcPropPart;
typedef struct {
    s32 be_flag;
    s8 routine;
    s8 r_no_1;
    u8 pad_06[0x22E];
    F5_PTR_CELL(NpcPropPart) parts;
    u8 pad_238[0x24];
    s8 action_flags;
    s8 aim_part_idx;
} NpcPropInitActor;
typedef struct {
    s32 be_flag;
    u8 pad_04[0x18];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad_28[0x32];
    s16 rot_y;
    u8 pad_5C[0xD4];
    s16 attach_ofs_x;
    s16 attach_ofs_y;
    u8 pad_134[0x44];
} NpcPonytailPart;
typedef struct {
    u8 pad_00[0x234];
    F5_PTR_CELL(NpcPonytailPart) parts;
} NpcClaireInitActor;
typedef struct {
    u8 pad_00[8];
    u8 em_id;
    u8 pad_09[5];
    u16 move_flags;
    u8 pad_10[0x2AF];
    u8 ai_sub_id;
    u8 pad_2C0[6];
    u8 shoot_cooldown;
} NpcPartnerDispatchActor;
typedef struct {
    u8 pad_00[4];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 r_no_2;
            u8 b3;
        } b;
    } routine;
    u8 pad_08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    u16 rot_y;
    u8 pad_68[0x18E];
    u16 turn_step;
    u8 pad_1F8[0xE];
    s8 step_cnt;
} AdaSidestepTurnActor;
typedef struct {
    u8 pad_00[4];
    s32 routine;
} AdaFacePlayerActor;
typedef struct {
    u8 pad_00[6];
    u8 r_no_2;
    u8 pad_07[0x1E3];
    u8 anim_blend;
    u8 pad_1EB[0x31];
    s32 goal_x;
    s32 goal_z;
} AdaGunCombatActor;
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
    F5_PTR_CELL(NpcIronsBurstMorph) morph_data;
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
    F5_PTR_CELL(Part178) parts;
} NpcIronsBurstActor;
typedef struct {
    u8 pad0[6];
    u8 r_no_2;
} NpcBurstEventActor;
typedef struct {
    u8 pad0[0x19D44];
    F5_PTR_CELL(NpcBurstEventActor) event_actor;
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
    F5_PTR_CELL(NpcBenBurstMorph) morph_data;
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
    F5_PTR_CELL(NpcBenBurstPart) parts;
} NpcBenBurstActor;
typedef struct {
    u8 pad_0[0x19D44];
    F5_PTR_CELL(NpcBenBurstActor) event_actor;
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
    F5_PTR_CELL(void) hit_col_ptr;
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
    F5_PTR_CELL(NpcFollowActor) partner_actor;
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
    F5_PTR_CELL(struct AdaElevatedTargetActor) lock_target;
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
    F5_PTR_CELL(struct AdaElevatedPairActor) lock_target;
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
    F5_PTR_CELL(void) lock_target;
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
    F5_PTR_CELL(struct AdaCloseElevatedActor) lock_target;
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
    F5_PTR_CELL(s32) anim_event_ptr;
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
    F5_PTR_CELL(s32) anim_event_ptr;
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
    F5_PTR_CELL(s32) anim_event_ptr;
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
    F5_PTR_CELL(u32) anim_event_ptr;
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
    F5_PTR_CELL(u32) anim_event_ptr;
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
    F5_PTR_CELL(s32) anim_event_ptr;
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
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad5[4];
    s32 goal_x;
    s32 goal_z;
} AdaTurnActor;

typedef void (*k_npcai_main_state_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_npcai_main_state_table_PcFn) k_npcai_main_state_table[];
typedef void (*k_npcai_post_update_table_PcFn)(void *);
extern F5_FPTR_CELL(k_npcai_post_update_table_PcFn) k_npcai_post_update_table[];
extern s32 g_common_flags;
extern s32 g_ex_costume_event_flags;
extern const Arr28 k_npc_init_scale_table;
extern const Arr2x28u k_npc_init_speed_table;
extern const Arr2x28s k_npc_init_radius_table;
typedef void (*k_npcai_init_actor_table_PcFn)(NpcInitActor *);
extern F5_FPTR_CELL(k_npcai_init_actor_table_PcFn) k_npcai_init_actor_table[];
extern s32 g_player_actor;
extern s32 g_scenario_flags;
extern Pair2 k_npcai_fade_part_pairs[];
extern s32 g_npcai_fade_prim_alpha;
typedef s32 (*NpcStateFn)();
extern F5_FPTR_CELL(NpcStateFn) k_npcai_damage_state_table[];
extern F5_FPTR_CELL(NpcStateFn) k_npcai_death_state_table[];
extern F5_FPTR_CELL(NpcStateFn) k_npcai_dead_loop_state_table[];
typedef s32 (*k_npcai_special_event_table_PcFn)(NpcSpecialEventActor *, s32, s32);
extern F5_FPTR_CELL(k_npcai_special_event_table_PcFn) k_npcai_special_event_table[][8];
extern NpcFollowOffsetEntry k_npcai_follow_goal_offsets[];
typedef void (*k_adaai_tactic_dispatch_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_adaai_tactic_dispatch_table_PcFn) k_adaai_tactic_dispatch_table[];
extern u8 k_adaai_tactic_flags_table[];
extern u8 g_partner_ai_tactic_eval_timer;
typedef void (*k_adaai_act_no_enemy_table_PcFn)(AdaNoEnemyActor *);
extern F5_FPTR_CELL(k_adaai_act_no_enemy_table_PcFn) k_adaai_act_no_enemy_table[];
typedef void (*k_adaai_act_one_near_front_table_PcFn)(AdaOneNearFrontActor *);
extern F5_FPTR_CELL(k_adaai_act_one_near_front_table_PcFn) k_adaai_act_one_near_front_table[];
typedef void (*k_adaai_act_one_far_pl_front_table_PcFn)(AdaOneFarFrontActor *);
extern F5_FPTR_CELL(k_adaai_act_one_far_pl_front_table_PcFn) k_adaai_act_one_far_pl_front_table[];
extern F5_FPTR_CELL(Fn1) k_adaai_act_one_near_back_table[];
typedef void (*k_adaai_act_one_far_pl_back_table_PcFn)(void *);
extern F5_FPTR_CELL(k_adaai_act_one_far_pl_back_table_PcFn) k_adaai_act_one_far_pl_back_table[];
typedef void (*k_adaai_act_multi_near_front_table_PcFn)(AdaMultiNearFrontActor *);
extern F5_FPTR_CELL(k_adaai_act_multi_near_front_table_PcFn) k_adaai_act_multi_near_front_table[];
typedef void (*k_adaai_act_multi_far_pl_front_table_PcFn)(AdaMultiFarFrontActor *);
extern F5_FPTR_CELL(k_adaai_act_multi_far_pl_front_table_PcFn) k_adaai_act_multi_far_pl_front_table[];
extern F5_FPTR_CELL(Fn1) k_adaai_act_multi_near_back_table[];
typedef void (*k_adaai_act_multi_far_pl_back_table_PcFn)(void *);
extern F5_FPTR_CELL(k_adaai_act_multi_far_pl_back_table_PcFn) k_adaai_act_multi_far_pl_back_table[];
typedef void (*k_adaai_act_multi_near_both_table_PcFn)(AdaMultiNearBothActor *);
extern F5_FPTR_CELL(k_adaai_act_multi_near_both_table_PcFn) k_adaai_act_multi_near_both_table[];
typedef void (*k_adaai_act_multi_far_pl_both_table_PcFn)(AdaMultiFarBothActor *);
extern F5_FPTR_CELL(k_adaai_act_multi_far_pl_both_table_PcFn) k_adaai_act_multi_far_pl_both_table[];
extern u16 g_partner_ai_second_enemy_dist;
extern u16 g_partner_ai_nearest_dists;
extern u8 k_adaai_enemy_class_table[];
typedef void (*k_adaai_idle_cautious_aim_table_PcFn)(void *, u16);
extern F5_FPTR_CELL(k_adaai_idle_cautious_aim_table_PcFn) k_adaai_idle_cautious_aim_table[];
typedef void (*k_adaai_idle_alert_aim_table_PcFn)(AdaIdleAlertActor *, u16);
extern F5_FPTR_CELL(k_adaai_idle_alert_aim_table_PcFn) k_adaai_idle_alert_aim_table[];
extern AdaIdleAnimIdTbl k_partner_idle_anim_ids;
typedef void (*k_adaai_walk_evade_aim_table_PcFn)(void *, u16);
extern F5_FPTR_CELL(k_adaai_walk_evade_aim_table_PcFn) k_adaai_walk_evade_aim_table[];
extern AdaRunAnimIdTbl k_partner_run_anim_ids;
extern Byte3 k_partner_sidestep_anim_ids;
typedef void (*k_adaai_aim_substate_table_PcFn)(void *);
extern F5_FPTR_CELL(k_adaai_aim_substate_table_PcFn) k_adaai_aim_substate_table[];

extern void ik_update_head_look_at(void *, s32);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void ik_update_coat_tail_part(void *);
extern void ik_update_hair_chain_all(void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void *skin_init_torso_limb_joints(NpcAdaInitActor *, void *);
extern void partner_ai_pre_render_hook(void *);
extern void partner_ai_post_render_noop(void);
extern void mirror_post_pass_noop(void);
extern s32 skin_init_passthrough(s32, s32);
extern void skin_draw_with_mirror_check(void *);
extern s32 gte_sqrt_u32(s32);
extern s32 blk_path_update_enemy_route(NpcFollowActor *, Vec32 *, s32, s32);
extern u8 blk_path_find_zone_at_pos(s32, s32);
extern u32 partner_ai_pick_closer_offset(s32, s32, s32, SVec4 *);
extern void sherryai_eval_tactics_and_run(void *, s32, s32);
extern void partner_ai_scan_nearest_enemies(void *);
extern u32 partner_ai_classify_threat_state(void *, s32);
extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void partner_gun_dispatch_state(void *, s32, s32);
void npcai_update_fade_parts(NpcFadeActor *actor);
void npcai_kendo_clear_flag(NpcIronsInitActor *actor);
void npcai_irons_alt_bloody_swap(NpcIronsBloodyActor *actor);
void npcai_ben_bloody_tex_swap(NpcIronsInitActor *actor);
void npcai_annette_bloody_tex_swap(NpcIronsInitActor *actor);
void npcai_marvin_bloody_tex_swap(NpcIronsInitActor *actor);
void npcai_irons_gore_tex_swap(NpcGoreSwapActor *actor);
void npcai_ada_tex_swap_flag100(NpcIronsInitActor *actor);
void npcai_ada_tex_swap_flag200(NpcIronsInitActor *actor);
void npcai_update_follow_goal(NpcFollowActor *actor);
void adaai_eval_tactics_and_run(AdaTacticEvalActor *actor, s32 anim_table, s32 anim_data);

extern F5_FPTR_CELL(Fn3) k_partner_ai_anim_state_table[];
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u8 actor_is_target_in_front(void *, void *);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 bitflag_test(void *, s32);
extern s32 col_em_check_climb_drop(void *);
extern s32 esp_spawn_basic(s32, s16, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void *partner_ai_pick_alternate_enemy(void *, void *);
extern void *partner_ai_pick_best_front_enemy(void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern u8 g_game_state[];
extern F5_PTR_CELL(void) g_partner_ai_nearest_enemies;
extern F5_PTR_CELL(void) g_partner_ai_second_enemy_ptr;
extern const u8 k_partner_walk_anim_ids[];

void npcai_update_actor(NpcUpdateActor *actor) {

    u8 pad[24];
    npcai_update_follow_goal((NpcFollowActor *)actor);
    if (actor == F5_PTR_GET(((NpcUpdateGameView *)g_game_state)->partner_actor, void)) {
        if (((NpcUpdateGameView *)g_game_state)->room_flags & NPC_ROOM_FLAG_PARTNER_PAUSE) {
            return;
        }
    } else {
        if (((NpcUpdateGameView *)g_game_state)->room_flags & NPC_ROOM_FLAG_ENEMY_PAUSE) {
            return;
        }
    }
    F5_FPTR_GET(k_npcai_main_state_table[actor->routine], k_npcai_main_state_table_PcFn)(actor, actor->anim_table, actor->anim_data);
    ik_update_head_look_at(actor, actor->rot_y);
    F5_FPTR_GET(k_npcai_post_update_table[actor->em_id - NPC_EM_ID_BASE], k_npcai_post_update_table_PcFn)(actor);
    col_resolve_actor_all(actor);
    if (actor->em_id == NPC_EM_ID_SHERRY || actor->em_id == NPC_EM_ID_SHERRY_ALT) {
        col_check_actor_bg(actor, NPC_BG_COL_RAD_SHERRY);
    } else {
        col_check_actor_bg(actor, NPC_BG_COL_RAD_DEFAULT);
    }
}

void npcai_post_irons_copy_part(NpcIronsCopyActor *actor) {
    NpcIronsCopyParts *p = F5_PTR_GET(actor->parts, NpcIronsCopyParts);
    p->dst = p->src;
}

void npcai_post_irons_alt(void *actor) {
    npcai_irons_alt_bloody_swap(actor);
}

void npcai_post_ada_swap_part(NpcAdaInitActor *actor, void *unused_ctx) {
    u16 status_flags;
    PartCopy *src;
    PartCopy *dst;
    NpcAdaPartsBuf *parts;

    (void)unused_ctx;
    status_flags = actor->status_flags;
    if (status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = F5_PTR_GET(actor->parts, NpcAdaPartsBuf);
        actor->status_flags = (u16)(status_flags & NPC_STATUS_WEAPON_SWAP_CLR);
        src = &parts->part_weapon;
        dst = &parts->part_hand_r;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts->part_hand_r.be_flag = 1;
        parts->part_weapon.be_flag = 0;
    }
    npcai_ada_tex_swap_flag100((NpcIronsInitActor *)actor);
    npcai_ada_tex_swap_flag200((NpcIronsInitActor *)actor);
}

void npcai_post_ben_copy_part(NpcBenCopyActor *actor) {
    NpcBenCopyParts *p = F5_PTR_GET(actor->parts, NpcBenCopyParts);
    p->dst = p->src;
    npcai_ben_bloody_tex_swap((NpcIronsInitActor *)actor);
}

void npcai_post_sherry_pendant(void *actor) {

    if (bitflag_test(&g_common_flags, NPC_COMMON_FLAG_PENDANT) != 0) {
        ik_update_coat_tail_part(actor);
    }
}

void npcai_post_annette(void *actor) {
    npcai_annette_bloody_tex_swap(actor);
}

void npcai_post_marvin(void *actor) {
    npcai_marvin_bloody_tex_swap(actor);
}

void npcai_post_kendo(void *actor) {
    npcai_kendo_clear_flag(actor);
}

void npcai_post_fade_npc(void *actor) {
    npcai_update_fade_parts(actor);
}

void npcai_post_prop_noop(void) {

}

void npcai_post_leon_tex_swap(NpcIronsInitActor *actor) {

    u16 status_flags;

    if ((bitflag_test(&g_ex_costume_event_flags, 5) == 0) && (bitflag_test(&g_ex_costume_event_flags, NPC_EX_COSTUME_FLAG_ALT) == 0)) {
        status_flags = actor->status_flags;
        if (status_flags & NPC_STATUS_TEX_SWAP_A) {
            actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
            t64rq_bind_secondary_tex_variant(actor, F5_PTR_GET(actor->parts, NpcIronsPart), 1);
        }
    }
}

void npcai_post_claire_hair(void *actor) {
    ik_update_hair_chain_all(actor);
}

void npcai_post_static_noop(void) {

}

void npcai_init_actor(NpcInitActor *e, s32 anim_table, s32 anim_data) {


    Arr28 t1 = k_npc_init_scale_table;
    Arr2x28u t2 = k_npc_init_speed_table;
    Arr2x28s t3 = k_npc_init_radius_table;
    u16 hp;

    e->routine.w = RE2_RTN_MOVE_0;
    hp = t1.v[e->em_id - NPC_EM_ID_BASE];
    e->dmg_scale_c = 0;
    e->dmg_scale_b = 0;
    e->aux_timer = 0;
    e->dmg_scale_a = 0;
    e->invuln_flags = 0;
    F5_PTR_SET(e->lock_target, void, e);
    F5_PTR_SET(e->hit_col_ptr, void, e);
    e->anim_state = 0;
    e->init_scale = hp;
    skelanim_step_euler_keyframe(e, F5_PTR(void, anim_table), F5_PTR(void, anim_data), NPC_ANIM_SPEED_NORMAL);
    if (e->em_id != NPC_EM_ID_PROP) {
        NpcInitColPart *sub;
        e->aim_part_idx = 8;
        e->action_flags = 0;
        sub = &F5_PTR_GET(e->parts, NpcInitColPart)[8];
        sub->col_ofs_z = NPC_HEAD_COL_SIZE;
        sub->col_half_x = NPC_HEAD_COL_SIZE;
        sub->col_half_y = NPC_HEAD_COL_DEPTH;
        sub->col_ofs_x = 0;
        sub->col_ofs_y = 0;
        sub->col_half_z = NPC_HEAD_COL_HEIGHT;
        e->action_flags |= NPC_ACTION_FLAG_HEAD_COL;
    }
    e->ai_param = 1;
    e->col_ofs_x = 0;
    {
        s32 w = t2.v[0][e->em_id - NPC_EM_ID_BASE];
        e->col_ofs_y = 0;
        e->col_ofs_z = -w * NPC_COL_HEIGHT_SCALE;
    }
    e->col_half_x = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_half_z = t2.v[0][e->em_id - NPC_EM_ID_BASE] * NPC_COL_HEIGHT_SCALE;
    e->col_half_y = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_rx = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_rz = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    shadow_alloc_slot(e->shadow_slot, 0, t3.v[0][e->em_id - NPC_EM_ID_BASE] | (t3.v[1][e->em_id - NPC_EM_ID_BASE] << 16), 0, F5_PTR_GET(e->parts, NpcInitColPart)->shadow_anchor);
    e->status_flags |= NPC_STATUS_NO_COLLIDE;
    if (e->status_flags & NPC_STATUS_IS_PARTNER) {
        ((NpcInitGameView *)g_game_state)->game_flags |= NPC_GAME_FLAG_PARTNER_ACTIVE;
        e->status_flags &= ~NPC_STATUS_NO_COLLIDE;
    } else {
        e->status_flags |= NPC_STATUS_CUTSCENE_IDLE;
        e->hp = -1;
        e->max_hp = -1;
        if (e->em_id == NPC_EM_ID_ADA || e->em_id == NPC_EM_ID_ADA_ALT || e->em_id == NPC_EM_ID_SHERRY || e->em_id == NPC_EM_ID_SHERRY_ALT) {
            ((NpcInitGameView *)g_game_state)->game_flags &= ~NPC_GAME_FLAG_PARTNER_ACTIVE;
        }
    }
    if (e->status_flags & NPC_STATUS_CUTSCENE_IDLE) {
        e->routine.b.b0 = RE2_ROUTINE_FALL;
        e->routine.b.b1 = 6;
    }
    F5_FPTR_GET(k_npcai_init_actor_table[e->em_id - NPC_EM_ID_BASE], k_npcai_init_actor_table_PcFn)(e);
}

void npcai_init_irons(NpcIronsInitActor *actor) {

    NpcIronsPart *p;

    F5_PTR_GET(actor->parts, NpcIronsPart)[15].be_flag = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        NpcIronsPart *base = F5_PTR_GET(actor->parts, NpcIronsPart);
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
        NpcIronsPart *base = F5_PTR_GET(actor->parts, NpcIronsPart);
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
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[9], 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[10], 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[12], 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[13], 0);
    p = &F5_PTR_GET(actor->parts, NpcIronsPart)[0];
    F5_PTR_GET(p->morph_data, NpcIronsMorphData)->morph_weight = 0;
    morph_anim_eval_part_and_bones(actor, p);
    p = &F5_PTR_GET(actor->parts, NpcIronsPart)[16];
    F5_PTR_GET(p->morph_data, NpcIronsMorphData)->morph_weight = 0;
    morph_anim_eval_part_and_bones(actor, p);
    if (actor->status_flags & NPC_STATUS_TEX_SWAP_B) {
        if (((NpcIronsInitGameView *)g_game_state)->opt_flags & 8) {
            p = &F5_PTR_GET(actor->parts, NpcIronsPart)[0];
            F5_PTR_GET(p->morph_data, NpcIronsMorphData)->morph_weight = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
            {
                NpcIronsPart *base = F5_PTR_GET(actor->parts, NpcIronsPart);
                base[16].be_flag |= 1;
                p = &base[16];
                F5_PTR_GET(p->morph_data, NpcIronsMorphData)->morph_weight = FX_ONE;
                morph_anim_eval_part_and_bones(actor, p);
            }
        }
        npcai_irons_gore_tex_swap((NpcGoreSwapActor *)actor);
    }
}

void npcai_init_irons_alt(NpcAdaInitActor *actor) {
    PartCopy *src;
    NpcAdaPartsBuf *parts;
    PartCopy *dst;

    F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->part_weapon.be_flag = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = F5_PTR_GET(actor->parts, NpcAdaPartsBuf);
        src = &parts->part_weapon;
        dst = &parts->part_hand_r;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts->part_weapon.be_flag = 0;
        parts->part_hand_r.be_flag = 1;
    }
}

void npcai_init_ada(NpcAdaInitActor *actor) {

    u8 *s;
    u8 *p;

    if (actor->status_flags & NPC_STATUS_IS_PARTNER) {
        actor->status_flags |= NPC_STATUS_WEAPON_SWAP;
    }
    F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->part_weapon.be_flag = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        NpcAdaPartsBuf *v = F5_PTR_GET(actor->parts, NpcAdaPartsBuf);
        actor->status_flags &= ~NPC_STATUS_WEAPON_SWAP;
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
    p = (u8 *)&F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->part_extra;
    s = (u8 *)F5_PTR_GET(actor->parts, NpcAdaPartsBuf);
    ((NpcAdaPartsBuf *)s)->part_extra.be_flag = 0;
    F5_PTR_SET(((NpcAdaExtraPart *)p)->parent_mtx, void, ((NpcAdaPartsBuf *)s)->world_mtx);
    ((NpcAdaExtraPart *)p)->local_tx = NPC_ADA_EXTRA_PART_X;
    F5_PTR_SET(((NpcAdaExtraPart *)p)->parent_part, void, s);
    ((NpcAdaExtraPart *)p)->local_ty = NPC_ADA_EXTRA_PART_Y;
    ((NpcAdaExtraPart *)p)->local_tz = 0;
    ((NpcAdaExtraPart *)p)->rot_x = 0;
    ((NpcAdaExtraPart *)p)->rot_y = 0;
    ((NpcAdaExtraPart *)p)->rot_z = 0;
    ((NpcAdaExtraPart *)p)->attach_ofs_x = 0;
    ((NpcAdaExtraPart *)p)->attach_ofs_y = 0;
    if (bitflag_test(&g_scenario_flags, NPC_SCEN_FLAG_ADA_BADGE) != 0) {
        ((NpcAdaPartsBuf *)s)->part_extra.be_flag = 1;
    }
    F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->be_flag |= NPC_PART_FLAG_SKIN_ROOT;
    F5_FPTR_SET(actor->pre_render_cb, NpcRenderCbFn, (NpcRenderCbFn)partner_ai_pre_render_hook);
    F5_FPTR_SET(actor->post_render_cb, NpcRenderCbFn, partner_ai_post_render_noop);
    if (!(actor->status_flags & NPC_STATUS_SKIN_INIT)) {
        ((NpcAdaInitGameView *)g_game_state)->heap_cur = F5_PTR_ADDR(skin_init_torso_limb_joints(actor, F5_PTR(void, ((NpcAdaInitGameView *)g_game_state)->heap_cur)));
    }
    actor->status_flags |= NPC_STATUS_SKIN_INIT;
    if (((NpcAdaInitGameView *)g_game_state)->game_flags & NPC_GAME_FLAG_PARTNER_ACTIVE) {
        F5_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
        actor->routine = RE2_ROUTINE_MOVE;
        actor->action_flags = 0;
        actor->r_no_1 = 0;
        actor->hp = ((NpcAdaInitGameView *)g_game_state)->extra_flags;
        actor->max_hp = NPC_PARTNER_MAX_HP;
    }
    actor->partner_flags = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->shoot_cooldown = 0;
    actor->anim_slot = 0;
}

void npcai_init_ben(NpcBenInitActor *actor) {

    NpcBenPart *base = F5_PTR_GET(actor->parts, NpcBenPart);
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
    t64rq_bind_secondary_tex_variant(actor, F5_PTR_GET(actor->parts, NpcBenPart), 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenPart)[9], 0);
    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenPart)[12], 0);
    p = F5_PTR_GET(actor->parts, NpcBenPart);
    sub = F5_PTR_GET(p->morph_data, NpcBenMorphData);
    sub->morph_weight = 0;
    morph_anim_eval_part_and_bones(actor, p);
    p = &F5_PTR_GET(actor->parts, NpcBenPart)[15];
    sub = F5_PTR_GET(p->morph_data, NpcBenMorphData);
    sub->morph_weight = 0;
    morph_anim_eval_part_and_bones(actor, p);
    if (actor->status_flags & NPC_STATUS_TEX_SWAP_B) {
        if (((NpcBenInitGameView *)g_game_state)->opt_flags & 8) {
            p = F5_PTR_GET(actor->parts, NpcBenPart);
            sub = F5_PTR_GET(p->morph_data, NpcBenMorphData);
            sub->morph_weight = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
            p = &F5_PTR_GET(actor->parts, NpcBenPart)[15];
            p->be_flag |= 1;
            sub = F5_PTR_GET(p->morph_data, NpcBenMorphData);
            sub->morph_weight = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
        }
        actor->status_flags |= NPC_STATUS_TEX_SWAP_A;
    }
}

void npcai_init_sherry(NpcSherryInitActor *actor) {

    NpcSherryPartsBuf *s1;
    NpcSherryExtraPart *s0;

    if (((NpcSherryInitGameView *)g_game_state)->game_flags & NPC_GAME_FLAG_PARTNER_ACTIVE) {
        u16 hp;
        F5_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
        actor->routine = RE2_ROUTINE_MOVE;
        actor->action_flags = 0;
        actor->r_no_1 = 0;
        hp = ((NpcSherryInitGameView *)g_game_state)->extra_flags;
        actor->max_hp = NPC_PARTNER_MAX_HP;
        actor->hp = hp;
    }
    s1 = F5_PTR_GET(actor->parts, NpcSherryPartsBuf);
    actor->partner_flags = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->shoot_cooldown = 0;
    actor->anim_slot = 0;
    s0 = &s1->part_weapon;
    s1->part_weapon.be_flag = 0;
    F5_PTR_SET(s0->parent_mtx, void, s1->world_mtx);
    s0->local_tx = 8;
    F5_PTR_SET(s0->parent_part, void, s1);
    s0->local_ty = NPC_SHERRY_PENDANT_Y;
    s0->local_tz = 0;
    s0->rot_x = 0;
    s0->rot_y = 0;
    s0->rot_z = 0;
    gte_rot_matrix_yxz(&s1->part_weapon.rot_x, s1->part_weapon.local_mtx);
    s0->attach_ofs_x = 0;
    s0->attach_ofs_y = 0;
    s1->part_weapon.be_flag |= NPC_PART_FLAG_PENDANT_IK;
    if (bitflag_test(&g_common_flags, NPC_COMMON_FLAG_PENDANT) != 0) {
        s1->part_weapon.be_flag |= 1;
    }
}

void npcai_init_annette_marvin(NpcAdaInitActor *actor) {
    PartCopy *src;
    NpcAdaPartsBuf *parts;
    PartCopy *dst;

    F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->part_weapon.be_flag = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = F5_PTR_GET(actor->parts, NpcAdaPartsBuf);
        src = &parts->part_weapon;
        dst = &parts->part_hand_r;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts->part_weapon.be_flag = 0;
        parts->part_hand_r.be_flag = 1;
    }
}

void npcai_init_kendo_noop(void) {

}

void npcai_init_fade_npc(NpcFadeActor *actor) {
    s32 i;
    NpcFadePart *p;

    g_npcai_fade_prim_alpha = BYTE_MASK;
    F5_PTR_GET(actor->shadow_slot, NpcShadowWork)->shadow_alpha = 0;
    if (actor->status.fields.status_flags & NPC_STATUS_WEAPON_SWAP) {
        NpcFadePart *base = F5_PTR_GET(actor->parts, NpcFadePart);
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
    if (actor->status.status_word & NPC_STATUS_FADE_INIT_MASK) {
        g_npcai_fade_prim_alpha = 0;
        actor->status.fields.status_flags &= NPC_STATUS_FADE_INIT_CLR;
        return;
    }
    do {
        p = &F5_PTR_GET(actor->parts, NpcFadePart)[k_npcai_fade_part_pairs[i - 1].part_idx];
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((void (*)(void *, s32))mirror_post_pass_noop)(&p->part_sub_flags, 1);
#else
        mirror_post_pass_noop();
#endif
        p->part_alpha = 0;
        p->part_scale = 0;
        p->part_sub_flags |= 2;
        i--;
    } while (i != 0);
}

void npcai_init_prop_actor(NpcPropInitActor *actor) {
    F5_PTR_GET(actor->parts, NpcPropPart)->local_ty = 0;
    actor->action_flags = 1;
    actor->routine = RE2_ROUTINE_FALL;
    actor->aim_part_idx = 0;
    actor->r_no_1 = NPC_PROP_SUB_IDLE;
    actor->be_flag |= NPC_PROP_BE_FLAG_INIT;
}

void npcai_init_leon_noop(void) {

}

void npcai_init_leon_special(NpcAdaInitActor *actor) {

    F5_PTR_GET(actor->parts, NpcAdaPartsBuf)->be_flag |= NPC_PART_FLAG_SKIN_ROOT;
    F5_FPTR_SET(actor->pre_render_cb, NpcRenderCbFn, (NpcRenderCbFn)skin_draw_with_mirror_check);
    F5_FPTR_SET(actor->post_render_cb, NpcRenderCbFn, partner_ai_post_render_noop);
    if (!(actor->status_flags & NPC_STATUS_SKIN_INIT)) {
        ((NpcPropInitGameView *)g_game_state)->heap_cur = skin_init_passthrough(F5_PTR_ADDR(actor), ((NpcPropInitGameView *)g_game_state)->heap_cur);
    }
    actor->partner_flags = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->anim_slot = 0;
    actor->status_flags |= NPC_STATUS_SKIN_INIT;
}

void npcai_init_claire_ponytail(NpcClaireInitActor *actor) {
    NpcPonytailPart *base = F5_PTR_GET(actor->parts, NpcPonytailPart);
    NpcPonytailPart *tail = &base[15];

    tail[0].local_tx = NPC_CLAIRE_TAIL0_X;
    tail[0].local_ty = NPC_CLAIRE_TAIL0_Y;
    tail[0].local_tz = 0;
    tail[0].attach_ofs_x = 0;
    tail[0].attach_ofs_y = 0;
    tail[0].rot_y = 0;
    base[15].be_flag |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[1].local_tx = NPC_CLAIRE_TAIL1_X;
    tail[1].local_ty = NPC_CLAIRE_TAIL1_Y;
    tail[2].local_tx = NPC_CLAIRE_TAIL2_X;
    tail[2].local_ty = NPC_CLAIRE_TAIL2_Y;
    tail[3].local_tx = -1;
    tail[3].local_ty = NPC_CLAIRE_TAIL3_Y;
    tail[1].local_tz = 0;
    tail[1].attach_ofs_x = 0;
    tail[1].attach_ofs_y = 0;
    tail[1].rot_y = 0;
    tail[2].local_tz = 0;
    tail[2].attach_ofs_x = 0;
    tail[2].attach_ofs_y = 0;
    tail[2].rot_y = 0;
    tail[3].local_tz = 0;
    tail[3].attach_ofs_x = 0;
    tail[3].attach_ofs_y = 0;
    tail[3].rot_y = 0;
    tail[1].be_flag |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[2].be_flag |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[3].be_flag |= NPC_PART_FLAG_HAIR_CHAIN;
}

void npcai_init_static_noop(void) {

}

void npcai_dispatch_damage_state(NpcRoutineView *actor) {
    F5_FPTR_GET(k_npcai_damage_state_table[actor->r_no_1], NpcStateFn)();
}

void npcai_dispatch_death_state(NpcRoutineView *actor) {
    F5_FPTR_GET(k_npcai_death_state_table[actor->r_no_1], NpcStateFn)();
}

void npcai_dispatch_dead_loop_state(NpcRoutineView *actor) {
    F5_FPTR_GET(k_npcai_dead_loop_state_table[actor->r_no_1], NpcStateFn)();
}

void npcai_unused_stub_a(void) {

}

void npcai_register_all_handlers(void) {

    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[0], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[1], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[2], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[3], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[4], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[5], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[6], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[7], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[8], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[9], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[10], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[11], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[12], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[13], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[14], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[15], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[16], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[17], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[18], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[19], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[20], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[21], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[22], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[23], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[24], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[25], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[26], NpcUpdateHandlerFn, npcai_update_actor);
    F5_FPTR_SET(((NpcRegisterGameView *)g_game_state)->npc_handler_ptrs[27], NpcUpdateHandlerFn, npcai_update_actor);
}

void npcai_update_fade_parts(NpcFadeActor *actor) {
    s32 fade_val;
    s32 alpha_val;
    s32 idx;
    NpcFadePart *part;

    idx = 7;
    if (actor->status.fields.status_flags & NPC_STATUS_TEX_SWAP_B) {
        do {
            part = &F5_PTR_GET(actor->parts, NpcFadePart)[k_npcai_fade_part_pairs[idx - 1].part_idx];
            if (part->part_alpha == 0) {
                fade_val = part->part_scale + NPC_FADE_RGB_INC;
                part->part_scale = fade_val;
                if ((fade_val & NPC_FADE_RGB_MASK) == NPC_FADE_RGB_PEAK) {
                    part->part_alpha = 1;
                }
            }
            if (part->part_alpha == 1) {
                fade_val = part->part_scale + NPC_FADE_RGB_DEC;
                part->part_scale = fade_val;
                if (!(fade_val & NPC_FADE_RGB_MASK)) {
                    part->part_alpha = 2;
                    actor->status.fields.status_flags &= NPC_STATUS_TEX_SWAP_B_CLR;
                    part->part_sub_flags &= ~2;
                }
            }
            idx -= 1;
        } while (idx != 0);
        alpha_val = g_npcai_fade_prim_alpha - 2;
        g_npcai_fade_prim_alpha = alpha_val;
        if (alpha_val < 0) {
            g_npcai_fade_prim_alpha = 0;
        }
    }
}

void npcai_unused_stub_b(void) {

}

void npcai_kendo_clear_flag(NpcIronsInitActor *actor) {
    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
    }
}

void npcai_irons_alt_bloody_swap(NpcIronsBloodyActor *actor) {

    if (actor->status_flags & NPC_STATUS_TEX_SWAP_A) {
        NpcIronsBloodyPart *arr = F5_PTR_GET(actor->parts, NpcIronsBloodyPart);
        NpcIronsBloodyPart *src = &arr[16];
        NpcIronsBloodyPart *dst = &arr[1];
        actor->status_flags &= NPC_STATUS_TEX_SWAP_A_CLR;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        if ((F5_PTR_ADDR(dst) << 1) & 1U) { dst->be_flag = 0; }
        arr[16].be_flag = 0;
        F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[2].be_flag = 0;
        F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[3].be_flag = 0;
        F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[4].be_flag = 0;
        F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[5].be_flag = 0;
        do { F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[6].be_flag = 0; } while (0);
        F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[7].be_flag = 0;
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsBloodyPart)[13], 1);
    }
}

void npcai_ben_bloody_tex_swap(NpcIronsInitActor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[12], 1);
    }
}

void npcai_annette_bloody_tex_swap(NpcIronsInitActor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
    }
}

void npcai_marvin_bloody_tex_swap(NpcIronsInitActor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[1], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[2], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[5], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[13], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
    }
}

void npcai_irons_gore_tex_swap(NpcGoreSwapActor *actor) {


    if (((NpcGoreSwapGameView *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[13], 1);
    }
}

void npcai_ada_tex_swap_flag100(NpcIronsInitActor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
    }
}

void npcai_ada_tex_swap_flag200(NpcIronsInitActor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_B) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_B_CLR);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcIronsPart)[8], 1);
    }
}

void npcai_unused_stub_c(void) {

}

s32 npcai_dispatch_special_event(NpcSpecialEventActor *actor, s32 anim_table, s32 anim_data) {
    return F5_FPTR_GET(k_npcai_special_event_table[actor->em_id - NPC_EM_ID_BASE][actor->r_no_1], k_npcai_special_event_table_PcFn)(actor, anim_table, anim_data);
}

extern __inline__ void call_66288(NpcIronsBurstActor *actor, Part178 *p) {
    call_66288(actor, p);
}

enum NpcChestburstStep {
    NPC_CHESTBURST_INIT      = 0,
    NPC_CHESTBURST_PLAY_ANIM = 1,
    NPC_CHESTBURST_HOLD_INIT = 2,
    NPC_CHESTBURST_HOLD_WAIT = 3,
    NPC_CHESTBURST_DONE      = 4
};

void npcai_irons_chestburst_seq(NpcIronsBurstActor *actor) {

    Vec3s fx_ofs;
    s32 s3 = actor->saved_pos_x;
    s32 s4 = actor->saved_pos_z;
    Part178 *p;

    switch (actor->r_no_2) {
        case NPC_CHESTBURST_INIT:
            actor->anim_state.w = NPC_ANIM_FLAGS_BLEND;
            actor->r_no_2 = 1;
            if (((NpcIronsBurstGameView *)g_game_state)->opt_flags & 8) {
                F5_PTR_GET(actor->parts, Part178)[16].be_flag |= 1;
                p = &F5_PTR_GET(actor->parts, Part178)[0];
                F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight = NPC_BURST_MORPH_INIT;
                call_66288(actor, p);
                p = &F5_PTR_GET(actor->parts, Part178)[16];
                F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight = NPC_BURST_MORPH_INIT;
                call_66288(actor, p);
            }
            {
                void *pos;
                p = F5_PTR_GET(actor->parts, Part178);
                fx_ofs.x = NPC_BURST_ESP_X_A;
                fx_ofs.y = -NPC_BURST_ESP_Y_A;
                fx_ofs.z = -NPC_BURST_ESP_Z;
                pos = p->world_mtx;
                esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y, pos, &fx_ofs);
                fx_ofs.x = NPC_BURST_ESP_X_B;
                fx_ofs.y = -NPC_BURST_ESP_Y_B;
                fx_ofs.z = -NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y + ANGLE_180, pos, &fx_ofs);
            }
            actor->target_yaw = 0;
            actor->step_cnt = 5;
            actor->step_timer = 0;
            F5_PTR_GET(actor->parts, Part178)[9].be_flag |= NPC_PART_FLAG_BURST_LOCK;
            F5_PTR_GET(actor->parts, Part178)[10].be_flag |= NPC_PART_FLAG_BURST_LOCK;
            F5_PTR_GET(actor->parts, Part178)[11].be_flag |= NPC_PART_FLAG_BURST_LOCK;
        case NPC_CHESTBURST_PLAY_ANIM:
            if (actor->anim_state.b[1] < NPC_BURST_FRAME_SPRAY_END_U) {
                if (!(actor->anim_state.b[1] & 3)) {
                    void *pos;
                    p = F5_PTR_GET(actor->parts, Part178);
                    fx_ofs.x = NPC_BURST_ESP_X_A;
                    fx_ofs.y = actor->target_yaw * NPC_BURST_ESP_Y_STEP_A - NPC_BURST_ESP_Y_A;
                    fx_ofs.z = actor->target_yaw * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                    pos = p->world_mtx;
                    esp_spawn_basic(NPC_ESP_BURST_SPRAY_A, actor->rot_y, pos, &fx_ofs);
                    fx_ofs.x = NPC_BURST_ESP_X_C;
                    fx_ofs.y = actor->target_yaw * NPC_BURST_ESP_Y_STEP_B - NPC_BURST_ESP_Y_B;
                    fx_ofs.z = actor->target_yaw * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                    esp_spawn_basic(NPC_ESP_BURST_SPRAY_B, actor->rot_y + ANGLE_180, pos, &fx_ofs);
                    actor->target_yaw++;
                }
                if (actor->anim_state.b[1] < NPC_BURST_FRAME_SPRAY_END_U) {
                    if (((NpcIronsBurstGameView *)g_game_state)->opt_flags & 8) {
                        if (actor->step_cnt >= 4) {
                            p = &F5_PTR_GET(actor->parts, Part178)[0];
                            F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                            call_66288(actor, p);
                            p = &F5_PTR_GET(actor->parts, Part178)[16];
                            F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                            call_66288(actor, p);
                        } else {
                            p = &F5_PTR_GET(actor->parts, Part178)[0];
                            F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_STEP_SUB;
                            call_66288(actor, p);
                            p = &F5_PTR_GET(actor->parts, Part178)[16];
                            F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_STEP_SUB;
                            call_66288(actor, p);
                        }
                    }
                    actor->step_cnt--;
                    if (actor->step_cnt == -1) {
                        actor->step_cnt = 5;
                    }
                }
            }
            if (actor->anim_state.b[1] == NPC_BURST_FRAME_TEX_TORSO) {
                if (((NpcIronsBurstGameView *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
                    t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[0], 1);
                }
            }
            if (actor->anim_state.b[1] == NPC_BURST_FRAME_TEX_LIMBS && (((NpcIronsBurstGameView *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK)) {
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[8], 1);
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[9], 1);
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[10], 1);
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[12], 1);
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, Part178)[13], 1);
            }
            if (actor->anim_state.b[1] >= NPC_BURST_FRAME_MORPH_END_U && actor->step_timer == 0 && (((NpcIronsBurstGameView *)g_game_state)->opt_flags & 8)) {
                p = &F5_PTR_GET(actor->parts, Part178)[0];
                F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                if (F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight >= NPC_BURST_MORPH_OVER_MAX) {
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight = FX_ONE;
                    actor->step_timer = 1;
                }
                call_66288(actor, p);
                p = &F5_PTR_GET(actor->parts, Part178)[16];
                F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                if (F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight >= NPC_BURST_MORPH_OVER_MAX) {
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight = FX_ONE;
                }
                call_66288(actor, p);
            }
            if (actor->anim_state.b[1] >= NPC_BURST_FRAME_GUSH_START_U && actor->anim_state.b[1] < NPC_BURST_FRAME_GUSH_END_U && !(actor->anim_state.b[1] & 3)) {
                esp_spawn_basic(NPC_ESP_BURST_GUSH, actor->rot_y, F5_PTR_GET(actor->parts, Part178)[0].world_mtx, NULL);
            }
            if (actor->anim_state.b[1] == NPC_BURST_FRAME_EVT_ADV) {
                F5_PTR_GET(((NpcIronsBurstGameView *)g_game_state)->event_actor, NpcBurstEventActor)->r_no_2 = 5;
            }
            actor->r_no_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, s3), F5_PTR(void, s4), NPC_ANIM_SPEED_NORMAL);
            break;
        case NPC_CHESTBURST_HOLD_INIT:
            actor->target_yaw = NPC_BURST_HOLD_INIT;
            actor->r_no_2 = 3;
        case NPC_CHESTBURST_HOLD_WAIT:
            if (actor->target_yaw == NPC_BURST_HOLD_EVT_TICK) {
                F5_PTR_GET(((NpcIronsBurstGameView *)g_game_state)->event_actor, NpcBurstEventActor)->r_no_2++;
            }
            if (((NpcIronsBurstGameView *)g_game_state)->opt_flags & 8) {
                if (actor->target_yaw >= NPC_BURST_HOLD_PULSE1_LO && actor->target_yaw < NPC_BURST_HOLD_EVT_TICK) {
                    p = &F5_PTR_GET(actor->parts, Part178)[0];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_HOLD_INC;
                    call_66288(actor, p);
                    p = &F5_PTR_GET(actor->parts, Part178)[16];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_HOLD_INC;
                    call_66288(actor, p);
                }
                if (actor->target_yaw >= NPC_BURST_HOLD_PULSE2_LO && actor->target_yaw < NPC_BURST_HOLD_PULSE2_HI) {
                    p = &F5_PTR_GET(actor->parts, Part178)[0];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_STEP_BIG;
                    call_66288(actor, p);
                    p = &F5_PTR_GET(actor->parts, Part178)[16];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_STEP_BIG;
                    call_66288(actor, p);
                }
                if (actor->target_yaw >= NPC_BURST_HOLD_PULSE3_LO && actor->target_yaw < NPC_BURST_HOLD_PULSE3_HI) {
                    p = &F5_PTR_GET(actor->parts, Part178)[0];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_SUB;
                    call_66288(actor, p);
                    p = &F5_PTR_GET(actor->parts, Part178)[16];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_SUB;
                    call_66288(actor, p);
                }
                if (actor->target_yaw >= NPC_BURST_HOLD_PULSE4_LO && actor->target_yaw < NPC_BURST_HOLD_PULSE4_HI) {
                    p = &F5_PTR_GET(actor->parts, Part178)[0];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_HOLD_DEC;
                    call_66288(actor, p);
                    p = &F5_PTR_GET(actor->parts, Part178)[16];
                    F5_PTR_GET(p->morph_data, NpcIronsBurstMorph)->morph_weight -= NPC_BURST_MORPH_HOLD_DEC;
                    call_66288(actor, p);
                }
            }
            if ((u16)actor->target_yaw >= NPC_BURST_HOLD_DRIP_LO_U && (u16)actor->target_yaw < NPC_BURST_HOLD_DRIP_HI_U && !(actor->target_yaw & 7)) {
                esp_spawn_basic(NPC_ESP_BURST_DRIP, actor->rot_y, F5_PTR_GET(actor->parts, Part178)[0].world_mtx, NULL);
            }
            actor->target_yaw--;
            if (actor->target_yaw == -1) {
                actor->r_no_2 = 4;
                F5_PTR_GET(((NpcIronsBurstGameView *)g_game_state)->event_actor, NpcBurstEventActor)->r_no_2++;
            }
            break;
        case NPC_CHESTBURST_DONE:
            break;
    }
}

void npcai_ben_chestburst_seq(NpcBenBurstActor *actor) {

    Vec16 v;
    s32 s3 = actor->saved_pos_x;
    s32 s4 = actor->saved_pos_z;
    NpcBenBurstPart *p;

    switch (actor->r_no_2) {
    case NPC_CHESTBURST_INIT: {
        void *p38;
        actor->u1E8.w = NPC_ANIM_FLAGS_BLEND;
        actor->r_no_2 = 1;
        if (((NpcBenBurstGameView *)g_game_state)->opt_flags & 8) {
            F5_PTR_GET(actor->parts, NpcBenBurstPart)[15].be_flag |= 1;
            p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[0];
            F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight = NPC_BURST_MORPH_INIT;
            morph_anim_eval_part_and_bones(actor, p);
            p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[15];
            F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight = NPC_BURST_MORPH_INIT;
            morph_anim_eval_part_and_bones(actor, p);
        }
        p = F5_PTR_GET(actor->parts, NpcBenBurstPart);
        p38 = p->world_mtx;
        v.x = NPC_BURST_ESP_X_A;
        v.y = -NPC_BURST_ESP_Y_A;
        v.z = -NPC_BURST_ESP_Z;
        esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y, p38, &v);
        v.x = NPC_BURST_ESP_X_B;
        v.y = -NPC_BURST_ESP_Y_B;
        v.z = -NPC_BURST_ESP_Z;
        esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y + ANGLE_180, p38, &v);
        actor->target_yaw = 0;
        actor->step_cnt = 5;
        actor->step_timer = 0;
    }
    case NPC_CHESTBURST_PLAY_ANIM:
        if (actor->u1E8.b.anim_frame < NPC_BURST_FRAME_SPRAY_END) {
            if (!(actor->u1E8.b.anim_frame & 3)) {
                void *p38;
                p = F5_PTR_GET(actor->parts, NpcBenBurstPart);
                p38 = p->world_mtx;
                v.x = NPC_BURST_ESP_X_A;
                v.y = actor->target_yaw * NPC_BURST_ESP_Y_STEP_A - NPC_BURST_ESP_Y_A;
                v.z = actor->target_yaw * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_SPRAY_A, actor->rot_y, p38, &v);
                v.x = NPC_BURST_ESP_X_C;
                v.y = actor->target_yaw * NPC_BURST_ESP_Y_STEP_B - NPC_BURST_ESP_Y_B;
                v.z = actor->target_yaw * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_SPRAY_B, actor->rot_y + ANGLE_180, p38, &v);
                actor->target_yaw++;
            }
            if (actor->u1E8.b.anim_frame < NPC_BURST_FRAME_SPRAY_END) {
                if (((NpcBenBurstGameView *)g_game_state)->opt_flags & 8) {
                    if (actor->step_cnt >= 4) {
                        NpcBenBurstMorph *s;
                        p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[0];
                        F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                        morph_anim_eval_part_and_bones(actor, p);
                        p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[15];
                        s = F5_PTR_GET(p->morph_data, NpcBenBurstMorph);
                        s->morph_weight += NPC_BURST_MORPH_STEP_BIG;
                        morph_anim_eval_part_and_bones(actor, p);
                    } else {
                        NpcBenBurstMorph *s;
                        p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[0];
                        F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight -= NPC_BURST_MORPH_STEP_SUB;
                        morph_anim_eval_part_and_bones(actor, p);
                        p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[15];
                        s = F5_PTR_GET(p->morph_data, NpcBenBurstMorph);
                        s->morph_weight -= NPC_BURST_MORPH_STEP_SUB;
                        morph_anim_eval_part_and_bones(actor, p);
                    }
                }
                if (--actor->step_cnt == -1) {
                    actor->step_cnt = 5;
                }
            }
        }
        if (actor->u1E8.b.anim_frame == NPC_BURST_FRAME_TEX_TORSO) {
            if (((NpcBenBurstGameView *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenBurstPart)[9], 1);
                t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenBurstPart)[0], 1);
            }
        }
        if (actor->u1E8.b.anim_frame == NPC_BURST_FRAME_TEX_LIMBS && (((NpcBenBurstGameView *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK)) {
            t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenBurstPart)[8], 1);
            t64rq_bind_secondary_tex_variant(actor, &F5_PTR_GET(actor->parts, NpcBenBurstPart)[12], 1);
        }
        if (actor->u1E8.b.anim_frame >= NPC_BURST_FRAME_MORPH_END && actor->step_timer == 0 && (((NpcBenBurstGameView *)g_game_state)->opt_flags & 8)) {
            p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[0];
            F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
            if (F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight > FX_ONE) {
                F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight = FX_ONE;
                actor->step_timer = 1;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &F5_PTR_GET(actor->parts, NpcBenBurstPart)[15];
            F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight += NPC_BURST_MORPH_STEP_BIG;
            if (F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight > FX_ONE) {
                F5_PTR_GET(p->morph_data, NpcBenBurstMorph)->morph_weight = FX_ONE;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->u1E8.b.anim_frame >= NPC_BURST_FRAME_GUSH_START && actor->u1E8.b.anim_frame <= NPC_BURST_FRAME_GUSH_LAST && !(actor->u1E8.b.anim_frame & 3)) {
            esp_spawn_basic(NPC_ESP_BURST_GUSH, actor->rot_y, F5_PTR_GET(actor->parts, NpcBenBurstPart)[0].world_mtx, NULL);
        }
        if (actor->u1E8.b.anim_frame == NPC_BURST_FRAME_EVT_ADV) {
            F5_PTR_GET(((NpcBenBurstGameView *)g_game_state)->event_actor, NpcBenBurstActor)->r_no_2 = 5;
        }
        actor->r_no_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, s3), F5_PTR(void, s4), NPC_ANIM_SPEED_NORMAL);
        break;
    case NPC_CHESTBURST_HOLD_INIT:
        actor->target_yaw = NPC_BURST_HOLD_INIT;
        actor->r_no_2 = 3;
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

void npcai_update_follow_goal(NpcFollowActor *actor) {

    Vec32 route_goal;
    SVec4 offset_pos;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (actor->em_id == NPC_EM_ID_SHERRY || actor->em_id == NPC_EM_ID_SHERRY_ALT) {
        idx = 1;
    }
    if (!(((NpcFollowGameView *)g_game_state)->game_flags & NPC_GAME_FLAG_PARTNER_ACTIVE) || actor != F5_PTR_GET(((NpcFollowGameView *)g_game_state)->partner_actor, NpcFollowActor)) {
        route_goal.x = actor->follow_x;
        route_goal.z = actor->follow_z;
        route_goal.y = 0;
        blk_path_update_enemy_route(actor, &route_goal, 0, 0);
        return;
    }
    switch (actor->partner_flags & 3) {
    case NPC_FOLLOW_GOAL_NEAR_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].a0, k_npcai_follow_goal_offsets[idx].a1, k_npcai_follow_goal_offsets[idx].a2, &offset_pos);
        actor->follow_goal_x = route_goal.x = offset_pos.x;
        route_goal.y = offset_pos.y;
        actor->follow_goal_z = route_goal.z = offset_pos.z;
        break;
    case NPC_FOLLOW_GOAL_KEEP_SAVED:
        route_goal.x = actor->follow_goal_x;
        route_goal.y = 0;
        route_goal.z = actor->follow_goal_z;
        break;
    case NPC_FOLLOW_GOAL_ALT_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].b0, k_npcai_follow_goal_offsets[idx].b1, k_npcai_follow_goal_offsets[idx].b2, &offset_pos);
        actor->follow_goal_x = route_goal.x = offset_pos.x;
        route_goal.y = offset_pos.y;
        actor->follow_goal_z = route_goal.z = offset_pos.z;
        break;
    }
    if (blk_path_find_zone_at_pos((s16)route_goal.x, (s16)route_goal.z) == INVALID_IDX_U8) {
        actor->follow_goal_x = ((NpcFollowGameView *)g_game_state)->pl_pos_x;
        actor->follow_goal_z = ((NpcFollowGameView *)g_game_state)->pl_pos_z;
        route_goal.x = ((NpcFollowGameView *)g_game_state)->pl_pos_x;
        route_goal.z = ((NpcFollowGameView *)g_game_state)->pl_pos_z;
    }
    blk_path_update_enemy_route(actor, &route_goal, 0, 0);
    dx = actor->x - actor->follow_goal_x;
    dz = actor->z - actor->follow_goal_z;
    F5_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
    actor->tactic_state = gte_sqrt_u32(dx * dx + dz * dz);
}

void npcai_dispatch_partner_ai(NpcPartnerDispatchActor *actor, s32 anim_table, s32 anim_data) {
    u8 cooldown;
    u8 sub_id;
    u8 em_id;

    if (actor->move_flags & NPC_MOVE_FLAG_BLOCKED) {
        sub_id = (actor->ai_sub_id + 1) & BIT_MASK_7;
        actor->ai_sub_id = sub_id;
        if (sub_id >= NPC_STUCK_COUNT_THRESH_U) {
            actor->ai_sub_id = (u8)(sub_id | NPC_AI_SUB_STUCK_BIT);
        }
    } else {
        actor->ai_sub_id = 0U;
    }
    cooldown = actor->shoot_cooldown;
    if (cooldown != 0) {
        actor->shoot_cooldown = (u8)(cooldown - 1);
    }
    em_id = actor->em_id;
    if ((em_id == NPC_EM_ID_SHERRY) || (em_id == NPC_EM_ID_SHERRY_ALT)) {
        sherryai_eval_tactics_and_run(actor, anim_table, anim_data);
        return;
    }
    adaai_eval_tactics_and_run((AdaTacticEvalActor *)actor, anim_table, anim_data);
}

void npcai_unused_stub_d(void) {

}

void adaai_eval_tactics_and_run(AdaTacticEvalActor *actor, s32 anim_table, s32 anim_data) {
    u8 prev;
    partner_ai_scan_nearest_enemies(actor);
    if (g_partner_ai_tactic_eval_timer == 0) {
        prev = actor->status_flags.b.lo & BIT_MASK_4;
        actor->status_flags.h &= NPC_STATUS_TACTIC_CLR;
        actor->status_flags.h |= partner_ai_classify_threat_state(actor, ADA_THREAT_SCAN_RANGE);
        actor->partner_flags &= ADA_PFLAG_CHANGED_CLR;
        if (prev != (actor->status_flags.h & BIT_MASK_4)) {
            actor->partner_flags &= ADA_PFLAG_GOAL_AND_CHG_CLR;
            actor->partner_flags = (actor->partner_flags | k_adaai_tactic_flags_table[actor->status_flags.h & BIT_MASK_4]) | ADA_PFLAG_TACTIC_CHANGED;
        }
        g_partner_ai_tactic_eval_timer = ADA_TACTIC_EVAL_INTERVAL;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    F5_FPTR_GET(k_adaai_tactic_dispatch_table[actor->status_flags.h & BIT_MASK_4], k_adaai_tactic_dispatch_table_PcFn)(actor, anim_table, anim_data);
}

void adaai_tactic_no_enemy(AdaNoEnemyActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_no_enemy_table[actor->r_no_1], k_adaai_act_no_enemy_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_near_front(AdaOneNearFrontActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_one_near_front_table[actor->r_no_1], k_adaai_act_one_near_front_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_far_pl_front(AdaOneFarFrontActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_one_far_pl_front_table[actor->r_no_1], k_adaai_act_one_far_pl_front_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_near_back(NpcRoutineView *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_one_near_back_table[actor->r_no_1], Fn1)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_far_pl_back(NpcRoutineView *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_one_far_pl_back_table[actor->r_no_1], k_adaai_act_one_far_pl_back_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_front(AdaMultiNearFrontActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_near_front_table[actor->r_no_1], k_adaai_act_multi_near_front_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_front(AdaMultiFarFrontActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_far_pl_front_table[actor->r_no_1], k_adaai_act_multi_far_pl_front_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_back(NpcRoutineView *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_near_back_table[actor->r_no_1], Fn1)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_back(NpcRoutineView *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_far_pl_back_table[actor->r_no_1], k_adaai_act_multi_far_pl_back_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_both(AdaMultiNearBothActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_near_both_table[actor->r_no_1], k_adaai_act_multi_near_both_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_both(AdaMultiFarBothActor *actor, s32 anim_table, s32 anim_data) {

    F5_FPTR_GET(k_adaai_act_multi_far_pl_both_table[actor->r_no_1], k_adaai_act_multi_far_pl_both_table_PcFn)(actor);
    F5_FPTR_GET(k_partner_ai_anim_state_table[actor->r_no_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_try_aim_ground_target(AdaCloseTargetActor *actor, s32 tactic_flags) {

    AdaCloseTargetActor *target;
    u16 status_flags;

    target = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (actor->shoot_cooldown == 0) {
        if ((tactic_flags & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH) {
            target = partner_ai_pick_best_front_enemy(actor);
            if (target == NULL) {
                return;
            }
            if ((target->hp < 0) || (target->status_flags & NPC_TARGET_STATUS_PRONE)) {
                target = partner_ai_pick_alternate_enemy(actor, target);
            }
        }
        if ((target != NULL) && (target->hp >= 0)) {
            status_flags = target->status_flags;
            if (!(status_flags & NPC_TARGET_STATUS_PRONE)) {
                actor->routine = ADA_RTN_AIM_SHOOT;
                F5_PTR_SET(actor->lock_target, void, target);
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            } else if ((status_flags & 1) && (target->be_flag & NPC_TARGET_BE_FLAG_LOW)) {
                actor->routine = ADA_RTN_AIM_SHOOT;
                F5_PTR_SET(actor->lock_target, void, target);
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_try_aim_primary_or_second(AdaCloseTargetActor *actor) {

    AdaCloseTargetActor *target;
    u16 status_flags;
    u16 dist;

    target = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (actor->shoot_cooldown == 0) {
        if ((target != NULL) && (target->hp >= 0)) {
            status_flags = target->status_flags;
            if (status_flags & NPC_TARGET_STATUS_PRONE) {
                if ((status_flags & 1) && (target->be_flag & NPC_TARGET_BE_FLAG_LOW)) {
                    actor->routine = ADA_RTN_AIM_SHOOT;
                    F5_PTR_SET(actor->lock_target, void, target);
                    actor->target_dist = (u16)((actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN);
                }
                goto check_second_enemy;
            }
            goto engage_enemy;
        }
check_second_enemy:
        target = F5_PTR_GET(g_partner_ai_second_enemy_ptr, void);
        dist = g_partner_ai_second_enemy_dist;
        if ((target != NULL) && (target->hp >= 0) && !(target->status_flags & NPC_TARGET_STATUS_PRONE) && (dist < ADA_THREAT_SCAN_RANGE_U)) {
engage_enemy:
            actor->routine = ADA_RTN_AIM_SHOOT;
            F5_PTR_SET(actor->lock_target, void, target);
            actor->target_dist = (u16)((actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL);
        }
    }
}

void adaai_try_aim_elevated_target(AdaElevatedTargetActor *actor, s32 tactic_flags) {

    AdaElevatedTargetActor *target = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    u32 dist = g_partner_ai_nearest_dists;

    if ((tactic_flags & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH) {
        target = partner_ai_pick_best_front_enemy(actor);
        if (target != NULL && target->hp < 0) {
            target = partner_ai_pick_alternate_enemy(actor, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->pos_y_lo - actor->pos_y_lo;
        if (target->hp >= 0 && dist < ADA_DIST_EVADE_NEAR) {
            if (dy > ADA_ELEV_DY_MIN) {
                if (dy < ADA_ELEV_DY_MAX) {
                    actor->routine = ADA_RTN_AIM_SHOOT;
                    F5_PTR_SET(actor->lock_target, struct AdaElevatedTargetActor, target);
                    actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
                    if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
                    }
                    if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
                    }
                }
            }
        }
    }
}

void adaai_try_aim_elevated_pair(AdaElevatedPairActor *actor) {

    AdaElevatedPairActor *p;
    s16 dy;
    u16 dist;

    p = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (p != (void *)0) {
        dy = p->pos_y_lo - actor->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine = ADA_RTN_AIM_SHOOT;
            F5_PTR_SET(actor->lock_target, struct AdaElevatedPairActor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            dy = p->pos_y_lo - actor->pos_y_lo;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
            return;
        }
    }
    p = F5_PTR_GET(g_partner_ai_second_enemy_ptr, void);
    dist = g_partner_ai_second_enemy_dist;
    if (p != (void *)0) {
        dy = p->pos_y_lo - actor->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_NEAR && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine = ADA_RTN_AIM_SHOOT;
            F5_PTR_SET(actor->lock_target, struct AdaElevatedPairActor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_target_noop_a(void) {

}

void adaai_target_noop_b(void) {

}

void adaai_decide_idle_cautious(AdaIdleCautiousActor *actor) {

    s32 res;
    s32 ok;

    if (((AdaIdleCautiousStepView *)actor)->r_no_2 == 0) {
        s32 ratio;
        actor->anim_slot = 0;
        ratio = (actor->hp << FX_SHIFT) / actor->max_hp;
        if (((AdaIdleCautiousGameView *)g_game_state)->partner_ai_mode & 1) {
            actor->anim_slot = 1;
        }
        if (ratio < ADA_HP_RATIO_CAUTION) {
            actor->anim_slot = 1;
        }
        if (ratio < ADA_HP_RATIO_DANGER) {
            actor->anim_slot = 2;
        }
    }
    if (F5_PTR_GET(g_partner_ai_nearest_enemies, void) != NULL && (((AdaIdleCautiousGameView *)g_game_state)->partner_ctrl_flags & 1)) {
        F5_FPTR_GET(k_adaai_idle_cautious_aim_table[k_adaai_enemy_class_table[((AdaEnemyIdView *)F5_PTR_GET(g_partner_ai_nearest_enemies, void))->em_id - EM_ID_ZOMBIE_COP]], k_adaai_idle_cautious_aim_table_PcFn)(actor, actor->status_flags);
    }
    res = actor_calc_turn_step_xz(actor, actor->follow_goal_x, actor->follow_goal_z, ANGLE_90);
    if (actor->partner_flags & ADA_PFLAG_TACTIC_CHANGED) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine = cmd;
        return;
    }
    if ((actor->status_flags & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH && actor->tactic_state > ADA_DIST_TIGHT_FOLLOW) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine = cmd;
        return;
    }
    if (actor->tactic_state > ADA_DIST_FOLLOW_WALK) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine = cmd;
        return;
    }
    if (actor->tactic_state > ADA_DIST_IDLE_RUN) {
        u32 cmd = RE2_RTN_MOVE_2;
        if (res != 0) cmd = ADA_RTN_TURN_RUN;
        actor->routine = cmd;
        return;
    }
    ok = 0;
    if (actor->tactic_timer < ADA_DIST_PL_RUN_SIDESTEP && ((AdaIdleCautiousGameView *)g_game_state)->pl_r_no_1 == 2 && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
        ok = actor_calc_turn_step_xz(actor, ((AdaIdleCautiousGameView *)g_game_state)->pl_pos_x, ((AdaIdleCautiousGameView *)g_game_state)->pl_pos_z, ANGLE_45) == 0;
    }
    if (ok) {
        actor->routine = ADA_RTN_SIDESTEP;
        return;
    }
    {
        s32 ok2 = 0;
        if (actor->tactic_timer < ADA_DIST_PL_WALK_SIDESTEP && ((AdaIdleCautiousGameView *)g_game_state)->pl_r_no_1 == 1 && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
            ok2 = actor_calc_turn_step_xz(actor, ((AdaIdleCautiousGameView *)g_game_state)->pl_pos_x, ((AdaIdleCautiousGameView *)g_game_state)->pl_pos_z, ANGLE_45) == 0;
        }
        if (ok2) {
            actor->routine = ADA_RTN_SIDESTEP;
        }
    }
}

void adaai_decide_idle_alert(AdaIdleAlertActor *actor) {

    AdaAlertEnemyIdView *p = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    s32 res;
    u16 d;

    if (((u8 *)actor)[6] == 0) {
        s32 val;
        actor->anim_slot = 0;
        val = (actor->hp << FX_SHIFT) / actor->max_hp;
        if (((AdaIdleAlertGameView *)g_game_state)->partner_ai_mode & 1) {
            actor->anim_slot = 1;
        }
        if (val < ADA_HP_RATIO_CAUTION) {
            actor->anim_slot = 1;
        }
        if (val < ADA_HP_RATIO_DANGER) {
            actor->anim_slot = 2;
        }
    }
    if (p != NULL) {
        F5_FPTR_GET(k_adaai_idle_alert_aim_table[k_adaai_enemy_class_table[p->em_id - EM_ID_ZOMBIE_COP]], k_adaai_idle_alert_aim_table_PcFn)(actor, actor->status_flags);
    }
    res = actor_calc_turn_step_xz(actor, actor->follow_goal_x, actor->follow_goal_z, ANGLE_90);
    d = actor->tactic_state;
    if (d > ADA_DIST_FOLLOW_WALK) {
        u32 val = RE2_RTN_MOVE_1;
        if (res != 0) {
            val = ADA_RTN_TURN_WALK;
        }
        actor->routine = val;
    } else if (d > ADA_DIST_IDLE_RUN) {
        if (res != 0) {
            actor->routine = ADA_RTN_TURN_RUN;
        } else {
            actor->routine = RE2_RTN_MOVE_2;
        }
    }
}

enum PartnerAnimStep {
    PARTNER_ANIM_INIT = 0,
    PARTNER_ANIM_STEP = 1
};

void adaai_anim_idle_stance(AdaIdleAnimActor *actor) {

    AdaIdleAnimIdTbl anim_ids = k_partner_idle_anim_ids;
    u32 v;

    switch (actor->r_no_2) {
    case PARTNER_ANIM_INIT:
        v = anim_ids.a[actor->anim_slot];
        actor->r_no_2 = 1;
        actor->anim_state = (v << 24) + NPC_ANIM_FLAGS_NORMAL;
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), NPC_ANIM_SPEED_PARTNER);
        break;
    }
}

void adaai_try_aim_close_target(AdaCloseTargetActor *actor) {

    AdaCloseTargetActor *p = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    u16 dist = g_partner_ai_nearest_dists;
    if (actor->shoot_cooldown != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_CLOSE) {
        actor->routine = ADA_RTN_AIM_SHOOT;
        F5_PTR_SET(actor->lock_target, void, p);
        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
        return;
    }
    if (p->hp >= 0 && (p->status_flags & 1) && (p->be_flag & NPC_TARGET_BE_FLAG_LOW)) {
        actor->routine = ADA_RTN_AIM_SHOOT;
        F5_PTR_SET(actor->lock_target, void, p);
        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
    }
}

void adaai_try_aim_close_elevated(AdaCloseElevatedActor *actor) {

    AdaCloseElevatedActor *p = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    u16 dist = g_partner_ai_nearest_dists;
    s16 dy;

    if (p != (void *)0) {
        dy = p->pos_y_lo - actor->pos_y_lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_CLOSE && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine = ADA_RTN_AIM_SHOOT;
            F5_PTR_SET(actor->lock_target, struct AdaCloseElevatedActor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_unused_stub_e(void) {

}

void adaai_decide_walk_evade(AdaWalkEvadeActor *actor) {

    AdaEvadeEnemyPosView *p = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    u32 dist = g_partner_ai_nearest_dists;

    if (actor->combat_flags & 1) {
        if (!(actor->partner_flags & ADA_PFLAG_EVADING)) {
            if (++actor->combat_timer > ADA_STUCK_EVADE_LIMIT) {
                s32 r1;
                s32 r2;
                s32 off;
                actor->partner_flags |= ADA_PFLAG_EVADING;
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                off = ((((s32)(r1 & BYTE_MASK) >> (r2 & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_WALK_EVADE_FRAMES;
                actor->evade_angle = actor->rot_y - off;
                return;
            }
        }
    }
    if (!(actor->combat_flags & 1) && !(actor->partner_flags & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0;
    }
    if ((actor->partner_flags & ADA_PFLAG_EVADING) && actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_WALK_TURN_SPEED);
        if (--actor->combat_timer == 0) {
            actor->partner_flags &= ~ADA_PFLAG_EVADING;
        }
        return;
    }
    if (p != NULL) {
        if (actor->anim_slot != 0) {
            F5_FPTR_GET(k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->em_id - EM_ID_ZOMBIE_COP]], k_adaai_walk_evade_aim_table_PcFn)(actor, actor->status_flags);
        }
        if (dist < ADA_DIST_AIM_NEAR && dist < actor->tactic_timer) {
            F5_FPTR_GET(k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->em_id - EM_ID_ZOMBIE_COP]], k_adaai_walk_evade_aim_table_PcFn)(actor, actor->status_flags);
        }
    }
    if (actor->tactic_state < ADA_DIST_ARRIVED) {
        actor->routine = ADA_RTN_STOP_IDLE;
        return;
    }
    if (actor->tactic_state > ADA_DIST_FOLLOW_RUN) {
        actor->routine = RE2_RTN_MOVE_2;
        return;
    }
    if (actor->tactic_state < ADA_DIST_AIM_NEAR && ((AdaWalkEvadeGameView *)g_game_state)->pl_r_no_1 == 2 && !actor_is_target_in_front(actor, &g_player_actor)) {
        actor->routine = ADA_RTN_SIDESTEP;
        return;
    }
    if (dist < ADA_DIST_EVADE_NEAR && actor_calc_turn_step_xz(actor, p->pos_x, p->pos_z, ADA_EVADE_CONE_ANGLE) == 0 && !(actor->combat_flags & 1)) {
        actor_turn_toward_xz(actor, p->pos_x, p->pos_z, -ADA_WALK_TURN_SPEED);
    } else {
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_WALK_TURN_SPEED);
    }
    col_em_check_climb_drop(actor);
}

void adaai_decide_walk_follow(AdaWalkFollowActor *actor) {

    s32 rand_val;
    s32 evade_ofs;
    u16 stuck_timer;
    u16 evade_timer;
    u16 goal_dist;

    if (actor->combat_flags & 1) {
        if (!(actor->partner_flags & ADA_PFLAG_EVADING)) {
            stuck_timer = actor->combat_timer + 1;
            actor->combat_timer = stuck_timer;
            if ((s16) stuck_timer >= ADA_STUCK_EVADE_THRESH) {
                actor->partner_flags = (u16) (actor->partner_flags | ADA_PFLAG_EVADING);
                rand_val = actor_rand_u8();
                evade_ofs = ((((s32) (rand_val & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_WALK_EVADE_FRAMES_U;
                actor->evade_angle = (s16) (actor->rot_y - evade_ofs);
                return;
            }
        }
        if (!(actor->combat_flags & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(actor->partner_flags & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0U;
check_evade_mode:
        if (actor->partner_flags & ADA_PFLAG_EVADING) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_WALK_TURN_SPEED);
        evade_timer = actor->combat_timer - 1;
        actor->combat_timer = evade_timer;
        if ((evade_timer << 16) == 0) {
            actor->partner_flags = (u16) (actor->partner_flags & ADA_PFLAG_EVADING_CLR);
        }
    } else {
follow_player:
        goal_dist = actor->tactic_state;
        if (goal_dist < ADA_DIST_ARRIVED_U) {
            actor->routine = ADA_RTN_STOP_IDLE;
            return;
        }
        if (goal_dist >= ADA_DIST_FOLLOW_RUN_U) {
            actor->routine = RE2_RTN_MOVE_2;
            return;
        }
        if (goal_dist < ADA_DIST_AIM_NEAR_U) {
            if ((((AdaWalkStepGameView *)g_game_state)->pl_r_no_1 == 2) && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
                actor->routine = ADA_RTN_SIDESTEP;
                return;
            }
        }
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_WALK_TURN_SPEED);
        col_em_check_climb_drop(actor);
    }
}

void adaai_anim_walk_step(AdaWalkStepActor *actor) {

    S16x3 tbl;
    s32 flags;

    tbl = *(const S16x3 *)k_partner_walk_anim_ids;
    switch (((AdaWalkStepSubView *)actor)->r_no_2) {
    case PARTNER_ANIM_INIT:
        actor->anim_state = (tbl.a[actor->anim_slot] << 24) + NPC_ANIM_FLAGS_NORMAL;
        ((AdaWalkStepSubView *)actor)->r_no_2 = 1;
        actor->target_yaw = ADA_WALK_STOP_TIMEOUT;
        actor->turn_step = ADA_WALK_STOP_TIMEOUT;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), NPC_ANIM_SPEED_PARTNER);
        flags = *F5_PTR_GET(actor->anim_event_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        if (actor->tactic_state < ADA_DIST_EVADE_NEAR && (actor->combat_flags & 1)) {
            if (--actor->target_yaw == 0) {
                actor->routine = ADA_RTN_FACE_PLAYER;
            }
        } else {
            actor->target_yaw = ADA_WALK_STOP_TIMEOUT;
        }
        if (actor->tactic_timer < ADA_DIST_EVADE_NEAR) {
            if (--actor->turn_step == 0) {
                actor->routine = ADA_RTN_FACE_PLAYER;
            }
        } else {
            actor->turn_step = ADA_WALK_STOP_TIMEOUT;
        }
        break;
    }
    if (actor->floor_y < actor->move_timer - ADA_SLOPE_SLOW_DY) {
        actor->move_speed -= actor->move_speed / 3;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_run_evade(AdaRunEvadeActor *actor) {

    TargetObj *tgt = F5_PTR_GET(g_partner_ai_nearest_enemies, void);
    u32 dist = g_partner_ai_nearest_dists;

    if ((actor->combat_flags & 1) && !(actor->partner_flags & ADA_PFLAG_EVADING)) {
        actor->combat_timer++;
        if (actor->combat_timer >= ADA_STUCK_EVADE_THRESH) {
            s32 r1, r2, d;
            actor->partner_flags |= ADA_PFLAG_EVADING;
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            d = ((((r1 & BYTE_MASK) >> (r2 & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
            actor->combat_timer = ADA_RUN_EVADE_FRAMES;
            actor->evade_angle = actor->rot_y - d;
            return;
        }
    }
    if (!(actor->combat_flags & 1) && !(actor->partner_flags & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0;
    }
    if ((actor->partner_flags & ADA_PFLAG_EVADING) && actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_RUN_EVADE_TURN_SPEED);
        if (--actor->combat_timer == 0) {
            actor->partner_flags &= ~ADA_PFLAG_EVADING;
        }
        return;
    }
    if (actor->tactic_state < ADA_DIST_FOLLOW_WALK) {
        actor->routine = RE2_RTN_MOVE_1;
        return;
    }
    if (dist < ADA_DIST_AIM_NEAR && actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_z, ANGLE_90) == 0 && !(actor->combat_flags & 1)) {
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, -ADA_RUN_TURN_SPEED);
    } else {
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_RUN_TURN_SPEED);
    }
    col_em_check_climb_drop(actor);
}

void adaai_decide_run_follow(AdaRunFollowActor *actor) {

    s32 rand_val;
    s32 evade_ofs;
    u16 stuck_timer;
    u16 evade_timer;

    if (actor->combat_flags & 1) {
        if (!(actor->partner_flags & ADA_PFLAG_EVADING)) {
            stuck_timer = actor->combat_timer + 1;
            actor->combat_timer = stuck_timer;
            if ((s16) stuck_timer >= ADA_STUCK_EVADE_THRESH) {
                actor->partner_flags = (u16) (actor->partner_flags | ADA_PFLAG_EVADING);
                rand_val = actor_rand_u8();
                evade_ofs = ((((s32) (rand_val & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_RUN_EVADE_FRAMES_U;
                actor->evade_angle = (s16) (actor->rot_y - evade_ofs);
                return;
            }
        }
        if (!(actor->combat_flags & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(actor->partner_flags & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0U;
check_evade_mode:
        if (actor->partner_flags & ADA_PFLAG_EVADING) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_RUN_EVADE_TURN_SPEED);
        evade_timer = actor->combat_timer - 1;
        actor->combat_timer = evade_timer;
        if ((evade_timer << 16) == 0) {
            actor->partner_flags = (u16) (actor->partner_flags & ADA_PFLAG_EVADING_CLR);
        }
    } else {
follow_player:
        if ((u16) actor->tactic_state < ADA_THREAT_SCAN_RANGE_U) {
            actor->routine = RE2_RTN_MOVE_1;
            return;
        }
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_RUN_TURN_SPEED);
        col_em_check_climb_drop(actor);
    }
}

void adaai_anim_run_step(AdaRunStepActor *actor) {

    AdaRunAnimIdTbl tab = k_partner_run_anim_ids;
    u32 flags;

    switch (actor->r_no_2) {
    case PARTNER_ANIM_INIT: {
        u8 b = tab.a[actor->anim_slot];
        actor->r_no_2 = 1;
        actor->u1E8.anim_state = (b << 24) + NPC_ANIM_FLAGS_NORMAL;
    }
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), NPC_ANIM_SPEED_PARTNER);
        flags = *F5_PTR_GET(actor->anim_event_ptr, u32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(1, (((flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        break;
    }
    if (actor->u1E8.bytes.anim_blend != 0) {
        actor->move_speed >>= 1;
    }
    if (actor->floor_y < actor->move_timer - ADA_SLOPE_SLOW_DY) {
        actor->move_speed -= actor->move_speed / 3;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_sidestep_turn(AdaSidestepTurnActor *actor) {

    s32 turn_dir;

    if (actor->routine.b.r_no_2 == 0) {
        turn_dir = actor_calc_turn_step_xz(&g_player_actor, actor->pos_x, actor->pos_z, 1);
        actor->turn_step = (u16)(turn_dir * ADA_SIDESTEP_TURN_STEP);
        if ((turn_dir * ADA_SIDESTEP_TURN_CHECK) == 0) {
            actor->turn_step = ADA_SIDESTEP_TURN_STEP_U;
        }
        actor->step_cnt = 0;
    }
    if ((actor_calc_turn_step_yaw(actor, (s32)((AdaSidestepGameView *)g_game_state)->pl_rot_y, ANGLE_45) == 0) && (actor->step_cnt >= 6)) {
        actor->routine.w = RE2_RTN_MOVE_0;
    }
    if (actor->step_cnt >= ADA_SIDESTEP_MAX_STEPS) {
        actor->routine.w = RE2_RTN_MOVE_0;
    }
    actor->rot_y += actor->turn_step;
}

void adaai_anim_sidestep_step(AdaSidestepActor *actor, s32 anim_table, s32 anim_data) {

    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = k_partner_sidestep_anim_ids;
    switch (actor->r_no_2) {
    case PARTNER_ANIM_INIT:
        actor->anim_state = ((u32)tbl.a[actor->anim_slot] << 24) + NPC_ANIM_FLAGS_NORMAL;
        actor->r_no_2 = 1;
        actor->step_cnt = 0;
        v = actor_calc_turn_step_xz(&g_player_actor, actor->pos_x, actor->pos_z, 1);
        actor->turn_step = (s16)(v << 7);
        if (actor->turn_step == 0) {
            actor->turn_step = ADA_SIDESTEP_DEFAULT_TURN;
        }
        actor->target_yaw = ADA_SIDESTEP_TIMER_INIT;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_table), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_table), F5_PTR(void, anim_data), NPC_ANIM_SPEED_PARTNER);
        flags = *F5_PTR_GET(actor->anim_event_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        actor->step_cnt++;
        break;
    }
    if (((AdaSidestepBlendView *)actor)->anim_blend != 0) {
        actor->move_speed >>= 1;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_face_player(AdaFacePlayerActor *actor) {

    if (actor_calc_turn_step_xz(actor, ((AdaTurnGameView *)g_game_state)->pl_pos_x, ((AdaTurnGameView *)g_game_state)->pl_pos_z, ADA_FACE_PL_TURN_SPEED) == 0) {
        actor->routine = RE2_RTN_MOVE_0;
    } else {
        actor_turn_toward_xz(actor, ((AdaTurnGameView *)g_game_state)->pl_pos_x, ((AdaTurnGameView *)g_game_state)->pl_pos_z, ADA_FACE_PL_TURN_SPEED);
    }
}

void adaai_anim_turn_in_place(AdaTurnActor *actor) {

    AdaTurnAnimIdTbl tbl = *(const AdaTurnAnimIdTbl *)k_partner_walk_anim_ids;
    s32 flags;
    s32 v;

    switch (actor->r_no_2) {
    case PARTNER_ANIM_INIT:
        v = tbl.a[actor->anim_slot];
        actor->r_no_2 = 1;
        actor->move_speed = 0;
        actor->turn_speed = 0;
        actor->anim_state = (v << 24) + NPC_ANIM_FLAGS_NORMAL;
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->goal_x), F5_PTR(void, actor->goal_z), NPC_ANIM_SPEED_PARTNER);
        flags = *F5_PTR_GET(actor->anim_event_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        break;
    }
}

void adaai_dispatch_aim_substate(NpcRoutineView *actor) {
    F5_FPTR_GET(k_adaai_aim_substate_table[actor->r_no_2], k_adaai_aim_substate_table_PcFn)(actor);
}

void adaai_run_gun_combat(AdaGunCombatActor *actor) {
    partner_gun_dispatch_state(actor, actor->goal_x, actor->goal_z);
    if ((actor->r_no_2 != 0) || (actor->anim_blend == 0)) {
        actor_pin_foot_ik_anchor(actor, 0, 1);
    }
}
