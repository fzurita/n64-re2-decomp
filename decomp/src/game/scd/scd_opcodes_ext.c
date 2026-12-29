/* game/scd/scd_opcodes_ext.c (67 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define SCD_SCA_FLAGS_HIGH_MASK      0xFF80
#define SCD_ESP_POOL_COUNT           96
#define SCD_PART_OWNER_MASK          0x60
#define SCD_RTN_EVENT_BASE           0x04000000
#define SCD_RTN_EVENT_STOP           0x04140000
#define SCD_RTN_PARTNER_EVENT        0x04060000
#define SCD_IK_ACTIVE                0x80
#define SCD_IK_TRACK_POS             0x12
#define SCD_IK_LOOK_POS              0x2A
#define SCD_IK_LOCK_ANGLE            0x58
#define SCD_IK_EVENT_LOCK            0x92
#define SCD_PLAYER_ACTOR_ID_MAX      0x10U
#define SCD_TYPE_FLAGS_LOW_MASK      0xFFF
#define SCD_TYPE_FLAGS_CLEAR_EVENT   0xAFFF
#define SCD_STATUS_XA_ACTIVE         0x20
#define SCD_STATUS_FILE_OPEN         0x8000
#define SCD_STATUS_MIRROR_ENABLE     0x10000
#define SCD_STATUS_SCENARIO_B        0x02000000
#define SCD_STATUS_PARTNER_ACTIVE    0x10000000
#define SCD_STATUS_CLR_PARTNER       0xEFFFFFFF
#define SCD_ENEMY_WORK_SIZE          0x300
#define SCD_FLOOR_HEIGHT_UNIT        (-1800)
#define SCD_ENEMY_ID_LIMIT           0x40
#define SCD_ACTOR_TYPE_ENEMY         4
#define SCD_ACTOR_TYPE_NPC           0x80
#define SCD_EM_DEFAULT_COL_Y         0x5FA
#define SCD_EM_DEFAULT_COL_R         0x1C2
#define SCD_EM_MODEL_SHARE_ANIMS     0x80
#define SCD_EM_TYPE_IK_LOCK          0x4000
#define SCD_EM_SET_CMD_SIZE          0x16
#define SCD_XA_VOL_LIMIT             0x80U
#define SCD_SE_VOL_PERCENT_BASE      100
#define SCD_EQUIP_SLOT_NONE          0x80
#define SCD_WPN_FLAGS_MASK           0xF000
#define SCD_SHADOW_DEFAULT_SENTINEL  0xBFBF10
#define SCD_LIGHT_CUT_STRIDE         0x28
#define SCD_FLR_DISABLE_BIT          0x80
#define SCD_PARTNER_TYPE_AI_CTRL     0x400
#define SCD_PARTNER_TYPE_EVENT       0x5000
#define SCD_PARTNER_TYPE_CLR_AI      0xFBFF
#define SCD_PARTNER_MAX_HP           0xC8
#define SCD_ACTOR_ID_ADA             0x45
#define SCD_ACTOR_ID_SHERRY          0x4F
#define SCD_PARTNER_FLG_CLR_EVENT    0xDFFF
#define SCD_PART_GORE_BOMB_FLAGS     0x4A
#define SCD_PART_GORE_DOWN_FLAGS     0x1062
#define SCD_TEX_ANIM_CTRL_HIGH_MASK  0xC0
#define SCD_PARENT_REF_SHIFT         16
#define SCD_PLC_PLAYER_ID_MAX        16
#define SCD_PLC_PLAYER_SPD_OFFSET    16
#define SCD_PLC_NPC_ID_BASE          64
#define SCD_GUN_MUZZLE_HI_X          140
#define SCD_GUN_MUZZLE_HI_Y          605
#define SCD_GUN_MUZZLE_MID_X         145
#define SCD_GUN_MUZZLE_MID_Y         500
#define SCD_GUN_MUZZLE_MID_Z         (-25)
#define SCD_GUN_MUZZLE_LO_X          145
#define SCD_GUN_MUZZLE_LO_Y          265
#define SCD_GUN_MUZZLE_LO_Z          (-50)
#define SCD_FLR_ENTRY_HDR_OFS        12

enum ScdOwnerKind {
    SCD_OWNER_WORLD   = 0,
    SCD_OWNER_PLAYER  = 1,
    SCD_OWNER_PARTNER = 2,
    SCD_OWNER_ENEMY   = 3,
    SCD_OWNER_OMODEL  = 4
};

enum ScdPartOwnerKind {
    SCD_PART_OWNER_PLAYER  = 0,
    SCD_PART_OWNER_PARTNER = 1,
    SCD_PART_OWNER_ENEMY   = 2
};

enum ScdPlcDestAction {
    SCD_PLC_ACT_WALK      = 4,
    SCD_PLC_ACT_RUN       = 5,
    SCD_PLC_ACT_WALK_BACK = 7,
    SCD_PLC_ACT_LIMP_BACK = 8,
    SCD_PLC_ACT_LIMP      = 9,
    SCD_PLC_ACT_WALK_ALT  = 18
};

enum ScdPlcNeckMode {
    SCD_NECK_TRACK_POS   = 0,
    SCD_NECK_TRACK_ANGLE = 1,
    SCD_NECK_LOOK_DIR    = 2,
    SCD_NECK_LOOK_POS    = 3,
    SCD_NECK_LOCK_ANGLE  = 4,
    SCD_NECK_TRACK_ACTOR = 5,
    SCD_NECK_RESET       = 6
};

enum ScdPlcFlgOp {
    SCD_PLC_FLG_OR  = 0,
    SCD_PLC_FLG_SET = 1,
    SCD_PLC_FLG_XOR = 2
};

enum ScdPlcRotAxis {
    SCD_PLC_ROT_SPEED_X = 0,
    SCD_PLC_ROT_SPEED_Y = 1
};

enum ScdLightAxis {
    SCD_LIGHT_AXIS_X = 11,
    SCD_LIGHT_AXIS_Y = 12,
    SCD_LIGHT_AXIS_Z = 13
};

typedef struct {
    u8 opcode;
    u8 bank_id;
    s16 sfx_vol;
    s16 owner_ref;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
} ScdSeOnCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSeOnCmd) cmd;
} ScdSeOnCtx;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x334];
} ScdPosActor;
typedef struct {
    u8 pad0[0x19D38];
    F5_PTR_CELL(ScdPosActor) ptrs[34];
} ScdSeOnGameState;
typedef struct {
    u8 pad[8];
    u16 col_flags;
    u8 padA[6];
} ScdScaColElem;
typedef struct {
    u8 pad[0x20];
    F5_PTR_CELL(ScdScaColElem) sca_table;
} ScdScaRdtHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdScaRdtHdr) rdt_hdr;
} ScdScaGameState;
typedef struct {
    u8 opcode;
    u8 col_idx;
    u16 flags_val;
} ScdScaIdSetCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdScaIdSetCmd) pc;
} ScdScaIdSetCtx;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 esp_id;
    u16 parent_ref;
    u16 param_lo;
    u16 pos[3];
    s16 yaw;
} ScdEsprOnCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdEsprOnCmd) pc;
} ScdEsprOnCtx;
typedef struct {
    u8 opcode;
    u8 tag_lo;
    u16 esp_id;
    u16 parent_ref;
    u16 param_lo;
    u16 pos_x;
    u16 pos_y;
    u16 pos_z;
    u16 tag_hi;
} ScdEsprOn2Cmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdEsprOn2Cmd) pc;
} ScdEsprOn2Ctx;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ScdVec3u16;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ScdEspr3dVec;
typedef struct {
    u16 op_hdr;
    u16 esp_id;
    u16 parent_ref;
    u16 param_lo;
    u16 pos_x;
    u16 pos_y;
    u16 pos_z;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    s16 yaw;
} ScdEspr3dOnCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdEspr3dOnCmd) pc;
} ScdEspr3dOnCtx;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 opcode, tag_lo; u16 esp_id; u16 parent_ref; u16 param_lo, pos_x, pos_y, pos_z, rot_x, rot_y, rot_z, tag_hi; } ScdEspr3dOn2Cmd;
typedef struct { u8 pad0[0x1C]; F5_PTR_CELL(ScdEspr3dOn2Cmd) pc; } ScdEspr3dOn2Ctx;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdEsprKillCtx;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdEsprKillAllCtx;
typedef struct {
    u8 active;
    u8 state;
    u8 pad0[0x18 - 2];
    s16 timer;
    u8 pad1[0x6C - 0x1A];
    s32 parent_mtx;
    u8 pad2[0x7C - 0x70];
} ScdEspPoolSlot;
typedef struct {
    u8 pad00[0x38];
    u8 world_mat[0x178 - 0x38];
} ScdActorPart;
typedef struct {
    u8 pad00[0x14];
    u8 rot_mat[0x234 - 0x14];
    F5_PTR_CELL(ScdActorPart) parts;
} ScdParentActor;
typedef struct {
    u8 pad00[0x19D38];
    F5_PTR_CELL(ScdParentActor) actor_ptrs[18];
} ScdParentGameState;
typedef struct {
    u8 data[0x368];
} ScdOmodelMatSlot;
typedef struct {
    u8 opcode;
    u8 action_id;
    u8 anim_id;
    u8 flags;
} ScdPlcMotionCmd;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad8[0x1E0];
    u8 anim_id;
    s8 anim_frame;
    u8 pad1ea[0x7E];
    s16 plc_flags;
    u8 pad26a[6];
    s16 move_spd_x;
    s16 move_spd_y;
} ScdPlcMotionActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPlcMotionCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcMotionActor) target;
} ScdPlcMotionCtx;
typedef struct {
    u8 a;
    u8 b;
} ScdPlcSpeedPair;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 actor_id;
    u8 pad9[0x257];
    u16 dest_x;
    u16 dest_z;
    u8 pad264[3];
    u8 dest_flg;
    u16 plc_flags;
    u8 pad26A[6];
    s16 move_spd_x;
    s16 move_spd_y;
    u16 cur_dest_x;
    u16 cur_dest_z;
} ScdPlcDestActor;
typedef struct {
    u8 pad0[2];
    u8 action_id;
    u8 dest_flg;
    u16 dest_x;
    u16 dest_z;
} ScdPlcDestCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPlcDestCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcDestActor) target;
} ScdPlcDestCtx;
typedef struct { u8 pad[0x1C]; F5_PTR_CELL(u8) pc; } ScdPlcGunEffCtx;
typedef struct {
    u8 opcode;
    u8 mode;
    s16 tgt_x;
    s16 tgt_y;
    s16 tgt_z;
    s16 spd_pair;
} ScdPlcNeckCmd;
typedef struct {
    u8 pad0[0x13C];
    u8 turn_spd_h;
    u8 turn_spd_v;
    u8 pad13E[0x3A];
} ScdPlcNeckPart;
typedef struct {
    u8 pad0[0x20C];
    s16 neck_x;
    s16 neck_y;
    s16 neck_z;
    u8 pad212[0x22];
    F5_PTR_CELL(ScdPlcNeckPart) parts;
    u8 pad238[0x24];
    u8 ik_flg;
} ScdPlcNeckActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPlcNeckCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcNeckActor) target;
} ScdPlcNeckCtx;
typedef struct {
    u8 opcode;
    u8 op;
    u16 val;
} ScdPlcFlgCmd;
typedef struct {
    u8 pad[0x268];
    u16 plc_flags;
} ScdPlcFlgActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPlcFlgCmd) pc;
    u8 pad1[0x134];
    F5_PTR_CELL(ScdPlcFlgActor) target;
} ScdPlcFlgCtx;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcMotionActor) target;
    u8 pad158[0x18];
    s32 saved_routine;
} ScdPlcActorCtx;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 actor_id;
    u8 pad9[0x1A1];
    u16 type_flags;
    u8 pad1AC[0xB0];
    s8 ik_flg;
} ScdPlcRetActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcRetActor) target;
} ScdPlcRetCtx;
typedef struct {
    u8 opcode;
    u8 axis;
    u16 rot_spd;
} ScdPlcRotCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPlcRotCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPlcMotionActor) target;
} ScdPlcRotCtx;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 param_hi;
    u16 param_a;
    u16 param_b;
} ScdBgmTblSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdBgmTblSetCmd) pc;
} ScdBgmTblSetCtx;
typedef struct {
    u8 opcode;
    u8 chan_id;
    s16 target_val;
} ScdFadeAdjustCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdFadeAdjustCmd) pc;
} ScdFadeAdjustCtx;
typedef struct {
    u8 opcode;
    u8 chan_id;
    u16 voice_id;
} ScdXaOnCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdXaOnCmd) pc;
} ScdXaOnCtx;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 scroll_ofs;
} ScdScrMoveCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdScrMoveCmd) pc;
} ScdScrMoveCtx;
typedef struct {
    u8 opcode;
    u8 axis;
    u16 pos;
    u16 min_val;
    u16 max_val;
} ScdMirrorSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdMirrorSetCmd) pc;
} ScdMirrorSetCtx;
typedef struct {
    u8 opcode;
    u8 part_idx;
    u16 pos_x;
    u16 pos_z;
    u16 pos_y;
    u8 reserved;
    u8 fall_mode;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} ScdPartsDownCmd;
typedef struct {
    s32 be_flg;
    u8 pad_04[0x24];
    u16 pos_x;
    u16 pos_y;
    u16 pos_z;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad_34[0xDD];
    u8 fall_mode;
    u8 pad_112[0xC];
    s16 fall_timer;
    u8 pad_120[0x58];
} ScdDownPart;
typedef struct {
    u8 pad_00[0x234];
    F5_PTR_CELL(ScdDownPart) parts;
} ScdDownActor;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(ScdPartsDownCmd) pc;
    u8 pad_20[0x134];
    F5_PTR_CELL(ScdDownActor) target;
} ScdPartsDownCtx;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 strength;
    u16 duration;
} ScdRumbleSmallCmd;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(ScdRumbleSmallCmd) pc;
} ScdRumbleSmallCtx;
typedef struct {
    u8 opcode;
    u8 mode;
    u16 strength;
    u16 duration;
} ScdRumbleLargeCmd;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(ScdRumbleLargeCmd) pc;
} ScdRumbleLargeCtx;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 start_val;
    u8 end_val;
    u16 strength;
    u16 duration;
} ScdRumbleRampCmd;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(ScdRumbleRampCmd) pc;
} ScdRumbleRampCtx;
typedef struct {
    u8 pad00[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdEmSetCtx;
typedef struct {
    u8 opcode;
    u8 pad_byte;
    s8 slot_idx;
    u8 enemy_id;
    u16 type_flags;
    u8 floor_no;
    u8 sound_bank;
    u8 model_flags;
    u8 defeat_flag_id;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 yaw;
    u16 init_param_a;
    u16 init_param_b;
} ScdEmSetCmd;
typedef struct {
    u8 pad00[0x4C];
    u32 em_data_ptr;
} ScdEmSetRdtHdr;
typedef struct ScdEnemyWork {
    u32 be_flg;
    u32 routine_word;
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[2];
    u8 slot_id;
    u8 pad0D[0x1B];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 spawn_x;
    s16 spawn_y;
    s16 spawn_z;
    u8 pad3A[0x2A];
    s16 cdir_x;
    s16 cdir_y;
    s16 cdir_z;
    u8 pad6A[0xC2];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_center_x;
    s16 col_center_z;
    s16 col_y_min;
    s16 col_half_w;
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x64];
    u8 part_cnt;
    u8 tex_cnt;
    u8 floor_no;
    u32 anim_chunk_ptr;
    s16 water_y;
    u16 type_flags;
    u8 pad1AC[8];
    s16 home_x;
    s16 home_z;
    u8 pad1B8[0x2E];
    u8 dmg_flg;
    u8 pad1E7;
    u8 anim_id;
    u8 pad1E9[3];
    u8 ai_slot_mask;
    u8 pad1ED[3];
    s16 em_flg;
    u8 pad1F2[2];
    u16 init_param_a;
    u16 init_param_b;
    u8 pad1F8[0x20];
    u32 anim_delta_ptr;
    u32 extra_anim_0;
    u32 extra_anim_1;
    u32 extra_anim_2;
    u32 extra_anim_3;
    u8 pad22C[0x2C];
    u32 morph_data;
    u8 ik_flg;
    s16 ground_y;
    u8 pad260[8];
    s16 plc_flags;
    u8 defeat_flag_id;
    u8 model_flags;
    s16 neck_rot_z;
    u8 pad26E;
    u8 invuln_timer;
    s16 move_spd_x;
    s16 move_spd_y;
    s16 cur_dest_x;
    s16 cur_dest_z;
    u8 pad278[2];
    s16 scale;
    u8 pad27C[4];
    u32 ext_flg_0;
    u32 shadow_enabled;
    u8 pad288[4];
    u32 dist_to_pl;
    u32 ext_flg_1;
    u8 pad294[2];
    u8 sound_bank;
    u8 pad297[9];
    u32 pre_draw_cb;
    u32 post_draw_cb;
    u8 pad2A8[6];
    s16 ai_state_ext;
} ScdEnemyWork;
typedef struct {
    u8 pad00[0x1827C];
    F5_PTR_CELL(ScdEmSetRdtHdr) rdt_hdr;
    u8 pad18280[4];
    u32 arena_cursor;
    u8 pad18288[4];
    F5_PTR_CELL(F5_PTR_CELL(ScdEnemyWork)) enemy_list_end;
    u8 pad18290[0x17CC];
    u32 status_flg;
    u8 pad19A60[0x16];
    u8 enemy_count;
    u8 pad19A77[0x2C1];
    F5_PTR_CELL(ScdEnemyWork) actor_ptrs[32];
    u8 pad19DB8[0x7840];
    s16 scenario_id;
} ScdEmSetGameState;
typedef struct {
    u8 pad00[0x145C];
    u32 em_data_ptr;
    F5_PTR_CELL(ScdEnemyWork) last_em_actor;
    u8 em_load_state;
    u8 pad1465;
    u8 last_em_id;
    u8 last_model_flags;
    u8 last_motion_grp;
    u8 pad1469[3];
    u8 em_se_bank_a;
    u8 em_se_bank_b;
} ScdVmWork;
typedef struct {
    u8 opcode;
    u8 expect_val;
    u16 key_mask;
} ScdKeyCkCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdKeyCkCmd) pc;
} ScdKeyCkCtx;
typedef struct {
    u8 pad[0x18264];
    s32 key_held;
} ScdKeyCkGameState;
typedef struct {
    u8 pad[0x18268];
    u32 key_trg;
} ScdTrgCkGameState;
typedef struct {
    u8 opcode;
    u8 expect_val;
    u16 key_mask;
} ScdTrgCkCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdTrgCkCmd) pc;
} ScdTrgCkCtx;
typedef struct {
    u8 opcode;
    u8 chan_id;
    u8 mode;
    u8 color_idx;
    u16 rate;
} ScdFadeSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdFadeSetCmd) pc;
} ScdFadeSetCtx;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT;
typedef struct {
    s16 cur_alpha;
    u8 pad2[0x2A];
} FadeSlot;
typedef struct {
    u8 pad[0x19A5C];
    u32 status_flg;
} ScdXaOnGameState;
typedef struct {
    u8 pad[0x146E];
    u8 saved_se_vol;
} ScdSeVolVmWork;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdSeVolCtx;
typedef struct {
    s32 f[10];
} ScdVideoModeEntry;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(s8) pc;
} ScdShakeOnCtx;
typedef struct {
    u8 pad00[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdItemNumCkCtx;
typedef struct {
    u8 pad00[8];
    u8 equip_slot;
} ScdItemStatWork;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 extra;
    u8 pad_byte;
} ScdInvSlot;
typedef struct {
    u8 pad00[0x21818];
    ScdInvSlot inventory[16];
} ScdItemNumGameState;
typedef struct {
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} ScdInvSlotSigned;
typedef struct {
    u8 pad[0x21818];
    ScdInvSlotSigned inventory[64];
} ScdItemLostGameState;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 extra;
    u8 pad_byte;
} ScdItemDecSlot;
typedef struct {
    u8 pad[0x21818];
    ScdItemDecSlot items[16];
} ScdItemDecGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdItemDecCtx;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdWeaponChgCtx;
typedef struct {
    u8 pad[0x1AA];
    u16 wpn_id;
} ScdWeaponPlayer;
typedef struct {
    u8 pad[8];
    u8 equip_slot;
    u8 reserved;
    u8 equip_wpn_id;
} ScdWeaponStatWork;
typedef struct {
    u8 pad0[0x18284];
    u32 arena_cursor;
} ScdItemGetGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdItemGetCtx;
typedef struct {
    u16 ofs_x;
    u16 ofs_z;
    u16 radius_x;
    u16 radius_z;
} ScdShadowSlot;
typedef struct {
    u8 pad0[0x208];
    F5_PTR_CELL(ScdShadowSlot) shadow_slot;
} ScdKageActor;
typedef struct {
    u32 default_shadow_col;
    u8 pad4[0x19D34];
    F5_PTR_CELL(ScdKageActor) actor_ptrs[16];
} ScdKageGameState;
typedef struct {
    u8 opcode;
    u8 actor_kind;
    s8 actor_idx;
    u8 col_r;
    u8 col_g;
    u8 col_b;
    u16 radius_x;
    u16 radius_z;
    u16 ofs_x;
    u16 ofs_z;
} ScdKageSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdKageSetCmd) pc;
} ScdKageSetCtx;
typedef struct {
    u8 pad0[0x2C];
    F5_PTR_CELL(u8) light_cuts;
} ScdLightPosRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdLightPosRdtHdr) rdt_hdr;
    u8 pad1[0x937C];
    s16 cur_cut_no;
} ScdLightPosGameState;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 light_idx;
    u8 axis;
    u16 coord;
} ScdLightPosCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdLightPosCmd) pc;
} ScdLightPosCtx;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ScdLightPosVec;
typedef struct {
    u8 pad0[0x10];
    ScdLightPosVec e[4];
} ScdLightCutEntry;
typedef struct {
    u8 pad[0x22];
    u16 intensity[3];
} ScdLightKidoEntry;
typedef struct {
    u8 pad[0x2C];
    F5_PTR_CELL(ScdLightKidoEntry) light_cuts;
} ScdLightKidoRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdLightKidoRdtHdr) rdt_hdr;
    u8 pad1[0x937C];
    s16 cur_cut_no;
} ScdLightKidoGameState;
typedef struct {
    u8 opcode;
    u8 light_idx;
    u16 intensity;
} ScdLightKidoCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdLightKidoCmd) pc;
} ScdLightKidoCtx;
typedef struct {
    u8 pad[0x2C];
    F5_PTR_CELL(u8) light_cuts;
} ScdLightColRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdLightColRdtHdr) rdt_hdr;
    u8 pad1[0x215FC - 0x18280];
    s16 cur_cut_no;
} ScdLightColGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdLightColCtx;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ScdLightPos2Vec;
typedef struct {
    u8 pad[0x10];
    ScdLightPos2Vec tris[4];
} ScdLightCut2Entry;
typedef struct {
    u8 pad[0x2C];
    F5_PTR_CELL(ScdLightCut2Entry) light_cuts;
} ScdLightPos2RdtHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdLightPos2RdtHdr) rdt_hdr;
} ScdLightPos2GameState;
typedef struct {
    u8 opcode;
    u8 cut_idx;
    u8 light_idx;
    u8 axis;
    u16 coord;
} ScdLightPos2Cmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdLightPos2Cmd) pc;
} ScdLightPos2Ctx;
typedef struct {
    u8 pad[0x22];
    u16 intensity[3];
} ScdLightKido2Entry;
typedef struct {
    u8 pad[0x2C];
    F5_PTR_CELL(ScdLightKido2Entry) light_cuts;
} ScdLightKido2RdtHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdLightKido2RdtHdr) rdt_hdr;
} ScdLightKido2GameState;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 cut_idx;
    u8 light_idx;
    u16 intensity;
} ScdLightKido2Cmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdLightKido2Cmd) pc;
} ScdLightKido2Ctx;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdLightCol2Ctx;
typedef struct {
    u8 pad0[0x2C];
    F5_PTR_CELL(u8) light_cuts;
} ScdLightCol2RdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdLightCol2RdtHdr) rdt_hdr;
} ScdLightCol2GameState;
typedef struct {
    u8 pad[0x21270];
    u16 bg_scroll_ofs;
} ScdScrMoveGameState;
typedef struct {
    u16 floor_flags;
    u8 pad[0xA];
} ScdFloorEntry;
typedef struct {
    u8 pad[0x34];
    F5_PTR_CELL(ScdFloorEntry) floor_table;
} ScdFloorRdtHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdFloorRdtHdr) rdt_hdr;
} ScdFloorGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdFloorSetCtx;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad1[0x7F00];
    u16 partner_hp;
} ScdSplcRetGameState;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 actor_id;
    u8 pad1[0x1A1];
    u16 type_flags;
    u8 pad2[0x46];
    u16 hp;
    u8 pad3[0xA];
    s16 max_hp;
    u8 pad4[0x54];
    F5_PTR_CELL(s32) look_target;
    u8 pad5[4];
    s8 ik_flg;
    u8 pad6[0x5B];
    u16 partner_flg;
} ScdSplcRetActor;
typedef struct {
    u8 pad0[0x1C];
    s32 pc;
    u8 pad1[0x134];
    F5_PTR_CELL(ScdSplcRetActor) target;
} ScdSplcRetCtx;
typedef struct ScdSplcSceActor ScdSplcSceActor;
struct ScdSplcSceActor {
    u8 pad0[4];
    u32 routine_word;
    u8 pad1[0x1AA - 8];
    u16 type_flags;
    u8 pad2[0x1F2 - 0x1AC];
    s16 hp;
    u8 pad3[0x1FE - 0x1F4];
    s16 max_hp;
    u8 pad4[0x254 - 0x200];
    F5_PTR_CELL(ScdSplcSceActor) look_target;
    u8 pad5[0x25C - 0x258];
    u8 ik_flg;
};
typedef struct {
    u8 pad0[0x1C];
    s32 pc;
    u8 pad1[0x154 - 0x20];
    F5_PTR_CELL(ScdSplcSceActor) target;
} ScdSplcSceCtx;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
} ScdSplcSceGameState;
typedef struct {
    u8 pad0[0x1F2];
    s16 hp;
    u8 pad1[0xA];
    s16 max_hp;
} ScdPartnerActor;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(ScdPartnerActor) partner_ptr;
    u8 pad1[0x2195F - 0x19D40];
    s8 partner_state;
    s16 partner_hp;
} ScdSplcHpGameState;
typedef struct {
    u8 pad0[0x19A41];
    u8 mirror_axis;
    u16 mirror_pos;
    u16 mirror_max;
    u16 mirror_min;
    u8 pad1[0x14];
    s32 status_flg;
} ScdMirrorGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdSimpleCtx;
typedef struct {
    u8 pad0[0x21962];
    u8 gore_flags;
} ScdPartsBombGameState;
typedef struct {
    u32 be_flg;
    u8 pad4[0x5C];
    u32 color_rgb;
    u8 pad64[0xCC];
    u16 vel_x;
    u16 vel_y;
    u16 vel_z;
    u16 rot_spd_y;
    s16 timer;
    u8 pad13A[2];
    u16 rot_spd_x;
    u8 pad13E[0x3A];
} ScdBombPart;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(ScdBombPart) parts;
} ScdBombActor;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 part_idx;
    u8 col_r;
    u8 col_g;
    u8 col_b;
    u16 vel_x;
    u16 vel_z;
    u16 rot_spd_x;
    u16 vel_y;
    u16 rot_spd_y;
} ScdPartsBombCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPartsBombCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdBombActor) target;
} ScdPartsBombCtx;
typedef struct {
    u8 pad[0x21962];
    u8 gore_flags;
} ScdPartsDownGameState;
typedef struct { u8 ctrl_mode, param_a, param_b, param_c; u8 pad4[0x14]; s32 owner_actor; } ScdTexAnimEntry;
typedef struct { ScdTexAnimEntry entries[30]; u8 pad348[2]; u8 count; } ScdTexAnimTable;
typedef struct { u8 pad0[0x1C]; F5_PTR_CELL(u8) pc; u8 pad20[0x134]; s32 target; } ScdColChgCtx;
typedef struct {
    u8 pad0[0x19C72];
    u16 pl_hp_cur;
    u8 pad1[0xA];
    u16 pl_hp_max;
    u8 pad2[0xB4];
    s16 poison_flg;
    s8 poison_timer;
} ScdPoisonClrGameState;
typedef struct {
    u8 pad[0x19A5C];
    u32 status_flg;
    u32 event_flg;
} ScdFileOpenGameState;
typedef struct {
    u8 pad0[0x10];
    s8 menu_mode;
    u8 pad1[0x3579];
    u8 file_id;
} ScdFileStatWork;
typedef struct {
    u8 sub_mode;
    u8 pad[0x43];
    u32 saved_event_flg;
} ScdGameLoopCtrl;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdFileOpenCtx;
typedef struct {
    u8 pad[0x28];
    s32 x;
    s32 y;
    s32 z;
} ScdLosActor;
typedef struct {
    u8 pad[0x19D38];
    F5_PTR_CELL(ScdLosActor) ents[16];
} ScdLosGameState;
typedef struct {
    u8 opcode;
    u8 actor_a;
    u8 actor_b;
    u8 ray_mode;
    u16 ray_flags;
} ScdLosCkCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdLosCkCmd) pc;
} ScdLosCkCtx;
typedef struct {
    u8 pad[0x19D34];
    u16 poison_flg;
} ScdPoisonCkGameState;
typedef struct {
    u8 pad[0x19D34];
    s16 poison_flg;
    s8 poison_timer;
} ScdResetPoisonGameState;

extern ScdPosActor g_omodel_array[];
extern ScdEspPoolSlot g_esp_slot_pool[96];
extern ScdOmodelMatSlot g_omodel_matrix_slots[];
extern u8 k_gte_identity_mtx[];
extern ScdPlcSpeedPair k_scd_plc_walk_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_walk_back_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_limp_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_limp_back_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_run_speed_table[];
extern F5_PTR_CELL(ScdEmSetCmd) g_scd_em_set_cmd_ptr;
extern u8 g_enemy_defeated_flags_a[];
extern u8 g_enemy_defeated_flags_b[];
extern FadeSlot g_fade_channels[];
extern u8 g_rom_voice_volume;
extern u8 g_snd_se_master_vol;
extern ScdVideoModeEntry g_gfx_video_mode_table[];
extern s32 g_main_active_video_mode;
extern s32 k_tag_scd_itp;
extern u16 k_stat_item_icon_rom_ids[];
extern ScdTexAnimTable g_omodel_tex_anim_table;
extern s32 g_scd_col_chg_anim_timer;
extern ScdGameLoopCtrl g_gameloop_ctrl;
extern s32 g_player_state_word;

extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s32 esp_spawn_basic(u32, s32, void *, u16 *);
extern s32 esp_spawn_ext(u32, u32, void *, ScdVec3u16 *);
extern s32 esp_spawn_with_rot(u32, s32, void *, ScdEspr3dVec *, ScdEspr3dVec *);
extern s32 esp_spawn_ext_with_rot(u32, u32, void *, SVECTOR *, SVECTOR *);
extern s32 esp_kill_by_bank_id(u8, u8, void *);
extern s32 esp_kill_by_tag(s32);
extern void esp_kill_all(void);
extern s32 esp_set_cmd_by_bank_id(u8, u8, s32, s32);
s32 bitflag_test(u8 *, u32);
void em_mgr_load_enemy_overlay(u32);
u32 scd_get_enemy_motion_group(u32);
u32 em_mgr_load_enemy_assets(u32, ScdEnemyWork *, u32);
u32 mdlutil_clone_model_instance(ScdEnemyWork *, ScdEnemyWork *, u32);
u32 skelanim_assign_part_buffer(ScdEnemyWork *, u32);
u32 skelanim_init_skeleton_full(ScdEnemyWork *, u32, u32, u32);
void morph_anim_init_actor_data(ScdEnemyWork *, u32);
extern void sndmgr_exec_bgm_cmd(u32);
extern void sndmgr_set_bank_param_be(u32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void rom_voice_play(u8, u16);
extern void se_bank_apply_master_volume(s32);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void statcore_compact_inventory(void);
extern void main_request_bg_zbuf_clear(void);
extern void wpn_load_model_and_anim(ScdWeaponPlayer *);
extern void wpn_unload_parts(ScdWeaponPlayer *);
extern s32 rom_archive_load_entry(u16, void *, s32, void *);
extern void statmenu_insert_item_and_icon(u32, u8, void *);
extern void shadow_set_slot_color(void *, u32);
extern void fmvplay_start_movie(s32);
extern s32 sca_raycast_los(s32 *, s32 *, u32, u32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 g_scd_vm_work[];
extern u8 g_stat_work[];
extern void fade_set_channel_rect(s32, s32, s32, RECT *);
extern s32 statcore_find_item_slot(s32);
void *scd_resolve_parent_matrix(s8 owner_code, s8 slot_idx);

s32 scd_op_se_on(ScdSeOnCtx *ctx) {
    s32 pos[3];
    ScdSeOnCmd *cmd;
    ScdPosActor *ent;
    s32 x, y, z;
    u8 a3;
    s32 a2;
    s32 a1;

    cmd = F5_PTR_GET(ctx->cmd, ScdSeOnCmd);
    a1 = cmd->owner_ref;
    a3 = cmd->bank_id;
    a2 = cmd->sfx_vol;
    switch ((u32)a1 >> 8) {
    case SCD_OWNER_WORLD:
        z = y = x = 0;
        goto set_pos;
    case SCD_OWNER_PLAYER:
        ent = F5_PTR_GET(((ScdSeOnGameState *)g_game_state)->ptrs[0], ScdPosActor);
        break;
    case SCD_OWNER_PARTNER:
        ent = F5_PTR_GET(((ScdSeOnGameState *)g_game_state)->ptrs[1], ScdPosActor);
        break;
    case SCD_OWNER_ENEMY:
        ent = F5_PTR_GET(((ScdSeOnGameState *)g_game_state)->ptrs[(a1 & BYTE_MASK) + 2], ScdPosActor);
        break;
    case SCD_OWNER_OMODEL:
        ent = &g_omodel_array[a1 & BYTE_MASK];
        break;
    }
    x = ent->x;
    y = ent->y;
    z = ent->z;
set_pos:
    pos[0] = cmd->ofs_x + x;
    pos[1] = cmd->ofs_y + y;
    pos[2] = cmd->ofs_z + z;
    sndmgr_queue_sfx_3d(((u32)a3 << 24) | (((u32)a2 >> 8) << 16) | (a2 & BYTE_MASK), pos);
    F5_PTR_SET(ctx->cmd, ScdSeOnCmd, cmd + 1);
    return 1;
}

s32 scd_op_sca_id_set(ScdScaIdSetCtx *ctx) {
    ScdScaIdSetCmd *cmd = F5_PTR_GET(ctx->pc, ScdScaIdSetCmd);
    u32 idx = cmd->col_idx + 1;
    ScdScaColElem *elem = &F5_PTR_GET(F5_PTR_GET(((ScdScaGameState *)g_game_state)->rdt_hdr, ScdScaRdtHdr)->sca_table, ScdScaColElem)[idx];
    elem->col_flags = (elem->col_flags & BIT_MASK_7) | (cmd->flags_val & SCD_SCA_FLAGS_HIGH_MASK);
    F5_PTR_SET(ctx->pc, ScdScaIdSetCmd, cmd + 1);
    return 1;
}

s32 scd_op_espr_on(ScdEsprOnCtx *ctx) {
    u16 pos[3];
    u32 esp_id;
    ScdEsprOnCmd *p = F5_PTR_GET(ctx->pc, ScdEsprOnCmd);
    u32 param_val = p->parent_ref;
    void *tmp;
    u32 a0;

    esp_id = p->esp_id;
    tmp = scd_resolve_parent_matrix((s32)(param_val << 16) >> 24, (s8)param_val);
    param_val = p->param_lo;
    a0 = ((esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16) | param_val;
    pos[0] = p->pos[0];
    pos[1] = p->pos[1];
    pos[2] = p->pos[2];
    esp_spawn_basic(a0, p->yaw, tmp, pos);
    F5_PTR_SET(ctx->pc, ScdEsprOnCmd, p + 1);
    return 1;
}

s32 scd_op_espr_on2(ScdEsprOn2Ctx *ctx) {
    ScdVec3u16 pos;
    u32 esp_id;
    ScdEsprOn2Cmd *p;
    u32 param_val;
    void *parent_mtx;
    u32 a0;

    p = F5_PTR_GET(ctx->pc, ScdEsprOn2Cmd);
    param_val = p->parent_ref;
    esp_id = p->esp_id;
    parent_mtx = scd_resolve_parent_matrix((s32)(param_val << 16) >> 24, (s8)param_val);
    param_val = p->param_lo;
    a0 = ((esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16);
    pos.x = p->pos_x;
    pos.y = p->pos_y;
    pos.z = p->pos_z;
    esp_spawn_ext(a0 | param_val, (p->tag_hi << 16) | p->tag_lo, parent_mtx, &pos);
    F5_PTR_SET(ctx->pc, ScdEsprOn2Cmd, p + 1);
    return 1;
}

s32 scd_op_espr3d_on(ScdEspr3dOnCtx *ctx) {
    ScdEspr3dOnCmd *cmd = F5_PTR_GET(ctx->pc, ScdEspr3dOnCmd);
    u32 esp_id = cmd->esp_id;
    s32 parent_ref = cmd->parent_ref;
    void *res;
    u32 id;
    ScdEspr3dVec v1;
    ScdEspr3dVec v2;

    parent_ref <<= SCD_PARENT_REF_SHIFT;
    res = scd_resolve_parent_matrix(parent_ref >> 24, (parent_ref << 8) >> 24);
    id = ((esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16) | cmd->param_lo;
    v1.x = cmd->pos_x;
    v1.y = cmd->pos_y;
    v1.z = cmd->pos_z;
    v2.x = cmd->rot_x;
    v2.y = cmd->rot_y;
    v2.z = cmd->rot_z;
    esp_spawn_with_rot(id, cmd->yaw, res, &v1, &v2);
    F5_PTR_SET(ctx->pc, ScdEspr3dOnCmd, cmd + 1);
    return 1;
}

s32 scd_op_espr3d_on2(ScdEspr3dOn2Ctx *ctx) {
    SVECTOR v1, v2;
    ScdEspr3dOn2Cmd *op = F5_PTR_GET(ctx->pc, ScdEspr3dOn2Cmd);
    s32 esp_id = op->esp_id;
    s32 parent_ref = (s16)op->parent_ref; void *res = scd_resolve_parent_matrix(parent_ref >> 8, (s8)parent_ref);
    u32 a0 = (((u32)esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16) | op->param_lo;
    v1.vx = op->pos_x; v1.vy = op->pos_y; v1.vz = op->pos_z;
    v2.vx = op->rot_x; v2.vy = op->rot_y; v2.vz = op->rot_z;
    esp_spawn_ext_with_rot(a0, (op->tag_hi << 16) | op->tag_lo, res, &v1, &v2);
    F5_PTR_SET(ctx->pc, ScdEspr3dOn2Cmd, op + 1);
    return 1;
}

s32 scd_op_espr_kill(ScdEsprKillCtx *ctx) {
    void *ret = scd_resolve_parent_matrix((s8)F5_PTR_GET(ctx->pc, u8)[3], (s8)F5_PTR_GET(ctx->pc, u8)[4]);
    esp_kill_by_bank_id(F5_PTR_GET(ctx->pc, u8)[1], F5_PTR_GET(ctx->pc, u8)[2], ret);
    F5_PTR_ADD(ctx->pc, u8, 5);
    return 1;
}

s32 scd_op_espr_kill_id(ScdSimpleCtx *ctx) {
    esp_kill_by_tag(F5_PTR_GET(ctx->pc, u8)[1]);
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_espr_kill_all(ScdEsprKillAllCtx *ctx) {
    u8 *cmd = F5_PTR_GET(ctx->pc, u8);
    u8 type = cmd[1];

    if (type != 6) {
        s32 id = (s32)F5_PTR_ADDR(scd_resolve_parent_matrix((s8)type, (s8)cmd[2]));
        u32 i;
        for (i = 0; i < SCD_ESP_POOL_COUNT; i++) {
            if (g_esp_slot_pool[i].parent_mtx == id) {
                g_esp_slot_pool[i].state = 0;
                g_esp_slot_pool[i].active = 0;
                g_esp_slot_pool[i].timer = 0;
            }
        }
    } else {
        esp_kill_all();
    }
    F5_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_espr_ctl(ScdSimpleCtx *ctx) {
    u8 *cmd = F5_PTR_GET(ctx->pc, u8);

    esp_set_cmd_by_bank_id(cmd[1], cmd[2], cmd[3], F5_PTR_ADDR(scd_resolve_parent_matrix((s8)cmd[4], (s8)cmd[5])));
    F5_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

void *scd_resolve_parent_matrix(s8 owner_code, s8 slot_idx) {
    ScdParentActor *w;

    if ((owner_code & S8_SIGN_BIT) == 0) {
        switch (owner_code) {
        case SCD_OWNER_WORLD:
            return k_gte_identity_mtx;
        case SCD_OWNER_PLAYER:
            return F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[0], ScdParentActor)->rot_mat;
        case SCD_OWNER_PARTNER:
            return F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[1], ScdParentActor)->rot_mat;
        case SCD_OWNER_ENEMY:
            return F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[slot_idx + 2], ScdParentActor)->rot_mat;
        case SCD_OWNER_OMODEL:
            return &g_omodel_matrix_slots[slot_idx];
        }
    } else {
        switch ((owner_code & SCD_PART_OWNER_MASK) >> 5) {
        case SCD_PART_OWNER_PLAYER:
            w = F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[0], ScdParentActor);
            break;
        case SCD_PART_OWNER_PARTNER:
            w = F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[1], ScdParentActor);
            break;
        case SCD_PART_OWNER_ENEMY:
            w = F5_PTR_GET(((ScdParentGameState *)g_game_state)->actor_ptrs[slot_idx + 2], ScdParentActor);
            break;
        }
        return F5_PTR_GET(w->parts, ScdActorPart)[owner_code & BIT_MASK_5].world_mat;
    }
}

s32 scd_op_plc_motion(ScdPlcMotionCtx *ctx) {
    ScdPlcMotionCmd *a = F5_PTR_GET(ctx->pc, ScdPlcMotionCmd);
    ScdPlcMotionActor *b = F5_PTR_GET(ctx->target, ScdPlcMotionActor);
    s32 b2 = a->anim_id;
    s32 b3 = a->flags;
    s32 b1 = a->action_id;

    b->anim_frame = 0;
    b->move_spd_x = 0;
    b->move_spd_y = 0;
    b->routine_word = (b1 << 16) | SCD_RTN_EVENT_BASE;
    b->anim_id = b2;
    b->plc_flags = b3;
    F5_PTR_ADD(ctx->pc, ScdPlcMotionCmd, 1);
    return 1;
}

s32 scd_op_plc_dest(ScdPlcDestCtx *ctx) {
    ScdPlcDestActor *a2 = F5_PTR_GET(ctx->target, ScdPlcDestActor);
    ScdPlcDestCmd *t0 = F5_PTR_GET(ctx->pc, ScdPlcDestCmd);
    u32 a3 = a2->actor_id;
    u32 a1 = t0->action_id;
    u8 b3;

    if (!(a2->plc_flags & 4) || ((u8 *)a2)[5] != a1) {
        a2->routine_word = (a1 << 16) | SCD_RTN_EVENT_BASE;
    }
    if (a3 < SCD_PLC_PLAYER_ID_MAX) {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->move_spd_x = k_scd_plc_walk_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->move_spd_x = k_scd_plc_run_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->move_spd_x = k_scd_plc_walk_back_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->move_spd_x = k_scd_plc_limp_back_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->move_spd_x = k_scd_plc_limp_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        }
    } else {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->move_spd_x = k_scd_plc_walk_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->move_spd_x = k_scd_plc_run_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->move_spd_x = k_scd_plc_walk_back_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->move_spd_x = k_scd_plc_limp_back_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->move_spd_x = k_scd_plc_limp_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        }
    }
    b3 = t0->dest_flg;
    a2->plc_flags = 0;
    a2->move_spd_y = 0;
    a2->dest_flg = b3;
    a2->dest_x = t0->dest_x;
    a2->dest_z = t0->dest_z;
    a2->cur_dest_x = a2->dest_x;
    a2->cur_dest_z = a2->dest_z;
    F5_PTR_SET(ctx->pc, ScdPlcDestCmd, t0 + 1);
    return 1;
}

s32 scd_op_plc_gun(ScdPlcActorCtx *ctx) {
    ScdPlcMotionActor *target = F5_PTR_GET(ctx->target, ScdPlcMotionActor);

    target->routine_word = (F5_PTR_GET(ctx->pc, u8)[1] << 16) | SCD_RTN_EVENT_BASE;
    target->move_spd_x = 0;
    target->move_spd_y = 0;
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_plc_gun_eff_noop(ScdPlcGunEffCtx *ctx) {
    s32 sp[3];
    sp[0] = SCD_GUN_MUZZLE_HI_X; sp[1] = SCD_GUN_MUZZLE_HI_Y; sp[2] = 0;
    sp[0] = SCD_GUN_MUZZLE_MID_X; sp[1] = SCD_GUN_MUZZLE_MID_Y; sp[2] = SCD_GUN_MUZZLE_MID_Z;
    sp[0] = SCD_GUN_MUZZLE_LO_X; sp[1] = SCD_GUN_MUZZLE_LO_Y; sp[2] = SCD_GUN_MUZZLE_LO_Z;
    F5_PTR_POSTINC(ctx->pc, u8);
    return 1;
}

s32 scd_op_plc_neck(ScdPlcNeckCtx *ctx) {
    ScdPlcNeckActor *obj = F5_PTR_GET(ctx->target, ScdPlcNeckActor);
    s32 mode = F5_PTR_GET(ctx->pc, ScdPlcNeckCmd)->mode;
    ScdPlcNeckCmd *cmd;
    ScdPlcNeckPart *sub;
    s32 spd_pair, tgt_x, tgt_y, tgt_z;

    obj->ik_flg = SCD_IK_ACTIVE;
    cmd = F5_PTR_GET(ctx->pc, ScdPlcNeckCmd);
    sub = &F5_PTR_GET(obj->parts, ScdPlcNeckPart)[8];
    tgt_x = cmd->tgt_x;
    tgt_y = cmd->tgt_y;
    tgt_z = cmd->tgt_z;
    spd_pair = cmd->spd_pair;
    switch (mode) {
    case SCD_NECK_TRACK_POS:
        obj->ik_flg |= SCD_IK_TRACK_POS;
        break;
    case SCD_NECK_LOOK_DIR:
        obj->ik_flg |= 8;
        break;
    case SCD_NECK_LOOK_POS:
        obj->ik_flg |= SCD_IK_LOOK_POS;
        break;
    case SCD_NECK_LOCK_ANGLE:
        obj->ik_flg |= SCD_IK_LOCK_ANGLE;
        break;
    case SCD_NECK_TRACK_ANGLE:
    case SCD_NECK_TRACK_ACTOR:
        obj->ik_flg |= 4;
        break;
    case SCD_NECK_RESET:
        obj->ik_flg = 0;
        break;
    }
    obj->neck_x = tgt_x;
    obj->neck_y = tgt_y;
    obj->neck_z = tgt_z;
    if (mode == SCD_NECK_TRACK_ACTOR) {
        switch (obj->neck_x) {
        case SCD_OWNER_PLAYER:
            obj->neck_x = 0;
            break;
        case SCD_OWNER_PARTNER:
            obj->neck_x = 1;
            break;
        default:
            obj->neck_x = obj->neck_y + 2;
            break;
        }
        obj->neck_y = -S16_SIGN_BIT;
    }
    {
        u32 hi;
        do {
            hi = (u32)spd_pair >> 8;
        } while (0);
        sub->turn_spd_h = hi;
    }
    sub->turn_spd_v = spd_pair;
    F5_PTR_POSTINC(ctx->pc, ScdPlcNeckCmd);
    return 1;
}

s32 scd_op_plc_ret(ScdPlcRetCtx *ctx) {
    ScdPlcRetActor *target = F5_PTR_GET(ctx->target, ScdPlcRetActor);

    target->routine_word = RE2_RTN_MOVE_0;
    if (target->actor_id < SCD_PLAYER_ACTOR_ID_MAX) {
        target->type_flags &= SCD_TYPE_FLAGS_LOW_MASK;
    }
    target->ik_flg = 0;
    target->type_flags &= SCD_TYPE_FLAGS_CLEAR_EVENT;
    F5_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_plc_stop(ScdPlcActorCtx *ctx) {
    s32 cur_routine;
    ScdPlcMotionActor *target = F5_PTR_GET(ctx->target, ScdPlcMotionActor);

    cur_routine = target->routine_word;
    if (cur_routine == SCD_RTN_EVENT_STOP) {
        target->routine_word = ctx->saved_routine;
    } else {
        ctx->saved_routine = cur_routine;
        F5_PTR_GET(ctx->target, ScdPlcMotionActor)->routine_word = SCD_RTN_EVENT_STOP;
    }
    F5_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_plc_flg(ScdPlcFlgCtx *ctx) {
    ScdPlcFlgCmd *cmd = F5_PTR_GET(ctx->pc, ScdPlcFlgCmd);
    u32 op = cmd->op;
    u16 val = cmd->val;

    switch (op) {
    case SCD_PLC_FLG_OR:
        F5_PTR_GET(ctx->target, ScdPlcFlgActor)->plc_flags |= val;
        break;
    case SCD_PLC_FLG_SET:
        F5_PTR_GET(ctx->target, ScdPlcFlgActor)->plc_flags = val;
        break;
    case SCD_PLC_FLG_XOR:
        F5_PTR_GET(ctx->target, ScdPlcFlgActor)->plc_flags ^= val;
        break;
    }
    F5_PTR_ADD(ctx->pc, ScdPlcFlgCmd, 1);
    return 1;
}

s32 scd_op_plc_rot(ScdPlcRotCtx *ctx) {
    ScdPlcRotCmd *cmd = F5_PTR_GET(ctx->pc, ScdPlcRotCmd);

    switch (cmd->axis) {
    case SCD_PLC_ROT_SPEED_X:
        F5_PTR_GET(ctx->target, ScdPlcMotionActor)->move_spd_x = cmd->rot_spd;
        break;
    case SCD_PLC_ROT_SPEED_Y:
        F5_PTR_GET(ctx->target, ScdPlcMotionActor)->move_spd_y = cmd->rot_spd;
        break;
    }
    F5_PTR_ADD(ctx->pc, ScdPlcRotCmd, 1);
    return 1;
}

s32 scd_op_plc_cnt(ScdPlcActorCtx *ctx) {
    F5_PTR_GET(ctx->target, ScdPlcMotionActor)->anim_frame = F5_PTR_GET(ctx->pc, u8)[1];
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_em_set(ScdEmSetCtx *ctx) {
    ScdEmSetGameState *g = (ScdEmSetGameState *)g_game_state;
    u8 *tbl;
    s32 idx;
    ScdEnemyWork *obj;
    u32 mem;

    F5_PTR_SET(g_scd_em_set_cmd_ptr, ScdEmSetCmd, (ScdEmSetCmd *)F5_PTR_GET(ctx->pc, u8));
    if (g->scenario_id >= 3 || (g->status_flg & SCD_STATUS_SCENARIO_B)) {
        tbl = g_enemy_defeated_flags_b;
    } else {
        tbl = g_enemy_defeated_flags_a;
    }

    if (F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id == INVALID_IDX_U8 || bitflag_test(tbl, F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id) == 0) {

    em_mgr_load_enemy_overlay(F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->enemy_id);
    idx = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->slot_idx + 2;
    if (idx != 1) {
        g->enemy_count++;
    }

    obj = F5_PTR_SET(g->actor_ptrs[idx], ScdEnemyWork, F5_PTR(ScdEnemyWork, g->arena_cursor = (g->arena_cursor + 7) & ~7));
    obj->slot_id = idx;
    g->arena_cursor += SCD_ENEMY_WORK_SIZE;
    if (F5_PTR_GET(g->enemy_list_end, F5_PTR_CELL(ScdEnemyWork)) < &g->actor_ptrs[idx + 1]) {
        F5_PTR_SET(g->enemy_list_end, F5_PTR_CELL(ScdEnemyWork), &g->actor_ptrs[idx + 1]);
    }
    mem = g->arena_cursor;

    obj->be_flg = 1;
    obj->sound_bank = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
    if (((ScdVmWork *)g_scd_vm_work)->em_se_bank_a != F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank) {
        if (((ScdVmWork *)g_scd_vm_work)->em_se_bank_a != 0) {
            ((ScdVmWork *)g_scd_vm_work)->em_se_bank_b = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
        } else {
            ((ScdVmWork *)g_scd_vm_work)->em_se_bank_a = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
        }
    }

    obj->pos_x = obj->spawn_x = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_x;
    obj->pos_y = obj->spawn_y = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_y;
    obj->pos_z = obj->spawn_z = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_z;
    obj->home_x = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_x;
    obj->home_z = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_z;
    obj->cdir_x = 0;
    obj->cdir_y = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->yaw;
    obj->cdir_z = 0;
    obj->actor_id = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->enemy_id;
    obj->type_flags = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->type_flags;
    obj->defeat_flag_id = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id;
    obj->model_flags = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->model_flags;
    obj->floor_no = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->floor_no;
    obj->ground_y = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->floor_no * SCD_FLOOR_HEIGHT_UNIT;

    obj->routine_word = 0;
    obj->neck_rot_z = 0;
    obj->invuln_timer = 0;
    obj->em_flg = 0;
    obj->dmg_flg = 0;
    obj->plc_flags = 0;
    obj->scale = FX_ONE;
    obj->move_spd_x = 0;
    obj->move_spd_y = 0;
    obj->cur_dest_x = 0;
    obj->cur_dest_z = 0;
    obj->pre_draw_cb = 0;
    obj->post_draw_cb = 0;
    obj->ext_flg_0 = 0;
    obj->ai_state_ext = 0;
    obj->water_y = 0;
    obj->dist_to_pl = 0;
    obj->ext_flg_1 = 0;
    if (obj->actor_id < SCD_ENEMY_ID_LIMIT) {
        obj->actor_type = SCD_ACTOR_TYPE_ENEMY;
    } else {
        obj->actor_type = SCD_ACTOR_TYPE_NPC;
    }

    obj->col_y_min = -SCD_EM_DEFAULT_COL_Y;
    obj->col_half_w = SCD_EM_DEFAULT_COL_R;
    obj->col_half_d = SCD_EM_DEFAULT_COL_R;
    obj->col_y_max = SCD_EM_DEFAULT_COL_Y;
    obj->col_radius_x = SCD_EM_DEFAULT_COL_R;
    obj->col_radius_z = SCD_EM_DEFAULT_COL_R;
    obj->ai_slot_mask = idx & 7;
    obj->shadow_enabled = 0;
    obj->col_center_x = 0;
    obj->col_center_z = 0;

    if (obj->actor_id != ((ScdVmWork *)g_scd_vm_work)->last_em_id) {
        ScdEnemyWork *prev;
        u32 v;

        ((ScdVmWork *)g_scd_vm_work)->last_em_id = obj->actor_id;
        ((ScdVmWork *)g_scd_vm_work)->last_model_flags = obj->model_flags;
        prev = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork);
        F5_PTR_SET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork, obj);
        v = scd_get_enemy_motion_group(obj->actor_id);
        if (v != ((ScdVmWork *)g_scd_vm_work)->last_motion_grp) {
            obj->model_flags &= BIT_MASK_7;
        }
        ((ScdVmWork *)g_scd_vm_work)->last_motion_grp = v;
        mem = em_mgr_load_enemy_assets(((ScdVmWork *)g_scd_vm_work)->last_em_id, obj, mem);
        ((ScdVmWork *)g_scd_vm_work)->em_load_state = 0;
        ((ScdVmWork *)g_scd_vm_work)->em_data_ptr = F5_PTR_GET(((ScdEmSetGameState *)g_game_state)->rdt_hdr, ScdEmSetRdtHdr)->em_data_ptr;
        if (obj->model_flags & SCD_EM_MODEL_SHARE_ANIMS) {
            obj->extra_anim_0 = prev->extra_anim_0;
            obj->extra_anim_1 = prev->extra_anim_1;
            obj->extra_anim_2 = prev->extra_anim_2;
            obj->extra_anim_3 = prev->extra_anim_3;
        }
    } else {
        obj->anim_chunk_ptr = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->anim_chunk_ptr;
        obj->anim_delta_ptr = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->anim_delta_ptr;
        obj->extra_anim_0 = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->extra_anim_0;
        obj->extra_anim_1 = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->extra_anim_1;
        obj->extra_anim_2 = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->extra_anim_2;
        obj->extra_anim_3 = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->extra_anim_3;
        obj->morph_data = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->morph_data;
        mem = mdlutil_clone_model_instance(F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork), obj, mem);
        obj->part_cnt = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->part_cnt;
        obj->tex_cnt = F5_PTR_GET(((ScdVmWork *)g_scd_vm_work)->last_em_actor, ScdEnemyWork)->tex_cnt;
    }

    mem = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, mem), obj->anim_chunk_ptr, 0);
    morph_anim_init_actor_data(obj, obj->morph_data);
    g->arena_cursor = mem;
    obj->anim_id = 0;
    obj->init_param_a = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->init_param_a;
    obj->init_param_b = F5_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->init_param_b;
    if (obj->type_flags & SCD_EM_TYPE_IK_LOCK) {
        obj->ik_flg = SCD_IK_EVENT_LOCK;
    }
    }

    F5_PTR_ADD(ctx->pc, u8, SCD_EM_SET_CMD_SIZE);
    return 1;
}

s32 scd_op_sce_key_ck(ScdKeyCkCtx *ctx) {
    ScdKeyCkCmd *cmd = F5_PTR_GET(ctx->pc, ScdKeyCkCmd);
    s32 a2 = cmd->expect_val;
    s32 mask = cmd->key_mask;

    F5_PTR_SET(ctx->pc, ScdKeyCkCmd, cmd + 1);
    if (((ScdKeyCkGameState *)g_game_state)->key_held & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_trg_ck(ScdTrgCkCtx *ctx) {
    ScdTrgCkCmd *cmd = F5_PTR_GET(ctx->pc, ScdTrgCkCmd);
    u32 a2 = cmd->expect_val;
    u32 mask = cmd->key_mask;
    F5_PTR_SET(ctx->pc, ScdTrgCkCmd, cmd + 1);
    if (((ScdTrgCkGameState *)g_game_state)->key_trg & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_bgm_control(ScdSimpleCtx *ctx) {
    u8 *cmd = F5_PTR_GET(ctx->pc, u8);

    sndmgr_exec_bgm_cmd((cmd[1] << 28) | (cmd[2] << 24) | (cmd[3] << 16) | (cmd[4] << 8) | cmd[5]);
    F5_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

s32 scd_op_sce_bgmtbl_set(ScdBgmTblSetCtx *ctx) {
    ScdBgmTblSetCmd *cmd = F5_PTR_GET(ctx->pc, ScdBgmTblSetCmd);

    sndmgr_set_bank_param_be((cmd->param_hi << 16) | cmd->param_a | cmd->param_b);
    F5_PTR_ADD(ctx->pc, ScdBgmTblSetCmd, 1);
    return 1;
}

s32 scd_op_fade_set(ScdFadeSetCtx *ctx) {
    RECT rect;
    ScdFadeSetCmd *op = F5_PTR_GET(ctx->pc, ScdFadeSetCmd);
    s32 id = op->chan_id;
    s32 a0 = id | (op->mode << 8);
    s32 a2 = op->color_idx;
    u16 val = op->rate;
    s16 sval = val;
    FadeSlot *slot;

    rect.w = RE2_SCREEN_WIDTH;
    rect.x = 0;
    rect.y = 0;
    rect.h = RE2_SCREEN_HEIGHT;
    fade_start_channel(a0, sval, a2, 7);
    fade_set_channel_rect(id, 0, 0, &rect);
    slot = &g_fade_channels[id];
    if (sval != 0) {
        if (sval <= 0) {
            slot->cur_alpha = val + S16_SIGN_BIT;
        } else {
            slot->cur_alpha = 0;
        }
    }
    F5_PTR_SET(ctx->pc, ScdFadeSetCmd, op + 1);
    return 1;
}

s32 scd_op_fade_adjust(ScdFadeAdjustCtx *ctx) {
    ScdFadeAdjustCmd *cmd = F5_PTR_GET(ctx->pc, ScdFadeAdjustCmd);

    fade_set_channel_rect(cmd->chan_id, cmd->target_val, 0, 0);
    F5_PTR_SET(ctx->pc, ScdFadeAdjustCmd, cmd + 1);
    return 1;
}

s32 scd_op_xa_on(ScdXaOnCtx *ctx) {
    ScdXaOnCmd *cmd = F5_PTR_GET(ctx->pc, ScdXaOnCmd);

    rom_voice_play(cmd->chan_id, cmd->voice_id);
    ((ScdXaOnGameState *)g_game_state)->status_flg |= SCD_STATUS_XA_ACTIVE;
    F5_PTR_ADD(ctx->pc, ScdXaOnCmd, 1);
    return 1;
}

s32 scd_op_xa_vol(ScdSimpleCtx *ctx) {
    u32 vol = F5_PTR_GET(ctx->pc, u8)[1];

    if (vol < SCD_XA_VOL_LIMIT) {
        g_rom_voice_volume = vol;
    }
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_se_vol(ScdSeVolCtx *ctx) {
    if (((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol == INVALID_IDX_U8) {
        ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol = g_snd_se_master_vol;
        g_snd_se_master_vol = (g_snd_se_master_vol * F5_PTR_GET(ctx->pc, u8)[1]) / SCD_SE_VOL_PERCENT_BASE;
    } else {
        g_snd_se_master_vol = ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol;
        ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol = INVALID_IDX_U8;
    }
    se_bank_apply_master_volume(0);
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_sce_shake_on(ScdShakeOnCtx *ctx) {
    ScdVideoModeEntry *base = g_gfx_video_mode_table;
    ScdVideoModeEntry *l = &base[g_main_active_video_mode];
    s8 *p = F5_PTR_GET(ctx->pc, s8);
    s32 dx = p[1];
    s32 dy = p[2];

    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
    F5_PTR_ADD(ctx->pc, s8, 3);
    return 1;
}

s32 scd_op_sce_line_start_noop(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 4);
    return 1;
}

s32 scd_op_sce_line_main_noop(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 6);
    return 1;
}

s32 scd_op_sce_line_end_noop(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_mizu_div_set_noop(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

u32 scd_op_keep_item_ck(ScdSimpleCtx *ctx) {
    u8 *cmd = F5_PTR_GET(ctx->pc, u8);
    s32 val = cmd[1];

    F5_PTR_SET(ctx->pc, u8, cmd + 2);
    return (u32) ~statcore_find_item_slot(val) >> 31;
}

s32 scd_op_item_num_ck(ScdItemNumCkCtx *ctx) {
    u8 *p = F5_PTR_GET(ctx->pc, u8);
    u32 val;
    u8 op;
    u32 imm;

    if (((ScdItemStatWork *)g_stat_work)->equip_slot & SCD_EQUIP_SLOT_NONE) {
        val = 0;
    } else {
        val = ((ScdItemNumGameState *)g_game_state)->inventory[((ScdItemStatWork *)g_stat_work)->equip_slot].quantity;
    }
    F5_PTR_ADD(ctx->pc, u8, 3);
    op = p[1];
    imm = p[2];
    switch (op) {
    case SCD_CMP_EQ:
        return val == imm;
    case SCD_CMP_GT:
        return val > imm;
    case SCD_CMP_GE:
        return val >= imm;
    case SCD_CMP_LT:
        return val < imm;
    case SCD_CMP_LE:
        return val <= imm;
    case SCD_CMP_NE:
        return val != imm;
    case SCD_CMP_AND:
        return (val & imm) != 0;
    }
    return 1;
}

s32 scd_op_sce_item_lost(ScdSimpleCtx *ctx) {
    s32 slot;

    slot = statcore_find_item_slot(F5_PTR_GET(ctx->pc, u8)[1]);
    if (slot >= 0) {
        ((ScdItemLostGameState *)g_game_state)->inventory[slot].a = 0;
        ((ScdItemLostGameState *)g_game_state)->inventory[slot].b = 0;
        ((ScdItemLostGameState *)g_game_state)->inventory[slot].c = 0;
    }
    statcore_compact_inventory();
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_item_dec(ScdItemDecCtx *ctx) {
    u8 *p = F5_PTR_GET(ctx->pc, u8);
    s32 idx;

    F5_PTR_SET(ctx->pc, u8, p + 3);
    idx = statcore_find_item_slot(p[1]);
    if (idx < 0) {
        return 1;
    }
    ((ScdItemDecGameState *)g_game_state)->items[idx].quantity -= p[2];
    if (((ScdItemDecGameState *)g_game_state)->items[idx].quantity == 0) {
        ((ScdItemDecGameState *)g_game_state)->items[idx].item_id = 0;
        ((ScdItemDecGameState *)g_game_state)->items[idx].quantity = 0;
        ((ScdItemDecGameState *)g_game_state)->items[idx].extra = 0;
    }
    statcore_compact_inventory();
    return 1;
}

s32 scd_op_weapon_chg(ScdWeaponChgCtx *ctx) {
    s32 val;
    ScdWeaponPlayer *p = (ScdWeaponPlayer *)g_player_actor;

    val = F5_PTR_GET(ctx->pc, u8)[1];
    p->wpn_id = (p->wpn_id & SCD_WPN_FLAGS_MASK) | val;
    if (val != 0) {
        ((ScdWeaponStatWork *)g_stat_work)->equip_slot = statcore_find_item_slot(val);
        ((ScdWeaponStatWork *)g_stat_work)->equip_wpn_id = val;
    } else {
        ((ScdWeaponStatWork *)g_stat_work)->equip_slot = SCD_EQUIP_SLOT_NONE;
        ((ScdWeaponStatWork *)g_stat_work)->equip_wpn_id = 0;
    }
    wpn_unload_parts(p);
    wpn_load_model_and_anim(p);
    main_request_bg_zbuf_clear();
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_sce_item_get(ScdItemGetCtx *ctx) {
    u32 a1 = (((ScdItemGetGameState *)g_game_state)->arena_cursor + 7) & ~7;
    u32 idx = F5_PTR_GET(ctx->pc, u8)[1];

    ((ScdItemGetGameState *)g_game_state)->arena_cursor = a1;
    rom_archive_load_entry(k_stat_item_icon_rom_ids[idx], F5_PTR(void, a1), 0, &k_tag_scd_itp);
    statmenu_insert_item_and_icon(idx, F5_PTR_GET(ctx->pc, u8)[2], F5_PTR(void, ((ScdItemGetGameState *)g_game_state)->arena_cursor));
    F5_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_kage_set(ScdKageSetCtx *ctx) {
    ScdShadowSlot *s0;
    u32 a1, a3, a2;

    switch (F5_PTR_GET(ctx->pc, ScdKageSetCmd)->actor_kind) {
    case SCD_OWNER_PLAYER:
        s0 = F5_PTR_GET(F5_PTR_GET(((ScdKageGameState *)g_game_state)->actor_ptrs[0], ScdKageActor)->shadow_slot, ScdShadowSlot);
        break;
    case SCD_OWNER_PARTNER:
        s0 = F5_PTR_GET(F5_PTR_GET(((ScdKageGameState *)g_game_state)->actor_ptrs[1], ScdKageActor)->shadow_slot, ScdShadowSlot);
        break;
    case SCD_OWNER_ENEMY:
        s0 = F5_PTR_GET(F5_PTR_GET(((ScdKageGameState *)g_game_state)->actor_ptrs[F5_PTR_GET(ctx->pc, ScdKageSetCmd)->actor_idx + 2], ScdKageActor)->shadow_slot, ScdShadowSlot);
        break;
    }
    a3 = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->col_g;
    a1 = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->col_r;
    a2 = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->col_b;
    if ((a1 | (a3 << 8) | (a2 << 16)) == SCD_SHADOW_DEFAULT_SENTINEL) {
        shadow_set_slot_color(s0, ((ScdKageGameState *)g_game_state)->default_shadow_col);
    } else {
        shadow_set_slot_color(s0, (a1 << 24) | (a3 << 16) | (a2 << 8));
    }
    s0->radius_x = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->radius_x;
    s0->radius_z = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->radius_z;
    s0->ofs_x = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->ofs_x;
    s0->ofs_z = F5_PTR_GET(ctx->pc, ScdKageSetCmd)->ofs_z;
    F5_PTR_ADD(ctx->pc, ScdKageSetCmd, 1);
    return 1;
}

s32 scd_op_light_pos_set(ScdLightPosCtx *ctx) {
    ScdLightPosCmd *cmd = F5_PTR_GET(ctx->pc, ScdLightPosCmd);
    ScdLightCutEntry *r = (ScdLightCutEntry *)F5_PTR_GET(F5_PTR_GET(((ScdLightPosGameState *)g_game_state)->rdt_hdr, ScdLightPosRdtHdr)->light_cuts, u8);
    ScdLightPosVec *dst = &r[((ScdLightPosGameState *)g_game_state)->cur_cut_no].e[cmd->light_idx];
    switch (cmd->axis) {
    case SCD_LIGHT_AXIS_X:
        dst->x = cmd->coord;
        break;
    case SCD_LIGHT_AXIS_Y:
        dst->y = cmd->coord;
        break;
    case SCD_LIGHT_AXIS_Z:
        dst->z = cmd->coord;
        break;
    }
    F5_PTR_SET(ctx->pc, ScdLightPosCmd, cmd + 1);
    return 1;
}

s32 scd_op_light_kido_set(ScdLightKidoCtx *ctx) {
    ScdLightKidoCmd *cmd = F5_PTR_GET(ctx->pc, ScdLightKidoCmd);
    F5_PTR_GET(F5_PTR_GET(((ScdLightKidoGameState *)g_game_state)->rdt_hdr, ScdLightKidoRdtHdr)->light_cuts, ScdLightKidoEntry)[((ScdLightKidoGameState *)g_game_state)->cur_cut_no].intensity[cmd->light_idx] = cmd->intensity;
    F5_PTR_SET(ctx->pc, ScdLightKidoCmd, cmd + 1);
    return 1;
}

s32 scd_op_light_color_set(ScdLightColCtx *ctx) {
    u8 *p = F5_PTR_GET(ctx->pc, u8);
    u8 *dst = F5_PTR_GET(F5_PTR_GET(((ScdLightColGameState *)g_game_state)->rdt_hdr, ScdLightColRdtHdr)->light_cuts, u8) + ((ScdLightColGameState *)g_game_state)->cur_cut_no * SCD_LIGHT_CUT_STRIDE + (p[1] * 3 + 4);

    dst[0] = p[2];
    dst[1] = p[3];
    dst[2] = p[4];
    F5_PTR_SET(ctx->pc, u8, p + 6);
    return 1;
}

s32 scd_op_light_pos_set2(ScdLightPos2Ctx *ctx) {
    ScdLightPos2Cmd *cmd = F5_PTR_GET(ctx->pc, ScdLightPos2Cmd);
    ScdLightPos2Vec *tri = &F5_PTR_GET(F5_PTR_GET(((ScdLightPos2GameState *)g_game_state)->rdt_hdr, ScdLightPos2RdtHdr)->light_cuts, ScdLightCut2Entry)[cmd->cut_idx].tris[cmd->light_idx];

    switch (cmd->axis) {
    case SCD_LIGHT_AXIS_X:
        tri->x = cmd->coord;
        break;
    case SCD_LIGHT_AXIS_Y:
        tri->y = cmd->coord;
        break;
    case SCD_LIGHT_AXIS_Z:
        tri->z = cmd->coord;
        break;
    }
    F5_PTR_SET(ctx->pc, ScdLightPos2Cmd, cmd + 1);
    return 1;
}

s32 scd_op_light_kido_set2(ScdLightKido2Ctx *ctx) {
    ScdLightKido2Cmd *cmd = F5_PTR_GET(ctx->pc, ScdLightKido2Cmd);
    F5_PTR_GET(F5_PTR_GET(((ScdLightKido2GameState *)g_game_state)->rdt_hdr, ScdLightKido2RdtHdr)->light_cuts, ScdLightKido2Entry)[cmd->cut_idx].intensity[cmd->light_idx] = cmd->intensity;
    F5_PTR_SET(ctx->pc, ScdLightKido2Cmd, cmd + 1);
    return 1;
}

s32 scd_op_light_color_set2(ScdLightCol2Ctx *ctx) {
    u8 *cmd = F5_PTR_GET(ctx->pc, u8);
    u8 *dst = F5_PTR_GET(F5_PTR_GET(((ScdLightCol2GameState *)g_game_state)->rdt_hdr, ScdLightCol2RdtHdr)->light_cuts, u8) + cmd[1] * SCD_LIGHT_CUT_STRIDE + (cmd[2] * 3 + 4);

    dst[0] = cmd[3];
    dst[1] = cmd[4];
    dst[2] = cmd[5];
    F5_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

s32 scd_op_sce_scr_move(ScdScrMoveCtx *ctx) {
    ((ScdScrMoveGameState *)g_game_state)->bg_scroll_ofs = F5_PTR_GET(ctx->pc, ScdScrMoveCmd)->scroll_ofs;
    F5_PTR_ADD(ctx->pc, ScdScrMoveCmd, 1);
    return 1;
}

s32 scd_op_flr_set(ScdFloorSetCtx *ctx) {
    u8 *p = F5_PTR_GET(ctx->pc, u8);
    ScdFloorEntry *arr = F5_PTR_GET(F5_PTR_GET(((ScdFloorGameState *)g_game_state)->rdt_hdr, ScdFloorRdtHdr)->floor_table, ScdFloorEntry);
    u32 idx = p[1];

    if (idx < arr[0].floor_flags) {
        ScdFloorEntry *e = (ScdFloorEntry *)((u8 *)&arr[idx] + (SCD_FLR_ENTRY_HDR_OFS | (((u32)idx << 1) & 1U)));
        if (p[2] == 1) {
            e->floor_flags &= ~SCD_FLR_DISABLE_BIT;
        } else {
            e->floor_flags |= SCD_FLR_DISABLE_BIT;
        }
    }
    F5_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_movie_on(ScdSimpleCtx *ctx) {
    fmvplay_start_movie(F5_PTR_GET(ctx->pc, u8)[1]);
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_splc_ret(ScdSplcRetCtx *ctx) {
    ScdSplcRetActor *p = F5_PTR_GET(ctx->target, ScdSplcRetActor);
    p->routine_word = RE2_RTN_MOVE_0;
    F5_PTR_SET(p->look_target, s32, (s32 *)g_player_actor);
    p->ik_flg = 0;
    p->type_flags = (p->type_flags & SCD_TYPE_FLAGS_CLEAR_EVENT) | SCD_PARTNER_TYPE_AI_CTRL;
    ((ScdSplcRetGameState *)g_game_state)->status_flg |= SCD_STATUS_PARTNER_ACTIVE;
    p->hp = ((ScdSplcRetGameState *)g_game_state)->partner_hp;
    p->max_hp = SCD_PARTNER_MAX_HP;
    if (p->actor_id == SCD_ACTOR_ID_ADA || p->actor_id == SCD_ACTOR_ID_SHERRY) {
        p->partner_flg &= SCD_PARTNER_FLG_CLR_EVENT;
    }
    ctx->pc++;
    return 1;
}

s32 scd_op_splc_sce(ScdSplcSceCtx *ctx) {
    ScdSplcSceActor *sub = F5_PTR_GET(ctx->target, ScdSplcSceActor);

    sub->routine_word = SCD_RTN_PARTNER_EVENT;
    sub->ik_flg = SCD_IK_EVENT_LOCK;
    F5_PTR_SET(sub->look_target, ScdSplcSceActor, sub);
    sub->type_flags = (sub->type_flags | SCD_PARTNER_TYPE_EVENT) & SCD_PARTNER_TYPE_CLR_AI;
    ((ScdSplcSceGameState *)g_game_state)->status_flg &= SCD_STATUS_CLR_PARTNER;
    sub->hp = -1;
    sub->max_hp = -1;
    ctx->pc++;
    return 1;
}

s32 scd_op_splc_hp_reset(ScdSimpleCtx *ctx) {
    ((ScdSplcHpGameState *)g_game_state)->partner_state = 0;
    ((ScdSplcHpGameState *)g_game_state)->partner_hp = SCD_PARTNER_MAX_HP;
    F5_PTR_GET(((ScdSplcHpGameState *)g_game_state)->partner_ptr, ScdPartnerActor)->hp = SCD_PARTNER_MAX_HP;
    F5_PTR_GET(((ScdSplcHpGameState *)g_game_state)->partner_ptr, ScdPartnerActor)->max_hp = SCD_PARTNER_MAX_HP;
    F5_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_mirror_set(ScdMirrorSetCtx *ctx) {
    ((ScdMirrorGameState *)g_game_state)->status_flg |= SCD_STATUS_MIRROR_ENABLE;
    ((ScdMirrorGameState *)g_game_state)->mirror_axis = F5_PTR_GET(ctx->pc, ScdMirrorSetCmd)->axis;
    ((ScdMirrorGameState *)g_game_state)->mirror_pos = F5_PTR_GET(ctx->pc, ScdMirrorSetCmd)->pos;
    ((ScdMirrorGameState *)g_game_state)->mirror_min = F5_PTR_GET(ctx->pc, ScdMirrorSetCmd)->min_val;
    ((ScdMirrorGameState *)g_game_state)->mirror_max = F5_PTR_GET(ctx->pc, ScdMirrorSetCmd)->max_val;
    F5_PTR_ADD(ctx->pc, ScdMirrorSetCmd, 1);
    return 1;
}

s32 scd_op_sce_parts_bomb(ScdPartsBombCtx *ctx) {
    ScdPartsBombCmd *p = F5_PTR_GET(ctx->pc, ScdPartsBombCmd);
    ScdBombPart *e = &F5_PTR_GET(F5_PTR_GET(ctx->target, ScdBombActor)->parts, ScdBombPart)[p->part_idx];
    u32 flags = e->be_flg;
    u32 col;

    if (((ScdPartsBombGameState *)g_game_state)->gore_flags & 8) {
        flags |= SCD_PART_GORE_BOMB_FLAGS;
    }
    e->be_flg = flags;
    col = p->col_r | (p->col_g << 8) | (p->col_b << 16);
    e->timer = 0;
    e->color_rgb = col;
    e->vel_x = p->vel_x;
    e->vel_z = p->vel_z;
    e->rot_spd_x = p->rot_spd_x;
    e->vel_y = p->vel_y;
    e->rot_spd_y = p->rot_spd_y;
    F5_PTR_POSTINC(ctx->pc, ScdPartsBombCmd);
    return 1;
}

s32 scd_op_sce_parts_down(ScdPartsDownCtx *ctx) {
    s32 flags;
    ScdPartsDownCmd *cmd = F5_PTR_GET(ctx->pc, ScdPartsDownCmd);
    ScdDownPart *part = &F5_PTR_GET(F5_PTR_GET(ctx->target, ScdDownActor)->parts, ScdDownPart)[cmd->part_idx];

    flags = part->be_flg;
    if (((ScdPartsDownGameState *)g_game_state)->gore_flags & 8) {
        flags |= SCD_PART_GORE_DOWN_FLAGS;
    }
    part->be_flg = flags;
    part->fall_timer = 0;
    part->pos_x = cmd->pos_x;
    part->pos_z = cmd->pos_z;
    part->pos_y = cmd->pos_y;
    part->fall_mode = cmd->fall_mode;
    part->rot_x = cmd->rot_x;
    part->rot_y = cmd->rot_y;
    part->rot_z = cmd->rot_z;
    F5_PTR_ADD(ctx->pc, ScdPartsDownCmd, 1);
    return 1;
}

s32 scd_op_col_chg_set(ScdColChgCtx *ctx) {
    u32 i;
    u32 cnt = g_omodel_tex_anim_table.count;
    ScdTexAnimEntry *p;
    for (i = 0; i < cnt; i++) {
        p = &g_omodel_tex_anim_table.entries[i];
        if (p->owner_actor == ctx->target) {
            goto found;
        }
    }
    goto done;
found:
    {
        u8 *src = F5_PTR_GET(ctx->pc, u8);
        p->ctrl_mode = (p->ctrl_mode & SCD_TEX_ANIM_CTRL_HIGH_MASK) | src[1];
        p->param_a = src[2];
        p->param_b = src[3];
        p->param_c = src[4];
    }
done:
    g_scd_col_chg_anim_timer = 1;
    F5_PTR_ADD(ctx->pc, u8, 5);
    return 1;
}

s32 scd_op_poison_clr(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 1);
    ((ScdPoisonClrGameState *)g_game_state)->poison_flg = 0;
    ((ScdPoisonClrGameState *)g_game_state)->poison_timer = 0;
    ((ScdPoisonClrGameState *)g_game_state)->pl_hp_cur = ((ScdPoisonClrGameState *)g_game_state)->pl_hp_max;
    return 1;
}

s32 scd_op_file_open(ScdFileOpenCtx *ctx) {
    ((ScdFileStatWork *)g_stat_work)->menu_mode = 4;
    g_gameloop_ctrl.sub_mode = 1;
    g_gameloop_ctrl.saved_event_flg = ((ScdFileOpenGameState *)g_game_state)->event_flg;
    ((ScdFileOpenGameState *)g_game_state)->status_flg |= SCD_STATUS_FILE_OPEN;
    ((ScdFileStatWork *)g_stat_work)->file_id = F5_PTR_GET(ctx->pc, u8)[1];
    F5_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_los_ck(ScdLosCkCtx *ctx) {
    s32 pos_a[3];
    s32 pos_b[3];
    ScdLosCkCmd *cmd = F5_PTR_GET(ctx->pc, ScdLosCkCmd);
    s32 i1 = cmd->actor_a;
    s32 i2 = cmd->actor_b;

    pos_a[0] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i1], ScdLosActor)->x;
    pos_a[1] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i1], ScdLosActor)->y;
    pos_a[2] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i1], ScdLosActor)->z;
    pos_b[0] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i2], ScdLosActor)->x;
    pos_b[1] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i2], ScdLosActor)->y;
    pos_b[2] = F5_PTR_GET(((ScdLosGameState *)g_game_state)->ents[i2], ScdLosActor)->z;
    F5_PTR_ADD(ctx->pc, ScdLosCkCmd, 1);
    return sca_raycast_los(pos_a, pos_b, cmd->ray_flags, cmd->ray_mode) == 0;
}

s32 scd_op_poison_ck(ScdSimpleCtx *ctx) {
    F5_PTR_ADD(ctx->pc, u8, 1);
    return ((ScdPoisonCkGameState *)g_game_state)->poison_flg != 0;
}

s32 scd_op_pl_reset_poison(ScdSimpleCtx *ctx) {
    g_player_state_word = RE2_RTN_MOVE_0;
    F5_PTR_ADD(ctx->pc, u8, 1);
    ((ScdResetPoisonGameState *)g_game_state)->poison_flg = 0;
    ((ScdResetPoisonGameState *)g_game_state)->poison_timer = 0;
    return 1;
}

s32 scd_op_rumble_small(ScdRumbleSmallCtx *ctx) {
    ScdRumbleSmallCmd *cmd = F5_PTR_GET(ctx->pc, ScdRumbleSmallCmd);

    pad_rumble_add_small(cmd->strength, cmd->duration);
    F5_PTR_ADD(ctx->pc, ScdRumbleSmallCmd, 1);
    return 1;
}

s32 scd_op_rumble_large(ScdRumbleLargeCtx *ctx) {
    ScdRumbleLargeCmd *cmd = F5_PTR_GET(ctx->pc, ScdRumbleLargeCmd);

    pad_rumble_add_large(cmd->strength, cmd->mode, cmd->duration);
    F5_PTR_ADD(ctx->pc, ScdRumbleLargeCmd, 1);
    return 1;
}

s32 scd_op_rumble_ramp(ScdRumbleRampCtx *ctx) {
    ScdRumbleRampCmd *cmd = F5_PTR_GET(ctx->pc, ScdRumbleRampCmd);

    pad_rumble_add_ramp(cmd->strength, cmd->start_val, cmd->end_val, cmd->duration);
    F5_PTR_ADD(ctx->pc, ScdRumbleRampCmd, 1);
    return 1;
}
