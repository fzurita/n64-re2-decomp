/* ovl01/game/scd_opcodes_ext.c (67 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_enums.h"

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
    ScdSeOnCmd *cmd;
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
    ScdPosActor *ptrs[34];
} ScdSeOnGameState;
typedef struct {
    u8 pad[8];
    u16 col_flags;
    u8 padA[6];
} ScdScaColElem;
typedef struct {
    u8 pad[0x20];
    ScdScaColElem *sca_table;
} ScdScaRdtHdr;
typedef struct {
    u8 pad[0x1827C];
    ScdScaRdtHdr *rdt_hdr;
} ScdScaGameState;
typedef struct {
    u8 opcode;
    u8 col_idx;
    u16 flags_val;
} ScdScaIdSetCmd;
typedef struct {
    u8 pad[0x1C];
    ScdScaIdSetCmd *pc;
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
    ScdEsprOnCmd *pc;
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
    ScdEsprOn2Cmd *pc;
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
    ScdEspr3dOnCmd *pc;
} ScdEspr3dOnCtx;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 opcode, tag_lo; u16 esp_id; u16 parent_ref; u16 param_lo, pos_x, pos_y, pos_z, rot_x, rot_y, rot_z, tag_hi; } ScdEspr3dOn2Cmd;
typedef struct { u8 pad0[0x1C]; ScdEspr3dOn2Cmd *pc; } ScdEspr3dOn2Ctx;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdEsprKillCtx;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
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
    ScdActorPart *parts;
} ScdParentActor;
typedef struct {
    u8 pad00[0x19D38];
    ScdParentActor *actor_ptrs[18];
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
    ScdPlcMotionCmd *pc;
    u8 pad20[0x134];
    ScdPlcMotionActor *target;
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
    ScdPlcDestCmd *pc;
    u8 pad20[0x134];
    ScdPlcDestActor *target;
} ScdPlcDestCtx;
typedef struct { u8 pad[0x1C]; u8 *pc; } ScdPlcGunEffCtx;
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
} ScdPlcNeckPart;
typedef struct {
    u8 pad0[0x20C];
    s16 neck_x;
    s16 neck_y;
    s16 neck_z;
    u8 pad212[0x22];
    u8 *parts;
    u8 pad238[0x24];
    u8 ik_flg;
} ScdPlcNeckActor;
typedef struct {
    u8 pad0[0x1C];
    ScdPlcNeckCmd *pc;
    u8 pad20[0x134];
    ScdPlcNeckActor *target;
} ScdPlcNeckCtx;
typedef struct {
    u8 pad[0x268];
    u16 plc_flags;
} ScdPlcFlgActor;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
    u8 pad1[0x134];
    ScdPlcFlgActor *target;
} ScdPlcFlgCtx;
typedef struct {
    u8 pad00[0x1C];
    u8 *pc;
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
    u8 pad1A3;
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
    u8 pad25D;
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
    ScdEmSetRdtHdr *rdt_hdr;
    u8 pad18280[4];
    u32 arena_cursor;
    u8 pad18288[4];
    ScdEnemyWork **enemy_list_end;
    u8 pad18290[0x17CC];
    u32 status_flg;
    u8 pad19A60[0x16];
    u8 enemy_count;
    u8 pad19A77[0x2C1];
    ScdEnemyWork *actor_ptrs[32];
    u8 pad19DB8[0x7840];
    s16 scenario_id;
} ScdEmSetGameState;
typedef struct {
    u8 pad00[0x145C];
    u32 em_data_ptr;
    ScdEnemyWork *last_em_actor;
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
    ScdKeyCkCmd *pc;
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
    ScdTrgCkCmd *pc;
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
    ScdFadeSetCmd *pc;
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
    u8 *pc;
} ScdSeVolCtx;
typedef struct {
    s32 f[10];
} ScdVideoModeEntry;
typedef struct {
    u8 pad0[0x1C];
    s8 *pc;
} ScdShakeOnCtx;
typedef struct {
    u8 pad00[0x1C];
    u8 *pc;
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
    u8 *pc;
} ScdItemDecCtx;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    u8 *pc;
} ScdItemGetCtx;
typedef struct {
    u16 ofs_x;
    u16 ofs_z;
    u16 radius_x;
    u16 radius_z;
} ScdShadowSlot;
typedef struct {
    u8 pad0[0x208];
    ScdShadowSlot *shadow_slot;
} ScdKageActor;
typedef struct {
    u32 default_shadow_col;
    u8 pad4[0x19D34];
    ScdKageActor *actor_ptrs[16];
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
    ScdKageSetCmd *pc;
} ScdKageSetCtx;
typedef struct {
    u8 pad0[0x2C];
    u8 *light_cuts;
} ScdLightPosRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    ScdLightPosRdtHdr *rdt_hdr;
    u8 pad1[0x937C];
    s16 cur_cut_no;
} ScdLightPosGameState;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
} ScdLightPosCtx;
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
    u8 pad0[0x10];
    ScdLightPosVec e[4];
} ScdLightCutEntry;
typedef struct {
    u8 pad[0x22];
    u16 intensity[3];
} ScdLightKidoEntry;
typedef struct {
    u8 pad[0x2C];
    ScdLightKidoEntry *light_cuts;
} ScdLightKidoRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    ScdLightKidoRdtHdr *rdt_hdr;
    u8 pad1[0x937C];
    s16 cur_cut_no;
} ScdLightKidoGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdLightKidoCtx;
typedef struct {
    u8 pad[0x2C];
    u8 *light_cuts;
} ScdLightColRdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    ScdLightColRdtHdr *rdt_hdr;
    u8 pad1[0x215FC - 0x18280];
    s16 cur_cut_no;
} ScdLightColGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    ScdLightCut2Entry *light_cuts;
} ScdLightPos2RdtHdr;
typedef struct {
    u8 pad[0x1827C];
    ScdLightPos2RdtHdr *rdt_hdr;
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
    ScdLightPos2Cmd *pc;
} ScdLightPos2Ctx;
typedef struct {
    u8 pad[0x22];
    u16 intensity[3];
} ScdLightKido2Entry;
typedef struct {
    u8 pad[0x2C];
    ScdLightKido2Entry *light_cuts;
} ScdLightKido2RdtHdr;
typedef struct {
    u8 pad[0x1827C];
    ScdLightKido2RdtHdr *rdt_hdr;
} ScdLightKido2GameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdLightKido2Ctx;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
} ScdLightCol2Ctx;
typedef struct {
    u8 pad0[0x2C];
    u8 *light_cuts;
} ScdLightCol2RdtHdr;
typedef struct {
    u8 pad0[0x1827C];
    ScdLightCol2RdtHdr *rdt_hdr;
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
    ScdFloorEntry *floor_table;
} ScdFloorRdtHdr;
typedef struct {
    u8 pad[0x1827C];
    ScdFloorRdtHdr *rdt_hdr;
} ScdFloorGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    s32 *look_target;
    u8 pad5[4];
    s8 ik_flg;
    u8 pad6[0x5B];
    u16 partner_flg;
} ScdSplcRetActor;
typedef struct {
    u8 pad0[0x1C];
    s32 pc;
    u8 pad1[0x134];
    ScdSplcRetActor *target;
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
    ScdSplcSceActor *look_target;
    u8 pad5[0x25C - 0x258];
    u8 ik_flg;
};
typedef struct {
    u8 pad0[0x1C];
    s32 pc;
    u8 pad1[0x154 - 0x20];
    ScdSplcSceActor *target;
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
    ScdPartnerActor *partner_ptr;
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
    u8 *pc;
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
    ScdBombPart *parts;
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
    ScdPartsBombCmd *pc;
    u8 pad20[0x134];
    ScdBombActor *target;
} ScdPartsBombCtx;
typedef struct {
    u8 pad[0x21962];
    u8 gore_flags;
} ScdPartsDownGameState;
typedef struct { u8 ctrl_mode, param_a, param_b, param_c; u8 pad4[0x14]; s32 owner_actor; } ScdTexAnimEntry;
typedef struct { ScdTexAnimEntry entries[30]; u8 pad348[2]; u8 count; } ScdTexAnimTable;
typedef struct { u8 pad0[0x1C]; u8 *pc; u8 pad20[0x134]; s32 target; } ScdColChgCtx;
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
    u8 *pc;
} ScdFileOpenCtx;
typedef struct {
    u8 pad[0x28];
    s32 x;
    s32 y;
    s32 z;
} ScdLosActor;
typedef struct {
    u8 pad[0x19D38];
    ScdLosActor *ents[16];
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
    ScdLosCkCmd *pc;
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
extern ScdEmSetCmd *g_scd_em_set_cmd_ptr;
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
extern void esp_spawn_basic(u32, s32, s32, u16 *);
extern void esp_spawn_ext(u32, u32, s32, ScdVec3u16 *);
extern void esp_spawn_with_rot(u32, s32, s32, ScdEspr3dVec *, ScdEspr3dVec *);
extern void esp_spawn_ext_with_rot(u32, u32, s32, SVECTOR *, SVECTOR *);
extern void esp_kill_by_bank_id(u8, u8, s32);
extern s32 esp_kill_by_tag();
extern void esp_kill_all(void);
extern s32 esp_set_cmd_by_bank_id();
s32 bitflag_test(u8 *, u32);
void em_mgr_load_enemy_overlay(u32);
u32 scd_get_enemy_motion_group(u32);
u32 em_mgr_load_enemy_assets(u32, ScdEnemyWork *, u32);
u32 mdlutil_clone_model_instance(ScdEnemyWork *, ScdEnemyWork *, u32);
u32 skelanim_assign_part_buffer(ScdEnemyWork *, u32);
u32 skelanim_init_skeleton_full(ScdEnemyWork *, u32, u32, u32);
void morph_anim_init_actor_data(ScdEnemyWork *, u32);
extern s32 sndmgr_exec_bgm_cmd();
extern void sndmgr_set_bank_param_be();
extern void fade_start_channel(s32, s32, s32, s32);
extern void rom_voice_play(u8, u16);
extern void se_bank_apply_master_volume(s32);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void statcore_compact_inventory(void);
extern void main_request_bg_zbuf_clear(void);
extern void wpn_load_model_and_anim(ScdWeaponPlayer *);
extern void wpn_unload_parts(ScdWeaponPlayer *);
extern void rom_archive_load_entry(u16, u32, s32, void *);
extern s32 statmenu_insert_item_and_icon(u32, u8, u32);
extern void shadow_set_slot_color(void *, u32);
extern void fmvplay_start_movie();
extern s32 sca_raycast_los(s32 *, s32 *, u32, u32);
extern void pad_rumble_add_small();
extern void pad_rumble_add_large();
extern void pad_rumble_add_ramp();
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 g_scd_vm_work[];
extern u8 g_stat_work[];
extern void fade_set_channel_rect(s32, s32, s32, RECT *);
extern s32 statcore_find_item_slot(s32);
void *scd_resolve_parent_matrix(s8 arg0, s8 arg1);

s32 scd_op_se_on(ScdSeOnCtx *arg0) {
    s32 pos[3];
    ScdSeOnCmd *cmd;
    ScdPosActor *ent;
    s32 x, y, z;
    u8 a3;
    s32 a2;
    s32 a1;

    cmd = arg0->cmd;
    a1 = cmd->owner_ref;
    a3 = cmd->bank_id;
    a2 = cmd->sfx_vol;
    switch ((u32)a1 >> 8) {
    case SCD_OWNER_WORLD:
        z = y = x = 0;
        goto set_pos;
    case SCD_OWNER_PLAYER:
        ent = ((ScdSeOnGameState *)g_game_state)->ptrs[0];
        break;
    case SCD_OWNER_PARTNER:
        ent = ((ScdSeOnGameState *)g_game_state)->ptrs[1];
        break;
    case SCD_OWNER_ENEMY:
        ent = ((ScdSeOnGameState *)g_game_state)->ptrs[(a1 & 0xFF) + 2];
        break;
    case SCD_OWNER_OMODEL:
        ent = &g_omodel_array[a1 & 0xFF];
        break;
    }
    x = ent->x;
    y = ent->y;
    z = ent->z;
set_pos:
    pos[0] = cmd->ofs_x + x;
    pos[1] = cmd->ofs_y + y;
    pos[2] = cmd->ofs_z + z;
    sndmgr_queue_sfx_3d(((u32)a3 << 24) | (((u32)a2 >> 8) << 16) | (a2 & 0xFF), pos);
    arg0->cmd = cmd + 1;
    return 1;
}

s32 scd_op_sca_id_set(ScdScaIdSetCtx *arg0) {
    ScdScaIdSetCmd *cmd = arg0->pc;
    u32 idx = cmd->col_idx + 1;
    ScdScaColElem *elem = &((ScdScaGameState *)g_game_state)->rdt_hdr->sca_table[idx];
    elem->col_flags = (elem->col_flags & 0x7F) | (cmd->flags_val & 0xFF80);
    arg0->pc = cmd + 1;
    return 1;
}

s32 scd_op_espr_on(ScdEsprOnCtx *arg0) {
    u16 sp10[3];
    u32 esp_id;
    ScdEsprOnCmd *p = arg0->pc;
    u32 param_val = p->parent_ref;
    s32 tmp;
    u32 a0;

    esp_id = p->esp_id;
    tmp = scd_resolve_parent_matrix((s32)(param_val << 16) >> 24, (s8)param_val);
    param_val = p->param_lo;
    a0 = ((esp_id >> 8) << 24) | ((esp_id & 0xFF) << 16) | param_val;
    sp10[0] = p->pos[0];
    sp10[1] = p->pos[1];
    sp10[2] = p->pos[2];
    esp_spawn_basic(a0, p->yaw, tmp, sp10);
    arg0->pc = p + 1;
    return 1;
}

s32 scd_op_espr_on2(ScdEsprOn2Ctx *arg0) {
    ScdVec3u16 sp10;
    u32 temp_s0;
    ScdEsprOn2Cmd *p;
    u32 temp_a1;
    s32 temp_a2;
    u32 a0;

    p = arg0->pc;
    temp_a1 = p->parent_ref;
    temp_s0 = p->esp_id;
    temp_a2 = scd_resolve_parent_matrix((s32)(temp_a1 << 16) >> 24, (s8)temp_a1);
    temp_a1 = p->param_lo;
    a0 = ((temp_s0 >> 8) << 24) | ((temp_s0 & 0xFF) << 16);
    sp10.x = p->pos_x;
    sp10.y = p->pos_y;
    sp10.z = p->pos_z;
    esp_spawn_ext(a0 | temp_a1, (p->tag_hi << 16) | p->tag_lo, temp_a2, &sp10);
    arg0->pc = p + 1;
    return 1;
}

s32 scd_op_espr3d_on(ScdEspr3dOnCtx *arg0) {
    ScdEspr3dOnCmd *cmd = arg0->pc;
    u32 esp_id = cmd->esp_id;
    s32 parent_ref = cmd->parent_ref;
    s32 res;
    u32 id;
    ScdEspr3dVec v1;
    ScdEspr3dVec v2;

    parent_ref <<= 16;
    res = scd_resolve_parent_matrix(parent_ref >> 24, (parent_ref << 8) >> 24);
    id = ((esp_id >> 8) << 24) | ((esp_id & 0xFF) << 16) | cmd->param_lo;
    v1.x = cmd->pos_x;
    v1.y = cmd->pos_y;
    v1.z = cmd->pos_z;
    v2.x = cmd->rot_x;
    v2.y = cmd->rot_y;
    v2.z = cmd->rot_z;
    esp_spawn_with_rot(id, cmd->yaw, res, &v1, &v2);
    arg0->pc = cmd + 1;
    return 1;
}

s32 scd_op_espr3d_on2(ScdEspr3dOn2Ctx *arg0) {
    SVECTOR v1, v2;
    ScdEspr3dOn2Cmd *op = arg0->pc;
    s32 esp_id = op->esp_id;
    s32 parent_ref = (s16)op->parent_ref; s32 res = scd_resolve_parent_matrix(parent_ref >> 8, (s8)parent_ref);
    u32 a0 = (((u32)esp_id >> 8) << 24) | ((esp_id & 0xFF) << 16) | op->param_lo;
    v1.vx = op->pos_x; v1.vy = op->pos_y; v1.vz = op->pos_z;
    v2.vx = op->rot_x; v2.vy = op->rot_y; v2.vz = op->rot_z;
    esp_spawn_ext_with_rot(a0, (op->tag_hi << 16) | op->tag_lo, res, &v1, &v2);
    arg0->pc = (ScdEspr3dOn2Cmd *)((u8 *)op + 0x16);
    return 1;
}

s32 scd_op_espr_kill(ScdEsprKillCtx *arg0) {
    s32 ret = scd_resolve_parent_matrix((s8)arg0->pc[3], (s8)arg0->pc[4]);
    esp_kill_by_bank_id(arg0->pc[1], arg0->pc[2], ret);
    arg0->pc += 5;
    return 1;
}

s32 scd_op_espr_kill_id(void *arg0) {
    esp_kill_by_tag((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_espr_kill_all(ScdEsprKillAllCtx *arg0) {
    u8 *cmd = arg0->pc;
    u8 type = cmd[1];

    if (type != 6) {
        s32 id = scd_resolve_parent_matrix((s8)type, (s8)cmd[2]);
        u32 i;
        for (i = 0; i < 96; i++) {
            if (g_esp_slot_pool[i].parent_mtx == id) {
                g_esp_slot_pool[i].state = 0;
                g_esp_slot_pool[i].active = 0;
                g_esp_slot_pool[i].timer = 0;
            }
        }
    } else {
        esp_kill_all();
    }
    arg0->pc += 3;
    return 1;
}

s32 scd_op_espr_ctl(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    esp_set_cmd_by_bank_id((*(u8 *)((s8 *)(temp_s0) + (1))), (*(u8 *)((s8 *)(temp_s0) + (2))), (*(u8 *)((s8 *)(temp_s0) + (3))), scd_resolve_parent_matrix((*(s8 *)((s8 *)(temp_s0) + (4))), (*(s8 *)((s8 *)(temp_s0) + (5)))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 6);
    return 1;
}

void *scd_resolve_parent_matrix(s8 arg0, s8 arg1) {
    ScdParentActor *w;

    if ((arg0 & 0x80) == 0) {
        switch (arg0) {
        case SCD_OWNER_WORLD:
            return k_gte_identity_mtx;
        case SCD_OWNER_PLAYER:
            return ((ScdParentGameState *)g_game_state)->actor_ptrs[0]->rot_mat;
        case SCD_OWNER_PARTNER:
            return ((ScdParentGameState *)g_game_state)->actor_ptrs[1]->rot_mat;
        case SCD_OWNER_ENEMY:
            return ((ScdParentGameState *)g_game_state)->actor_ptrs[arg1 + 2]->rot_mat;
        case SCD_OWNER_OMODEL:
            return &g_omodel_matrix_slots[arg1];
        }
    } else {
        switch ((arg0 & 0x60) >> 5) {
        case SCD_PART_OWNER_PLAYER:
            w = ((ScdParentGameState *)g_game_state)->actor_ptrs[0];
            break;
        case SCD_PART_OWNER_PARTNER:
            w = ((ScdParentGameState *)g_game_state)->actor_ptrs[1];
            break;
        case SCD_PART_OWNER_ENEMY:
            w = ((ScdParentGameState *)g_game_state)->actor_ptrs[arg1 + 2];
            break;
        }
        return w->parts[arg0 & 0x1F].world_mat;
    }
}

s32 scd_op_plc_motion(ScdPlcMotionCtx *arg0) {
    ScdPlcMotionCmd *a = arg0->pc;
    ScdPlcMotionActor *b = arg0->target;
    s32 b2 = a->anim_id;
    s32 b3 = a->flags;
    s32 b1 = a->action_id;

    b->anim_frame = 0;
    b->move_spd_x = 0;
    b->move_spd_y = 0;
    b->routine_word = (b1 << 0x10) | 0x04000000;
    b->anim_id = b2;
    b->plc_flags = b3;
    arg0->pc += 1;
    return 1;
}

s32 scd_op_plc_dest(ScdPlcDestCtx *arg0) {
    ScdPlcDestActor *a2 = arg0->target;
    ScdPlcDestCmd *t0 = arg0->pc;
    u32 a3 = a2->actor_id;
    u32 a1 = t0->action_id;
    u8 b3;

    if (!(a2->plc_flags & 4) || ((u8 *)a2)[5] != a1) {
        a2->routine_word = (a1 << 16) | 0x04000000;
    }
    if (a3 < 16) {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->move_spd_x = k_scd_plc_walk_speed_table[a3 + 16].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->move_spd_x = k_scd_plc_run_speed_table[a3 + 16].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->move_spd_x = k_scd_plc_walk_back_speed_table[a3 + 16].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->move_spd_x = k_scd_plc_limp_back_speed_table[a3 + 16].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->move_spd_x = k_scd_plc_limp_speed_table[a3 + 16].b;
            break;
        }
    } else {
        switch (a1) {
        case SCD_PLC_ACT_WALK:
        case SCD_PLC_ACT_WALK_ALT:
            a2->move_spd_x = k_scd_plc_walk_speed_table[a3 - 64].b;
            break;
        case SCD_PLC_ACT_RUN:
            a2->move_spd_x = k_scd_plc_run_speed_table[a3 - 64].b;
            break;
        case SCD_PLC_ACT_WALK_BACK:
            a2->move_spd_x = k_scd_plc_walk_back_speed_table[a3 - 64].b;
            break;
        case SCD_PLC_ACT_LIMP_BACK:
            a2->move_spd_x = k_scd_plc_limp_back_speed_table[a3 - 64].b;
            break;
        case SCD_PLC_ACT_LIMP:
            a2->move_spd_x = k_scd_plc_limp_speed_table[a3 - 64].b;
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
    arg0->pc = t0 + 1;
    return 1;
}

s32 scd_op_plc_gun(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))) << 0x10) | 0x04000000);
    (*(s16 *)((s8 *)(temp_a1) + (0x270))) = 0;
    (*(s16 *)((s8 *)(temp_a1) + (0x272))) = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_plc_gun_eff_noop(ScdPlcGunEffCtx *arg0) {
    s32 sp[3];
    sp[0] = 140; sp[1] = 605; sp[2] = 0;
    sp[0] = 145; sp[1] = 500; sp[2] = -25;
    sp[0] = 145; sp[1] = 265; sp[2] = -50;
    arg0->pc++;
    return 1;
}

s32 scd_op_plc_neck(ScdPlcNeckCtx *arg0) {
    ScdPlcNeckActor *obj = arg0->target;
    s32 mode = arg0->pc->mode;
    ScdPlcNeckCmd *cmd;
    ScdPlcNeckPart *sub;
    s32 spd_pair, tgt_x, tgt_y, tgt_z;

    obj->ik_flg = 0x80;
    cmd = arg0->pc;
    sub = (ScdPlcNeckPart *)(obj->parts + 0xBC0);
    tgt_x = cmd->tgt_x;
    tgt_y = cmd->tgt_y;
    tgt_z = cmd->tgt_z;
    spd_pair = cmd->spd_pair;
    switch (mode) {
    case SCD_NECK_TRACK_POS:
        obj->ik_flg |= 0x12;
        break;
    case SCD_NECK_LOOK_DIR:
        obj->ik_flg |= 8;
        break;
    case SCD_NECK_LOOK_POS:
        obj->ik_flg |= 0x2A;
        break;
    case SCD_NECK_LOCK_ANGLE:
        obj->ik_flg |= 0x58;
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
    if (mode == 5) {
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
        obj->neck_y = -0x8000;
    }
    {
        u32 hi;
        do {
            hi = (u32)spd_pair >> 8;
        } while (0);
        sub->turn_spd_h = hi;
    }
    sub->turn_spd_v = spd_pair;
    arg0->pc++;
    return 1;
}

s32 scd_op_plc_ret(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = 0x01000000;
    if ((u8) (*(u8 *)((s8 *)(temp_a1) + (8))) < 0x10U) {
        (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xFFF);
    }
    (*(s8 *)((s8 *)(temp_a1) + (0x25C))) = 0;
    (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xAFFF);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_plc_stop(void *arg0) {
    s32 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    temp_v1 = (*(s32 *)((s8 *)(temp_a1) + (4)));
    if (temp_v1 == 0x04140000) {
        (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x170)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x170))) = temp_v1;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (4))) = 0x04140000;
    }
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_plc_flg(ScdPlcFlgCtx *arg0) {
    u8 *p = arg0->pc;
    u32 op = p[1];
    u16 val = *(u16 *)(p + 2);

    switch (op) {
    case SCD_PLC_FLG_OR:
        arg0->target->plc_flags |= val;
        break;
    case SCD_PLC_FLG_SET:
        arg0->target->plc_flags = val;
        break;
    case SCD_PLC_FLG_XOR:
        arg0->target->plc_flags ^= val;
        break;
    }
    arg0->pc += 4;
    return 1;
}

s32 scd_op_plc_rot(void *arg0) {
    u8 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_v1 = (*(u8 *)((s8 *)(temp_a1) + (1)));
    switch (temp_v1) {                              
    case SCD_PLC_ROT_SPEED_X:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x270))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    case SCD_PLC_ROT_SPEED_Y:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x272))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}

s32 scd_op_plc_cnt(void *arg0) {
    (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x1E9))) = (u8) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_em_set(ScdEmSetCtx *arg0) {
    ScdEmSetGameState *g = (ScdEmSetGameState *)g_game_state;
    u8 *tbl;
    s32 idx;
    ScdEnemyWork *obj;
    u32 mem;

    g_scd_em_set_cmd_ptr = (ScdEmSetCmd *)arg0->pc;
    if (g->scenario_id >= 3 || (g->status_flg & 0x02000000)) {
        tbl = g_enemy_defeated_flags_b;
    } else {
        tbl = g_enemy_defeated_flags_a;
    }

    if (g_scd_em_set_cmd_ptr->defeat_flag_id == 0xFF || bitflag_test(tbl, g_scd_em_set_cmd_ptr->defeat_flag_id) == 0) {

    em_mgr_load_enemy_overlay(g_scd_em_set_cmd_ptr->enemy_id);
    idx = g_scd_em_set_cmd_ptr->slot_idx + 2;
    if (idx != 1) {
        g->enemy_count++;
    }

    obj = g->actor_ptrs[idx] = (ScdEnemyWork *)(g->arena_cursor = (g->arena_cursor + 7) & ~7);
    obj->slot_id = idx;
    g->arena_cursor += 0x300;
    if (g->enemy_list_end < &g->actor_ptrs[idx + 1]) {
        g->enemy_list_end = &g->actor_ptrs[idx + 1];
    }
    mem = g->arena_cursor;

    obj->be_flg = 1;
    obj->sound_bank = g_scd_em_set_cmd_ptr->sound_bank;
    if (((ScdVmWork *)g_scd_vm_work)->em_se_bank_a != g_scd_em_set_cmd_ptr->sound_bank) {
        if (((ScdVmWork *)g_scd_vm_work)->em_se_bank_a != 0) {
            ((ScdVmWork *)g_scd_vm_work)->em_se_bank_b = g_scd_em_set_cmd_ptr->sound_bank;
        } else {
            ((ScdVmWork *)g_scd_vm_work)->em_se_bank_a = g_scd_em_set_cmd_ptr->sound_bank;
        }
    }

    obj->pos_x = obj->spawn_x = g_scd_em_set_cmd_ptr->pos_x;
    obj->pos_y = obj->spawn_y = g_scd_em_set_cmd_ptr->pos_y;
    obj->pos_z = obj->spawn_z = g_scd_em_set_cmd_ptr->pos_z;
    obj->home_x = g_scd_em_set_cmd_ptr->pos_x;
    obj->home_z = g_scd_em_set_cmd_ptr->pos_z;
    obj->cdir_x = 0;
    obj->cdir_y = g_scd_em_set_cmd_ptr->yaw;
    obj->cdir_z = 0;
    obj->actor_id = g_scd_em_set_cmd_ptr->enemy_id;
    obj->type_flags = g_scd_em_set_cmd_ptr->type_flags;
    obj->defeat_flag_id = g_scd_em_set_cmd_ptr->defeat_flag_id;
    obj->model_flags = g_scd_em_set_cmd_ptr->model_flags;
    obj->floor_no = g_scd_em_set_cmd_ptr->floor_no;
    obj->ground_y = g_scd_em_set_cmd_ptr->floor_no * -1800;

    obj->routine_word = 0;
    obj->neck_rot_z = 0;
    obj->invuln_timer = 0;
    obj->em_flg = 0;
    obj->dmg_flg = 0;
    obj->plc_flags = 0;
    obj->scale = 0x1000;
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
    if (obj->actor_id < 0x40) {
        obj->actor_type = 4;
    } else {
        obj->actor_type = 0x80;
    }

    obj->col_y_min = -0x5FA;
    obj->col_half_w = 0x1C2;
    obj->col_half_d = 0x1C2;
    obj->col_y_max = 0x5FA;
    obj->col_radius_x = 0x1C2;
    obj->col_radius_z = 0x1C2;
    obj->ai_slot_mask = idx & 7;
    obj->shadow_enabled = 0;
    obj->col_center_x = 0;
    obj->col_center_z = 0;

    if (obj->actor_id != ((ScdVmWork *)g_scd_vm_work)->last_em_id) {
        ScdEnemyWork *prev;
        u32 v;

        ((ScdVmWork *)g_scd_vm_work)->last_em_id = obj->actor_id;
        ((ScdVmWork *)g_scd_vm_work)->last_model_flags = obj->model_flags;
        prev = ((ScdVmWork *)g_scd_vm_work)->last_em_actor;
        ((ScdVmWork *)g_scd_vm_work)->last_em_actor = obj;
        v = scd_get_enemy_motion_group(obj->actor_id);
        if (v != ((ScdVmWork *)g_scd_vm_work)->last_motion_grp) {
            obj->model_flags &= 0x7F;
        }
        ((ScdVmWork *)g_scd_vm_work)->last_motion_grp = v;
        mem = em_mgr_load_enemy_assets(((ScdVmWork *)g_scd_vm_work)->last_em_id, obj, mem);
        ((ScdVmWork *)g_scd_vm_work)->em_load_state = 0;
        ((ScdVmWork *)g_scd_vm_work)->em_data_ptr = ((ScdEmSetGameState *)g_game_state)->rdt_hdr->em_data_ptr;
        if (obj->model_flags & 0x80) {
            obj->extra_anim_0 = prev->extra_anim_0;
            obj->extra_anim_1 = prev->extra_anim_1;
            obj->extra_anim_2 = prev->extra_anim_2;
            obj->extra_anim_3 = prev->extra_anim_3;
        }
    } else {
        obj->anim_chunk_ptr = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->anim_chunk_ptr;
        obj->anim_delta_ptr = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->anim_delta_ptr;
        obj->extra_anim_0 = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->extra_anim_0;
        obj->extra_anim_1 = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->extra_anim_1;
        obj->extra_anim_2 = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->extra_anim_2;
        obj->extra_anim_3 = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->extra_anim_3;
        obj->morph_data = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->morph_data;
        mem = mdlutil_clone_model_instance(((ScdVmWork *)g_scd_vm_work)->last_em_actor, obj, mem);
        obj->part_cnt = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->part_cnt;
        obj->tex_cnt = ((ScdVmWork *)g_scd_vm_work)->last_em_actor->tex_cnt;
    }

    mem = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, mem), obj->anim_chunk_ptr, 0);
    morph_anim_init_actor_data(obj, obj->morph_data);
    g->arena_cursor = mem;
    obj->anim_id = 0;
    obj->init_param_a = g_scd_em_set_cmd_ptr->init_param_a;
    obj->init_param_b = g_scd_em_set_cmd_ptr->init_param_b;
    if (obj->type_flags & 0x4000) {
        obj->ik_flg = 0x92;
    }
    }

    arg0->pc += 0x16;
    return 1;
}

s32 scd_op_sce_key_ck(ScdKeyCkCtx *arg0) {
    ScdKeyCkCmd *cmd = arg0->pc;
    s32 a2 = cmd->expect_val;
    s32 mask = cmd->key_mask;

    arg0->pc = cmd + 1;
    if (((ScdKeyCkGameState *)g_game_state)->key_held & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_trg_ck(ScdTrgCkCtx *arg0) {
    ScdTrgCkCmd *cmd = arg0->pc;
    u32 a2 = cmd->expect_val;
    u32 mask = cmd->key_mask;
    arg0->pc = cmd + 1;
    if (((ScdTrgCkGameState *)g_game_state)->key_trg & mask) {
        return a2;
    }
    return a2 ^ 1;
}

s32 scd_op_sce_bgm_control(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    sndmgr_exec_bgm_cmd(((*(u8 *)((s8 *)(temp_s0) + (1))) << 0x1C) | ((*(u8 *)((s8 *)(temp_s0) + (2))) << 0x18) | ((*(u8 *)((s8 *)(temp_s0) + (3))) << 0x10) | ((*(u8 *)((s8 *)(temp_s0) + (4))) << 8) | (*(u8 *)((s8 *)(temp_s0) + (5))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 6);
    return 1;
}

s32 scd_op_sce_bgmtbl_set(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    sndmgr_set_bank_param_be(((*(u16 *)((s8 *)(temp_v0) + (2))) << 0x10) | (*(u16 *)((s8 *)(temp_v0) + (4))) | (*(u16 *)((s8 *)(temp_v0) + (6))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8);
    return 1;
}

s32 scd_op_fade_set(ScdFadeSetCtx *arg0) {
    RECT rect;
    ScdFadeSetCmd *op = arg0->pc;
    s32 id = op->chan_id;
    s32 a0 = id | (op->mode << 8);
    s32 a2 = op->color_idx;
    u16 val = op->rate;
    s16 sval = val;
    FadeSlot *slot;

    rect.w = 0x140;
    rect.x = 0;
    rect.y = 0;
    rect.h = 0xF0;
    fade_start_channel(a0, sval, a2, 7);
    fade_set_channel_rect(id, 0, 0, &rect);
    slot = &g_fade_channels[id];
    if (sval != 0) {
        if (sval <= 0) {
            slot->cur_alpha = val + 0x8000;
        } else {
            slot->cur_alpha = 0;
        }
    }
    arg0->pc = (ScdFadeSetCmd *)((u8 *)op + 6);
    return 1;
}

s32 scd_op_fade_adjust(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    fade_set_channel_rect((*(u8 *)((s8 *)(temp_s0) + (1))), (*(s16 *)((s8 *)(temp_s0) + (2))), 0, 0);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 4);
    return 1;
}

s32 scd_op_xa_on(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((s8 *)(arg0) + (0x1C)));
    rom_voice_play((*(u8 *)((s8 *)(temp_v0) + (1))), (*(u16 *)((s8 *)(temp_v0) + (2))));
    ((ScdXaOnGameState *)g_game_state)->status_flg |= 0x20;
    (*(void **)((s8 *)(arg0) + (0x1C))) = (void *)((u8 *)(*(void **)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_xa_vol(void *arg0) {
    u32 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)));
    if (temp_v1 < 0x80U) {
        g_rom_voice_volume = temp_v1;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_se_vol(ScdSeVolCtx *arg0) {
    if (((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol == 0xFF) {
        ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol = g_snd_se_master_vol;
        g_snd_se_master_vol = (g_snd_se_master_vol * arg0->pc[1]) / 100;
    } else {
        g_snd_se_master_vol = ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol;
        ((ScdSeVolVmWork *)g_scd_vm_work)->saved_se_vol = 0xFF;
    }
    se_bank_apply_master_volume(0);
    arg0->pc += 2;
    return 1;
}

s32 scd_op_sce_shake_on(ScdShakeOnCtx *arg0) {
    ScdVideoModeEntry *base = g_gfx_video_mode_table;
    ScdVideoModeEntry *l = &base[g_main_active_video_mode];
    s8 *p = arg0->pc;
    s32 dx = p[1];
    s32 dy = p[2];

    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
    arg0->pc += 3;
    return 1;
}

s32 scd_op_sce_line_start_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_sce_line_main_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 6);
    return 1;
}

s32 scd_op_sce_line_end_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_mizu_div_set_noop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

u32 scd_op_keep_item_ck(void *arg0) {
    u8 *temp_v0;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    val = temp_v0[1];
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 2;
    return (u32) ~statcore_find_item_slot(val) >> 0x1F;
}

s32 scd_op_item_num_ck(ScdItemNumCkCtx *arg0) {
    u8 *p = arg0->pc;
    u32 val;
    u8 op;
    u32 imm;

    if (((ScdItemStatWork *)g_stat_work)->equip_slot & 0x80) {
        val = 0;
    } else {
        val = ((ScdItemNumGameState *)g_game_state)->inventory[((ScdItemStatWork *)g_stat_work)->equip_slot].quantity;
    }
    arg0->pc += 3;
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

s32 scd_op_sce_item_lost(void *arg0) {
    s32 temp_v0;

    temp_v0 = statcore_find_item_slot(*(u8 *)((s8 *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + (1)));
    if (temp_v0 >= 0) {
        ((ScdItemLostGameState *)g_game_state)->inventory[temp_v0].a = 0;
        ((ScdItemLostGameState *)g_game_state)->inventory[temp_v0].b = 0;
        ((ScdItemLostGameState *)g_game_state)->inventory[temp_v0].c = 0;
    }
    statcore_compact_inventory();
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *)((unsigned char *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_item_dec(ScdItemDecCtx *arg0) {
    u8 *p = arg0->pc;
    s32 idx;

    arg0->pc = p + 3;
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

s32 scd_op_weapon_chg(ScdWeaponChgCtx *arg0) {
    s32 val;
    ScdWeaponPlayer *p = (ScdWeaponPlayer *)g_player_actor;

    val = arg0->pc[1];
    p->wpn_id = (p->wpn_id & 0xF000) | val;
    if (val != 0) {
        ((ScdWeaponStatWork *)g_stat_work)->equip_slot = statcore_find_item_slot(val);
        ((ScdWeaponStatWork *)g_stat_work)->equip_wpn_id = val;
    } else {
        ((ScdWeaponStatWork *)g_stat_work)->equip_slot = 0x80;
        ((ScdWeaponStatWork *)g_stat_work)->equip_wpn_id = 0;
    }
    wpn_unload_parts(p);
    wpn_load_model_and_anim(p);
    main_request_bg_zbuf_clear();
    arg0->pc += 2;
    return 1;
}

s32 scd_op_sce_item_get(ScdItemGetCtx *arg0) {
    u32 a1 = (((ScdItemGetGameState *)g_game_state)->arena_cursor + 7) & ~7;
    u32 idx = arg0->pc[1];

    ((ScdItemGetGameState *)g_game_state)->arena_cursor = a1;
    rom_archive_load_entry(k_stat_item_icon_rom_ids[idx], a1, 0, &k_tag_scd_itp);
    statmenu_insert_item_and_icon(idx, arg0->pc[2], ((ScdItemGetGameState *)g_game_state)->arena_cursor);
    arg0->pc += 3;
    return 1;
}

s32 scd_op_kage_set(ScdKageSetCtx *arg0) {
    ScdShadowSlot *s0;
    u32 a1, a3, a2;

    switch (arg0->pc->actor_kind) {
    case SCD_OWNER_PLAYER:
        s0 = ((ScdKageGameState *)g_game_state)->actor_ptrs[0]->shadow_slot;
        break;
    case SCD_OWNER_PARTNER:
        s0 = ((ScdKageGameState *)g_game_state)->actor_ptrs[1]->shadow_slot;
        break;
    case SCD_OWNER_ENEMY:
        s0 = ((ScdKageGameState *)g_game_state)->actor_ptrs[arg0->pc->actor_idx + 2]->shadow_slot;
        break;
    }
    a3 = arg0->pc->col_g;
    a1 = arg0->pc->col_r;
    a2 = arg0->pc->col_b;
    if ((a1 | (a3 << 8) | (a2 << 16)) == 0xBFBF10) {
        shadow_set_slot_color(s0, ((ScdKageGameState *)g_game_state)->default_shadow_col);
    } else {
        shadow_set_slot_color(s0, (a1 << 24) | (a3 << 16) | (a2 << 8));
    }
    s0->radius_x = arg0->pc->radius_x;
    s0->radius_z = arg0->pc->radius_z;
    s0->ofs_x = arg0->pc->ofs_x;
    s0->ofs_z = arg0->pc->ofs_z;
    arg0->pc = (ScdKageSetCmd *)((u8 *)arg0->pc + 14);
    return 1;
}

s32 scd_op_light_pos_set(ScdLightPosCtx *arg0) {
    ScdLightPosCmd *cmd = (ScdLightPosCmd *)arg0->pc;
    ScdLightCutEntry *r = (ScdLightCutEntry *)((ScdLightPosGameState *)g_game_state)->rdt_hdr->light_cuts;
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
    arg0->pc = (u8 *)cmd + 6;
    return 1;
}

s32 scd_op_light_kido_set(ScdLightKidoCtx *arg0) {
    u8 *p = arg0->pc;
    ((ScdLightKidoGameState *)g_game_state)->rdt_hdr->light_cuts[((ScdLightKidoGameState *)g_game_state)->cur_cut_no].intensity[p[1]] = *(u16 *)(p + 2);
    arg0->pc = p + 4;
    return 1;
}

s32 scd_op_light_color_set(ScdLightColCtx *arg0) {
    u8 *p = arg0->pc;
    u8 *dst = ((ScdLightColGameState *)g_game_state)->rdt_hdr->light_cuts + ((ScdLightColGameState *)g_game_state)->cur_cut_no * 0x28 + (p[1] * 3 + 4);

    dst[0] = p[2];
    dst[1] = p[3];
    dst[2] = p[4];
    arg0->pc = p + 6;
    return 1;
}

s32 scd_op_light_pos_set2(ScdLightPos2Ctx *arg0) {
    ScdLightPos2Cmd *cmd = arg0->pc;
    ScdLightPos2Vec *tri = &((ScdLightPos2GameState *)g_game_state)->rdt_hdr->light_cuts[cmd->cut_idx].tris[cmd->light_idx];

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
    arg0->pc = cmd + 1;
    return 1;
}

s32 scd_op_light_kido_set2(ScdLightKido2Ctx *arg0) {
    u8 *p = arg0->pc;
    ((ScdLightKido2GameState *)g_game_state)->rdt_hdr->light_cuts[p[2]].intensity[p[3]] = *(u16 *)(p + 4);
    arg0->pc = p + 6;
    return 1;
}

s32 scd_op_light_color_set2(ScdLightCol2Ctx *arg0) {
    u8 *cmd = arg0->pc;
    u8 *dst = ((ScdLightCol2GameState *)g_game_state)->rdt_hdr->light_cuts + cmd[1] * 0x28 + (cmd[2] * 3 + 4);

    dst[0] = cmd[3];
    dst[1] = cmd[4];
    dst[2] = cmd[5];
    arg0->pc = cmd + 6;
    return 1;
}

s32 scd_op_sce_scr_move(void *arg0) {
    ((ScdScrMoveGameState *)g_game_state)->bg_scroll_ofs = *(u16 *)((s8 *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + (2));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *)((unsigned char *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

s32 scd_op_flr_set(ScdFloorSetCtx *arg0) {
    u8 *p = arg0->pc;
    ScdFloorEntry *arr = ((ScdFloorGameState *)g_game_state)->rdt_hdr->floor_table;
    u32 idx = p[1];

    if (idx < arr[0].floor_flags) {
        ScdFloorEntry *e = (ScdFloorEntry *)((u8 *)&arr[idx] + (12 | (((u32)idx << 1) & 1U)));
        if (p[2] == 1) {
            e->floor_flags &= ~0x80;
        } else {
            e->floor_flags |= 0x80;
        }
    }
    arg0->pc += 3;
    return 1;
}

s32 scd_op_movie_on(void *arg0) {
    fmvplay_start_movie((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_splc_ret(ScdSplcRetCtx *arg0) {
    ScdSplcRetActor *p = arg0->target;
    p->routine_word = 0x01000000;
    p->look_target = (s32 *)g_player_actor;
    p->ik_flg = 0;
    p->type_flags = (p->type_flags & 0xAFFF) | 0x400;
    ((ScdSplcRetGameState *)g_game_state)->status_flg |= 0x10000000;
    p->hp = ((ScdSplcRetGameState *)g_game_state)->partner_hp;
    p->max_hp = 0xC8;
    if (p->actor_id == 0x45 || p->actor_id == 0x4F) {
        p->partner_flg &= 0xDFFF;
    }
    arg0->pc++;
    return 1;
}

s32 scd_op_splc_sce(ScdSplcSceCtx *arg0) {
    ScdSplcSceActor *sub = arg0->target;

    sub->routine_word = 0x04060000;
    sub->ik_flg = 0x92;
    sub->look_target = sub;
    sub->type_flags = (sub->type_flags | 0x5000) & 0xFBFF;
    ((ScdSplcSceGameState *)g_game_state)->status_flg &= 0xEFFFFFFF;
    sub->hp = -1;
    sub->max_hp = -1;
    arg0->pc++;
    return 1;
}

s32 scd_op_splc_hp_reset(void *arg0) {
    ((ScdSplcHpGameState *)g_game_state)->partner_state = 0;
    ((ScdSplcHpGameState *)g_game_state)->partner_hp = 0xC8;
    ((ScdSplcHpGameState *)g_game_state)->partner_ptr->hp = 0xC8;
    ((ScdSplcHpGameState *)g_game_state)->partner_ptr->max_hp = 0xC8;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (*(s32 *)((s8 *)(arg0) + (0x1C))) + 1;
    return 1;
}

s32 scd_op_mirror_set(ScdSimpleCtx *arg0) {
    ((ScdMirrorGameState *)g_game_state)->status_flg |= 0x10000;
    ((ScdMirrorGameState *)g_game_state)->mirror_axis = arg0->pc[1];
    ((ScdMirrorGameState *)g_game_state)->mirror_pos = *(u16 *)(arg0->pc + 2);
    ((ScdMirrorGameState *)g_game_state)->mirror_min = *(u16 *)(arg0->pc + 4);
    ((ScdMirrorGameState *)g_game_state)->mirror_max = *(u16 *)(arg0->pc + 6);
    arg0->pc += 8;
    return 1;
}

s32 scd_op_sce_parts_bomb(ScdPartsBombCtx *arg0) {
    ScdPartsBombCmd *p = arg0->pc;
    ScdBombPart *e = &arg0->target->parts[p->part_idx];
    u32 flags = e->be_flg;
    u32 col;

    if (((ScdPartsBombGameState *)g_game_state)->gore_flags & 8) {
        flags |= 0x4A;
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
    arg0->pc++;
    return 1;
}

s32 scd_op_sce_parts_down(void *arg0) {
    s32 var_v1;
    void *temp_a0;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (u8 *)(*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(u8 *)((s8 *)(temp_a1) + (1))) * 0x178);
    var_v1 = (*(s32 *)(temp_a0));
    if (((ScdPartsDownGameState *)g_game_state)->gore_flags & 8) {
        var_v1 |= 0x1062;
    }
    (*(s32 *)(temp_a0)) = var_v1;
    (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0;
    (*(u16 *)((s8 *)(temp_a0) + (0x28))) = (*(u16 *)((s8 *)(temp_a1) + (2)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2C))) = (*(u16 *)((s8 *)(temp_a1) + (4)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2A))) = (*(u16 *)((s8 *)(temp_a1) + (6)));
    (*(u8 *)((s8 *)(temp_a0) + (0x111))) = (*(u8 *)((s8 *)(temp_a1) + (9)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2E))) = (*(u16 *)((s8 *)(temp_a1) + (0xA)));
    (*(u16 *)((s8 *)(temp_a0) + (0x30))) = (*(u16 *)((s8 *)(temp_a1) + (0xC)));
    (*(u16 *)((s8 *)(temp_a0) + (0x32))) = (*(u16 *)((s8 *)(temp_a1) + (0xE)));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 0x10);
    return 1;
}

s32 scd_op_col_chg_set(ScdColChgCtx *arg0) {
    u32 i;
    u32 cnt = g_omodel_tex_anim_table.count;
    ScdTexAnimEntry *p;
    for (i = 0; i < cnt; i++) {
        p = &g_omodel_tex_anim_table.entries[i];
        if (p->owner_actor == arg0->target) {
            goto found;
        }
    }
    goto done;
found:
    {
        u8 *src = arg0->pc;
        p->ctrl_mode = (p->ctrl_mode & 0xC0) | src[1];
        p->param_a = src[2];
        p->param_b = src[3];
        p->param_c = src[4];
    }
done:
    g_scd_col_chg_anim_timer = 1;
    arg0->pc += 5;
    return 1;
}

s32 scd_op_poison_clr(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) += 1;
    ((ScdPoisonClrGameState *)g_game_state)->poison_flg = 0;
    ((ScdPoisonClrGameState *)g_game_state)->poison_timer = 0;
    ((ScdPoisonClrGameState *)g_game_state)->pl_hp_cur = ((ScdPoisonClrGameState *)g_game_state)->pl_hp_max;
    return 1;
}

s32 scd_op_file_open(ScdFileOpenCtx *arg0) {
    ((ScdFileStatWork *)g_stat_work)->menu_mode = 4;
    g_gameloop_ctrl.sub_mode = 1;
    g_gameloop_ctrl.saved_event_flg = ((ScdFileOpenGameState *)g_game_state)->event_flg;
    ((ScdFileOpenGameState *)g_game_state)->status_flg |= 0x8000;
    ((ScdFileStatWork *)g_stat_work)->file_id = arg0->pc[1];
    arg0->pc += 2;
    return 1;
}

s32 scd_op_los_ck(ScdLosCkCtx *arg0) {
    s32 sp10[3];
    s32 sp20[3];
    ScdLosCkCmd *cmd = arg0->pc;
    s32 i1 = cmd->actor_a;
    s32 i2 = cmd->actor_b;

    sp10[0] = ((ScdLosGameState *)g_game_state)->ents[i1]->x;
    sp10[1] = ((ScdLosGameState *)g_game_state)->ents[i1]->y;
    sp10[2] = ((ScdLosGameState *)g_game_state)->ents[i1]->z;
    sp20[0] = ((ScdLosGameState *)g_game_state)->ents[i2]->x;
    sp20[1] = ((ScdLosGameState *)g_game_state)->ents[i2]->y;
    sp20[2] = ((ScdLosGameState *)g_game_state)->ents[i2]->z;
    arg0->pc = (ScdLosCkCmd *)((u8 *)arg0->pc + 6);
    return sca_raycast_los(sp10, sp20, cmd->ray_flags, cmd->ray_mode) == 0;
}

s32 scd_op_poison_ck(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) += 1;
    return ((ScdPoisonCkGameState *)g_game_state)->poison_flg != 0;
}

s32 scd_op_pl_reset_poison(ScdSimpleCtx *arg0) {
    g_player_state_word = 0x01000000;
    arg0->pc += 1;
    ((ScdResetPoisonGameState *)g_game_state)->poison_flg = 0;
    ((ScdResetPoisonGameState *)g_game_state)->poison_timer = 0;
    return 1;
}

s32 scd_op_rumble_small(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_small((*(u16 *)((s8 *)(temp_v0) + (2))), (*(u16 *)((s8 *)(temp_v0) + (4))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 scd_op_rumble_large(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_large((*(u16 *)((s8 *)(temp_v0) + (2))), (*(u8 *)((s8 *)(temp_v0) + (1))), (*(u16 *)((s8 *)(temp_v0) + (4))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 scd_op_rumble_ramp(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    pad_rumble_add_ramp((*(u16 *)((s8 *)(temp_v0) + (4))), (*(u8 *)((s8 *)(temp_v0) + (2))), (*(u8 *)((s8 *)(temp_v0) + (3))), (*(u16 *)((s8 *)(temp_v0) + (6))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8);
    return 1;
}
