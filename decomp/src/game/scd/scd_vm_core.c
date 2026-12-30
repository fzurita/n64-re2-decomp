/* game/scd/scd_vm_core.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define SCD_PRNG_INIT_SEED          0x138201C3
#define SCD_MOTION_GROUP_ZOMBIE     0x10
#define SCD_MOTION_GROUP_OTHER      0x80
#define SCD_HI_HALFWORD_MASK_U      0xFFFF0000U
#define SCD_HI_HALFWORD_MASK        0xFFFF0000
#define SCD_EM_SE_BANK_B_FLAG       0x2000
#define SCD_DEFAULT_VOICE_VOL       0x78
#define SCD_EVT_FLAG_WAIT_LOCK      0x00000020
#define SCD_EVT_FLAG_CUT_LOCK       0x00000100
#define SCD_EVT_FLAG_RESET_A        0x00000400
#define SCD_EVT_FLAG_RESET_B        0x00000800
#define SCD_EVT_FLAG_ROOM_FADE      0x00080000
#define SCD_EVT_FLAG_CUT_CHANGED    0x00100000
#define SCD_SCEN_FLAG_PAUSE_MAIN    0x02000000
#define SCD_PL_BE_FLAG_CLEAR_BIT    0x0400
#define SCD_WPN_ID_MASK             0x0FFF
#define SCD_BG_MASK_CAM_COUNT       0x40
#define SCD_AOT_TABLE_SLOTS         0x20
#define SCD_GS_AOT_COUNT_OFFS       0x20F54
#define SCD_OM_ANIM_PRE_FLAG        0x80
#define SCD_OM_ANIM_POST_FLAG       0x40
#define SCD_GLINT_ENABLE_FLAG       0x80
#define SCD_GLINT_TYPE_MASK         0x60
#define SCD_GLINT_Y_OFS             (-90)
#define SCD_GLINT_ESP_BASE          0x05002800
#define SCD_FADE_CHAN_SPEC          0x0102
#define SCD_FADE_STEP_IN            (-0x8000)
#define SCD_FADE_RECT_W             0x1800
#define SCD_IF_STACK_FRAME_SIZE     0x20
#define SCD_MSG_FLAG_ACTIVE         0x80
#define SCD_MSG_ID_BASE_FLAG        0x0300
#define SCD_AOT_CMD_SIZE            0x14
#define SCD_AOT_4P_CMD_SIZE         0x1C
#define SCD_DOOR_AOT_CMD_SIZE       0x20
#define SCD_DOOR_AOT_4P_CMD_SIZE    0x28
#define SCD_AOT_SAT_4P_FLAG         0x80
#define SCD_AOT_RECT_DATA_OFFS      0x0C
#define SCD_AOT_4P_DATA_OFFS        0x14
#define SCD_MAX_OMODELS             32
#define SCD_MAX_OMODELS_U           32U
#define SCD_OM_STATUS_HIDDEN_FLAG   0x20
#define SCD_PARENT_KIND_MASK        0xC0
#define SCD_ROOM_OMODEL_ENTRY_SIZE  0xB0
#define SCD_OM_TEX_ANIM_MASK        0xC0
#define SCD_SUPER_PART_FLAG         0x80
#define SCD_SUPER_UNIT_VEC_X        1000
#define SCD_STAGE_ROOM_INTRO_SKIP   0x00010000
#define SCD_LCG_MULT                0x41C64E6D
#define SCD_LCG_INC                 0x3039
#define SCD_OP_DEFAULT_TAG          21
#define SCD_OP_ESWITCH_TAG          22
#define SCD_TOTAL_THREAD_SLOTS      14
#define SCD_MAIN_THREAD_SLOTS       10
#define SCD_MAIN_THREAD_SLOTS_U     10U
#define SCD_SUB_THREAD_SLOT_LAST    13
#define SCD_RAND_SKIP_CHAR_HUNK     14
#define SCD_RAND_SKIP_CHAR_TOFU     15

enum ScdExecResult {
    SCD_EXEC_CONTINUE = 1,
    SCD_EXEC_YIELD    = 2
};

enum ScdFlagOp {
    SCD_FLAG_CLEAR  = 0,
    SCD_FLAG_SET    = 1,
    SCD_FLAG_TOGGLE = 7
};

enum ScdParentKind {
    SCD_PARENT_WORLD  = 0x00,
    SCD_PARENT_PLAYER = 0x40,
    SCD_PARENT_ENEMY  = 0x80,
    SCD_PARENT_OMODEL = 0xC0
};

enum ScdWorkTargetKind {
    SCD_WORK_PLAYER    = 1,
    SCD_WORK_PARTNER   = 2,
    SCD_WORK_ENEMY     = 3,
    SCD_WORK_OMODEL    = 4,
    SCD_WORK_DOORTRANS = 5
};

enum ScdPartFieldKind {
    SCD_PART_FIELD_COLOR_RG   = 0,
    SCD_PART_FIELD_COLOR_B    = 1,
    SCD_PART_FIELD_BE_FLAG_LO = 2,
    SCD_PART_FIELD_BE_FLAG_HI = 3,
    SCD_PART_FIELD_ROT_X      = 4,
    SCD_PART_FIELD_ROT_Y      = 5,
    SCD_PART_FIELD_ROT_Z      = 6
};

enum ScdActorMember {
    SCD_MEM_BE_FLAG_LO = 0,
    SCD_MEM_BE_FLAG_HI = 1,
    SCD_MEM_ROUTINE_0  = 2,
    SCD_MEM_ROUTINE_1  = 3,
    SCD_MEM_ROUTINE_2  = 4,
    SCD_MEM_ROUTINE_3  = 5,
    SCD_MEM_ID         = 6,
    SCD_MEM_MODEL_TYPE = 7,
    SCD_MEM_TYPE       = 8,
    SCD_MEM_OBJ_NO     = 9,
    SCD_MEM_STATUS_FLG = 10,
    SCD_MEM_POS_X      = 11,
    SCD_MEM_POS_Y      = 12,
    SCD_MEM_POS_Z      = 13,
    SCD_MEM_CDIR_X     = 14,
    SCD_MEM_CDIR_Y     = 15,
    SCD_MEM_CDIR_Z     = 16,
    SCD_MEM_FLOOR_NO   = 17,
    SCD_MEM_LIFE       = 18,
    SCD_MEM_NECK_POS_Y = 19,
    SCD_MEM_TARGET_X   = 20,
    SCD_MEM_TARGET_Z   = 21,
    SCD_MEM_NECK_ANGLE = 22,
    SCD_MEM_FREE_0     = 23,
    SCD_MEM_FREE_1     = 24,
    SCD_MEM_FREE_2     = 25,
    SCD_MEM_FREE_3     = 26,
    SCD_MEM_SPEED_X_B  = 27,
    SCD_MEM_SPEED_X_H  = 28,
    SCD_MEM_SPEED_Y    = 29,
    SCD_MEM_SPEED_Z    = 30,
    SCD_MEM_MOVE_NO    = 31,
    SCD_MEM_COL_OFS_X  = 32,
    SCD_MEM_COL_OFS_Y  = 33,
    SCD_MEM_COL_OFS_Z  = 34,
    SCD_MEM_COL_SIZE_X = 35,
    SCD_MEM_COL_SIZE_Y = 36,
    SCD_MEM_COL_SIZE_Z = 37,
    SCD_MEM_WATER_LVL  = 38,
    SCD_MEM_DEST_X     = 39,
    SCD_MEM_DEST_Z     = 40,
    SCD_MEM_EXTRA_0    = 41,
    SCD_MEM_EXTRA_1    = 42,
    SCD_MEM_DAMAGE_CNT = 43
};

enum ScdRandItemId {
    SCD_ITEM_HANDGUN_AMMO    = 20,
    SCD_ITEM_SHOTGUN_SHELLS  = 21,
    SCD_ITEM_MAGNUM_AMMO     = 22,
    SCD_ITEM_GRENADE_ROUNDS  = 24,
    SCD_ITEM_FLAME_ROUNDS    = 25,
    SCD_ITEM_BOWGUN_BOLTS    = 29,
    SCD_ITEM_FIRST_AID_SPRAY = 35,
    SCD_ITEM_GREEN_HERB      = 38,
    SCD_ITEM_RED_HERB        = 39,
    SCD_ITEM_BLUE_HERB       = 40
};

typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 be_flg;
    u8 pad04[0x292];
    s8 se_group_id;
} ScdEnemySeActor;
typedef struct {
    u16 player_event_id;
    u8 pad02[0x2B4];
    u16 npc_enemy_ptrs_base;
} ScdPlayerEventBlock;
typedef struct {
    u8 op;
    u16 rel_ofs;
} ScdIfCmd;
typedef struct {
    u8 op;
    u16 frames;
} ScdSleepCmd;
typedef struct {
    u8 op;
    s16 end_ofs;
} ScdDoCmd;
typedef struct {
    u8 op;
    u8 work_var_idx;
    u16 end_ofs;
} ScdSwitchCmd;
typedef struct {
    u8 op;
    u16 next_ofs;
    s16 value;
} ScdCaseCmd;
typedef struct {
    u8 op;
    u8 work_var_idx;
    s16 imm;
} ScdSaveCmd;
typedef struct {
    u8 op;
    u8 unused;
    u8 param_a;
    u8 msg_id;
    u16 flag_hi;
} ScdMessageCmd;
typedef struct {
    u8 op;
    u8 unused;
    s8 part_idx;
    s8 field_kind;
    u16 value;
} ScdPartsSetCmd;
typedef struct {
    RE2_BE_PAIR(u16 be_flag_hi, u16 be_flag_lo);
    u8 pad04[0x54];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad5E[2];
    u16 color_rg;
    s8 color_b;
    u8 pad63[0x69];
    s16 color_rg_swapped;
    s8 color_b_copy;
    u8 padCF[0xA9];
} ScdPartSlot;
typedef struct {
    u8 op;
    u8 member_id;
    s16 value;
} ScdMemberSetCmd;
typedef struct {
    u8 op;
    u16 op_and_member;
    s16 imm;
} ScdMemberCalcCmd;
typedef struct {
    u8 op;
    s16 target_x;
    s16 target_z;
    s16 cone_half;
} ScdDirCkCmd;
typedef struct {
    u8 raw[0x20];
} ScdIfStackFrame;
typedef struct {
    Re2I8 flags;
    Re2I8 active;
    Re2I8 gosub_depth;
    Re2I8 thread_id;
    Re2I8 if_sp[4];
    Re2I8 loop_sp[4];
    u8 saved_if_sp[4][4];
    union {
        RE2_PTR_CELL(u8) ptr;
        s32 raw;
    } pc;
    union {
        RE2_PTR_CELL(u8) ptr;
        s32 raw;
    } loop_start[4][4];
    union {
        RE2_PTR_CELL(u8) ptr;
        s32 raw;
    } loop_end[4][4];
    u16 loop_cnt[4][4];
    union {
        u8 bytes[4][32];
        s32 words[4][8];
        ScdIfStackFrame frames[4];
    } if_stack;
    union {
        RE2_PTR_CELL(RE2_PTR_CELL(u8)) cell_ptr;
        RE2_PTR_CELL(void) ptr;
    } if_sp_ptr;
    union {
        RE2_PTR_CELL(u8) ptr;
        s32 raw;
    } ret_pc[4];
    Re2Word32 target_actor;
    union {
        s32 regs[6];
        u16 words[12];
        struct {
            s16 spd_x;
            s16 spd_y;
            s16 spd_z;
            s16 rot_spd_x;
            s16 rot_spd_y;
            s16 rot_spd_z;
            s16 acc_x;
            s16 acc_y;
            s16 acc_z;
            s16 rot_acc_x;
            s16 rot_acc_y;
            s16 rot_acc_z;
        } s;
    } speed;
    s32 user_data;
} ScdThreadWork;
typedef struct {
    ScdThreadWork threads[14];
    u32 prng_state;
    s32 script_base_ptr;
    Re2Word32 last_em_actor;
    Re2I8 sub_mode;
    u8 sub_flags;
    u8 bgm_slot_0;
    u8 bgm_slot_1;
    u8 bgm_slot_2;
    s8 se_slot_0;
    s8 se_slot_1;
    s8 se_slot_2;
    union {
        u32 w;
        struct {
            Re2I8 se_id_a;
            Re2I8 se_id_b;
            u8 se_bank;
            u8 se_unused;
        } b;
    } se_pair;
} ScdVmWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 op;
    u8 unused;
    s16 end_ofs;
    s16 count;
} ScdForCmd;
typedef struct {
    u8 op;
    u8 unused0;
    s16 end_ofs;
    u8 unused1;
    u8 work_var_idx;
} ScriptOp;
typedef struct {
    u8 op;
    u8 cond_len;
    s16 end_ofs;
} ScdWhileCmd;
typedef struct {
    u8 op;
    u8 target_if_sp;
    u8 target_loop_sp;
    s16 rel_ofs;
} ScdGotoCmd;
typedef union {
    u16 h;
    u8 b[2];
} ScdWorkVarWord;
typedef struct {
    u8 op;
    u8 unused;
    u16 work_var_and_op;
    s16 imm;
} ScdOp;
typedef struct {
    u8 op;
    u8 unused;
    u8 alu_op;
    u8 dst_var;
    s16 imm;
} ScdCalcCmd;
typedef struct {
    u8 op;
    u8 alu_op;
    u8 dst_var;
    u8 src_var;
} ScdCalc2Cmd;
typedef struct {
    u8 enable_flag;
    u8 floor_no;
    u8 fcut;
    u8 tcut;
    s16 quad_xz[8];
} ScdCamSwitchEntry;
typedef struct {
    u8 op;
    u8 aot_idx;
    u8 aot_body[0x10];
    u16 item_flag_bit;
    u8 omodel_id;
    u8 glint_flags;
} ScdItemAotCmd;
typedef struct {
    u8 op;
    u8 aot_idx;
    u8 aot_sce;
    u8 aot_sat;
    u8 floor_no;
    u8 super_id;
    s16 quad_xz[8];
    u16 item_id;
    u16 item_qty;
    u16 item_flag_bit;
    u8 omodel_id;
    u8 glint_flags;
} ScdItemAot4pCmd;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 sce;
    u8 sat;
    u8 floor_no;
    u8 super_id;
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
    Vec3s data_rect;
    s16 extra_z3;
    Vec3s data_4p;
} ScdAotResetEntry;
typedef struct {
    u8 op;
    s8 aot_idx;
    u8 new_sce;
    u8 new_sat;
    s16 x;
    s16 y;
    s16 z;
} ScdAotResetCmd;
typedef struct {
    u8 op;
    u8 omodel_id;
    u8 model_id;
    u8 anim_flags;
    u8 anim_param_a;
    u8 anim_param_b;
    u8 floor_no;
    u8 parent_flag;
    u16 model_type;
    u16 be_flag_bits;
    s16 status_flag;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_size_x;
    s16 col_size_y;
    s16 col_size_z;
} ScriptCmd26;
typedef struct {
    s32 be_flg;
    u8 pad04[4];
    u8 model_id;
    u8 pad09;
    u16 event_id;
    u8 pad0C[4];
    s32 status_flag;
    u8 local_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x10];
    u8 world_mtx[0x20];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[6];
    RE2_PTR_CELL(void) parent_mtx;
    u8 pad74[0xBC];
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_size_x;
    s16 col_size_z;
    s16 col_size_y;
    u8 pad13C[0x66];
    u8 floor_no;
    u8 pad1A3[7];
    u16 model_type;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[0x174];
    RE2_PTR_CELL(void) tex_anim_entry;
    u8 pad364[4];
} Omodel368;
typedef struct {
    u8 pad0[8];
    u8 md1_header[0x4C];
    s32 md1_valid;
    u8 pad58[0x58];
} RoomEntryB0;
typedef struct {
    u8 pad0[0x1827C];
    RE2_PTR_CELL(Re2RdtHeader) room_hdr;
    u8 pad18280[0x220];
    s32 aot_work_a;
    s32 aot_work_b;
    u8 pad184A8[0x8];
    RE2_PTR_CELL(void) aot_ptrs[64];
    u8 pad185B0[0x148C];
    s32 game_flags;
    u8 pad19A40[0x1C];
    u32 event_flags;
    u8 pad19A60[0x20];
    u8 player_actor_raw[0x2B8];
    RE2_PTR_CELL(Re2Actor) enemy_ptrs[0x144];
    Re2OmodelWork omodels[32];
    RE2_PTR_CELL(Omodel368) omodel_end;
    u8 pad20F4C[0x8];
    u8 aot_count;
    u8 pad20F55[0x6A3];
    union {
        s16 s;
        s32 w;
    } stage_room;
    union {
        s16 s;
        u8 b[2];
    } cur_cut;
    u8 pad215FE[0x364];
    u8 rand_seed_flags;
} ScdGameState;
typedef struct {
    u8 anim_flags;
    u8 anim_step;
    u8 anim_param_a;
    u8 anim_param_b;
    u32 timer_work;
    u8 anim_slots[2][8];
    RE2_PTR_CELL(Omodel368) omodel;
} ScdOmodelTexAnimEntry;
typedef struct {
    ScdOmodelTexAnimEntry entries[30];
    u16 table_flags;
    u8 count;
} ScdOmodelTexAnimTable;
typedef struct {
    u8 op;
    u8 unused;
    u8 parent_spec;
    u8 part_spec;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdSuperSetCmd;
typedef struct {
    u8 op;
    u8 reg_idx;
    u16 value;
} ScdSpeedSetCmd;
typedef struct {
    s16 op_pad;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} ScdPosSetCmd;
typedef struct {
    u16 op_pad;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdDirSetCmd;
typedef struct {
    u16 op_pad;
    u16 member_and_op;
    s16 imm;
} ScdMemberCmpCmd;
typedef struct {
    RE2_PTR_CELL(u8) ammo_tbl;
    RE2_PTR_CELL(u8) herb_tbl;
} RandTable;

extern s32 g_scd_vm_prng_seed;
extern RE2_PTR_CELL(ScdEnemySeActor) g_npc_enemy_ptr_list[];
extern Pair2 k_scd_enemy_se_pair_table[];
extern u8 g_scd_frame_trigger_latch;
extern ScdPlayerEventBlock g_player_event_id;
extern u8 g_rom_voice_volume;
extern s32 g_bg_mask_cam_flags[64];
extern s32 g_aot_trigger_table[];
extern Re2MsgWork g_msg_work;
typedef struct {
    u8 val;
} ScdRbjResetFlag;
extern ScdRbjResetFlag g_scd_rbj_reset_flag;
extern RE2_PTR_CELL(u32) k_scd_flag_bank_ptrs[];
extern u16 g_scd_member_is_u8_flag;
extern u8 g_scd_prev_camera_cut;
extern u8 g_cam_cut_pending_flag;
extern s32 k_scd_item_flag_bank_lo;
extern s32 k_scd_item_flag_bank_hi;
typedef s32 (*k_aot_handler_table_PcFn)(u8 *, u8 *);
extern RE2_FPTR_CELL(k_aot_handler_table_PcFn) k_aot_handler_table[];
extern RE2_PTR_CELL(u8) g_aot_cur_entry_ptr;
extern Re2Actor g_player_actor;
extern RE2_PTR_CELL(void) g_doortrans_obj_ptrs[];
extern s32 g_lcg_rng_seed;
extern RE2_PTR_CELL(u8) g_rdt_rand_item_omd_buf;
extern s32 g_scd_rand_last_char_id;
extern RE2_PTR_CELL(RandTable) k_scd_rand_item_table_ptrs[2];
extern s32 k_scd_rand_seed_table[];

extern void omodel_pre_anim_noop(s32, ScdOmodelTexAnimEntry *);
extern void omodel_post_anim_noop(s32, ScdOmodelTexAnimEntry *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern void rdt_room_compact_models(void);
extern void camutil_switch_camera_cut(s32);
extern s32 msg_open_dialogue(s32, s32, s32, u32);
extern s32 bitflag_test(void *, u32);
extern void omodel_update_bounds(Omodel368 *);
extern void gte_apply_matrix_sv_asm(Re2Matrix *, Re2SVec *, Re2SVec *);
extern void wpn_vec_to_yaw_pitch(Re2SVec *, Re2SVec *);
extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
typedef s32 (*ScdOpcodeHandlerFn)(void *);
extern u16 camutil_bswap16(s16);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void omodel_init_slot(s32, void *);
extern u8 g_game_state[];
extern u8 g_omodel_array[];
extern u8 g_omodel_tex_anim_table[];
extern RE2_PTR_CELL(u8) g_scd_event_script_base_ptr[1];
extern u8 g_scd_vm_work[];
extern s16 g_scd_work_vars[];
extern Re2Matrix k_gte_identity_mtx;
extern RE2_FPTR_CELL(ScdOpcodeHandlerFn) k_scd_opcode_handler_table[];
void scd_clear_aot_table(void);
void scd_execute_all_threads(void);
s32 scd_eval_cond_expr(Re2ScdThread *thread, u8 *cond_pc, u8 cond_len);
void scd_apply_alu_op(u32 alu_op, u16 *dst_ptr, s32 rhs_val);
void scd_set_active_cut(s32 cut_id);
typedef struct {
    RE2_BE_PAIR(u16 be_flag_hi, u16 be_flag_lo);
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 id;
    u8 reserved_a;
    u8 type;
    u8 obj_no;
    u8 reserved_b[4];
    s32 status_flag;
    u8 reserved_c[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 reserved_d[0x24];
    s32 old_pos_x;
    s32 old_pos_y;
    s32 old_pos_z;
    s16 cdir_x;
    s16 cdir_y;
    s16 cdir_z;
    u8 reserved_e[6];
    RE2_PTR_CELL(s32) super_mtx;
    u8 reserved_f[0xBC];
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    u16 col_size_x;
    u16 col_size_z;
    u16 col_size_y;
    u8 reserved_g[0x66];
    u8 floor_no;
    u8 reserved_h[7];
    u16 model_type;
    u8 reserved_i[8];
    s16 dest_x;
    s16 dest_z;
    u8 reserved_j[0x28];
    union {
        u8 byte_val;
        s16 half_val;
    } speed_x;
    s16 speed_y;
    s16 speed_z;
    u8 reserved_k[4];
    u8 move_no;
    u8 reserved_l[5];
    u16 life;
    u8 reserved_m[0x6C];
    s16 neck_pos_y;
    s16 target_x;
    s16 target_z;
    u8 reserved_n[4];
    u16 neck_angle;
    u8 reserved_o[5];
    u8 damage_cnt;
    s16 free_0;
    s16 free_1;
    s16 free_2;
    s16 free_3;
    u8 reserved_p[2];
    s16 water_level;
    u8 reserved_q[0x38];
    u16 extra_0;
    u16 extra_1;
} ScdActorWork;

typedef struct {
    u8 op;
    u8 reserved_a;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdSuperResetCmd;


void scd_write_actor_member(u8 *actor_raw, s32 member_id, s32 value);
s32 scd_read_actor_member(u8 *actor_raw, s32 member_id);
void *scd_get_actor_member_ptr(u8 *actor_raw, s32 member_id);

void scd_init_all_threads(void) {

    s32 i;
    ScdThreadWork *p = ((ScdVmWork *)g_scd_vm_work)->threads;

    i = SCD_TOTAL_THREAD_SLOTS;
    do {
        i--;
        p->thread_id.s = i;
        p->active.s = 0;
        p->gosub_depth.s = 0;
        p->if_sp[0].s = -1;
        p->loop_sp[0].s = -1;
        p++;
    } while (i != 0);
    g_scd_vm_prng_seed = SCD_PRNG_INIT_SEED;
}

void scd_debug_init_noop(void) {

}

void scd_debug_trace_op_noop(u8 opcode) {

}

s32 scd_get_enemy_motion_group(s32 enemy_id) {
    if (enemy_id == EM_ID_ZOMBIE_COP) {
        return SCD_MOTION_GROUP_ZOMBIE;
    }
    return SCD_MOTION_GROUP_OTHER;
}

void scd_resolve_enemy_se_pair(void) {

    s32 swap;
    Pair2 *p;
    s32 idx;
    u32 target;
    RE2_PTR_CELL(ScdEnemySeActor) *ep;

    if ((((ScdVmWork *)g_scd_vm_work)->se_pair.w & SCD_HI_HALFWORD_MASK_U) == 0) {
        ((Re2GameState *)g_game_state)->enemy_se_idx = INVALID_IDX_U8;
        return;
    }
    swap = 0;
    p = k_scd_enemy_se_pair_table;
    target = ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_a.u;
    for (idx = 0; p->a != INVALID_IDX_U8; p++, idx++) {
        if (p->a == target && (((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.u == 0 || ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.u == p->b)) {
            goto found;
        }
        if (p->b == target && (((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.u == 0 || ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.u == p->a)) {
            goto found_swap;
        }
    }
    ((Re2GameState *)g_game_state)->enemy_se_idx = INVALID_IDX_U8;
    return;
found_swap:
    swap = 1;
found:
    ((Re2GameState *)g_game_state)->enemy_se_idx = idx;
    for (ep = g_npc_enemy_ptr_list; ep != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(ScdEnemySeActor)); ep++) {
        ScdEnemySeActor *e = RE2_PTR_GET(*ep, ScdEnemySeActor);
        if (e->be_flg & 1) {
            if (e->se_group_id == ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_a.u) {
                if (swap == 1) {
                    e->be_flg |= SCD_EM_SE_BANK_B_FLAG;
                }
            } else if (e->se_group_id == ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.u && swap == 0) {
                e->be_flg |= SCD_EM_SE_BANK_B_FLAG;
            }
        }
    }
}

void scd_advance_prng(void) {

    u32 next_state;
    u32 shifted_state;

    shifted_state = ((Re2ScdVmWork *)g_scd_vm_work)->prng_state * 2;
    next_state = ((((Re2ScdVmWork *)g_scd_vm_work)->prng_state + (shifted_state >> 16)) & HALFWORD_MASK) + (shifted_state & SCD_HI_HALFWORD_MASK);
    ((Re2ScdVmWork *)g_scd_vm_work)->prng_state = next_state;
    ((Re2GameState *)g_game_state)->scd_prng_val = (s16)next_state;
}

void scd_reset_room_objects(void) {

    ScdGameState *g = ((ScdGameState *)g_game_state);
    Re2OmodelWork *p;
    s32 i;
    g->aot_work_a = 0;
    g->aot_work_b = 0;
    p = g->omodels;
    for (i = SCD_MAX_OMODELS; i != 0; i--) {
        p->flags = 0;
        p->item_glint_flags = 0;
        p++;
    }
    for (i = RE2_PTR_GET(g->room_hdr, Re2RdtHeader)->count; i != 0; i--) {
    }
}

void scd_reset_frame_triggers(void) {

    ((Re2GameState *)g_game_state)->aot_trig_0 = -1;
    ((Re2GameState *)g_game_state)->aot_trig_1 = -1;
    ((Re2GameState *)g_game_state)->aot_trig_2 = -1;
    ((Re2GameState *)g_game_state)->aot_trig_3 = -1;
    ((Re2GameState *)g_game_state)->frame_trig_flags = 0;
    ((Re2GameState *)g_game_state)->frame_trig_0 = 0;
    ((Re2GameState *)g_game_state)->frame_trig_1 = 0;
    ((Re2GameState *)g_game_state)->frame_trig_2 = 0;
    ((Re2GameState *)g_game_state)->frame_trig_3 = 0;
    g_scd_frame_trigger_latch = 0;
}

void scd_reset_actor_event_ids(void) {

    RE2_PTR_CELL(Omodel368) *pp;
    Omodel368 *p;
    Omodel368 *end;
    g_player_event_id.player_event_id = INVALID_IDX_U16;
    for (pp = (RE2_PTR_CELL(Omodel368) *)&g_player_event_id.npc_enemy_ptrs_base; pp != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(Omodel368)); pp++) {
        if (RE2_PTR_GET(*pp, Omodel368)->be_flg & 1) {
            RE2_PTR_GET(*pp, Omodel368)->event_id = INVALID_IDX_U16;
        }
    }
    p = (Omodel368 *)g_omodel_array;
    end = p + RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->count;
    for (; p < end; p++) {
        if (p->be_flg & 1) {
            p->event_id = INVALID_IDX_U16;
        }
    }
}

void scd_reset_room_vm_state(void) {

    Re2GameState *g = ((Re2GameState *)g_game_state);
    u32 i;
    s32 *p;
    ScdThreadWork *q;

    q = ((ScdVmWork *)g_scd_vm_work)->threads;
    i = 0;
    do {
        q->thread_id.u = i;
        q->active.s = 0;
        q->gosub_depth.s = 0;
        q->if_sp[0].s = -1;
        q->loop_sp[0].s = -1;
        q++;
        i++;
    } while (i < SCD_MAIN_THREAD_SLOTS_U);
    scd_clear_aot_table();
    g->scd_room_flags = 0;
    ((ScdVmWork *)g_scd_vm_work)->se_slot_0 = 0;
    ((ScdVmWork *)g_scd_vm_work)->se_slot_1 = 0;
    ((ScdVmWork *)g_scd_vm_work)->se_slot_2 = 0;
    g_rom_voice_volume = SCD_DEFAULT_VOICE_VOL;
    ((Re2GameState *)g_game_state)->status_flg &= ~SCD_EVT_FLAG_RESET_B;
    ((Re2GameState *)g_game_state)->status_flg &= ~SCD_EVT_FLAG_RESET_A;
    g->ivy_global_flg = 0;
    g->hud_flg = 0;
    g->scd_var_a = -1;
    g->scd_var_b = -1;
    ((ScdVmWork *)g_scd_vm_work)->bgm_slot_0 = INVALID_IDX_U8;
    ((ScdVmWork *)g_scd_vm_work)->bgm_slot_1 = INVALID_IDX_U8;
    ((ScdVmWork *)g_scd_vm_work)->bgm_slot_2 = INVALID_IDX_U8;
    ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_a.s = 0;
    ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_id_b.s = 0;
    ((ScdVmWork *)g_scd_vm_work)->se_pair.b.se_bank = INVALID_IDX_U8;
    ((ScdVmWork *)g_scd_vm_work)->last_em_actor.p = ((Re2GameState *)g_game_state)->boss_actor;
    p = g_bg_mask_cam_flags;
    i = SCD_BG_MASK_CAM_COUNT;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (((Re2GameState *)g_game_state)->pl_be_flag & SCD_PL_BE_FLAG_CLEAR_BIT) {
        ((Re2GameState *)g_game_state)->pl_be_flag &= ~SCD_PL_BE_FLAG_CLEAR_BIT;
    }
    ((Re2GameState *)g_game_state)->player_weapon_id &= SCD_WPN_ID_MASK;
}

void scd_clear_aot_table(void) {

    s32 *slot_ptr;
    s32 remaining;

    slot_ptr = g_aot_trigger_table;
    remaining = SCD_AOT_TABLE_SLOTS;
    do {
        *slot_ptr = 0;
        remaining -= 1;
        slot_ptr += 1;
    } while (remaining != 0);
    g_game_state[SCD_GS_AOT_COUNT_OFFS] = 0;
}

void scd_load_thread_entry(ScdThreadWork *thread, s32 entry_idx) {

    u8 *base = RE2_PTR_GET(g_scd_event_script_base_ptr[0], u8);
    u32 off = ((u16 *)base)[entry_idx];

    RE2_PTR_SET(thread->pc.ptr, u8, base + off);
    thread->active.s = 1;
    RE2_PTR_SET(thread->if_sp_ptr.ptr, u8, thread->if_stack.bytes[thread->gosub_depth.s]);
    thread->flags.s = 0;
    thread->if_sp[0].s = -1;
    thread->loop_sp[0].s = -1;
}

void scd_spawn_event_thread(u32 slot_idx, s32 entry_idx) {

    ScdVmWork *g = ((ScdVmWork *)g_scd_vm_work);
    ScdThreadWork *p;
    s32 *q;
    s32 i;
    if (g->sub_mode.u == 0) {
        if (slot_idx >= SCD_MAIN_THREAD_SLOTS) {
            slot_idx = 2;
            while (g->threads[slot_idx].active.u != 0 && slot_idx != 9) {
                slot_idx++;
                if (slot_idx >= SCD_MAIN_THREAD_SLOTS) return;
            }
        }
    } else {
        if (slot_idx >= SCD_TOTAL_THREAD_SLOTS) {
            slot_idx = SCD_MAIN_THREAD_SLOTS;
            while (g->threads[slot_idx].active.u != 0 && slot_idx != SCD_SUB_THREAD_SLOT_LAST) {
                slot_idx++;
                if (slot_idx >= SCD_TOTAL_THREAD_SLOTS) return;
            }
        }
    }
    p = &g->threads[slot_idx];
    p->gosub_depth.u = 0;
    q = p->speed.regs;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)entry_idx << 1) & 1U) { g->threads[0].speed.regs[0] = i; scd_load_thread_entry((ScdThreadWork *)q, entry_idx); } else { scd_load_thread_entry(p, entry_idx); }
}

void scd_update_dynamic_col_anims(void) {

    u32 i;
    ScdOmodelTexAnimEntry *p;
    u32 cnt = ((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count;

    if (cnt != 0) {
        i = 0;
        p = ((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->entries;
        do {
            if (p->anim_flags & SCD_OM_ANIM_PRE_FLAG) {
                omodel_pre_anim_noop(i, p);
            } else if (p->anim_flags & SCD_OM_ANIM_POST_FLAG) {
                omodel_post_anim_noop(i, p);
            }
            p++;
            i++;
        } while (i < cnt);
    }
}

void scd_post_init_noop(void) {

}

void scd_spawn_item_glint_fx(void) {

    SVECTOR sv;
    u32 count = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->count;
    u32 i = 0;

    while (i < count) {
        Re2OmodelWork *cur = &((Re2OmodelWork *)g_omodel_array)[i++];
        if (cur->flags & 1) {
            u32 v = cur->item_glint_flags;
            if (v & SCD_GLINT_ENABLE_FLAG) {
                v = (v & SCD_GLINT_TYPE_MASK) >> 5;
                sv.vx = 0;
                sv.vy = SCD_GLINT_Y_OFS;
                sv.vz = 0;
                if (v == 0) {
                    v = 1;
                }
                esp_spawn_basic((((v * 8) + 7) << 16) | SCD_GLINT_ESP_BASE, 0, cur->world_mtx, &sv);
            }
        }
    }
}

void scd_check_room_fade_trigger(void) {

    if (((Re2GameState *)g_game_state)->status_flg & SCD_EVT_FLAG_ROOM_FADE) {
        fade_start_channel(SCD_FADE_CHAN_SPEC, SCD_FADE_STEP_IN, 2, 7);
        fade_set_channel_rect(2, SCD_FADE_RECT_W, 0, NULL);
    }
}

void scd_run_room_init_scripts(void) {

    scd_advance_prng();
    scd_reset_frame_triggers();
    scd_reset_room_vm_state();
    ((Re2ScdVmWork *)g_scd_vm_work)->sub_mode = 0;
    ((Re2ScdVmWork *)g_scd_vm_work)->script_base_ptr = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->init_script_ptr;
    scd_spawn_event_thread(0, 0);
    ((Re2ScdVmWork *)g_scd_vm_work)->script_base_ptr = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->main_script_ptr;
    scd_spawn_event_thread(1, 0);
    scd_execute_all_threads();
    scd_resolve_enemy_se_pair();
    scd_update_dynamic_col_anims();
    scd_post_init_noop();
    scd_spawn_item_glint_fx();
}

void scd_run_room_main_scripts(void) {

    scd_check_room_fade_trigger();
    if (!(((Re2GameState *)g_game_state)->scenario_flags & SCD_SCEN_FLAG_PAUSE_MAIN)) {
        scd_advance_prng();
        ((Re2ScdVmWork *)g_scd_vm_work)->sub_mode = 0;
        ((Re2ScdVmWork *)g_scd_vm_work)->script_base_ptr = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->main_script_ptr;
        scd_spawn_event_thread(0, 1);
        scd_execute_all_threads();
    }
}

void scd_execute_all_threads(void) {

    u32 i;

    for (i = 0; i < SCD_MAIN_THREAD_SLOTS_U; i++) {
        ScdThreadWork *p = &((ScdVmWork *)g_scd_vm_work)->threads[i];
        if (p->active.u == 0) {
            continue;
        }
    loop:
        scd_debug_trace_op_noop(*RE2_PTR_GET(p->pc.ptr, u8));
        switch (RE2_FPTR_GET(k_scd_opcode_handler_table[*RE2_PTR_GET(p->pc.ptr, u8)], ScdOpcodeHandlerFn)(p)) {
        case SCD_EXEC_CONTINUE:
            goto loop;
        case SCD_EXEC_YIELD:
            continue;
        }
        if (p->if_sp[p->gosub_depth.s].s < 0) {
            continue;
        }
        RE2_PTR_POSTDEC(p->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8));
        RE2_PTR_SET(p->pc.ptr, u8, RE2_PTR_LOAD(RE2_PTR_GET(p->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8)), u8));
        p->if_sp[p->gosub_depth.s].s--;
        goto loop;
    }
    scd_reset_frame_triggers();
    scd_reset_actor_event_ids();
}

s32 scd_op_break_point(Re2ScdThread *thread) {
    RE2_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_nop(Re2ScdThread *thread) {
    RE2_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_evt_end(ScdThreadWork *thread) {
    s32 idx = thread->gosub_depth.s;

    if (idx != 0) {
        s32 x;
        u8 *p;
        idx -= 1;
        x = thread->ret_pc[idx].raw;
        p = &thread->if_stack.bytes[idx][0] + (thread->if_sp[idx].s * 4 + 4);
        thread->gosub_depth.s = idx;
        thread->pc.raw = x;
        RE2_PTR_SET(thread->if_sp_ptr.ptr, void, p);
        return 1;
    }
    thread->active.s = 0;
    return 2;
}

s32 scd_op_evt_next(Re2ScdThread *thread) {
    RE2_PTR_POSTINC(thread->pc, u8);
    return 2;
}

s32 scd_op_evt_chain(Re2ScdThread *thread) {
    scd_load_thread_entry((ScdThreadWork *)thread, RE2_PTR_GET(thread->pc, u8)[3]);
    return 1;
}

s32 scd_op_evt_exec(Re2ScdThread *thread) {
    u8 *p = RE2_PTR_GET(thread->pc, u8);
    u32 a = p[1];
    u32 b = p[3];
    RE2_PTR_SET(thread->pc, u8, p + 4);
    scd_spawn_event_thread(a, b);
    return 1;
}

s32 scd_op_evt_kill(Re2ScdThread *thread) {
    ((ScdVmWork *)g_scd_vm_work)->threads[RE2_PTR_GET(thread->pc, u8)[1]].active.u = 0;
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_if_start(ScdThreadWork *thread) {
    RE2_PTR_CELL(u8) *sp_ptr;
    ScdIfCmd *cmd = (ScdIfCmd *)RE2_PTR_GET(thread->pc.ptr, u8) + 1;
    u8 c;
    u32 off;

    RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)cmd);
    c = thread->if_sp[thread->gosub_depth.s].u;
    off = cmd[-1].rel_ofs;
    thread->if_sp[thread->gosub_depth.s].u = c + 1;
    sp_ptr = RE2_PTR_GET(thread->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8));
    RE2_PTR_SET(*sp_ptr, u8, (u8 *)cmd + off);
    RE2_PTR_SET(thread->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8), sp_ptr + 1);
    return 1;
}

s32 scd_op_else_start(ScdThreadWork *thread) {
    ScdIfCmd *cmd = (ScdIfCmd *)RE2_PTR_GET(thread->pc.ptr, u8);

    RE2_PTR_POSTDEC(thread->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8));
    RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)cmd + cmd->rel_ofs);
    thread->if_sp[thread->gosub_depth.s].u--;
    return 1;
}

s32 scd_op_endif(ScdThreadWork *thread) {
    RE2_PTR_POSTDEC(thread->if_sp_ptr.cell_ptr, RE2_PTR_CELL(u8));
    RE2_PTR_ADD(thread->pc.ptr, u8, 2);
    thread->if_sp[thread->gosub_depth.s].u--;
    return 1;
}

s32 scd_op_sleep(ScdThreadWork *thread) {
    ScdSleepCmd *cmd = (ScdSleepCmd *)RE2_PTR_POSTINC(thread->pc.ptr, u8);
    s32 idx = thread->gosub_depth.s;
    s8 sub;

    sub = ++thread->loop_sp[idx].s;
    thread->loop_cnt[idx][sub] = cmd->frames;
    return 1;
}

s32 scd_op_sleeping(ScdThreadWork *thread) {
    s8 idx;
    u16 cnt;

    idx = thread->gosub_depth.s;
    cnt = thread->loop_cnt[idx][thread->loop_sp[idx].s] - 1;
    thread->loop_cnt[idx][thread->loop_sp[idx].s] = cnt;
    if ((cnt << 16) == 0) {
        RE2_PTR_ADD(thread->pc.ptr, u8, 3);
        thread->loop_sp[idx].s--;
    }
    return 2;
}

s32 scd_op_wsleep(Re2ScdThread *thread) {
    thread->loop_sp[thread->gosub_depth]++;
    RE2_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_wsleeping(Re2ScdThread *thread) {

    if (((Re2GameState *)g_game_state)->status_flg & SCD_EVT_FLAG_WAIT_LOCK) {
        return 2;
    }
    if (g_msg_work.msg_status & SCD_MSG_FLAG_ACTIVE) {
        return 2;
    }
    RE2_PTR_ADD(thread->pc, u8, 1);
    thread->loop_sp[thread->gosub_depth]--;
    return 2;
}

s32 scd_op_for(ScdThreadWork *thread) {
    ScdForCmd *cmd = (ScdForCmd *)RE2_PTR_GET(thread->pc.ptr, u8);
    s32 idx = thread->gosub_depth.s;
    s32 off;
    if (cmd->count != 0) {
        s8 sp;
        u16 cnt;
        thread->loop_sp[idx].s++;
        sp = thread->loop_sp[idx].s;
        off = cmd->end_ofs;
        cnt = cmd->count;
        cmd++;
        thread->loop_cnt[idx][sp] = cnt;
        RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)cmd);
        RE2_PTR_SET(thread->loop_end[idx][sp].ptr, u8, (u8 *)cmd + off);
        RE2_PTR_SET(thread->loop_start[idx][sp].ptr, u8, (u8 *)cmd);
        thread->saved_if_sp[idx][sp] = thread->if_sp[idx].u;
    } else {
        u8 *base;
        off = cmd->end_ofs;
        base = (u8 *)cmd + off;
        RE2_PTR_SET(thread->pc.ptr, u8, base + sizeof(*cmd));
    }
    return 1;
}

s32 scd_op_for2(ScdThreadWork *thread) {

    ScriptOp *op = RE2_PTR_GET(thread->pc.ptr, ScriptOp);
    s32 idx = thread->gosub_depth.s;
    s32 off;
    if (g_scd_work_vars[op->work_var_idx] != 0) {
        s8 depth = ++thread->loop_sp[idx].u;
        s32 tbl_idx = op->work_var_idx;
        off = op->end_ofs;
        op++;
        thread->loop_cnt[idx][depth] = g_scd_work_vars[tbl_idx];
        RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)op);
        RE2_PTR_SET(thread->loop_end[idx][depth].ptr, u8, (u8 *)op + off);
        RE2_PTR_SET(thread->loop_start[idx][depth].ptr, u8, (u8 *)op);
        thread->saved_if_sp[idx][depth] = thread->if_sp[idx].u;
    } else {
        u8 *base;
        off = op->end_ofs;
        base = (u8 *)op + off;
        RE2_PTR_SET(thread->pc.ptr, u8, base + sizeof(*op));
    }
    return 1;
}

s32 scd_op_next(ScdThreadWork *thread) {
    s8 idx;
    s8 sp;
    u16 cnt;

    idx = thread->gosub_depth.s;
    sp = thread->loop_sp[idx].s;
    cnt = thread->loop_cnt[idx][sp] - 1;
    thread->loop_cnt[idx][sp] = cnt;
    if ((cnt << 16) != 0) {
        RE2_PTR_SET(thread->pc.ptr, u8, RE2_PTR_GET(thread->loop_start[idx][sp].ptr, u8));
    } else {
        RE2_PTR_ADD(thread->pc.ptr, u8, 2);
        thread->loop_sp[idx].s--;
    }
    return 1;
}

s32 scd_op_while(ScdThreadWork *thread) {
    s32 idx = thread->gosub_depth.s;
    ScdWhileCmd *cmd = (ScdWhileCmd *)RE2_PTR_GET(thread->pc.ptr, u8);
    s8 sp;
    s32 off;
    u8 *next;
    thread->loop_sp[idx].s++;
    sp = thread->loop_sp[idx].s;
    off = cmd->end_ofs;
    RE2_PTR_SET(thread->loop_start[idx][sp].ptr, u8, (u8 *)cmd);
    cmd++;
    next = (u8 *)cmd;
    RE2_PTR_SET(thread->pc.ptr, u8, next);
    RE2_PTR_SET(thread->loop_end[idx][sp].ptr, u8, next + off);
    thread->saved_if_sp[idx][sp] = thread->if_sp[idx].u;
    if (scd_eval_cond_expr((Re2ScdThread *)thread, next, next[-3]) != 0) {
        return 1;
    }
    RE2_PTR_SET(thread->pc.ptr, u8, RE2_PTR_GET(thread->loop_end[idx][sp].ptr, u8));
    thread->loop_sp[idx].s--;
    return 1;
}

s32 scd_op_ewhile(ScdThreadWork *thread) {
    s8 idx = thread->gosub_depth.s;
    thread->pc.raw = thread->loop_start[idx][thread->loop_sp[idx].s].raw;
    thread->loop_sp[idx].s--;
    return 1;
}

s32 scd_op_do(ScdThreadWork *thread) {
    ScdDoCmd *cmd = (ScdDoCmd *)RE2_PTR_GET(thread->pc.ptr, u8);
    s8 idx = thread->gosub_depth.s;
    s8 cnt = ++thread->loop_sp[idx].s;
    s32 off = cmd->end_ofs;
    u8 *p;
    cmd++;
    p = (u8 *)cmd;
    RE2_PTR_SET(thread->pc.ptr, u8, p);
    RE2_PTR_SET(thread->loop_start[idx][cnt].ptr, u8, p);
    RE2_PTR_SET(thread->loop_end[idx][cnt].ptr, u8, p + off);
    thread->saved_if_sp[idx][cnt] = thread->if_sp[idx].u;
    return 1;
}

s32 scd_op_edwhile(ScdThreadWork *thread) {
    u8 *p = RE2_PTR_GET(thread->pc.ptr, u8) + 2;
    s32 idx;
    RE2_PTR_SET(thread->pc.ptr, u8, p);
    idx = thread->gosub_depth.s;
    if (scd_eval_cond_expr((Re2ScdThread *)thread, p, p[-1]) != 0) {
        RE2_PTR_SET(thread->pc.ptr, u8, RE2_PTR_GET(thread->loop_start[idx][thread->loop_sp[idx].s].ptr, u8));
        return 1;
    }
    thread->loop_sp[idx].s--;
    return 1;
}

s32 scd_eval_cond_expr(Re2ScdThread *thread, u8 *cond_pc, u8 cond_len) {

    u8 *end = cond_pc + cond_len;
    s32 res = RE2_FPTR_GET(k_scd_opcode_handler_table[*cond_pc], ScdOpcodeHandlerFn)(thread);

    cond_pc = RE2_PTR_GET(thread->pc, u8);
    while (cond_pc != end) {
        u32 op = *(u16 *)cond_pc;
        s32 v;
        cond_pc += 2;
        RE2_PTR_SET(thread->pc, u8, cond_pc);
        v = RE2_FPTR_GET(k_scd_opcode_handler_table[*cond_pc], ScdOpcodeHandlerFn)(thread);
        cond_pc = RE2_PTR_GET(thread->pc, u8);
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}

s32 scd_op_switch(ScdThreadWork *thread) {

    s32 idx;
    u8 *p;
    u32 off;
    u32 var;
    s8 depth;
    s32 val;
    s32 target;

    idx = thread->gosub_depth.s;
    p = RE2_PTR_GET(thread->pc.ptr, u8);
    off = ((ScdSwitchCmd *)p)->end_ofs;
    var = p[1];
    p += 4;
    depth = ++thread->loop_sp[idx].u;
    RE2_PTR_SET(thread->loop_end[idx][depth].ptr, u8, p + off);
    thread->saved_if_sp[idx][depth] = thread->if_sp[idx].u;
    val = g_scd_work_vars[var];
    while (1) {
        if (*p == SCD_OP_DEFAULT_TAG) {
            p += 2;
            break;
        }
        if (*p == SCD_OP_ESWITCH_TAG) {
            thread->loop_sp[idx].u--;
            p += 2;
            break;
        }
        off = ((ScdCaseCmd *)p)->next_ofs;
        target = ((ScdCaseCmd *)p)->value;
        p += 6;
        if (val == target) {
            break;
        }
        p += off;
    }
    RE2_PTR_SET(thread->pc.ptr, u8, p);
    return 1;
}

s32 scd_op_case(Re2ScdThread *thread) {
    RE2_PTR_ADD(thread->pc, u8, 6);
    return 1;
}

s32 scd_op_default(Re2ScdThread *thread) {
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_eswitch(Re2ScdThread *thread) {
    thread->loop_sp[thread->gosub_depth]--;
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_goto(ScdThreadWork *thread) {
    s32 idx = thread->gosub_depth.s;
    ScdGotoCmd *cmd = RE2_PTR_GET(thread->pc.ptr, ScdGotoCmd);
    u32 val = cmd->target_if_sp;
    u32 v2 = cmd->target_loop_sp;
    s32 v4 = cmd->rel_ofs;

    thread->if_sp[idx].u = val;
    RE2_PTR_SET(thread->if_sp_ptr.ptr, s32, &thread->if_stack.words[idx][val + 1]);
    thread->loop_sp[idx].u = v2;
    RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)cmd + v4);
    return 1;
}

s32 scd_op_gosub(ScdThreadWork *thread) {

    u8 *p;
    s32 idx;
    s32 b1;
    u32 off;

    p = RE2_PTR_GET(thread->pc.ptr, u8);
    idx = thread->gosub_depth.s;
    b1 = p[1];
    p += 2;
    RE2_PTR_SET(thread->ret_pc[idx].ptr, u8, p);
    idx++;
    thread->if_sp[idx].s = -1;
    thread->loop_sp[idx].s = -1;
    RE2_PTR_SET(thread->if_sp_ptr.ptr, ScdIfStackFrame, &thread->if_stack.frames[idx]);
    p = RE2_PTR_GET(g_scd_event_script_base_ptr[0], u8);
    off = ((u16 *)p)[b1];
    thread->gosub_depth.s = idx;
    RE2_PTR_SET(thread->pc.ptr, u8, p + off);
    return 1;
}

s32 scd_op_return(ScdThreadWork *thread) {
    u8 prev_depth;

    prev_depth = thread->gosub_depth.u - 1;
    thread->gosub_depth.u = prev_depth;
    thread->pc.raw = thread->ret_pc[(s8) prev_depth].raw;
    RE2_PTR_SET(thread->if_sp_ptr.ptr, s32, &thread->if_stack.words[(s8) prev_depth][thread->if_sp[(s8) prev_depth].s + 1]);
    return 1;
}

s32 scd_op_break(ScdThreadWork *thread) {
    s32 depth;
    s32 loop_idx;
    u8 val;

    depth = thread->gosub_depth.s;
    loop_idx = thread->loop_sp[depth].s;
    thread->pc.raw = thread->loop_end[depth][loop_idx].raw;
    val = thread->saved_if_sp[depth][loop_idx];
    thread->loop_sp[depth].s = loop_idx - 1;
    thread->if_sp[depth].u = val;
    return 1;
}

s32 scd_op_work_copy(Re2ScdThread *thread) {

    u8 *p = RE2_PTR_GET(thread->pc, u8);
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    RE2_PTR_SET(thread->pc, u8, p);
    if (is16) {
        *(u16 *)(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].h;
    } else {
        *(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].b[1];
    }
    return 1;
}

s32 scd_op_rbj_reset(Re2ScdThread *thread) {
    rdt_room_compact_models();
    g_scd_rbj_reset_flag.val = 1;
    RE2_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_ck_flag(Re2ScdThread *thread) {
    u8 *p = RE2_PTR_GET(thread->pc, u8);
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    RE2_PTR_SET(thread->pc, u8, p + 4);
    return (((*(u32 *)((u8 *)RE2_PTR_GET(k_scd_flag_bank_ptrs[b1], u32) + ((b2 >> 5) << 2))) & (S32_SIGN_BIT_U >> (b2 & BIT_MASK_5))) != 0) ^ (b3 == 0);
}

s32 scd_op_set_flag(Re2ScdThread *thread) {
    u8 *p = RE2_PTR_GET(thread->pc, u8);
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = S32_SIGN_BIT_U;

    RE2_PTR_SET(thread->pc, u8, p + 4);
    dst = &RE2_PTR_GET(k_scd_flag_bank_ptrs[a], u32)[b >> 5];
    bit = b & BIT_MASK_5;
    switch (c) {
    case SCD_FLAG_CLEAR:
        *dst &= ~(mask >> bit);
        return 1;
    case SCD_FLAG_SET:
        *dst |= mask >> bit;
        return 1;
    case SCD_FLAG_TOGGLE:
        *dst ^= mask >> bit;
        return 1;
    }
    return 1;
}

s32 scd_op_cmp(Re2ScdThread *thread) {

    ScdOp *p = RE2_PTR_GET(thread->pc, ScdOp);
    u32 t = p->work_var_and_op;
    s32 imm = p->imm;
    s32 idx;
    s32 val;
    RE2_PTR_SET(thread->pc, ScdOp, p + 1);
    idx = t >> 8;
    val = g_scd_work_vars[idx];

    switch (t & BYTE_MASK) {
    case SCD_CMP_EQ: return val == imm;
    case SCD_CMP_GT: return val > imm;
    case SCD_CMP_GE: return val >= imm;
    case SCD_CMP_LT: return val < imm;
    case SCD_CMP_LE: return val <= imm;
    case SCD_CMP_NE: return val != imm;
    case SCD_CMP_AND: return (val & imm) != 0;
    }
}

s32 scd_op_save(Re2ScdThread *thread) {

    ScdSaveCmd *cmd;
    u32 idx;
    s32 val;

    cmd = RE2_PTR_GET(thread->pc, ScdSaveCmd);
    idx = cmd->work_var_idx;
    val = cmd->imm;
    RE2_PTR_SET(thread->pc, ScdSaveCmd, cmd + 1);
    g_scd_work_vars[idx] = val;
    return 1;
}

s32 scd_op_copy(Re2ScdThread *thread) {

    u8 *p = RE2_PTR_GET(thread->pc, u8);
    s32 dst = p[1];
    s32 src = p[2];

    RE2_PTR_SET(thread->pc, u8, p + 3);
    ((u16 *)g_scd_work_vars)[dst] = ((u16 *)g_scd_work_vars)[src];
    return 1;
}

s32 scd_op_calc(Re2ScdThread *thread) {

    ScdCalcCmd *cmd = RE2_PTR_GET(thread->pc, ScdCalcCmd);
    s32 a = cmd->alu_op;
    s32 b = cmd->dst_var;
    s32 c = cmd->imm;
    RE2_PTR_SET(thread->pc, ScdCalcCmd, cmd + 1);
    scd_apply_alu_op(a, &((u16 *)g_scd_work_vars)[b], c);
    return 1;
}

s32 scd_op_calc2(Re2ScdThread *thread) {

    ScdCalc2Cmd *cmd = RE2_PTR_GET(thread->pc, ScdCalc2Cmd);
    s32 val = g_scd_work_vars[cmd->src_var];
    s32 a = cmd->alu_op;
    s16 *p = &g_scd_work_vars[cmd->dst_var];
    RE2_PTR_SET(thread->pc, ScdCalc2Cmd, cmd + 1);
    scd_apply_alu_op(a, p, val);
    return 1;
}

void scd_apply_alu_op(u32 alu_op, u16 *dst_ptr, s32 rhs_val) {

    u16 val;

    if (g_scd_member_is_u8_flag == 0) {
        switch (alu_op) {
        case SCD_CALC_ADD:
            *dst_ptr += rhs_val;
            break;
        case SCD_CALC_SUB:
            *dst_ptr -= rhs_val;
            break;
        case SCD_CALC_MUL:
            *dst_ptr = (s16)*dst_ptr * rhs_val;
            break;
        case SCD_CALC_DIV:
            *dst_ptr = (s16)*dst_ptr / rhs_val;
            break;
        case SCD_CALC_MOD:
            *dst_ptr = (s16)*dst_ptr % rhs_val;
            break;
        case SCD_CALC_OR:
            *dst_ptr |= rhs_val;
            break;
        case SCD_CALC_AND:
            *dst_ptr &= rhs_val;
            break;
        case SCD_CALC_XOR:
            *dst_ptr ^= rhs_val;
            break;
        case SCD_CALC_NOT:
            *dst_ptr = ~*dst_ptr;
            break;
        case SCD_CALC_LSL:
            *dst_ptr <<= rhs_val;
            break;
        case SCD_CALC_LSR:
            *dst_ptr = (s32)*dst_ptr >> rhs_val;
            break;
        case SCD_CALC_ASR:
            *dst_ptr = (s16)*dst_ptr >> rhs_val;
            break;
        }
    } else {
        val = camutil_bswap16((s16)*dst_ptr);
        switch (alu_op) {
        case SCD_CALC_ADD:
            val += rhs_val;
            break;
        case SCD_CALC_SUB:
            val -= rhs_val;
            break;
        case SCD_CALC_MUL:
            val = (s16)val * rhs_val;
            break;
        case SCD_CALC_DIV:
            val = (s16)val / rhs_val;
            break;
        case SCD_CALC_MOD:
            val = (s16)val % rhs_val;
            break;
        case SCD_CALC_OR:
            val |= rhs_val;
            break;
        case SCD_CALC_AND:
            val &= rhs_val;
            break;
        case SCD_CALC_XOR:
            val ^= rhs_val;
            break;
        case SCD_CALC_NOT:
            val = ~*dst_ptr;
            break;
        case SCD_CALC_LSL:
            val <<= rhs_val;
            break;
        case SCD_CALC_LSR:
            val = (s32)val >> rhs_val;
            break;
        case SCD_CALC_ASR:
            val = (s16)val >> rhs_val;
            break;
        }
        *dst_ptr = camutil_bswap16((s16)val);
        g_scd_member_is_u8_flag = 0;
    }
}

s32 scd_op_rnd(Re2ScdThread *thread) {
    RE2_PTR_POSTINC(thread->pc, u8);
    scd_advance_prng();
    return 1;
}

s32 scd_op_cut_chg(Re2ScdThread *thread) {

    ((Re2GameState *)g_game_state)->status_flg |= SCD_EVT_FLAG_CUT_LOCK;
    scd_set_active_cut(RE2_PTR_GET(thread->pc, u8)[1] & BIT_MASK_7);
    ((Re2GameState *)g_game_state)->status_flg |= SCD_EVT_FLAG_CUT_CHANGED;
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_cut_old(Re2ScdThread *thread) {

    scd_set_active_cut(g_scd_prev_camera_cut);
    ((Re2GameState *)g_game_state)->status_flg = (((Re2GameState *)g_game_state)->status_flg | SCD_EVT_FLAG_CUT_CHANGED) & ~SCD_EVT_FLAG_CUT_LOCK;
    RE2_PTR_POSTINC(thread->pc, u8);
    if ((RE2_PTR_ADDR(thread) << 1) & 1U) {
        RE2_PTR_SET(thread->pc, u8, (u8 *)thread);
    }
    return 1;
}

void scd_set_active_cut(s32 cut_id) {

    u32 prev = ((ScdGameState *)g_game_state)->cur_cut.b[1];
    ((ScdGameState *)g_game_state)->cur_cut.s = cut_id;
    g_cam_cut_pending_flag = 1;
    g_scd_prev_camera_cut = prev;
    if (!(((ScdGameState *)g_game_state)->game_flags & SCD_SCEN_FLAG_PAUSE_MAIN)) {
        camutil_switch_camera_cut(cut_id);
    }
}

s32 scd_op_cut_auto(Re2ScdThread *thread) {

    if (RE2_PTR_GET(thread->pc, u8)[1] == 1) {
        ((Re2GameState *)g_game_state)->status_flg &= ~SCD_EVT_FLAG_CUT_LOCK;
    } else {
        ((Re2GameState *)g_game_state)->status_flg |= SCD_EVT_FLAG_CUT_LOCK;
    }
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_cut_replace(Re2ScdThread *thread) {

    u8 *cmd = RE2_PTR_GET(thread->pc, u8);
    ScdCamSwitchEntry *p = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->cam_switches, ScdCamSwitchEntry);
    s32 a2 = cmd[1];
    s32 a1 = cmd[2];

    while (p->fcut != INVALID_IDX_U8) {
        if (p->fcut == a2) {
            p->fcut = a1;
        } else if (p->fcut == a1) {
            p->fcut = a2;
        }
        if (p->tcut == a2) {
            p->tcut = a1;
        } else if (p->tcut == a1) {
            p->tcut = a2;
        }
        p++;
    }
    if (!(((Re2GameState *)g_game_state)->sys_flags & SCD_SCEN_FLAG_PAUSE_MAIN) && RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_cut_info, ScdCamSwitchEntry)->fcut == a2) {
        camutil_switch_camera_cut(a1);
    }
    RE2_PTR_ADD(thread->pc, u8, 3);
    return 1;
}

s32 scd_op_cut_be_set(Re2ScdThread *thread) {

    ScdCamSwitchEntry *p = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->cam_switches, ScdCamSwitchEntry);
    s32 id = RE2_PTR_GET(thread->pc, u8)[1];

    while (p->fcut != id) {
        p++;
    }
    id = RE2_PTR_GET(thread->pc, u8)[2];
    p += id;
    p->enable_flag = RE2_PTR_GET(thread->pc, u8)[3];
    RE2_PTR_ADD(thread->pc, u8, 4);
    return 1;
}

s32 scd_op_message_on(Re2ScdThread *thread) {

    ScdMessageCmd *p = RE2_PTR_GET(thread->pc, ScdMessageCmd);
    s32 a2 = p->param_a;
    s32 a1 = p->msg_id | SCD_MSG_ID_BASE_FLAG;
    u32 s0 = p->flag_hi << 16;

    RE2_PTR_SET(thread->pc, ScdMessageCmd, p + 1);
    msg_open_dialogue(0, a1, a2, s0);
    ((Re2GameState *)g_game_state)->scenario_flags |= s0;
    return 1;
}

s32 scd_op_aot_set(Re2ScdThread *thread) {

    u8 idx = RE2_PTR_GET(thread->pc, u8)[1];
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((Re2GameState *)g_game_state)->aot_count += 1;
    }
    RE2_PTR_SET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void, RE2_PTR_GET(thread->pc, u8) + 2);
    RE2_PTR_ADD(thread->pc, u8, SCD_AOT_CMD_SIZE);
    return 1;
}

s32 scd_op_aot_set_4p(Re2ScdThread *thread) {

    u8 idx = RE2_PTR_GET(thread->pc, u8)[1];
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((Re2GameState *)g_game_state)->aot_count += 1;
    }
    RE2_PTR_SET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void, RE2_PTR_GET(thread->pc, u8) + 2);
    RE2_PTR_GET(thread->pc, u8)[3] |= SCD_AOT_SAT_4P_FLAG;
    RE2_PTR_ADD(thread->pc, u8, SCD_AOT_4P_CMD_SIZE);
    return 1;
}

s32 scd_op_door_aot_set(Re2ScdThread *thread) {

    u32 idx = RE2_PTR_GET(thread->pc, u8)[1];
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((Re2GameState *)g_game_state)->aot_count++;
    }
    RE2_PTR_SET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void, RE2_PTR_GET(thread->pc, u8) + 2);
    RE2_PTR_ADD(thread->pc, u8, SCD_DOOR_AOT_CMD_SIZE);
    return 1;
}

s32 scd_op_door_aot_set_4p(Re2ScdThread *thread) {

    u32 idx = RE2_PTR_GET(thread->pc, u8)[1];
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((Re2GameState *)g_game_state)->aot_count++;
    }
    RE2_PTR_SET(((Re2GameState *)g_game_state)->aot_ptrs[idx], void, RE2_PTR_GET(thread->pc, u8) + 2);
    RE2_PTR_GET(thread->pc, u8)[3] |= SCD_AOT_SAT_4P_FLAG;
    RE2_PTR_ADD(thread->pc, u8, SCD_DOOR_AOT_4P_CMD_SIZE);
    return 1;
}

s32 scd_op_item_aot_set(Re2ScdThread *thread) {

    s32 pad[2];
    ScdGameState *g = ((ScdGameState *)g_game_state);
    ScdItemAotCmd *cmd = RE2_PTR_GET(thread->pc, ScdItemAotCmd);
    u32 item_flag_bit = cmd->item_flag_bit;
    u32 omodel_id = cmd->omodel_id;
    u32 aot_idx;
    s32 tbl;

    RE2_PTR_ADD(thread->pc, u8, sizeof(ScdItemAotCmd));
    aot_idx = cmd->aot_idx;
    if (RE2_PTR_GET(g->aot_ptrs[aot_idx], u8) == NULL) {
        g->aot_count++;
    }
    RE2_PTR_SET(g->aot_ptrs[aot_idx], u8, cmd->aot_body);
    if (g->stage_room.s >= 4) {
        tbl = k_scd_item_flag_bank_hi;
    } else {
        tbl = k_scd_item_flag_bank_lo;
    }
    if (bitflag_test(RE2_PTR(void, tbl), item_flag_bit) != 0) {
        *RE2_PTR_GET(g->aot_ptrs[aot_idx], u8) = 0;
        if (omodel_id < SCD_MAX_OMODELS_U) {
            g->omodels[omodel_id].flags = BE_FLAG_ACTIVE_U;
            g->omodels[omodel_id].item_glint_flags = 0;
        }
    } else {
        aot_idx = cmd->glint_flags;
        if (omodel_id < SCD_MAX_OMODELS_U) {
            g->omodels[omodel_id].item_glint_flags = aot_idx;
            if (aot_idx & 2) {
                g->omodels[omodel_id].flags = BE_FLAG_ACTIVE_U;
            }
        }
    }
    return 1;
}

s32 scd_op_item_aot_set_4p(Re2ScdThread *thread) {

    ScdGameState *g = ((ScdGameState *)g_game_state);
    ScdItemAot4pCmd *p;
    u32 id;
    u32 idx;
    u32 flg;
    s32 pad[2];
    (void)&pad;

    p = RE2_PTR_GET(thread->pc, ScdItemAot4pCmd);
    flg = p->item_flag_bit;
    id = p->omodel_id;
    p->aot_sat |= SCD_AOT_SAT_4P_FLAG;
    RE2_PTR_SET(thread->pc, ScdItemAot4pCmd, p + 1);
    idx = p->aot_idx;
    if (RE2_PTR_GET(g->aot_ptrs[idx], u8) == NULL) {
        g->aot_count++;
    }
    RE2_PTR_SET(g->aot_ptrs[idx], u8, &p->aot_sce);
    if (bitflag_test(RE2_PTR(void, g->stage_room.s >= 4 ? k_scd_item_flag_bank_hi : k_scd_item_flag_bank_lo), flg) != 0) {
        *RE2_PTR_GET(g->aot_ptrs[idx], u8) = 0;
        if (id < SCD_MAX_OMODELS) {
            g->omodels[id].flags = BE_FLAG_ACTIVE;
            g->omodels[id].item_glint_flags = 0;
        }
    } else {
        idx = p->glint_flags;
        if (id < SCD_MAX_OMODELS) {
            g->omodels[id].item_glint_flags = idx;
            if (idx & 2) {
                g->omodels[id].flags = BE_FLAG_ACTIVE;
            }
        }
    }
    return 1;
}

s32 scd_op_aot_reset(Re2ScdThread *thread) {

    ScdAotResetCmd *p = RE2_PTR_GET(thread->pc, ScdAotResetCmd);
    s32 x = p->aot_idx;
    ScdAotResetEntry *obj = RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[x], ScdAotResetEntry);
    if (obj != NULL) {
        u8 flag;
        s32 y, z;
        obj->sce = p->new_sce;
        x = obj->sat;
        flag = x & SCD_AOT_SAT_4P_FLAG;
        obj->sat = p->new_sat | flag;
        if (flag != 0) {
            obj = (ScdAotResetEntry *)&obj->data_4p;
            do { x = p->x; } while (0);
        } else {
            obj = (ScdAotResetEntry *)&obj->data_rect;
            do { x = p->x; } while (0);
        }
        y = p->y;
        z = p->z;
        ((Vec3s *)obj)->x = x;
        ((Vec3s *)obj)->y = y;
        ((Vec3s *)obj)->z = z;
    }
    RE2_PTR_SET(thread->pc, ScdAotResetCmd, p + 1);
    return 1;
}

s32 scd_op_aot_on(Re2ScdThread *thread) {

    u8 *p = RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[RE2_PTR_GET(thread->pc, u8)[1]], u8);
    u8 *a0;

    RE2_PTR_SET(g_aot_cur_entry_ptr, u8, p);
    if (p[1] & SCD_AOT_SAT_4P_FLAG) {
        a0 = p + SCD_AOT_4P_DATA_OFFS;
    } else {
        a0 = p + SCD_AOT_RECT_DATA_OFFS;
    }
    RE2_FPTR_GET(k_aot_handler_table[p[0]], k_aot_handler_table_PcFn)(a0, p);
    RE2_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_obj_model_set(Re2ScdThread *thread) {



    ScriptCmd26 *cmd = RE2_PTR_GET(thread->pc, ScriptCmd26);
    ScdGameState *g = ((ScdGameState *)g_game_state);
    s32 t0, t1, t2;
    s32 id;
    Omodel368 *om;
    s32 old_be_flg;
    s32 parent_flag;
    RoomEntryB0 *re;

    t0 = cmd->model_id;
    t1 = cmd->floor_no;
    id = cmd->omodel_id;
    t2 = cmd->model_type;
    om = &((Omodel368 *)g->omodels)[id];
    old_be_flg = om->be_flg;
    om->model_id = t0;
    om->floor_no = t1;
    om->model_type = t2;
    parent_flag = cmd->parent_flag;
    if (old_be_flg != 0) {
        om->be_flg = 0;
    } else {
        om->be_flg = (s16)(cmd->be_flag_bits | 1);
    }
    if (RE2_PTR_GET(((ScdGameState *)g_game_state)->omodel_end, Omodel368) < om + 1) {
        RE2_PTR_SET(((ScdGameState *)g_game_state)->omodel_end, Omodel368, om + 1);
    }
    {
        s32 pz = cmd->pos_z;
        t0 = cmd->status_flag;
        t1 = cmd->pos_x;
        t2 = cmd->pos_y;
        om->pos_z = pz;
        om->status_flag = t0;
        om->pos_x = t1;
        om->pos_y = t2;
    }
    if (t0 & SCD_OM_STATUS_HIDDEN_FLAG) {
        om->be_flg &= ~1;
    }
    t0 = cmd->rot_x;
    t1 = cmd->rot_y;
    t2 = cmd->rot_z;
    om->rot_x = t0;
    om->rot_y = t1;
    om->rot_z = t2;
    t0 = cmd->col_ofs_x;
    t1 = cmd->col_ofs_y;
    t2 = cmd->col_ofs_z;
    om->col_ofs_x = t0;
    om->col_ofs_y = t1;
    om->col_ofs_z = t2;
    t0 = cmd->col_size_x;
    t1 = cmd->col_size_y;
    t2 = cmd->col_size_z;
    om->anim_state = 1;
    om->col_size_x = t0;
    om->col_size_y = t1;
    om->col_size_z = t2;
    switch ((u32)(parent_flag & SCD_PARENT_KIND_MASK)) {
    case SCD_PARENT_WORLD:
        RE2_PTR_SET(om->parent_mtx, void, (void *)&k_gte_identity_mtx);
        break;
    case SCD_PARENT_PLAYER:
        RE2_PTR_SET(om->parent_mtx, void, ((Re2Actor *)g->player_actor_raw)->root_mtx);
        break;
    case SCD_PARENT_ENEMY:
        RE2_PTR_SET(om->parent_mtx, void, RE2_PTR_GET(g->enemy_ptrs[parent_flag & BIT_MASK_6], Re2Actor)->root_mtx);
        break;
    case SCD_PARENT_OMODEL:
        RE2_PTR_SET(om->parent_mtx, void, g->omodels[parent_flag & BIT_MASK_6].world_mtx_44);
        break;
    }
    { RoomEntryB0 *base = RE2_PTR_GET(RE2_PTR_GET(g->room_hdr, Re2RdtHeader)->omodel_table, RoomEntryB0); t0 = (s32)((u32)(id * SCD_ROOM_OMODEL_ENTRY_SIZE) + RE2_PTR_ADDR(base)); }
    if (RE2_PTR(RoomEntryB0, t0)->md1_valid != 0) {
        omodel_init_slot(id, RE2_PTR(RoomEntryB0, t0)->md1_header);
    } else {
        om->be_flg = 0;
    }
    gte_rot_matrix_yxz(&om->rot_x, om->local_mtx);
    gte_comp_matrix_asm(RE2_PTR_GET(om->parent_mtx, void), om->local_mtx, om->world_mtx);
    t0 = cmd->anim_flags;
    t1 = cmd->anim_param_a;
    t2 = cmd->anim_param_b;
    if (t0 & SCD_OM_TEX_ANIM_MASK) {
        ScdOmodelTexAnimEntry *e = &((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->entries[((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count];
        e->anim_flags = t0;
        e->anim_param_a = t1;
        e->anim_param_b = t2;
        e->anim_step = 0;
        RE2_PTR_SET(e->omodel, Omodel368, om);
        RE2_PTR_SET(om->tex_anim_entry, void, e);
        ((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count++;
    } else {
        RE2_PTR_SET(om->tex_anim_entry, void, NULL);
    }
    omodel_update_bounds(om);
    RE2_PTR_SET(thread->pc, ScriptCmd26, cmd + 1);
    return 1;
}

s32 scd_op_super_set(Re2ScdThread *thread) {

    ScdSuperSetCmd *t0 = RE2_PTR_GET(thread->pc, ScdSuperSetCmd);
    Re2OmodelWork *a3 = RE2_PTR_GET(thread->target_actor, Re2OmodelWork);
    ScdGameState *g = ((ScdGameState *)g_game_state);
    u32 a1 = t0->parent_spec;
    u32 a2 = t0->part_spec;
    Re2Actor *act;
    s32 x, y;

    switch (a1 & SCD_PARENT_KIND_MASK) {
    case SCD_PARENT_WORLD:
        RE2_PTR_SET(a3->model_data, void, (void *)&k_gte_identity_mtx);
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & SCD_SUPER_PART_FLAG) {
            act = (Re2Actor *)g->player_actor_raw;
            RE2_PTR_SET(a3->model_data, void, RE2_PTR_GET(act->parts, Re2PartsWork)[a2 & BIT_MASK_7].world_mtx);
        } else {
            RE2_PTR_SET(a3->model_data, void, ((Re2Actor *)g->player_actor_raw)->root_mtx);
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & SCD_SUPER_PART_FLAG) {
            act = RE2_PTR_GET(g->enemy_ptrs[a1 - SCD_PARENT_ENEMY], Re2Actor);
            RE2_PTR_SET(a3->model_data, void, RE2_PTR_GET(act->parts, Re2PartsWork)[a2 & BIT_MASK_7].world_mtx);
        } else {
            RE2_PTR_SET(a3->model_data, void, RE2_PTR_GET(g->enemy_ptrs[a1 - SCD_PARENT_ENEMY], Re2Actor)->root_mtx);
        }
        break;
    case SCD_PARENT_OMODEL:
        RE2_PTR_SET(a3->model_data, void, g->omodels[a1 - SCD_PARENT_OMODEL].world_mtx_44);
        break;
    }
    x = t0->pos_x;
    y = t0->pos_y;
    a1 = t0->pos_z;
    a3->pos_x = x;
    a3->pos_y = y;
    a3->pos_z = a1;
    x = t0->rot_x;
    y = t0->rot_y;
    a1 = t0->rot_z;
    a3->rot_x = x;
    a3->yaw = y;
    a3->rot_z = a1;
    RE2_PTR_SET(thread->pc, ScdSuperSetCmd, t0 + 1);
    return 1;
}

s32 scd_op_super_on(Re2ScdThread *thread) {

    Re2Matrix m1;
    Re2Matrix m2;
    Re2SVec sv;
    Re2SVec v;
    Re2Matrix *mp;
    ScdSuperSetCmd *cmd;
    Re2Actor *ent;
    Re2SVec *svp;
    u32 a1, a2;

    cmd = RE2_PTR_GET(thread->pc, ScdSuperSetCmd);
    a1 = cmd->parent_spec;
    a2 = cmd->part_spec;
    switch (a1 & SCD_PARENT_KIND_MASK) {
    case SCD_PARENT_WORLD:
        mp = &k_gte_identity_mtx;
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & SCD_SUPER_PART_FLAG) {
            ent = &g_player_actor;
            mp = (Re2Matrix *)RE2_PTR_GET(ent->parts, Re2PartsWork)[a2 & BIT_MASK_7].world_mtx;
        } else {
            mp = (Re2Matrix *)g_player_actor.root_mtx;
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & SCD_SUPER_PART_FLAG) {
            ent = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[a1 - SCD_PARENT_ENEMY], Re2Actor);
            mp = (Re2Matrix *)RE2_PTR_GET(ent->parts, Re2PartsWork)[a2 & BIT_MASK_7].world_mtx;
        } else {
            mp = (Re2Matrix *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[a1 - SCD_PARENT_ENEMY], Re2Actor)->root_mtx;
        }
        break;
    case SCD_PARENT_OMODEL:
        mp = (Re2Matrix *)((Re2OmodelWork *)g_omodel_array)[a1 - SCD_PARENT_OMODEL].world_mtx_44;
        break;
    }
    svp = &sv;
    {
        s32 x = cmd->pos_x;
        s32 y = cmd->pos_y;
        s32 z = cmd->pos_z;
        m1.t[0] = x;
        m1.t[1] = y;
        m1.t[2] = z;
        x = cmd->rot_x;
        y = cmd->rot_y;
        z = cmd->rot_z;
        sv.vx = x;
        sv.vy = y;
        sv.vz = z;
    }
    gte_rot_matrix_yxz(svp, &m1);
    gte_comp_matrix_asm(mp, &m1, &m2);
    ent = RE2_PTR_GET(thread->target_actor, Re2Actor);
    ent->pos_x.w = m2.t[0];
    ent->pos_y.w = m2.t[1];
    ent->pos_z.w = m2.t[2];
    sv.vx = SCD_SUPER_UNIT_VEC_X;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&m2, svp, &v);
    wpn_vec_to_yaw_pitch(&v, svp);
    ent->rot_x = sv.vx;
    {
        s16 ry = sv.vy;
        s16 z0;
        s16 rz;
        ScdSuperSetCmd *npc;
        ent->rot_y.s = ry;
        z0 = sv.vz;
        if ((RE2_PTR_ADDR(svp) << 1) & 1U) { ent->rot_x = z0; ent->rot_y.s = ry; ent->rot_x = ry; ent->rot_z = ry; }
        rz = z0 + ANGLE_90;
        ent->rot_z = rz;
        if ((RE2_PTR_ADDR(ent) << 1) & 1U) { ent->rot_z = rz; ent->rot_y.s = ry; ent->rot_x = ry; ent->rot_z = ry; }
        npc = cmd + 1;
        RE2_PTR_SET(thread->pc, ScdSuperSetCmd, npc);
        if ((RE2_PTR_ADDR(cmd) << 1) & 1U) { ent->rot_y.s = ry; ent->rot_x = ry; ent->rot_z = ry; RE2_PTR_SET(thread->pc, ScdSuperSetCmd, npc); }
    }
    return 1;
}

s32 scd_op_super_reset(Re2ScdThread *thread) {

    ScdSuperResetCmd *cmd;
    ScdActorWork *actor;
    s32 a, b, c;

    actor = RE2_PTR_GET(thread->target_actor, ScdActorWork);
    cmd = RE2_PTR_GET(thread->pc, ScdSuperResetCmd);
    RE2_PTR_SET(actor->super_mtx, s32, (s32 *)&k_gte_identity_mtx);
    actor->pos_x = actor->old_pos_x;
    actor->pos_y = actor->old_pos_y;
    actor->pos_z = actor->old_pos_z;
    a = cmd->rot_x;
    b = cmd->rot_y;
    c = cmd->rot_z;
    actor->cdir_x = a;
    actor->cdir_y = b;
    actor->cdir_z = c;
    RE2_PTR_SET(thread->pc, ScdSuperResetCmd, cmd + 1);
    return 1;
}

s32 scd_op_work_set(ScdThreadWork *thread) {

    s32 *z = thread->speed.regs;
    u8 *p;
    s32 cmd;
    s32 id;

    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;

    p = RE2_PTR_GET(thread->pc.ptr, u8);
    cmd = p[1];
    id = ((s8 *)p)[2];
    RE2_PTR_SET(thread->pc.ptr, u8, p + 3);

    switch (cmd) {
    case SCD_WORK_PLAYER:
        RE2_PTR_SET(thread->target_actor.p, void, RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[0], void));
        break;
    case SCD_WORK_PARTNER:
        RE2_PTR_SET(thread->target_actor.p, void, RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void));
        break;
    case SCD_WORK_ENEMY:
        RE2_PTR_SET(thread->target_actor.p, void, RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[id + 2], void));
        break;
    case SCD_WORK_OMODEL:
        RE2_PTR_SET(thread->target_actor.p, void, &((Re2OmodelWork *)g_omodel_array)[id]);
        break;
    case SCD_WORK_DOORTRANS:
        RE2_PTR_SET(thread->target_actor.p, void, RE2_PTR_GET(g_doortrans_obj_ptrs[id], void));
        break;
    }
    return 1;
}

s32 scd_op_parts_set(Re2ScdThread *thread) {

    s8 field_kind;
    u16 value;
    ScdPartsSetCmd *cmd;
    ScdPartSlot *part;

    cmd = RE2_PTR_GET(thread->pc, ScdPartsSetCmd);
    field_kind = cmd->field_kind;
    value = cmd->value;
    part = &RE2_PTR_GET(RE2_PTR_GET(thread->target_actor, Re2Actor)->parts, ScdPartSlot)[cmd->part_idx];
    switch (field_kind) {
    case SCD_PART_FIELD_BE_FLAG_LO:
        part->be_flag_lo = value;
        break;
    case SCD_PART_FIELD_BE_FLAG_HI:
        part->be_flag_hi = value;
        break;
    case SCD_PART_FIELD_COLOR_RG:
        part->color_rg = value;
        part->color_rg_swapped = camutil_bswap16((s16) value);
        break;
    case SCD_PART_FIELD_COLOR_B:
        part->color_b = (s8) value;
        part->color_b_copy = (s8) value;
        break;
    case SCD_PART_FIELD_ROT_X:
        part->rot_x = value;
        break;
    case SCD_PART_FIELD_ROT_Y:
        part->rot_y = value;
        break;
    case SCD_PART_FIELD_ROT_Z:
        part->rot_z = value;
        break;
    }
    RE2_PTR_ADD(thread->pc, u8, sizeof(ScdPartsSetCmd));
    return 1;
}

s32 scd_op_speed_set(ScdThreadWork *thread) {
    ScdSpeedSetCmd *p = RE2_PTR_GET(thread->pc.ptr, ScdSpeedSetCmd);
    u32 idx = p->reg_idx;
    u16 val = p->value;
    RE2_PTR_SET(thread->pc.ptr, u8, (u8 *)(p + 1));
    idx[thread->speed.words] = val;
    return 1;
}

s32 scd_op_add_speed(ScdThreadWork *thread) {
    s32 dx = thread->speed.s.spd_x;
    Re2Actor *sub = RE2_PTR_GET(thread->target_actor.p, Re2Actor);
    s32 dy = thread->speed.s.spd_y;
    s32 dz = thread->speed.s.spd_z;
    s32 rx, ry, rz;

    sub->pos_x.w += dx;
    sub->pos_y.w += dy;
    sub->pos_z.w += dz;
    rx = thread->speed.s.rot_spd_x;
    ry = thread->speed.s.rot_spd_y;
    rz = thread->speed.s.rot_spd_z;
    sub->rot_x += rx;
    sub->rot_y.u += ry;
    sub->rot_z += rz;
    thread->pc.raw++;
    return 1;
}

s32 scd_op_add_aspeed(Re2ScdThread *thread) {
    thread->spd_x += thread->acc_x;
    thread->spd_y += thread->acc_y;
    thread->spd_z += thread->acc_z;
    thread->rot_spd_x += thread->rot_acc_x;
    thread->rot_spd_y += thread->rot_acc_y;
    thread->rot_spd_z += thread->rot_acc_z;
    RE2_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_pos_set(Re2ScdThread *thread) {
    ScdPosSetCmd *a = RE2_PTR_GET(thread->pc, ScdPosSetCmd);
    Re2Actor *b = RE2_PTR_GET(thread->target_actor, Re2Actor);
    s32 x = a->pos_x;
    s32 y = a->pos_y;
    s32 z = a->pos_z;

    b->pos_x.w = x;
    b->pos_y.w = y;
    b->pos_z.w = z;
    RE2_PTR_SET(thread->pc, ScdPosSetCmd, a + 1);
    return 1;
}

s32 scd_op_dir_set(Re2ScdThread *thread) {
    ScdDirSetCmd *cmd = RE2_PTR_GET(thread->pc, ScdDirSetCmd);
    Re2Actor *dst = RE2_PTR_GET(thread->target_actor, Re2Actor);
    s32 x = cmd->rot_x;
    s32 y = cmd->rot_y;
    s32 z = cmd->rot_z;
    dst->rot_x = x;
    dst->rot_y.s = y;
    dst->rot_z = z;
    RE2_PTR_SET(thread->pc, ScdDirSetCmd, cmd + 1);
    return 1;
}

s32 scd_op_member_set(Re2ScdThread *thread) {
    ScdMemberSetCmd *cmd;

    cmd = RE2_PTR_GET(thread->pc, ScdMemberSetCmd);
    scd_write_actor_member(RE2_PTR_GET(thread->target_actor, u8), cmd->member_id, cmd->value);
    RE2_PTR_ADD(thread->pc, u8, sizeof(ScdMemberSetCmd));
    return 1;
}

s32 scd_op_member_set2(Re2ScdThread *thread) {

    u8 *p = RE2_PTR_GET(thread->pc, u8);
    scd_write_actor_member(RE2_PTR_GET(thread->target_actor, u8), p[1], g_scd_work_vars[p[2]]);
    RE2_PTR_ADD(thread->pc, u8, 3);
    return 1;
}

void scd_write_actor_member(u8 *actor_raw, s32 member_id, s32 value) {
    ScdActorWork *actor = (ScdActorWork *)actor_raw;

    switch (member_id) {
    case SCD_MEM_BE_FLAG_HI:
        actor->be_flag_hi = value;
        break;
    case SCD_MEM_BE_FLAG_LO:
        actor->be_flag_lo = value;
        break;
    case SCD_MEM_ROUTINE_0:
        actor->routine_0 = value;
        break;
    case SCD_MEM_ROUTINE_1:
        actor->routine_1 = value;
        break;
    case SCD_MEM_ROUTINE_2:
        actor->routine_2 = value;
        break;
    case SCD_MEM_ROUTINE_3:
        actor->routine_3 = value;
        break;
    case SCD_MEM_ID:
        actor->id = value;
        break;
    case SCD_MEM_MODEL_TYPE:
        actor->model_type = value;
        break;
    case SCD_MEM_TYPE:
        actor->type = value;
        break;
    case SCD_MEM_OBJ_NO:
        actor->obj_no = value;
        break;
    case SCD_MEM_STATUS_FLG:
        actor->status_flag = value;
        break;
    case SCD_MEM_POS_X:
        actor->pos_x = value;
        break;
    case SCD_MEM_POS_Y:
        actor->pos_y = value;
        break;
    case SCD_MEM_POS_Z:
        actor->pos_z = value;
        break;
    case SCD_MEM_CDIR_X:
        actor->cdir_x = value;
        break;
    case SCD_MEM_CDIR_Y:
        actor->cdir_y = value;
        break;
    case SCD_MEM_CDIR_Z:
        actor->cdir_z = value;
        break;
    case SCD_MEM_FLOOR_NO:
        actor->floor_no = value;
        break;
    case SCD_MEM_LIFE:
        actor->life = value;
        break;
    case SCD_MEM_NECK_POS_Y:
        actor->neck_pos_y = value;
        break;
    case SCD_MEM_TARGET_X:
        actor->target_x = value;
        break;
    case SCD_MEM_TARGET_Z:
        actor->target_z = value;
        break;
    case SCD_MEM_NECK_ANGLE:
        actor->neck_angle = value;
        break;
    case SCD_MEM_FREE_0:
        actor->free_0 = value;
        break;
    case SCD_MEM_FREE_1:
        actor->free_1 = value;
        break;
    case SCD_MEM_FREE_2:
        actor->free_2 = value;
        break;
    case SCD_MEM_FREE_3:
        actor->free_3 = value;
        break;
    case SCD_MEM_SPEED_X_B:
        actor->speed_x.byte_val = value;
        break;
    case SCD_MEM_SPEED_X_H:
        actor->speed_x.half_val = value;
        break;
    case SCD_MEM_SPEED_Y:
        actor->speed_y = value;
        break;
    case SCD_MEM_SPEED_Z:
        actor->speed_z = value;
        break;
    case SCD_MEM_MOVE_NO:
        actor->move_no = value;
        break;
    case SCD_MEM_COL_OFS_X:
        actor->col_ofs_x = value;
        break;
    case SCD_MEM_COL_OFS_Y:
        actor->col_ofs_y = value;
        break;
    case SCD_MEM_COL_OFS_Z:
        actor->col_ofs_z = value;
        break;
    case SCD_MEM_COL_SIZE_X:
        actor->col_size_x = value;
        break;
    case SCD_MEM_COL_SIZE_Y:
        actor->col_size_y = value;
        break;
    case SCD_MEM_COL_SIZE_Z:
        actor->col_size_z = value;
        break;
    case SCD_MEM_WATER_LVL:
        actor->water_level = value;
        break;
    case SCD_MEM_DEST_X:
        actor->dest_x = value;
        break;
    case SCD_MEM_DEST_Z:
        actor->dest_z = value;
        break;
    case SCD_MEM_EXTRA_0:
        actor->extra_0 = value;
        break;
    case SCD_MEM_EXTRA_1:
        actor->extra_1 = value;
        break;
    case SCD_MEM_DAMAGE_CNT:
        actor->damage_cnt = value;
        break;
    }
}

s32 scd_op_member_copy(Re2ScdThread *thread) {

    s8 *p;
    s32 idx;
    s32 a1;

    p = (s8 *)RE2_PTR_GET(thread->pc, u8);
    idx = p[1];
    a1 = p[2];
    p += 3;
    RE2_PTR_SET(thread->pc, u8, (u8 *)p);
    g_scd_work_vars[idx] = scd_read_actor_member(RE2_PTR_GET(thread->target_actor, u8), a1);
    return 1;
}

s32 scd_op_member_cmp(Re2ScdThread *thread) {
    ScdMemberCmpCmd *cmd = RE2_PTR_GET(thread->pc, ScdMemberCmpCmd);
    u32 op = cmd->member_and_op;
    s32 val = cmd->imm;
    s32 lhs;

    RE2_PTR_SET(thread->pc, ScdMemberCmpCmd, cmd + 1);
    lhs = scd_read_actor_member(RE2_PTR_GET(thread->target_actor, u8), op >> 8);
    switch (op & BYTE_MASK) {
    case SCD_CMP_EQ:
        return lhs == val;
    case SCD_CMP_GT:
        return lhs > val;
    case SCD_CMP_GE:
        return lhs >= val;
    case SCD_CMP_LT:
        return lhs < val;
    case SCD_CMP_LE:
        return lhs <= val;
    case SCD_CMP_NE:
        return lhs != val;
    case SCD_CMP_AND:
        return (lhs & val) != 0;
    }
}

s32 scd_read_actor_member(u8 *actor_raw, s32 member_id) {
    ScdActorWork *actor = (ScdActorWork *)actor_raw;

    switch (member_id) {
    case SCD_MEM_BE_FLAG_HI:
        return actor->be_flag_hi;
    case SCD_MEM_BE_FLAG_LO:
        return actor->be_flag_lo;
    case SCD_MEM_ROUTINE_0:
        return actor->routine_0;
    case SCD_MEM_ROUTINE_1:
        return actor->routine_1;
    case SCD_MEM_ROUTINE_2:
        return actor->routine_2;
    case SCD_MEM_ROUTINE_3:
        return actor->routine_3;
    case SCD_MEM_ID:
        return actor->id;
    case SCD_MEM_MODEL_TYPE:
        return actor->model_type;
    case SCD_MEM_TYPE:
        return actor->type;
    case SCD_MEM_OBJ_NO:
        return actor->obj_no;
    case SCD_MEM_STATUS_FLG:
        return actor->status_flag;
    case SCD_MEM_POS_X:
        return actor->pos_x;
    case SCD_MEM_POS_Y:
        return actor->pos_y;
    case SCD_MEM_POS_Z:
        return actor->pos_z;
    case SCD_MEM_CDIR_X:
        return actor->cdir_x;
    case SCD_MEM_CDIR_Y:
        return actor->cdir_y;
    case SCD_MEM_CDIR_Z:
        return actor->cdir_z;
    case SCD_MEM_FLOOR_NO:
        return actor->floor_no;
    case SCD_MEM_LIFE:
        return actor->life;
    case SCD_MEM_NECK_POS_Y:
        return actor->neck_pos_y;
    case SCD_MEM_TARGET_X:
        return actor->target_x;
    case SCD_MEM_TARGET_Z:
        return actor->target_z;
    case SCD_MEM_NECK_ANGLE:
        return actor->neck_angle;
    case SCD_MEM_FREE_0:
        return actor->free_0;
    case SCD_MEM_FREE_1:
        return actor->free_1;
    case SCD_MEM_FREE_2:
        return actor->free_2;
    case SCD_MEM_FREE_3:
        return actor->free_3;
    case SCD_MEM_SPEED_X_B:
        return actor->speed_x.byte_val;
    case SCD_MEM_SPEED_X_H:
        return actor->speed_x.half_val;
    case SCD_MEM_SPEED_Y:
        return actor->speed_y;
    case SCD_MEM_SPEED_Z:
        return actor->speed_z;
    case SCD_MEM_MOVE_NO:
        return actor->move_no;
    case SCD_MEM_COL_OFS_X:
        return actor->col_ofs_x;
    case SCD_MEM_COL_OFS_Y:
        return actor->col_ofs_y;
    case SCD_MEM_COL_OFS_Z:
        return actor->col_ofs_z;
    case SCD_MEM_COL_SIZE_X:
        return actor->col_size_x;
    case SCD_MEM_COL_SIZE_Y:
        return actor->col_size_y;
    case SCD_MEM_COL_SIZE_Z:
        return actor->col_size_z;
    case SCD_MEM_WATER_LVL:
        return actor->water_level;
    case SCD_MEM_DEST_X:
        return actor->dest_x;
    case SCD_MEM_DEST_Z:
        return actor->dest_z;
    case SCD_MEM_EXTRA_0:
        return actor->extra_0;
    case SCD_MEM_EXTRA_1:
        return actor->extra_1;
    case SCD_MEM_DAMAGE_CNT:
        return actor->damage_cnt;
    }
}

s32 scd_op_member_calc(Re2ScdThread *thread) {
    ScdMemberCalcCmd *cmd = (ScdMemberCalcCmd *)RE2_PTR_GET(thread->pc, u8);
    u32 v1 = cmd->op_and_member;
    s32 v2 = cmd->imm;

    scd_apply_alu_op(v1 >> 8, scd_get_actor_member_ptr(RE2_PTR_GET(thread->target_actor, u8), v1 & BYTE_MASK), v2);
    RE2_PTR_ADD(thread->pc, u8, 6);
    return 1;
}

s32 scd_op_member_calc2(Re2ScdThread *thread) {

    u16 *tmp = (u16 *)scd_get_actor_member_ptr(RE2_PTR_GET(thread->target_actor, u8), RE2_PTR_GET(thread->pc, u8)[2]);
    scd_apply_alu_op(RE2_PTR_GET(thread->pc, u8)[1], tmp, g_scd_work_vars[RE2_PTR_GET(thread->pc, u8)[3]]);
    RE2_PTR_ADD(thread->pc, u8, 4);
    return 1;
}

void *scd_get_actor_member_ptr(u8 *actor_raw, s32 member_id) {
    ScdActorWork *actor = (ScdActorWork *)actor_raw;

    switch (member_id) {
    case SCD_MEM_BE_FLAG_HI:
        return &actor->be_flag_hi;
    case SCD_MEM_BE_FLAG_LO:
        return &actor->be_flag_lo;
    case SCD_MEM_ROUTINE_0:
        g_scd_member_is_u8_flag++;
        return &actor->routine_0;
    case SCD_MEM_ROUTINE_1:
        g_scd_member_is_u8_flag++;
        return &actor->routine_1;
    case SCD_MEM_ROUTINE_2:
        g_scd_member_is_u8_flag++;
        return &actor->routine_2;
    case SCD_MEM_ROUTINE_3:
        g_scd_member_is_u8_flag++;
        return &actor->routine_3;
    case SCD_MEM_ID:
        g_scd_member_is_u8_flag++;
        return &actor->id;
    case SCD_MEM_MODEL_TYPE:
        return &actor->model_type;
    case SCD_MEM_TYPE:
        g_scd_member_is_u8_flag++;
        return &actor->type;
    case SCD_MEM_OBJ_NO:
        g_scd_member_is_u8_flag++;
        return &actor->obj_no;
    case SCD_MEM_STATUS_FLG:
        return &actor->status_flag;
    case SCD_MEM_POS_X:
        return &actor->pos_x;
    case SCD_MEM_POS_Y:
        return &actor->pos_y;
    case SCD_MEM_POS_Z:
        return &actor->pos_z;
    case SCD_MEM_CDIR_X:
        return &actor->cdir_x;
    case SCD_MEM_CDIR_Y:
        return &actor->cdir_y;
    case SCD_MEM_CDIR_Z:
        return &actor->cdir_z;
    case SCD_MEM_FLOOR_NO:
        return &actor->floor_no;
    case SCD_MEM_LIFE:
        return &actor->life;
    case SCD_MEM_NECK_POS_Y:
        return &actor->neck_pos_y;
    case SCD_MEM_TARGET_X:
        return &actor->target_x;
    case SCD_MEM_TARGET_Z:
        return &actor->target_z;
    case SCD_MEM_NECK_ANGLE:
        return &actor->neck_angle;
    case SCD_MEM_FREE_0:
        return &actor->free_0;
    case SCD_MEM_FREE_1:
        return &actor->free_1;
    case SCD_MEM_FREE_2:
        return &actor->free_2;
    case SCD_MEM_FREE_3:
        return &actor->free_3;
    case SCD_MEM_SPEED_X_B:
        g_scd_member_is_u8_flag++;
        return &actor->speed_x.byte_val;
    case SCD_MEM_SPEED_X_H:
        return &actor->speed_x.half_val;
    case SCD_MEM_SPEED_Y:
        return &actor->speed_y;
    case SCD_MEM_SPEED_Z:
        return &actor->speed_z;
    case SCD_MEM_MOVE_NO:
        g_scd_member_is_u8_flag++;
        return &actor->move_no;
    case SCD_MEM_COL_OFS_X:
        return &actor->col_ofs_x;
    case SCD_MEM_COL_OFS_Y:
        return &actor->col_ofs_y;
    case SCD_MEM_COL_OFS_Z:
        return &actor->col_ofs_z;
    case SCD_MEM_COL_SIZE_X:
        return &actor->col_size_x;
    case SCD_MEM_COL_SIZE_Y:
        return &actor->col_size_y;
    case SCD_MEM_COL_SIZE_Z:
        return &actor->col_size_z;
    case SCD_MEM_WATER_LVL:
        return &actor->water_level;
    case SCD_MEM_DEST_X:
        return &actor->dest_x;
    case SCD_MEM_DEST_Z:
        return &actor->dest_z;
    case SCD_MEM_EXTRA_0:
        return &actor->extra_0;
    case SCD_MEM_EXTRA_1:
        return &actor->extra_1;
    case SCD_MEM_DAMAGE_CNT:
        g_scd_member_is_u8_flag++;
        return &actor->damage_cnt;
    }
}

s32 scd_op_dir_ck(Re2ScdThread *thread) {
    ScdDirCkCmd *cmd;

    cmd = (ScdDirCkCmd *)RE2_PTR_ADD(thread->pc, u8, sizeof(ScdDirCkCmd));
    return actor_calc_turn_step_xz(RE2_PTR_GET(thread->target_actor, void), cmd[-1].target_x, cmd[-1].target_z, cmd[-1].cone_half) == 0;
}

#define RAND_ROUND(out, scale, bias) \
    { \
        f32 v, av, frac; \
        g_lcg_rng_seed = g_lcg_rng_seed * SCD_LCG_MULT + SCD_LCG_INC; \
        v = (f32)((((f64)(((g_lcg_rng_seed >> 16) & S16_MAX_VAL) % S16_MAX_VAL) / 32767.0) * (scale)) + (bias)); \
        frac = av = (v < 0.0f) ? -v : v; \
        frac = frac - (f32)(s32)av; \
        if ((f64)frac > 0.5) { \
            if ((f64)v > 0.0) { \
                v = (f32)((f64)v + (1.0 - (f64)frac)); \
            } else { \
                v = v - frac; \
            } \
        } else if ((f64)v >= 0.0) { \
            v = v - frac; \
        } else { \
            v = (f32)((f64)v - (1.0 - (f64)frac)); \
        } \
        (out) = v; \
    }
void scd_randomize_room_items(void) {

    s32 saved_rng;
    s32 idx;
    s32 r_idx;
    u32 count;
    u32 total;
    u32 char_idx;

    if (((ScdGameState *)g_game_state)->stage_room.s == 0 || ((ScdGameState *)g_game_state)->stage_room.w == SCD_STAGE_ROOM_INTRO_SKIP) {
        return;
    }
    if (((Re2GameState *)g_game_state)->player_char_id == SCD_RAND_SKIP_CHAR_HUNK || ((Re2GameState *)g_game_state)->player_char_id == SCD_RAND_SKIP_CHAR_TOFU) {
        g_scd_rand_last_char_id = ((Re2GameState *)g_game_state)->player_char_id;
        return;
    }
    if (g_scd_rand_last_char_id == SCD_RAND_SKIP_CHAR_HUNK || g_scd_rand_last_char_id == SCD_RAND_SKIP_CHAR_TOFU) {
        g_scd_rand_last_char_id = ((Re2GameState *)g_game_state)->player_char_id;
        return;
    }

    idx = 0;
    count = 0;
    saved_rng = g_lcg_rng_seed;
    total = ((ScdGameState *)g_game_state)->aot_count;
    char_idx = ((ScdGameState *)g_game_state)->event_flags >> 31;
    g_scd_rand_last_char_id = ((Re2GameState *)g_game_state)->player_char_id;

    while (1) {
        Re2AotEntry *item;
        u8 *entry = NULL;

        if (count >= total) {
            break;
        }
        item = RE2_PTR_GET(((ScdGameState *)g_game_state)->aot_ptrs[idx++], Re2AotEntry);

        if (item == NULL) {
            continue;
        }
        do { count++; } while (0);
        if (item->aot_sce != 2) {
            continue;
        }

        g_lcg_rng_seed = k_scd_rand_seed_table[((ScdGameState *)g_game_state)->rand_seed_flags >> 4] * item->item_flag_bit * SCD_LCG_MULT + SCD_LCG_INC;

        switch (item->item_id) {
        case SCD_ITEM_BOWGUN_BOLTS:
            RAND_ROUND(item->item_qty, 36.0, 36.0);
            goto pick_ammo;
        case SCD_ITEM_SHOTGUN_SHELLS:
            RAND_ROUND(item->item_qty, 7.0, 7.0);
            goto pick_ammo;
        case SCD_ITEM_HANDGUN_AMMO:
            RAND_ROUND(item->item_qty, 15.0, 15.0);
            goto pick_ammo;
        case SCD_ITEM_MAGNUM_AMMO:
            RAND_ROUND(item->item_qty, 8.0, 8.0);
            goto pick_ammo;
        case SCD_ITEM_FLAME_ROUNDS:
            RAND_ROUND(item->item_qty, 6.0, 6.0);
            goto pick_ammo;
        case SCD_ITEM_GRENADE_ROUNDS:
            RAND_ROUND(item->item_qty, 6.0, 6.0);
        pick_ammo:
            { f32 r; RAND_ROUND(r, 9.0, 0.0); r_idx = (s32)r; entry = RE2_PTR_GET(RE2_PTR_GET(k_scd_rand_item_table_ptrs[char_idx | ((RE2_PTR_ADDR(item) << 1) & 1U)], RandTable)->ammo_tbl, u8) + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == SCD_ITEM_GREEN_HERB) {
                item->item_qty = 1;
            }
            break;
        case SCD_ITEM_FIRST_AID_SPRAY:
        case SCD_ITEM_GREEN_HERB:
        case SCD_ITEM_RED_HERB:
        case SCD_ITEM_BLUE_HERB:
            { f32 r; RAND_ROUND(r, 7.0, 0.0); r_idx = (s32)r; entry = RE2_PTR_GET(RE2_PTR_GET(k_scd_rand_item_table_ptrs[char_idx | ((RE2_PTR_ADDR(item) << 1) & 1U)], RandTable)->herb_tbl, u8) + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == SCD_ITEM_HANDGUN_AMMO) {
                RAND_ROUND(item->item_qty, 15.0, 15.0);
            }
            break;
        default:
            continue;
        }

        if (entry != NULL) {
            u32 slot = item->omodel_id;
            item->item_id = entry[0];
            if (slot < SCD_MAX_OMODELS_U) {
                void *has_obj = RE2_PTR_GET(((ScdGameState *)g_game_state)->omodels[slot].model_hdr, void);
                RoomEntryB0 *base = RE2_PTR_GET(g_rdt_rand_item_omd_buf, RoomEntryB0);
                if (base != NULL && has_obj != NULL) {
                    omodel_init_slot(slot, base[entry[1]].md1_header);
                }
            }
        }
    }

    g_lcg_rng_seed = saved_rng;
}
