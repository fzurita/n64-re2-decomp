/* game/scd/scd_opcodes_ext.c (67 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define SCD_SCA_FLAGS_HIGH_MASK      0xFF80
#define SCD_ESP_POOL_COUNT           96
#define SCD_PART_OWNER_MASK          0x60
#define SCD_RTN_EVENT_BASE           RE2_BE4(0x04000000)
#define SCD_RTN_EVENT_STOP           RE2_BE4(0x04140000)
#define SCD_RTN_PARTNER_EVENT        RE2_BE4(0x04060000)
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
    u8 pad[8];
    u16 col_flags;
    u8 padA[6];
} ScdScaColElem;
typedef struct {
    u8 opcode;
    u8 col_idx;
    u16 flags_val;
} ScdScaIdSetCmd;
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
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 opcode, tag_lo; u16 esp_id; u16 parent_ref; u16 param_lo, pos_x, pos_y, pos_z, rot_x, rot_y, rot_z, tag_hi; } ScdEspr3dOn2Cmd;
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
    u8 a;
    u8 b;
} ScdPlcSpeedPair;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 action_id;
    u8 dest_flg;
    u16 dest_x;
    u16 dest_z;
} ScdPlcDestCmd;
typedef struct {
    u8 opcode;
    u8 mode;
    s16 tgt_x;
    s16 tgt_y;
    s16 tgt_z;
    s16 spd_pair;
} ScdPlcNeckCmd;
typedef struct {
    u8 opcode;
    u8 op;
    u16 val;
} ScdPlcFlgCmd;
typedef struct {
    Re2ScdThread base;
    s32 saved_routine;
} ScdPlcStopThread;
typedef struct {
    u8 opcode;
    u8 axis;
    u16 rot_spd;
} ScdPlcRotCmd;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 param_hi;
    u16 param_a;
    u16 param_b;
} ScdBgmTblSetCmd;
typedef struct {
    u8 opcode;
    u8 chan_id;
    s16 target_val;
} ScdFadeAdjustCmd;
typedef struct {
    u8 opcode;
    u8 chan_id;
    u16 voice_id;
} ScdXaOnCmd;
typedef struct {
    u8 opcode;
    u8 reserved;
    u16 scroll_ofs;
} ScdScrMoveCmd;
typedef struct {
    u8 opcode;
    u8 axis;
    u16 pos;
    u16 min_val;
    u16 max_val;
} ScdMirrorSetCmd;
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
    u8 opcode;
    u8 reserved;
    u16 strength;
    u16 duration;
} ScdRumbleSmallCmd;
typedef struct {
    u8 opcode;
    u8 mode;
    u16 strength;
    u16 duration;
} ScdRumbleLargeCmd;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 start_val;
    u8 end_val;
    u16 strength;
    u16 duration;
} ScdRumbleRampCmd;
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
    u8 opcode;
    u8 expect_val;
    u16 key_mask;
} ScdKeyCkCmd;
typedef struct {
    u8 opcode;
    u8 expect_val;
    u16 key_mask;
} ScdTrgCkCmd;
typedef struct {
    u8 opcode;
    u8 chan_id;
    u8 mode;
    u8 color_idx;
    u16 rate;
} ScdFadeSetCmd;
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
    s32 f[10];
} ScdVideoModeEntry;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 extra;
    u8 pad_byte;
} ScdInvSlot;
typedef struct {
    u8 pad00[0x21818];
    ScdInvSlot inventory[64];
} ScdInvGameState;
typedef struct {
    u16 ofs_x;
    u16 ofs_z;
    u16 radius_x;
    u16 radius_z;
} ScdShadowSlot;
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
    u8 opcode;
    u8 reserved;
    u8 light_idx;
    u8 axis;
    u16 coord;
} ScdLightPosCmd;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ScdLightPosVec;
typedef struct {
    u8 ambient_mode;
    u8 light_types[3];
    u8 rgb[3][3];
    u8 light_bright[3];
    ScdLightPosVec pos[3];
    u16 intensity[3];
} ScdLightCutEntry;
typedef struct {
    u8 opcode;
    u8 light_idx;
    u16 intensity;
} ScdLightKidoCmd;
typedef struct {
    u8 opcode;
    u8 cut_idx;
    u8 light_idx;
    u8 axis;
    u16 coord;
} ScdLightPos2Cmd;
typedef struct {
    u8 opcode;
    u8 reserved;
    u8 cut_idx;
    u8 light_idx;
    u16 intensity;
} ScdLightKido2Cmd;
typedef struct {
    u16 floor_flags;
    u8 pad[0xA];
} ScdFloorEntry;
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
typedef struct { u8 ctrl_mode, param_a, param_b, param_c; u8 pad4[0x14]; s32 owner_actor; } ScdTexAnimEntry;
typedef struct { ScdTexAnimEntry entries[30]; u8 pad348[2]; u8 count; } ScdTexAnimTable;
typedef struct {
    u8 pad0[0x10];
    s8 menu_mode;
    u8 pad1[0x3579];
    u8 file_id;
} ScdFileStatWork;
typedef struct {
    u8 opcode;
    u8 actor_a;
    u8 actor_b;
    u8 ray_mode;
    u16 ray_flags;
} ScdLosCkCmd;

extern Re2OmodelWork g_omodel_array[];
extern Re2EspWork g_esp_slot_pool[96];
extern ScdOmodelMatSlot g_omodel_matrix_slots[];
extern u8 k_gte_identity_mtx[];
extern ScdPlcSpeedPair k_scd_plc_walk_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_walk_back_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_limp_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_limp_back_speed_table[];
extern ScdPlcSpeedPair k_scd_plc_run_speed_table[];
extern RE2_PTR_CELL(ScdEmSetCmd) g_scd_em_set_cmd_ptr;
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
extern Re2GameLoopCtrl g_gameloop_ctrl;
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
u32 em_mgr_load_enemy_assets(u32, Re2Actor *, u32);
u32 mdlutil_clone_model_instance(Re2Actor *, Re2Actor *, u32);
u32 skelanim_assign_part_buffer(Re2Actor *, u32);
u32 skelanim_init_skeleton_full(Re2Actor *, u32, u32, u32);
void morph_anim_init_actor_data(Re2Actor *, void *);
extern void sndmgr_exec_bgm_cmd(u32);
extern void sndmgr_set_bank_param_be(u32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void rom_voice_play(u8, u16);
extern void se_bank_apply_master_volume(s32);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void statcore_compact_inventory(void);
extern void main_request_bg_zbuf_clear(void);
extern void wpn_load_model_and_anim(Re2Actor *);
extern void wpn_unload_parts(Re2Actor *);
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

s32 scd_op_se_on(Re2ScdThread *ctx) {
    s32 pos[3];
    ScdSeOnCmd *cmd;
    Re2OmodelWork *ent;
    s32 x, y, z;
    u8 a3;
    s32 a2;
    s32 a1;

    cmd = RE2_PTR_GET(ctx->pc, ScdSeOnCmd);
    a1 = cmd->owner_ref;
    a3 = cmd->bank_id;
    a2 = cmd->sfx_vol;
    switch ((u32)a1 >> 8) {
    case SCD_OWNER_WORLD:
        z = y = x = 0;
        goto set_pos;
    case SCD_OWNER_PLAYER:
        ent = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[0], Re2OmodelWork);
        break;
    case SCD_OWNER_PARTNER:
        ent = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2OmodelWork);
        break;
    case SCD_OWNER_ENEMY:
        ent = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[(a1 & BYTE_MASK) + 2], Re2OmodelWork);
        break;
    case SCD_OWNER_OMODEL:
        ent = &g_omodel_array[a1 & BYTE_MASK];
        break;
    }
    x = ent->pos_x;
    y = ent->pos_y;
    z = ent->pos_z;
set_pos:
    pos[0] = cmd->ofs_x + x;
    pos[1] = cmd->ofs_y + y;
    pos[2] = cmd->ofs_z + z;
    sndmgr_queue_sfx_3d(((u32)a3 << 24) | (((u32)a2 >> 8) << 16) | (a2 & BYTE_MASK), pos);
    RE2_PTR_SET(ctx->pc, ScdSeOnCmd, cmd + 1);
    return 1;
}

s32 scd_op_sca_id_set(Re2ScdThread *ctx) {
    ScdScaIdSetCmd *cmd = RE2_PTR_GET(ctx->pc, ScdScaIdSetCmd);
    u32 idx = cmd->col_idx + 1;
    ScdScaColElem *elem = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->sca_table, ScdScaColElem)[idx];
    elem->col_flags = (elem->col_flags & BIT_MASK_7) | (cmd->flags_val & SCD_SCA_FLAGS_HIGH_MASK);
    RE2_PTR_SET(ctx->pc, ScdScaIdSetCmd, cmd + 1);
    return 1;
}

s32 scd_op_espr_on(Re2ScdThread *ctx) {
    u16 pos[3];
    u32 esp_id;
    ScdEsprOnCmd *p = RE2_PTR_GET(ctx->pc, ScdEsprOnCmd);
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
    RE2_PTR_SET(ctx->pc, ScdEsprOnCmd, p + 1);
    return 1;
}

s32 scd_op_espr_on2(Re2ScdThread *ctx) {
    ScdVec3u16 pos;
    u32 esp_id;
    ScdEsprOn2Cmd *p;
    u32 param_val;
    void *parent_mtx;
    u32 a0;

    p = RE2_PTR_GET(ctx->pc, ScdEsprOn2Cmd);
    param_val = p->parent_ref;
    esp_id = p->esp_id;
    parent_mtx = scd_resolve_parent_matrix((s32)(param_val << 16) >> 24, (s8)param_val);
    param_val = p->param_lo;
    a0 = ((esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16);
    pos.x = p->pos_x;
    pos.y = p->pos_y;
    pos.z = p->pos_z;
    esp_spawn_ext(a0 | param_val, (p->tag_hi << 16) | p->tag_lo, parent_mtx, &pos);
    RE2_PTR_SET(ctx->pc, ScdEsprOn2Cmd, p + 1);
    return 1;
}

s32 scd_op_espr3d_on(Re2ScdThread *ctx) {
    ScdEspr3dOnCmd *cmd = RE2_PTR_GET(ctx->pc, ScdEspr3dOnCmd);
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
    RE2_PTR_SET(ctx->pc, ScdEspr3dOnCmd, cmd + 1);
    return 1;
}

s32 scd_op_espr3d_on2(Re2ScdThread *ctx) {
    SVECTOR v1, v2;
    ScdEspr3dOn2Cmd *op = RE2_PTR_GET(ctx->pc, ScdEspr3dOn2Cmd);
    s32 esp_id = op->esp_id;
    s32 parent_ref = (s16)op->parent_ref; void *res = scd_resolve_parent_matrix(parent_ref >> 8, (s8)parent_ref);
    u32 a0 = (((u32)esp_id >> 8) << 24) | ((esp_id & BYTE_MASK) << 16) | op->param_lo;
    v1.vx = op->pos_x; v1.vy = op->pos_y; v1.vz = op->pos_z;
    v2.vx = op->rot_x; v2.vy = op->rot_y; v2.vz = op->rot_z;
    esp_spawn_ext_with_rot(a0, (op->tag_hi << 16) | op->tag_lo, res, &v1, &v2);
    RE2_PTR_SET(ctx->pc, ScdEspr3dOn2Cmd, op + 1);
    return 1;
}

s32 scd_op_espr_kill(Re2ScdThread *ctx) {
    void *ret = scd_resolve_parent_matrix((s8)RE2_PTR_GET(ctx->pc, u8)[3], (s8)RE2_PTR_GET(ctx->pc, u8)[4]);
    esp_kill_by_bank_id(RE2_PTR_GET(ctx->pc, u8)[1], RE2_PTR_GET(ctx->pc, u8)[2], ret);
    RE2_PTR_ADD(ctx->pc, u8, 5);
    return 1;
}

s32 scd_op_espr_kill_id(Re2ScdThread *ctx) {
    esp_kill_by_tag(RE2_PTR_GET(ctx->pc, u8)[1]);
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_espr_kill_all(Re2ScdThread *ctx) {
    u8 *cmd = RE2_PTR_GET(ctx->pc, u8);
    u8 type = cmd[1];

    if (type != 6) {
        s32 id = (s32)RE2_PTR_ADDR(scd_resolve_parent_matrix((s8)type, (s8)cmd[2]));
        u32 i;
        for (i = 0; i < SCD_ESP_POOL_COUNT; i++) {
            if (g_esp_slot_pool[i].parent_mtx == id) {
                g_esp_slot_pool[i].cmd_id_1 = 0;
                g_esp_slot_pool[i].cmd_id = 0;
                g_esp_slot_pool[i].be_flg = 0;
            }
        }
    } else {
        esp_kill_all();
    }
    RE2_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_espr_ctl(Re2ScdThread *ctx) {
    u8 *cmd = RE2_PTR_GET(ctx->pc, u8);

    esp_set_cmd_by_bank_id(cmd[1], cmd[2], cmd[3], RE2_PTR_ADDR(scd_resolve_parent_matrix((s8)cmd[4], (s8)cmd[5])));
    RE2_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

void *scd_resolve_parent_matrix(s8 owner_code, s8 slot_idx) {
    Re2Actor *w;

    if ((owner_code & S8_SIGN_BIT) == 0) {
        switch (owner_code) {
        case SCD_OWNER_WORLD:
            return k_gte_identity_mtx;
        case SCD_OWNER_PLAYER:
            return RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[0], Re2Actor)->root_mtx;
        case SCD_OWNER_PARTNER:
            return RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->root_mtx;
        case SCD_OWNER_ENEMY:
            return RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[slot_idx + 2], Re2Actor)->root_mtx;
        case SCD_OWNER_OMODEL:
            return &g_omodel_matrix_slots[slot_idx];
        }
    } else {
        switch ((owner_code & SCD_PART_OWNER_MASK) >> 5) {
        case SCD_PART_OWNER_PLAYER:
            w = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[0], Re2Actor);
            break;
        case SCD_PART_OWNER_PARTNER:
            w = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
            break;
        case SCD_PART_OWNER_ENEMY:
            w = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[slot_idx + 2], Re2Actor);
            break;
        }
        return RE2_PTR_GET(w->parts, Re2PartsWork)[owner_code & BIT_MASK_5].world_mtx;
    }
}

s32 scd_op_plc_motion(Re2ScdThread *ctx) {
    ScdPlcMotionCmd *a = RE2_PTR_GET(ctx->pc, ScdPlcMotionCmd);
    Re2Actor *b = RE2_PTR_GET(ctx->target_actor, Re2Actor);
    s32 b2 = a->anim_id;
    s32 b3 = a->flags;
    s32 b1 = a->action_id;

    b->anim_state.sbytes.routine_1 = 0;
    b->path_flags = 0;
    b->move_spd_y = 0;
    b->routine.s_word = (RE2_BE4((b1 << 16)) | SCD_RTN_EVENT_BASE);
    b->anim_state.bytes.routine_0 = b2;
    b->ctrl_flg = b3;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPlcMotionCmd));
    return 1;
}

s32 scd_op_plc_dest(Re2ScdThread *ctx) {
    Re2Actor *a2 = RE2_PTR_GET(ctx->target_actor, Re2Actor);
    ScdPlcDestCmd *t0 = RE2_PTR_GET(ctx->pc, ScdPlcDestCmd);
    u32 a3 = a2->id;
    u32 a1 = t0->action_id;
    u8 b3;

    if (!(a2->ctrl_flg & 4) || ((u8 *)a2)[5] != a1) {
        a2->routine.word = (RE2_BE4((a1 << 16)) | SCD_RTN_EVENT_BASE);
    }
    if (a3 < SCD_PLC_PLAYER_ID_MAX) {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->path_flags = k_scd_plc_walk_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->path_flags = k_scd_plc_run_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->path_flags = k_scd_plc_walk_back_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->path_flags = k_scd_plc_limp_back_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->path_flags = k_scd_plc_limp_speed_table[a3 + SCD_PLC_PLAYER_SPD_OFFSET].b;
            break;
        }
    } else {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->path_flags = k_scd_plc_walk_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->path_flags = k_scd_plc_run_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->path_flags = k_scd_plc_walk_back_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->path_flags = k_scd_plc_limp_back_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->path_flags = k_scd_plc_limp_speed_table[a3 - SCD_PLC_NPC_ID_BASE].b;
            break;
        }
    }
    b3 = t0->dest_flg;
    a2->ctrl_flg = 0;
    a2->move_spd_y = 0;
    a2->done_flag_bit = b3;
    a2->aim_yaw_lo = t0->dest_x;
    a2->aim_yaw_hi = t0->dest_z;
    a2->follow_x = a2->aim_yaw_lo;
    a2->follow_z = a2->aim_yaw_hi;
    RE2_PTR_SET(ctx->pc, ScdPlcDestCmd, t0 + 1);
    return 1;
}

s32 scd_op_plc_gun(Re2ScdThread *ctx) {
    Re2Actor *target = RE2_PTR_GET(ctx->target_actor, Re2Actor);

    target->routine.s_word = (RE2_BE4((RE2_PTR_GET(ctx->pc, u8)[1] << 16)) | SCD_RTN_EVENT_BASE);
    target->path_flags = 0;
    target->move_spd_y = 0;
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_plc_gun_eff_noop(Re2ScdThread *ctx) {
    s32 sp[3];
    sp[0] = SCD_GUN_MUZZLE_HI_X; sp[1] = SCD_GUN_MUZZLE_HI_Y; sp[2] = 0;
    sp[0] = SCD_GUN_MUZZLE_MID_X; sp[1] = SCD_GUN_MUZZLE_MID_Y; sp[2] = SCD_GUN_MUZZLE_MID_Z;
    sp[0] = SCD_GUN_MUZZLE_LO_X; sp[1] = SCD_GUN_MUZZLE_LO_Y; sp[2] = SCD_GUN_MUZZLE_LO_Z;
    RE2_PTR_POSTINC(ctx->pc, u8);
    return 1;
}

s32 scd_op_plc_neck(Re2ScdThread *ctx) {
    Re2Actor *obj = RE2_PTR_GET(ctx->target_actor, Re2Actor);
    s32 mode = RE2_PTR_GET(ctx->pc, ScdPlcNeckCmd)->mode;
    ScdPlcNeckCmd *cmd;
    Re2PartsWork *sub;
    s32 spd_pair, tgt_x, tgt_y, tgt_z;

    obj->ik_flg = SCD_IK_ACTIVE;
    cmd = RE2_PTR_GET(ctx->pc, ScdPlcNeckCmd);
    sub = &RE2_PTR_GET(obj->parts, Re2PartsWork)[8];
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
        ((u8 *)&sub->gravity_y)[0] = hi;
    }
    ((u8 *)&sub->gravity_y)[1] = spd_pair;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPlcNeckCmd));
    return 1;
}

s32 scd_op_plc_ret(Re2ScdThread *ctx) {
    Re2Actor *target = RE2_PTR_GET(ctx->target_actor, Re2Actor);

    target->routine.s_word = RE2_RTN_MOVE_0;
    if (target->id < SCD_PLAYER_ACTOR_ID_MAX) {
        target->status_flags &= SCD_TYPE_FLAGS_LOW_MASK;
    }
    target->ik_flg = 0;
    target->status_flags &= SCD_TYPE_FLAGS_CLEAR_EVENT;
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_plc_stop(ScdPlcStopThread *ctx) {
    s32 cur_routine;
    Re2Actor *target = RE2_PTR_GET(ctx->base.target_actor, Re2Actor);

    cur_routine = target->routine.s_word;
    if (cur_routine == SCD_RTN_EVENT_STOP) {
        target->routine.s_word = ctx->saved_routine;
    } else {
        ctx->saved_routine = cur_routine;
        RE2_PTR_GET(ctx->base.target_actor, Re2Actor)->routine.s_word = SCD_RTN_EVENT_STOP;
    }
    RE2_PTR_ADD(ctx->base.pc, u8, 1);
    return 1;
}

s32 scd_op_plc_flg(Re2ScdThread *ctx) {
    ScdPlcFlgCmd *cmd = RE2_PTR_GET(ctx->pc, ScdPlcFlgCmd);
    u32 op = cmd->op;
    u16 val = cmd->val;

    switch (op) {
    case SCD_PLC_FLG_OR:
        RE2_PTR_GET(ctx->target_actor, Re2Actor)->ctrl_flg |= val;
        break;
    case SCD_PLC_FLG_SET:
        RE2_PTR_GET(ctx->target_actor, Re2Actor)->ctrl_flg = val;
        break;
    case SCD_PLC_FLG_XOR:
        RE2_PTR_GET(ctx->target_actor, Re2Actor)->ctrl_flg ^= val;
        break;
    }
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPlcFlgCmd));
    return 1;
}

s32 scd_op_plc_rot(Re2ScdThread *ctx) {
    ScdPlcRotCmd *cmd = RE2_PTR_GET(ctx->pc, ScdPlcRotCmd);

    switch (cmd->axis) {
    case SCD_PLC_ROT_SPEED_X:
        RE2_PTR_GET(ctx->target_actor, Re2Actor)->path_flags = cmd->rot_spd;
        break;
    case SCD_PLC_ROT_SPEED_Y:
        RE2_PTR_GET(ctx->target_actor, Re2Actor)->move_spd_y = cmd->rot_spd;
        break;
    }
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPlcRotCmd));
    return 1;
}

s32 scd_op_plc_cnt(Re2ScdThread *ctx) {
    RE2_PTR_GET(ctx->target_actor, Re2Actor)->anim_state.sbytes.routine_1 = RE2_PTR_GET(ctx->pc, u8)[1];
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_em_set(Re2ScdThread *ctx) {
    Re2GameState *g = (Re2GameState *)g_game_state;
    u8 *tbl;
    s32 idx;
    Re2Actor *obj;
    u32 mem;

    RE2_PTR_SET(g_scd_em_set_cmd_ptr, ScdEmSetCmd, (ScdEmSetCmd *)RE2_PTR_GET(ctx->pc, u8));
    if (g->stage_no >= 3 || (g->status_flg & SCD_STATUS_SCENARIO_B)) {
        tbl = g_enemy_defeated_flags_b;
    } else {
        tbl = g_enemy_defeated_flags_a;
    }

    if (RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id == INVALID_IDX_U8 || bitflag_test(tbl, RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id) == 0) {

    em_mgr_load_enemy_overlay(RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->enemy_id);
    idx = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->slot_idx + 2;
    if (idx != 1) {
        g->enemy_count++;
    }

    obj = RE2_PTR_SET(g->target_actor_ptrs[idx], Re2Actor, RE2_PTR(Re2Actor, g->morph_pool_ptr = (g->morph_pool_ptr + 7) & ~7));
    obj->attribute = idx;
    g->morph_pool_ptr += SCD_ENEMY_WORK_SIZE;
    if (RE2_PTR_GET(g->enemy_list_end, RE2_PTR_CELL(void)) < &g->target_actor_ptrs[idx + 1]) {
        RE2_PTR_SET(g->enemy_list_end, RE2_PTR_CELL(void), &g->target_actor_ptrs[idx + 1]);
    }
    mem = g->morph_pool_ptr;

    obj->be_flg = 1;
    ((u8 *)&obj->partner_yaw)[2] = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
    if (((Re2ScdVmWork *)g_scd_vm_work)->em_se_bank_a != RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank) {
        if (((Re2ScdVmWork *)g_scd_vm_work)->em_se_bank_a != 0) {
            ((Re2ScdVmWork *)g_scd_vm_work)->em_se_bank_b = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
        } else {
            ((Re2ScdVmWork *)g_scd_vm_work)->em_se_bank_a = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->sound_bank;
        }
    }

    obj->pos_x.w = obj->prev_pos_x = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_x;
    obj->pos_y.w = obj->spawn_y = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_y;
    obj->pos_z.w = obj->cdir_x = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_z;
    obj->prev_x = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_x;
    obj->prev_z = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->pos_z;
    obj->rot_x = 0;
    obj->rot_y.s = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->yaw;
    obj->rot_z = 0;
    obj->id = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->enemy_id;
    obj->status_flags = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->type_flags;
    obj->defeated_bit_idx = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->defeat_flag_id;
    obj->tex_variant_cfg = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->model_flags;
    obj->floor_no = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->floor_no;
    obj->ground_y = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->floor_no * SCD_FLOOR_HEIGHT_UNIT;

    obj->routine.word = 0;
    obj->init_param_c = 0;
    obj->invuln_timer = 0;
    obj->target_dist = 0;
    *(u8 *)&obj->vel_pad = 0;
    obj->ctrl_flg = 0;
    obj->anim_mask_flg = FX_ONE;
    obj->path_flags = 0;
    obj->move_spd_y = 0;
    obj->follow_x = 0;
    obj->follow_z = 0;
    RE2_PTR_SET(obj->pre_render_cb, void, NULL);
    RE2_PTR_SET(obj->morph_cb, void, NULL);
    RE2_PTR_SET(obj->standing_omodel, void, NULL);
    *(s16 *)&obj->pad_2a8[6] = 0;
    obj->water_y = 0;
    obj->dist_to_player = 0;
    obj->partner_dist_flags = 0;
    if (obj->id < SCD_ENEMY_ID_LIMIT) {
        obj->type = SCD_ACTOR_TYPE_ENEMY;
    } else {
        obj->type = SCD_ACTOR_TYPE_NPC;
    }

    obj->col_y_min = -SCD_EM_DEFAULT_COL_Y;
    obj->col_size_x = SCD_EM_DEFAULT_COL_R;
    obj->col_ofs_x = SCD_EM_DEFAULT_COL_R;
    obj->col_y_max = SCD_EM_DEFAULT_COL_Y;
    obj->col_half_x = SCD_EM_DEFAULT_COL_R;
    obj->col_half_z = SCD_EM_DEFAULT_COL_R;
    obj->los_timer = idx & 7;
    obj->active_flg = 0;
    obj->col_z_or_rot_x = 0;
    obj->col_w_or_rot_y = 0;

    if (obj->id != ((Re2ScdVmWork *)g_scd_vm_work)->last_em_id) {
        Re2Actor *prev;
        u32 v;

        ((Re2ScdVmWork *)g_scd_vm_work)->last_em_id = obj->id;
        ((Re2ScdVmWork *)g_scd_vm_work)->last_model_flags = obj->tex_variant_cfg;
        prev = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor);
        RE2_PTR_SET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor, obj);
        v = scd_get_enemy_motion_group(obj->id);
        if (v != ((Re2ScdVmWork *)g_scd_vm_work)->last_motion_grp) {
            obj->tex_variant_cfg &= BIT_MASK_7;
        }
        ((Re2ScdVmWork *)g_scd_vm_work)->last_motion_grp = v;
        mem = em_mgr_load_enemy_assets(((Re2ScdVmWork *)g_scd_vm_work)->last_em_id, obj, mem);
        ((Re2ScdVmWork *)g_scd_vm_work)->sub_mode = 0;
        ((Re2ScdVmWork *)g_scd_vm_work)->script_base_ptr = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->main_script_ptr;
        if (obj->tex_variant_cfg & SCD_EM_MODEL_SHARE_ANIMS) {
            obj->anim_tbl = prev->anim_tbl;
            obj->anim_data = prev->anim_data;
            obj->sec_anim_tbl = prev->sec_anim_tbl;
            obj->sec_anim_data = prev->sec_anim_data;
        }
    } else {
        obj->anim_chunk_ptr = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->anim_chunk_ptr;
        obj->anim_delta_ptr = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->anim_delta_ptr;
        obj->anim_tbl = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->anim_tbl;
        obj->anim_data = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->anim_data;
        obj->sec_anim_tbl = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->sec_anim_tbl;
        obj->sec_anim_data = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->sec_anim_data;
        obj->morph_data = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->morph_data;
        mem = mdlutil_clone_model_instance(RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor), obj, mem);
        obj->tex_page_base = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->tex_page_base;
        obj->clut_base = RE2_PTR_GET(((Re2ScdVmWork *)g_scd_vm_work)->last_em_actor, Re2Actor)->clut_base;
    }

    mem = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, mem), obj->anim_chunk_ptr, 0);
    morph_anim_init_actor_data(obj, RE2_PTR_GET(obj->morph_data, void));
    g->morph_pool_ptr = mem;
    obj->anim_state.bytes.routine_0 = 0;
    obj->timer = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->init_param_a;
    obj->turn_step = RE2_PTR_GET(g_scd_em_set_cmd_ptr, ScdEmSetCmd)->init_param_b;
    if (obj->status_flags & SCD_EM_TYPE_IK_LOCK) {
        obj->ik_flg = SCD_IK_EVENT_LOCK;
    }
    }

    RE2_PTR_ADD(ctx->pc, u8, SCD_EM_SET_CMD_SIZE);
    return 1;
}

s32 scd_op_sce_key_ck(Re2ScdThread *ctx) {
    ScdKeyCkCmd *cmd = RE2_PTR_GET(ctx->pc, ScdKeyCkCmd);
    s32 a2 = cmd->expect_val;
    s32 mask = cmd->key_mask;

    RE2_PTR_SET(ctx->pc, ScdKeyCkCmd, cmd + 1);
    if (((Re2GameState *)g_game_state)->key_held & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_trg_ck(Re2ScdThread *ctx) {
    ScdTrgCkCmd *cmd = RE2_PTR_GET(ctx->pc, ScdTrgCkCmd);
    u32 a2 = cmd->expect_val;
    u32 mask = cmd->key_mask;
    RE2_PTR_SET(ctx->pc, ScdTrgCkCmd, cmd + 1);
    if (((Re2GameState *)g_game_state)->pad_trig_18268 & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_bgm_control(Re2ScdThread *ctx) {
    u8 *cmd = RE2_PTR_GET(ctx->pc, u8);

    sndmgr_exec_bgm_cmd((cmd[1] << 28) | (cmd[2] << 24) | (cmd[3] << 16) | (cmd[4] << 8) | cmd[5]);
    RE2_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

s32 scd_op_sce_bgmtbl_set(Re2ScdThread *ctx) {
    ScdBgmTblSetCmd *cmd = RE2_PTR_GET(ctx->pc, ScdBgmTblSetCmd);

    sndmgr_set_bank_param_be((cmd->param_hi << 16) | cmd->param_a | cmd->param_b);
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdBgmTblSetCmd));
    return 1;
}

s32 scd_op_fade_set(Re2ScdThread *ctx) {
    RECT rect;
    ScdFadeSetCmd *op = RE2_PTR_GET(ctx->pc, ScdFadeSetCmd);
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
    RE2_PTR_SET(ctx->pc, ScdFadeSetCmd, op + 1);
    return 1;
}

s32 scd_op_fade_adjust(Re2ScdThread *ctx) {
    ScdFadeAdjustCmd *cmd = RE2_PTR_GET(ctx->pc, ScdFadeAdjustCmd);

    fade_set_channel_rect(cmd->chan_id, cmd->target_val, 0, 0);
    RE2_PTR_SET(ctx->pc, ScdFadeAdjustCmd, cmd + 1);
    return 1;
}

s32 scd_op_xa_on(Re2ScdThread *ctx) {
    ScdXaOnCmd *cmd = RE2_PTR_GET(ctx->pc, ScdXaOnCmd);

    rom_voice_play(cmd->chan_id, cmd->voice_id);
    ((Re2GameState *)g_game_state)->status_flg |= SCD_STATUS_XA_ACTIVE;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdXaOnCmd));
    return 1;
}

s32 scd_op_xa_vol(Re2ScdThread *ctx) {
    u32 vol = RE2_PTR_GET(ctx->pc, u8)[1];

    if (vol < SCD_XA_VOL_LIMIT) {
        g_rom_voice_volume = vol;
    }
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_se_vol(Re2ScdThread *ctx) {
    if (((Re2ScdVmWork *)g_scd_vm_work)->saved_se_vol == INVALID_IDX_U8) {
        ((Re2ScdVmWork *)g_scd_vm_work)->saved_se_vol = g_snd_se_master_vol;
        g_snd_se_master_vol = (g_snd_se_master_vol * RE2_PTR_GET(ctx->pc, u8)[1]) / SCD_SE_VOL_PERCENT_BASE;
    } else {
        g_snd_se_master_vol = ((Re2ScdVmWork *)g_scd_vm_work)->saved_se_vol;
        ((Re2ScdVmWork *)g_scd_vm_work)->saved_se_vol = INVALID_IDX_U8;
    }
    se_bank_apply_master_volume(0);
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_sce_shake_on(Re2ScdThread *ctx) {
    ScdVideoModeEntry *base = g_gfx_video_mode_table;
    ScdVideoModeEntry *l = &base[g_main_active_video_mode];
    s8 *p = RE2_PTR_GET(ctx->pc, s8);
    s32 dx = p[1];
    s32 dy = p[2];

    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
    RE2_PTR_ADD(ctx->pc, s8, 3);
    return 1;
}

s32 scd_op_sce_line_start_noop(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 4);
    return 1;
}

s32 scd_op_sce_line_main_noop(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 6);
    return 1;
}

s32 scd_op_sce_line_end_noop(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_mizu_div_set_noop(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

u32 scd_op_keep_item_ck(Re2ScdThread *ctx) {
    u8 *cmd = RE2_PTR_GET(ctx->pc, u8);
    s32 val = cmd[1];

    RE2_PTR_SET(ctx->pc, u8, cmd + 2);
    return (u32) ~statcore_find_item_slot(val) >> 31;
}

s32 scd_op_item_num_ck(Re2ScdThread *ctx) {
    u8 *p = RE2_PTR_GET(ctx->pc, u8);
    u32 val;
    u8 op;
    u32 imm;

    if (((Re2StatusWork *)g_stat_work)->equip_slot_idx & SCD_EQUIP_SLOT_NONE) {
        val = 0;
    } else {
        val = ((ScdInvGameState *)g_game_state)->inventory[((Re2StatusWork *)g_stat_work)->equip_slot_idx].quantity;
    }
    RE2_PTR_ADD(ctx->pc, u8, 3);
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

s32 scd_op_sce_item_lost(Re2ScdThread *ctx) {
    s32 slot;

    slot = statcore_find_item_slot(RE2_PTR_GET(ctx->pc, u8)[1]);
    if (slot >= 0) {
        ((ScdInvGameState *)g_game_state)->inventory[slot].item_id = 0;
        ((ScdInvGameState *)g_game_state)->inventory[slot].quantity = 0;
        ((ScdInvGameState *)g_game_state)->inventory[slot].extra = 0;
    }
    statcore_compact_inventory();
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_item_dec(Re2ScdThread *ctx) {
    u8 *p = RE2_PTR_GET(ctx->pc, u8);
    s32 idx;

    RE2_PTR_SET(ctx->pc, u8, p + 3);
    idx = statcore_find_item_slot(p[1]);
    if (idx < 0) {
        return 1;
    }
    ((ScdInvGameState *)g_game_state)->inventory[idx].quantity -= p[2];
    if (((ScdInvGameState *)g_game_state)->inventory[idx].quantity == 0) {
        ((ScdInvGameState *)g_game_state)->inventory[idx].item_id = 0;
        ((ScdInvGameState *)g_game_state)->inventory[idx].quantity = 0;
        ((ScdInvGameState *)g_game_state)->inventory[idx].extra = 0;
    }
    statcore_compact_inventory();
    return 1;
}

s32 scd_op_weapon_chg(Re2ScdThread *ctx) {
    s32 val;
    Re2Actor *p = (Re2Actor *)g_player_actor;

    val = RE2_PTR_GET(ctx->pc, u8)[1];
    p->status_flags = (p->status_flags & SCD_WPN_FLAGS_MASK) | val;
    if (val != 0) {
        ((Re2StatusWork *)g_stat_work)->equip_slot_idx = statcore_find_item_slot(val);
        ((Re2StatusWork *)g_stat_work)->equip_item_id = val;
    } else {
        ((Re2StatusWork *)g_stat_work)->equip_slot_idx = SCD_EQUIP_SLOT_NONE;
        ((Re2StatusWork *)g_stat_work)->equip_item_id = 0;
    }
    wpn_unload_parts(p);
    wpn_load_model_and_anim(p);
    main_request_bg_zbuf_clear();
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_sce_item_get(Re2ScdThread *ctx) {
    u32 a1 = (((Re2GameState *)g_game_state)->morph_pool_ptr + 7) & ~7;
    u32 idx = RE2_PTR_GET(ctx->pc, u8)[1];

    ((Re2GameState *)g_game_state)->morph_pool_ptr = a1;
    rom_archive_load_entry(k_stat_item_icon_rom_ids[idx], RE2_PTR(void, a1), 0, &k_tag_scd_itp);
    statmenu_insert_item_and_icon(idx, RE2_PTR_GET(ctx->pc, u8)[2], RE2_PTR(void, ((Re2GameState *)g_game_state)->morph_pool_ptr));
    RE2_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_kage_set(Re2ScdThread *ctx) {
    ScdShadowSlot *s0;
    u32 a1, a3, a2;

    switch (RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->actor_kind) {
    case SCD_OWNER_PLAYER:
        s0 = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[0], Re2Actor)->shadow_slot, ScdShadowSlot);
        break;
    case SCD_OWNER_PARTNER:
        s0 = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->shadow_slot, ScdShadowSlot);
        break;
    case SCD_OWNER_ENEMY:
        s0 = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->actor_idx + 2], Re2Actor)->shadow_slot, ScdShadowSlot);
        break;
    }
    a3 = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->col_g;
    a1 = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->col_r;
    a2 = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->col_b;
    if ((a1 | (a3 << 8) | (a2 << 16)) == SCD_SHADOW_DEFAULT_SENTINEL) {
        shadow_set_slot_color(s0, ((Re2GameState *)g_game_state)->blood_mode_hi);
    } else {
        shadow_set_slot_color(s0, (a1 << 24) | (a3 << 16) | (a2 << 8));
    }
    s0->radius_x = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->radius_x;
    s0->radius_z = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->radius_z;
    s0->ofs_x = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->ofs_x;
    s0->ofs_z = RE2_PTR_GET(ctx->pc, ScdKageSetCmd)->ofs_z;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdKageSetCmd));
    return 1;
}

s32 scd_op_light_pos_set(Re2ScdThread *ctx) {
    ScdLightPosCmd *cmd = RE2_PTR_GET(ctx->pc, ScdLightPosCmd);
    ScdLightCutEntry *r = (ScdLightCutEntry *)RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, u8);
    ScdLightPosVec *dst = &r[((Re2GameState *)g_game_state)->cam_id].pos[cmd->light_idx];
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
    RE2_PTR_SET(ctx->pc, ScdLightPosCmd, cmd + 1);
    return 1;
}

s32 scd_op_light_kido_set(Re2ScdThread *ctx) {
    ScdLightKidoCmd *cmd = RE2_PTR_GET(ctx->pc, ScdLightKidoCmd);
    RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, ScdLightCutEntry)[((Re2GameState *)g_game_state)->cam_id].intensity[cmd->light_idx] = cmd->intensity;
    RE2_PTR_SET(ctx->pc, ScdLightKidoCmd, cmd + 1);
    return 1;
}

s32 scd_op_light_color_set(Re2ScdThread *ctx) {
    u8 *p = RE2_PTR_GET(ctx->pc, u8);
    u8 *dst = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, u8) + ((Re2GameState *)g_game_state)->cam_id * SCD_LIGHT_CUT_STRIDE + (p[1] * 3 + 4);

    dst[0] = p[2];
    dst[1] = p[3];
    dst[2] = p[4];
    RE2_PTR_SET(ctx->pc, u8, p + 6);
    return 1;
}

s32 scd_op_light_pos_set2(Re2ScdThread *ctx) {
    ScdLightPos2Cmd *cmd = RE2_PTR_GET(ctx->pc, ScdLightPos2Cmd);
    ScdLightPosVec *tri = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, ScdLightCutEntry)[cmd->cut_idx].pos[cmd->light_idx];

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
    RE2_PTR_SET(ctx->pc, ScdLightPos2Cmd, cmd + 1);
    return 1;
}

s32 scd_op_light_kido_set2(Re2ScdThread *ctx) {
    ScdLightKido2Cmd *cmd = RE2_PTR_GET(ctx->pc, ScdLightKido2Cmd);
    RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, ScdLightCutEntry)[cmd->cut_idx].intensity[cmd->light_idx] = cmd->intensity;
    RE2_PTR_SET(ctx->pc, ScdLightKido2Cmd, cmd + 1);
    return 1;
}

s32 scd_op_light_color_set2(Re2ScdThread *ctx) {
    u8 *cmd = RE2_PTR_GET(ctx->pc, u8);
    u8 *dst = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, u8) + cmd[1] * SCD_LIGHT_CUT_STRIDE + (cmd[2] * 3 + 4);

    dst[0] = cmd[3];
    dst[1] = cmd[4];
    dst[2] = cmd[5];
    RE2_PTR_SET(ctx->pc, u8, cmd + 6);
    return 1;
}

s32 scd_op_sce_scr_move(Re2ScdThread *ctx) {
    ((Re2GameState *)g_game_state)->bg_scroll_y = RE2_PTR_GET(ctx->pc, ScdScrMoveCmd)->scroll_ofs;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdScrMoveCmd));
    return 1;
}

s32 scd_op_flr_set(Re2ScdThread *ctx) {
    u8 *p = RE2_PTR_GET(ctx->pc, u8);
    ScdFloorEntry *arr = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->floor_table, ScdFloorEntry);
    u32 idx = p[1];

    if (idx < arr[0].floor_flags) {
        ScdFloorEntry *e = (ScdFloorEntry *)((u8 *)&arr[idx] + (SCD_FLR_ENTRY_HDR_OFS | (((u32)idx << 1) & 1U)));
        if (p[2] == 1) {
            e->floor_flags &= ~SCD_FLR_DISABLE_BIT;
        } else {
            e->floor_flags |= SCD_FLR_DISABLE_BIT;
        }
    }
    RE2_PTR_ADD(ctx->pc, u8, 3);
    return 1;
}

s32 scd_op_movie_on(Re2ScdThread *ctx) {
    fmvplay_start_movie(RE2_PTR_GET(ctx->pc, u8)[1]);
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_splc_ret(Re2ScdThread *ctx) {
    Re2Actor *p = RE2_PTR_GET(ctx->target_actor, Re2Actor);
    p->routine.s_word = RE2_RTN_MOVE_0;
    RE2_PTR_SET(p->hit_col_ptr, s32, (s32 *)g_player_actor);
    p->ik_flg = 0;
    p->status_flags = (p->status_flags & SCD_TYPE_FLAGS_CLEAR_EVENT) | SCD_PARTNER_TYPE_AI_CTRL;
    ((Re2GameState *)g_game_state)->status_flg |= SCD_STATUS_PARTNER_ACTIVE;
    p->hp = ((Re2GameState *)g_game_state)->extra_flags;
    p->max_hp = SCD_PARTNER_MAX_HP;
    if (p->id == SCD_ACTOR_ID_ADA || p->id == SCD_ACTOR_ID_SHERRY) {
        p->ai_flags_2b8 &= SCD_PARTNER_FLG_CLR_EVENT;
    }
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_splc_sce(Re2ScdThread *ctx) {
    Re2Actor *sub = RE2_PTR_GET(ctx->target_actor, Re2Actor);

    sub->routine.word = SCD_RTN_PARTNER_EVENT;
    sub->ik_flg = SCD_IK_EVENT_LOCK;
    RE2_PTR_SET(sub->hit_col_ptr, Re2Actor, sub);
    sub->status_flags = (sub->status_flags | SCD_PARTNER_TYPE_EVENT) & SCD_PARTNER_TYPE_CLR_AI;
    ((Re2GameState *)g_game_state)->status_flg &= SCD_STATUS_CLR_PARTNER;
    sub->hp = -1;
    sub->max_hp = -1;
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_splc_hp_reset(Re2ScdThread *ctx) {
    ((Re2GameState *)g_game_state)->partner_poison_flg = 0;
    ((Re2GameState *)g_game_state)->extra_flags = SCD_PARTNER_MAX_HP;
    RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->hp = SCD_PARTNER_MAX_HP;
    RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->max_hp = SCD_PARTNER_MAX_HP;
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return 1;
}

s32 scd_op_mirror_set(Re2ScdThread *ctx) {
    ((Re2GameState *)g_game_state)->status_flg |= SCD_STATUS_MIRROR_ENABLE;
    ((Re2GameState *)g_game_state)->mirror_axis = RE2_PTR_GET(ctx->pc, ScdMirrorSetCmd)->axis;
    ((Re2GameState *)g_game_state)->mirror_plane_coord = RE2_PTR_GET(ctx->pc, ScdMirrorSetCmd)->pos;
    ((Re2GameState *)g_game_state)->mirror_min = RE2_PTR_GET(ctx->pc, ScdMirrorSetCmd)->min_val;
    ((Re2GameState *)g_game_state)->mirror_max = RE2_PTR_GET(ctx->pc, ScdMirrorSetCmd)->max_val;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdMirrorSetCmd));
    return 1;
}

s32 scd_op_sce_parts_bomb(Re2ScdThread *ctx) {
    ScdPartsBombCmd *p = RE2_PTR_GET(ctx->pc, ScdPartsBombCmd);
    Re2PartsWork *e = &RE2_PTR_GET(RE2_PTR_GET(ctx->target_actor, Re2Actor)->parts, Re2PartsWork)[p->part_idx];
    u32 flags = e->flags;
    u32 col;

    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
        flags |= SCD_PART_GORE_BOMB_FLAGS;
    }
    e->flags = flags;
    col = p->col_r | (p->col_g << 8) | (p->col_b << 16);
    e->ik_limit_c = 0;
    e->tint_color = col;
    e->col_ofs_x = p->vel_x;
    e->cur_rot_z = p->vel_z;
    e->gravity_y = p->rot_spd_x;
    e->vel_y = p->vel_y;
    e->ang_vel_x = p->rot_spd_y;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPartsBombCmd));
    return 1;
}

s32 scd_op_sce_parts_down(Re2ScdThread *ctx) {
    s32 flags;
    ScdPartsDownCmd *cmd = RE2_PTR_GET(ctx->pc, ScdPartsDownCmd);
    Re2PartsWork *part = &RE2_PTR_GET(RE2_PTR_GET(ctx->target_actor, Re2Actor)->parts, Re2PartsWork)[cmd->part_idx];

    flags = part->flags;
    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
        flags |= SCD_PART_GORE_DOWN_FLAGS;
    }
    part->flags = flags;
    part->detach_state = 0;
    part->scatter_yaw = cmd->pos_x;
    part->scatter_vel_y = cmd->pos_z;
    part->scatter_pitch = cmd->pos_y;
    part->detach_timer = cmd->fall_mode;
    part->scatter_vel_z = cmd->rot_x;
    part->rot_y = cmd->rot_y;
    part->scatter_roll = cmd->rot_z;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdPartsDownCmd));
    return 1;
}

s32 scd_op_col_chg_set(Re2ScdThread *ctx) {
    u32 i;
    u32 cnt = g_omodel_tex_anim_table.count;
    ScdTexAnimEntry *p;
    for (i = 0; i < cnt; i++) {
        p = &g_omodel_tex_anim_table.entries[i];
        if (p->owner_actor == (s32)RE2_PTR_ADDR(RE2_PTR_GET(ctx->target_actor, void))) {
            goto found;
        }
    }
    goto done;
found:
    {
        u8 *src = RE2_PTR_GET(ctx->pc, u8);
        p->ctrl_mode = (p->ctrl_mode & SCD_TEX_ANIM_CTRL_HIGH_MASK) | src[1];
        p->param_a = src[2];
        p->param_b = src[3];
        p->param_c = src[4];
    }
done:
    g_scd_col_chg_anim_timer = 1;
    RE2_PTR_ADD(ctx->pc, u8, 5);
    return 1;
}

s32 scd_op_poison_clr(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 1);
    ((Re2GameState *)g_game_state)->poison_flg = 0;
    ((Re2GameState *)g_game_state)->player_poison_tick = 0;
    ((Re2GameState *)g_game_state)->pl_hp = ((Re2GameState *)g_game_state)->pl_hp_max;
    return 1;
}

s32 scd_op_file_open(Re2ScdThread *ctx) {
    ((ScdFileStatWork *)g_stat_work)->menu_mode = 4;
    g_gameloop_ctrl.mode_req = 1;
    g_gameloop_ctrl.saved_stop_flg = ((Re2GameState *)g_game_state)->scenario_flags;
    ((Re2GameState *)g_game_state)->status_flg |= SCD_STATUS_FILE_OPEN;
    ((ScdFileStatWork *)g_stat_work)->file_id = RE2_PTR_GET(ctx->pc, u8)[1];
    RE2_PTR_ADD(ctx->pc, u8, 2);
    return 1;
}

s32 scd_op_los_ck(Re2ScdThread *ctx) {
    s32 pos_a[3];
    s32 pos_b[3];
    ScdLosCkCmd *cmd = RE2_PTR_GET(ctx->pc, ScdLosCkCmd);
    s32 i1 = cmd->actor_a;
    s32 i2 = cmd->actor_b;

    pos_a[0] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i1], Re2Actor)->pos_x.w;
    pos_a[1] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i1], Re2Actor)->pos_y.w;
    pos_a[2] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i1], Re2Actor)->pos_z.w;
    pos_b[0] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i2], Re2Actor)->pos_x.w;
    pos_b[1] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i2], Re2Actor)->pos_y.w;
    pos_b[2] = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i2], Re2Actor)->pos_z.w;
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdLosCkCmd));
    return sca_raycast_los(pos_a, pos_b, cmd->ray_flags, cmd->ray_mode) == 0;
}

s32 scd_op_poison_ck(Re2ScdThread *ctx) {
    RE2_PTR_ADD(ctx->pc, u8, 1);
    return ((Re2GameState *)g_game_state)->poison_flg != 0;
}

s32 scd_op_pl_reset_poison(Re2ScdThread *ctx) {
    g_player_state_word = RE2_RTN_MOVE_0;
    RE2_PTR_ADD(ctx->pc, u8, 1);
    ((Re2GameState *)g_game_state)->poison_flg = 0;
    ((Re2GameState *)g_game_state)->player_poison_tick = 0;
    return 1;
}

s32 scd_op_rumble_small(Re2ScdThread *ctx) {
    ScdRumbleSmallCmd *cmd = RE2_PTR_GET(ctx->pc, ScdRumbleSmallCmd);

    pad_rumble_add_small(cmd->strength, cmd->duration);
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdRumbleSmallCmd));
    return 1;
}

s32 scd_op_rumble_large(Re2ScdThread *ctx) {
    ScdRumbleLargeCmd *cmd = RE2_PTR_GET(ctx->pc, ScdRumbleLargeCmd);

    pad_rumble_add_large(cmd->strength, cmd->mode, cmd->duration);
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdRumbleLargeCmd));
    return 1;
}

s32 scd_op_rumble_ramp(Re2ScdThread *ctx) {
    ScdRumbleRampCmd *cmd = RE2_PTR_GET(ctx->pc, ScdRumbleRampCmd);

    pad_rumble_add_ramp(cmd->strength, cmd->start_val, cmd->end_val, cmd->duration);
    RE2_PTR_ADD(ctx->pc, u8, sizeof(ScdRumbleRampCmd));
    return 1;
}
