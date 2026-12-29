/* game/scd/scd_vm_core.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
    u8 flags;
    s8 active;
    s8 gosub_depth;
    s8 thread_id;
    s8 if_sp;
    u8 pad5[3];
    s8 loop_sp;
    u8 pad9[0x16B];
} ScdThreadInit;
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
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(ScdEnemySeActor)) enemy_list_end;
    u8 pad18290[0x8CDF];
    u8 enemy_se_pair_idx;
} ScdSePairGameState;
typedef struct {
    u8 pad0[0x146C];
    union {
        u32 w;
        struct {
            u8 se_id_a;
            u8 se_id_b;
            u8 se_bank;
            u8 se_pad;
        } b;
    } u;
} ScdSePairVmWork;
typedef struct {
    u8 pad[0x21602];
    s16 scd_prng_val;
} ScdPrngGameState;
typedef struct {
    u8 pad[0x1458];
    u32 prng_state;
} ScdPrngVmWork;
typedef struct {
    s32 be_flg;
    u8 pad4[0x1DD];
    s8 item_glint_flags;
    u8 pad1E2[0x186];
} ScdResetOmodel;
typedef struct {
    u8 pad[2];
    u8 omodel_count;
} ScdResetRoomHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdResetRoomHdr) room_hdr;
    u8 pad1[0x220];
    s32 aot_work_a;
    s32 aot_work_b;
    u8 pad2[0x1DA0];
    ScdResetOmodel omodels[32];
} ScdResetObjGameState;
typedef struct {
    u8 pad0[0x19A64];
    s32 frame_trig_0;
    s32 frame_trig_1;
    s32 frame_trig_2;
    s32 frame_trig_3;
    u8 pad1[0x215C8 - 0x19A74];
    s16 aot_trig_0;
    s16 aot_trig_1;
    s16 aot_trig_2;
    s16 aot_trig_3;
    u8 pad2[0x21654 - 0x215D0];
    s32 frame_trig_flags;
} ScdFrameTrigGameState;
typedef struct {
    u32 flags;
    u8 pad4[6];
    u16 event_id;
    u8 padC[0x35C];
} ScdEventActorSlot;
typedef struct {
    u8 pad0[2];
    u8 count;
} ScdEventRoomHdr;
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
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    u8 if_sp[4];
    u8 pad8[0x14];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x120];
    F5_PTR_CELL(F5_PTR_CELL(u8)) if_sp_ptr;
} ScdIfThread;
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
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSaveCmd) pc;
} ScdSaveThread;
typedef struct {
    u8 op;
    u8 pad;
    u8 param_a;
    u8 msg_id;
    u16 flag_hi;
} ScdMessageCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdMessageCmd) pc;
} ScdMessageCmdThread;
typedef struct {
    u8 op;
    u8 pad;
    s8 part_idx;
    s8 field_kind;
    u16 value;
} ScdPartsSetCmd;
typedef struct {
    u16 be_flag_hi;
    u16 be_flag_lo;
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
    u8 pad0[0x234];
    F5_PTR_CELL(ScdPartSlot) parts;
} ScdPartsActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPartsSetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPartsActor) target_actor;
} ScdPartsSetThread;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x138];
    u16 spd_x;
    u16 spd_y;
    u16 spd_z;
    u16 rot_spd_x;
    u16 rot_spd_y;
    u16 rot_spd_z;
    u16 acc_x;
    u16 acc_y;
    u16 acc_z;
    u16 rot_acc_x;
    u16 rot_acc_y;
    u16 rot_acc_z;
} ScdAddAspeedThread;
typedef struct {
    u8 op;
    u8 member_id;
    s16 value;
} ScdMemberSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdMemberSetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(u8) target_actor;
} ScdMemberSetThread;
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
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdDirCkCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(void) target_actor;
} ScdDirCkThread;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdEventRoomHdr) room_hdr;
    u8 pad1[0xC];
    F5_PTR_CELL(F5_PTR_CELL(ScdEventActorSlot)) enemy_list_end;
} ScdEventIdGameState;
typedef struct {
    u8 flags;
    s8 active;
    s8 gosub_depth;
    u8 thread_id;
    s8 if_sp;
    u8 pad05[3];
    s8 loop_sp;
    u8 pad09[0x174 - 9];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[8];
    s32 saved_enemy_ptr;
    u8 pad1464[2];
    u8 bgm_slot_0;
    u8 bgm_slot_1;
    u8 bgm_slot_2;
    s8 se_slot_0;
    s8 se_slot_1;
    s8 se_slot_2;
    s8 enemy_se_id_a;
    s8 enemy_se_id_b;
    u8 enemy_se_bank;
} ScdRoomResetVmWork;
typedef struct {
    u8 pad0[0x19A5C];
    s32 event_flags;
    u8 pad19A60[0x18];
    s16 scd_timer_a;
    s16 scd_timer_b;
    u8 pad19A7C[4];
    s32 player_be_flg;
    u8 pad19A84[0x1A6];
    u16 pl_weapon_id;
    u8 pad19C2C[0x114];
    s32 active_enemy_ptr;
    u8 pad19D44[0x78C6];
    s16 scd_var_a;
    s16 scd_var_b;
    u8 pad2160E[0x42];
    s32 scd_room_flags;
} ScdRoomResetGameState;
typedef struct {
    s8 flags;
    s8 active;
    s8 gosub_depth;
    s8 thread_id;
    s8 if_sp;
    u8 pad0[3];
    s8 loop_sp;
    u8 pad1[0x13];
    F5_PTR_CELL(u8) pc;
    u8 pad2[0xA0];
    u8 if_stack[4][0x20];
    F5_PTR_CELL(u8) if_sp_ptr;
} ScdLoadThreadCtx;
typedef struct {
    u8 flags; u8 active; u8 gosub_depth; u8 pad3[0x155];
    s32 speed_regs[6]; u8 pad170[4];
} ScdSpawnThreadSlot;
typedef struct {
    ScdSpawnThreadSlot slots[14]; u8 pad[0xC]; u8 sub_mode;
} ScdSpawnVmWork;
typedef struct {
    u8 flags;
    u8 pad[27];
} ScdOmodelAnimElem;
typedef struct {
    ScdOmodelAnimElem arr[30];
    u8 pad[2];
    u8 cnt;
} ScdOmodelAnimTable;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[2];
    u8 count;
} ScdGlintRoomHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdGlintRoomHdr) room_hdr;
} ScdGlintGameState;
typedef struct {
    s32 be_flg;
    u8 pad04[0x10];
    s32 world_mtx[3];
    u8 pad20[0x1C1];
    u8 item_glint_flags;
    u8 pad1E2[0x186];
} ScdGlintOmodel;
typedef struct {
    u8 pad[0x19A5C];
    s32 event_flags;
} ScdFadeTrigGameState;
typedef struct {
    u8 pad[0x48];
    s32 init_script_ptr;
    s32 main_script_ptr;
} ScdRoomScriptHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdRoomScriptHdr) room_hdr;
} ScdInitRunGameState;
typedef struct {
    u8 pad[0x145C];
    s32 script_base_ptr;
    u8 pad2[4];
    s8 sub_mode;
} ScdInitRunVmWork;
typedef struct {
    u8 pad[0x4C];
    s32 main_script_ptr;
} ScdMainScriptHdr;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdMainScriptHdr) room_hdr;
    u8 pad1[0x17E0];
    u32 scenario_flags;
} ScdMainRunGameState;
typedef struct {
    u8 pad0[0x145C];
    s32 script_base_ptr;
    u8 pad1[4];
    s8 sub_mode;
} ScdMainRunVmWork;
typedef struct ScdExecThread {
    u8 flags;
    u8 active;
    s8 gosub_depth;
    u8 thread_id;
    s8 if_sp[0x18];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x120];
    F5_PTR_CELL(F5_PTR_CELL(u8)) if_sp_ptr;
    u8 pad144[0x30];
} ScdExecThread;
typedef struct {
    u8 pad0[1];
    s8 active;
    s8 gosub_depth;
    u8 pad1[1];
    s8 if_sp[0x1C - 4];
    s32 pc;
    u8 pad2[0xC0 - 0x20];
    u8 if_stack[0x140 - 0xC0];
    F5_PTR_CELL(void) if_sp_ptr;
    s32 ret_pc[8];
} ScdEvtEndThread;
typedef struct {
    u8 flags;
    u8 active;
    u8 pad[0x172];
} ScdEvtKillThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad1[5];
    s8 loop_sp[4];
    u8 pad2[0x10];
    F5_PTR_CELL(u8) pc;
    u8 pad3[0x80];
    u16 loop_cnt[4][4];
} ScdSleepThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad1[5];
    u8 loop_sp[4];
    u8 pad2[0x10];
    F5_PTR_CELL(u8) pc;
} ScdWsleepThread;
typedef struct {
    u8 pad[0x19A5C];
    s32 event_flags;
} ScdEventFlagGameState;
typedef struct {
    u8 pad[0xD00C];
    u8 msg_flags;
} ScdMsgWorkView;
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 if_sp[4]; s8 loop_sp[4]; u8 saved_if_sp[4][4];
    F5_PTR_CELL(u8) pc; F5_PTR_CELL(u8) loop_start[4][4]; F5_PTR_CELL(u8) loop_end[4][4]; u16 loop_cnt[4][4];
} ScdForThread;
typedef struct { u8 op, pad; s16 end_ofs; s16 count; } ScdForCmd;
typedef struct { u8 op; u8 pad; s16 end_ofs; u8 unused; u8 work_var_idx; } ScriptOp;
typedef struct { u8 pad0[2]; s8 gosub_depth; u8 pad3; u8 if_sp[4]; u8 loop_sp[4]; u8 saved_if_sp[4][4]; F5_PTR_CELL(ScriptOp) pc; F5_PTR_CELL(u8) loop_start[4][4]; F5_PTR_CELL(u8) loop_end[4][4]; u16 loop_cnt[4][4]; } ScdFor2Thread;
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 if_sp[4]; s8 loop_sp[4]; u8 saved_if_sp[4][4];
    F5_PTR_CELL(u8) pc; F5_PTR_CELL(u8) loop_start[4][4]; F5_PTR_CELL(u8) loop_end[4][4]; u16 loop_cnt[4][4];
} ScdWhileThread;
typedef struct { u8 op; u8 cond_len; s16 end_ofs; } ScdWhileCmd;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3[5];
    s8 loop_sp[0x14];
    s32 pc;
    s32 loop_start[4][4];
} ScdEwhileThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    u8 if_sp[4];
    s8 loop_sp[4];
    u8 saved_if_sp[4][4];
    F5_PTR_CELL(u8) pc;
    F5_PTR_CELL(u8) loop_start[4][4];
    F5_PTR_CELL(u8) loop_end[4][4];
} ScdDoThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3[5];
    s8 loop_sp[4];
    u8 padC[0x10];
    F5_PTR_CELL(u8) pc;
    F5_PTR_CELL(u8) loop_start[4][4];
} ScdEdwhileThread;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCondThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    u8 if_sp[4];
    u8 loop_sp[4];
    u8 saved_if_sp[4][4];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x40];
    F5_PTR_CELL(u8) loop_end[4][4];
} ScdSwitchThread;
typedef struct {
    u8 op;
    u8 target_if_sp;
    u8 target_loop_sp;
    s16 rel_ofs;
} ScdGotoCmd;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad1[1];
    u8 if_sp[4];
    u8 loop_sp[4];
    u8 pad2[0x10];
    F5_PTR_CELL(ScdGotoCmd) pc;
    u8 pad3[0xA0];
    s32 if_stack[4][8];
    F5_PTR_CELL(s32) if_sp_ptr;
} ScdGotoThread;
typedef struct {
    u8 raw[0x20];
} ScdIfStackFrame;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    s8 if_sp[4];
    s8 loop_sp[4];
    u8 padC[0x10];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0xA0];
    ScdIfStackFrame if_stack[4];
    F5_PTR_CELL(ScdIfStackFrame) if_sp_ptr;
    F5_PTR_CELL(u8) ret_pc[4];
} ScdGosubThread;
typedef struct {
    u8 pad0[2];
    u8 gosub_depth;
    u8 pad3[1];
    s8 if_sp[0x18];
    s32 pc;
    u8 pad20[0xA0];
    s32 if_stack[4][8];
    F5_PTR_CELL(s32) if_sp_ptr;
    s32 ret_pc[8];
} ScdReturnThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    u8 if_sp[4];
    s8 loop_sp[4];
    u8 saved_if_sp[4][4];
    s32 pc;
    u8 pad20[0x40];
    s32 loop_end[4][4];
} ScdBreakThread;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdWorkCopyThread;
typedef union {
    u16 h;
    u8 b[2];
} ScdWorkVarWord;
typedef struct { u8 pad[0x1C]; F5_PTR_CELL(u8) pc; } ScdCkFlagThread;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdSetFlagThread;
typedef struct { u8 pad00[0x1C]; F5_PTR_CELL(u8) pc; } ScdWork;
typedef struct { u8 op; u8 pad; u16 work_var_and_op; s16 imm; } ScdOp;
typedef struct { u8 pad00[0x1C]; F5_PTR_CELL(ScdOp) pc; } ScdWork2;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCopyThread;
typedef struct {
    u8 op;
    u8 pad;
    u8 alu_op;
    u8 dst_var;
    s16 imm;
} ScdCalcCmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdCalcCmd) pc;
} ScdCalcThread;
typedef struct {
    u8 op;
    u8 alu_op;
    u8 dst_var;
    u8 src_var;
} ScdCalc2Cmd;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(ScdCalc2Cmd) pc;
} ScdCalc2Thread;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
} ScdCutChgGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCutChgThread;
typedef struct {
    u8 pad[0x19A5C];
    s32 event_flags;
} ScdCutOldGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCutOldThread;
typedef struct {
    u8 pad0[0x19A3C];
    s32 game_flags;
    u8 pad1[0x215FC - 0x19A40];
    union {
        s16 s;
        u8 b[2];
    } cur_cut;
} ScdActiveCutGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCutAutoThread;
typedef struct {
    u8 pad0[2];
    u8 a;
    u8 b;
    u8 pad4[0x10];
} ScdCamSwitchEntry;
typedef struct {
    u8 pad0[0x28];
    F5_PTR_CELL(ScdCamSwitchEntry) cam_switches;
} ScdCutReplaceRoomHdr;
typedef struct {
    u8 pad0[2];
    u8 cur_cut_id;
} ScdCurCutInfo;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScdCutReplaceRoomHdr) room_hdr;
    u8 pad18280[0x14];
    F5_PTR_CELL(ScdCurCutInfo) cur_cut_info;
    u8 pad18298[0x17A4];
    u32 game_flags;
} ScdCutReplaceGameState;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCutReplaceThread;
typedef struct {
    u8 enable_flag;
    u8 unused_1;
    u8 cut_id;
    u8 pad[0x11];
} ScdCamBeEntry;
typedef struct {
    u8 pad[0x28];
    F5_PTR_CELL(ScdCamBeEntry) cam_switches;
} ScdCutBeRoomHdr;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(ScdCutBeRoomHdr) room_hdr;
} ScdCutBeGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdCutBeThread;
typedef struct {
    u8 pad[0x19A60];
    u32 scenario_flags;
} ScdMessageGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdMessageThread;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(void) aot_ptrs[256];
    u8 pad1[0x20F54 - 0x184B0 - 0x400];
    u8 aot_count;
} ScdAotSetGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdAotSetThread;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(void) aot_ptrs[256];
    u8 pad1[0x20F54 - 0x184B0 - 0x400];
    u8 aot_count;
} ScdAotSet4pGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdAotSet4pThread;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(void) aot_ptrs[256];
    u8 pad1[0x86A4];
    u8 aot_count;
} ScdDoorAotGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdDoorAotThread;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(void) aot_ptrs[256];
    u8 pad1[0x86A4];
    u8 aot_count;
} ScdDoorAot4pGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdDoorAot4pThread;
typedef struct {
    u32 be_flg;
    u8 pad4[0x1DD];
    u8 item_glint_flags;
    u8 pad1E2[0x186];
} ScdItemAotOmodel;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(u8) aot_ptrs[32];
    u8 pad18530[0x1D18];
    ScdItemAotOmodel omodels[32];
    u8 pad20F48[0xC];
    u8 aot_count;
    u8 pad20F55[0x6A3];
    s16 stage_no;
} ScdItemAotGameState;
typedef struct {
    u8 op;
    u8 aot_idx;
    u8 aot_body[0x10];
    u16 item_flag_bit;
    u8 omodel_id;
    u8 glint_flags;
} ScdItemAotCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdItemAotCmd) pc;
} ScriptObj;
typedef struct {
    u8 op;
    u8 aot_idx;
    u8 aot_sce;
    u8 aot_sat;
    u8 pad04[0x16];
    u16 item_flag_bit;
    u8 omodel_id;
    u8 glint_flags;
} ScdItemAot4pCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdItemAot4pCmd) pc;
} ScdItemAot4pThread;
typedef struct {
    u32 be_flg;
    u8 pad04[0x1DD];
    u8 item_glint_flags;
    u8 pad1E2[0x368 - 0x1E2];
} ScdItemAot4pOmodel;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(u8) aot_ptrs[64];
    u8 pad185B0[0x1A248 - 0x185B0];
    ScdItemAot4pOmodel omodels[32];
    u8 pad20F48[0x20F54 - 0x20F48];
    u8 aot_count;
    u8 pad20F55[0x215F8 - 0x20F55];
    s16 stage_no;
} ScdItemAot4pGameState;
typedef struct { s16 x; s16 y; s16 z; } Vec3s;
typedef struct { u8 sce; u8 sat; u8 pad2[0xA]; Vec3s data_rect; u8 pad12[2]; Vec3s data_4p; } ScdAotResetEntry;
typedef struct { u8 pad0[0x184B0]; F5_PTR_CELL(ScdAotResetEntry) aot_ptrs[256]; } ScdAotResetGameState;
typedef struct { u8 op; s8 aot_idx; u8 new_sce; u8 new_sat; s16 x; s16 y; s16 z; } ScdAotResetCmd;
typedef struct { u8 pad[0x1C]; F5_PTR_CELL(ScdAotResetCmd) pc; } ScdAotResetThread;
typedef struct {
    u8 pad[0x184B0];
    F5_PTR_CELL(u8) aot_ptrs[256];
} ScdAotOnGameState;
typedef struct {
    u8 pad[0x1C];
    F5_PTR_CELL(u8) pc;
} ScdAotOnThread;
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
    u8 pad0[0x1C];
    F5_PTR_CELL(ScriptCmd26) pc;
} ScdOmodelSetThread;
typedef struct {
    s32 be_flg;
    u8 pad04[4];
    u8 model_id;
    u8 pad09[7];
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
    F5_PTR_CELL(void) parent_mtx;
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
    F5_PTR_CELL(void) tex_anim_entry;
    u8 pad364[4];
} Omodel368;
typedef struct {
    u8 pad0[8];
    u8 md1_header[0x4C];
    s32 md1_valid;
    u8 pad58[0x58];
} RoomEntryB0;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(RoomEntryB0) omodel_table;
} RoomPtr;
typedef struct {
    u8 pad0[0x14];
    u8 local_mtx[0x220];
    F5_PTR_CELL(void) parts;
} ScdOmodelEnemyActor;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RoomPtr) room_hdr;
    u8 pad18280[0x1814];
    u8 player_local_mtx[0x2A4];
    F5_PTR_CELL(ScdOmodelEnemyActor) enemy_ptrs[0x144];
    Omodel368 omodels[32];
    F5_PTR_CELL(Omodel368) omodel_end;
} ScdOmodelSetGameState;
typedef struct {
    u8 anim_flags;
    u8 anim_step;
    u8 anim_param_a;
    u8 anim_param_b;
    u8 pad04[0x14];
    F5_PTR_CELL(Omodel368) omodel;
} ScdOmodelTexAnimEntry;
typedef struct {
    ScdOmodelTexAnimEntry entries[30];
    u8 pad348[2];
    u8 count;
} ScdOmodelTexAnimTable;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x140];
} ScdSuperPart;
typedef struct {
    u8 pad0[0x14];
    u8 local_mtx[0x220];
    F5_PTR_CELL(ScdSuperPart) parts;
} ScdSuperActor;
typedef struct {
    u8 pad0[0x44];
    u8 world_mtx[0x324];
} ScdSuperOmodel;
typedef struct {
    u8 pad0[0x19A80];
    ScdSuperActor player_actor;
    u8 pad19CB8[0x80];
    F5_PTR_CELL(ScdSuperActor) enemy_ptrs[16];
    u8 pad19D78[0x4D0];
    ScdSuperOmodel omodels[16];
} ScdSuperSetGameState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6C[4];
    F5_PTR_CELL(void) parent_mtx;
} ScdSuperTarget;
typedef struct {
    u8 op, pad, parent_spec, part_spec;
    s16 pos_x, pos_y, pos_z, rot_x, rot_y, rot_z;
} ScdSuperSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSuperSetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdSuperTarget) target_actor;
} ScdSuperSetThread;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} ScdSuperVec;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x38];
    MATRIX world_mtx;
    u8 pad58[0x120];
} ScdSuperOnPart;
typedef struct {
    u8 pad0[0x14];
    MATRIX local_mtx;
    u8 pad34[0x10];
    MATRIX world_mtx;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x1CA];
    F5_PTR_CELL(ScdSuperOnPart) parts;
    u8 pad238[0x130];
} ScdSuperOnActor;
typedef struct {
    u8 pad0[2];
    u8 parent_spec;
    u8 part_spec;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdSuperOnCmd;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdSuperPosView;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSuperOnCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdSuperOnActor) target_actor;
} ScdSuperOnThread;
typedef struct {
    u8 pad0[0x19D38];
    F5_PTR_CELL(ScdSuperOnActor) arr[64];
} ScdSuperOnGameState;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(void) target_actor;
    s32 speed_regs[6];
} ScdWorkSetThread;
typedef struct {
    u8 pad0[0x19D38];
    F5_PTR_CELL(void) enemy_ptrs[16];
} ScdWorkSetGameState;
typedef struct {
    u8 pad[0x368];
} ScdWorkSetOmodel;
typedef struct {
    u8 op;
    u8 reg_idx;
    u16 value;
} ScdSpeedSetCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSpeedSetCmd) pc;
    u8 pad20[0x138];
    u16 speed_words[256];
} ScdSpeedSetThread;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad1[0x64 - 0x34];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} ScdAddSpeedActor;
typedef struct {
    u8 pad0[0x1C];
    s32 pc;
    u8 pad1[0x154 - 0x20];
    F5_PTR_CELL(ScdAddSpeedActor) target_actor;
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 rot_spd_x;
    s16 rot_spd_y;
    s16 rot_spd_z;
} ScdAddSpeedThread;
typedef struct {
    s16 op_pad;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} ScdPosSetCmd;
typedef struct {
    u8 pad[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} ScdPosSetActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdPosSetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdPosSetActor) target_actor;
} ScdPosSetThread;
typedef struct {
    u16 op_pad;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdDirSetCmd;
typedef struct {
    u8 pad[0x64];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} ScdDirSetActor;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdDirSetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdDirSetActor) target_actor;
} ScdDirSetThread;
typedef struct {
    u16 op_pad;
    u16 member_and_op;
    s16 imm;
} ScdMemberCmpCmd;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdMemberCmpCmd) pc;
    u8 pad1[0x154 - 0x20];
    s32 target_actor;
} ScdMemberCmpThread;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad1[0x154 - 0x20];
    s32 target_actor;
} ScdMemberCalcThread;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) pc;
    u8 pad1[0x134];
    s32 target_actor;
} ScdMemberCalc2Thread;
typedef struct {
    u8 aot_sce;
    u8 pad01[0xB];
    u16 item_id;
    s16 item_qty;
    u16 item_flag_bit;
    u8 omodel_id;
} ItemObj;
typedef struct {
    u8 pad00[0x368];
} ScdOmodelPad;
typedef struct {
    u8 pad00[0x184B0];
    F5_PTR_CELL(ItemObj) aot_ptrs[64];
    u8 pad185B0[0x14AC];
    u32 event_flags;
    u8 pad19A60[0x28];
    u8 player_char_id;
    u8 pad19A89[0x883];
    struct {
        s32 be_flg;
        u8 pad04[0x364];
    } omodel_flags[31];
    u8 pad20CA4[0x2B0];
    u8 aot_count;
    u8 pad20F55[0x6A3];
    union {
        s16 s;
        s32 w;
    } stage_room;
    u8 pad215FC[0x366];
    u8 rand_seed_flags;
} ScdRandItemGameState;
typedef struct {
    F5_PTR_CELL(u8) ammo_tbl;
    F5_PTR_CELL(u8) herb_tbl;
} RandTable;

extern s32 g_scd_vm_prng_seed;
extern F5_PTR_CELL(ScdEnemySeActor) g_npc_enemy_ptr_list[];
extern Pair2 k_scd_enemy_se_pair_table[];
extern u8 g_scd_frame_trigger_latch;
extern ScdPlayerEventBlock g_player_event_id;
extern u8 g_rom_voice_volume;
extern s32 g_bg_mask_cam_flags[64];
extern s32 g_aot_trigger_table[];
extern ScdMsgWorkView g_msg_work;
typedef struct {
    u8 val;
} ScdRbjResetFlag;
extern ScdRbjResetFlag g_scd_rbj_reset_flag;
extern F5_PTR_CELL(u32) k_scd_flag_bank_ptrs[];
extern u16 g_scd_member_is_u8_flag;
extern u8 g_scd_prev_camera_cut;
extern u8 g_cam_cut_pending_flag;
extern s32 k_scd_item_flag_bank_lo;
extern s32 k_scd_item_flag_bank_hi;
typedef s32 (*k_aot_handler_table_PcFn)(u8 *, u8 *);
extern F5_FPTR_CELL(k_aot_handler_table_PcFn) k_aot_handler_table[];
extern F5_PTR_CELL(u8) g_aot_cur_entry_ptr;
extern ScdSuperOnActor g_player_actor;
extern F5_PTR_CELL(void) g_doortrans_obj_ptrs[];
extern s32 g_lcg_rng_seed;
extern F5_PTR_CELL(u8) g_rdt_rand_item_omd_buf;
extern s32 g_scd_rand_last_char_id;
extern F5_PTR_CELL(RandTable) k_scd_rand_item_table_ptrs[2];
extern s32 k_scd_rand_seed_table[];

extern void omodel_pre_anim_noop(s32, ScdOmodelAnimElem *);
extern void omodel_post_anim_noop(s32, ScdOmodelAnimElem *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern void rdt_room_compact_models(void);
extern void camutil_switch_camera_cut(s32);
extern s32 msg_open_dialogue(s32, s32, s32, u32);
extern s32 bitflag_test(void *, u32);
extern void omodel_update_bounds(Omodel368 *);
extern void gte_apply_matrix_sv_asm(MATRIX *, ScdSuperVec *, ScdSuperVec *);
extern void wpn_vec_to_yaw_pitch(ScdSuperVec *, ScdSuperVec *);
extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
typedef s32 (*ScdOpcodeHandlerFn)(void *);
extern u16 camutil_bswap16(s16);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void omodel_init_slot(s32, void *);
extern u8 g_game_state[];
extern u8 g_omodel_array[];
extern u8 g_omodel_tex_anim_table[];
extern F5_PTR_CELL(u8) g_scd_event_script_base_ptr[1];
extern u8 g_scd_vm_work[];
extern s16 g_scd_work_vars[];
extern MATRIX k_gte_identity_mtx;
extern F5_FPTR_CELL(ScdOpcodeHandlerFn) k_scd_opcode_handler_table[];
void scd_clear_aot_table(void);
void scd_execute_all_threads(void);
s32 scd_eval_cond_expr(ScdCondThread *thread, u8 *cond_pc, u8 cond_len);
void scd_apply_alu_op(u32 alu_op, u16 *dst_ptr, s32 rhs_val);
void scd_set_active_cut(s32 cut_id);
typedef struct {
    u16 be_flag_hi;
    u16 be_flag_lo;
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
    F5_PTR_CELL(s32) super_mtx;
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

typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ScdSuperResetCmd) pc;
    u8 pad20[0x134];
    F5_PTR_CELL(ScdActorWork) target_actor;
} ScdSuperResetThread;

void scd_write_actor_member(u8 *actor_raw, s32 member_id, s32 value);
s32 scd_read_actor_member(u8 *actor_raw, s32 member_id);
void *scd_get_actor_member_ptr(u8 *actor_raw, s32 member_id);

void scd_init_all_threads(void) {

    s32 i;
    ScdThreadInit *p = (ScdThreadInit *)g_scd_vm_work;

    i = SCD_TOTAL_THREAD_SLOTS;
    do {
        i--;
        p->thread_id = i;
        p->active = 0;
        p->gosub_depth = 0;
        p->if_sp = -1;
        p->loop_sp = -1;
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
    F5_PTR_CELL(ScdEnemySeActor) *ep;

    if ((((ScdSePairVmWork *)g_scd_vm_work)->u.w & SCD_HI_HALFWORD_MASK_U) == 0) {
        ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = INVALID_IDX_U8;
        return;
    }
    swap = 0;
    p = k_scd_enemy_se_pair_table;
    target = ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_a;
    for (idx = 0; p->a != INVALID_IDX_U8; p++, idx++) {
        if (p->a == target && (((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == 0 || ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == p->b)) {
            goto found;
        }
        if (p->b == target && (((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == 0 || ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == p->a)) {
            goto found_swap;
        }
    }
    ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = INVALID_IDX_U8;
    return;
found_swap:
    swap = 1;
found:
    ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = idx;
    for (ep = g_npc_enemy_ptr_list; ep != F5_PTR_GET(((ScdSePairGameState *)g_game_state)->enemy_list_end, F5_PTR_CELL(ScdEnemySeActor)); ep++) {
        ScdEnemySeActor *e = F5_PTR_GET(*ep, ScdEnemySeActor);
        if (e->be_flg & 1) {
            if (e->se_group_id == ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_a) {
                if (swap == 1) {
                    e->be_flg |= SCD_EM_SE_BANK_B_FLAG;
                }
            } else if (e->se_group_id == ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b && swap == 0) {
                e->be_flg |= SCD_EM_SE_BANK_B_FLAG;
            }
        }
    }
}

void scd_advance_prng(void) {

    u32 next_state;
    u32 shifted_state;

    shifted_state = ((ScdPrngVmWork *)g_scd_vm_work)->prng_state * 2;
    next_state = ((((ScdPrngVmWork *)g_scd_vm_work)->prng_state + (shifted_state >> 16)) & HALFWORD_MASK) + (shifted_state & SCD_HI_HALFWORD_MASK);
    ((ScdPrngVmWork *)g_scd_vm_work)->prng_state = next_state;
    ((ScdPrngGameState *)g_game_state)->scd_prng_val = (s16)next_state;
}

void scd_reset_room_objects(void) {

    ScdResetObjGameState *g = ((ScdResetObjGameState *)g_game_state);
    ScdResetOmodel *p;
    s32 i;
    g->aot_work_a = 0;
    g->aot_work_b = 0;
    p = g->omodels;
    for (i = SCD_MAX_OMODELS; i != 0; i--) {
        p->be_flg = 0;
        p->item_glint_flags = 0;
        p++;
    }
    for (i = F5_PTR_GET(g->room_hdr, ScdResetRoomHdr)->omodel_count; i != 0; i--) {
    }
}

void scd_reset_frame_triggers(void) {

    ((ScdFrameTrigGameState *)g_game_state)->aot_trig_0 = -1;
    ((ScdFrameTrigGameState *)g_game_state)->aot_trig_1 = -1;
    ((ScdFrameTrigGameState *)g_game_state)->aot_trig_2 = -1;
    ((ScdFrameTrigGameState *)g_game_state)->aot_trig_3 = -1;
    ((ScdFrameTrigGameState *)g_game_state)->frame_trig_flags = 0;
    ((ScdFrameTrigGameState *)g_game_state)->frame_trig_0 = 0;
    ((ScdFrameTrigGameState *)g_game_state)->frame_trig_1 = 0;
    ((ScdFrameTrigGameState *)g_game_state)->frame_trig_2 = 0;
    ((ScdFrameTrigGameState *)g_game_state)->frame_trig_3 = 0;
    g_scd_frame_trigger_latch = 0;
}

void scd_reset_actor_event_ids(void) {

    F5_PTR_CELL(ScdEventActorSlot) *pp;
    ScdEventActorSlot *p;
    ScdEventActorSlot *end;
    g_player_event_id.player_event_id = INVALID_IDX_U16;
    for (pp = (F5_PTR_CELL(ScdEventActorSlot) *)&g_player_event_id.npc_enemy_ptrs_base; pp != F5_PTR_GET(((ScdEventIdGameState *)g_game_state)->enemy_list_end, F5_PTR_CELL(ScdEventActorSlot)); pp++) {
        if (F5_PTR_GET(*pp, ScdEventActorSlot)->flags & 1) {
            F5_PTR_GET(*pp, ScdEventActorSlot)->event_id = INVALID_IDX_U16;
        }
    }
    p = (ScdEventActorSlot *)g_omodel_array;
    end = p + F5_PTR_GET(((ScdEventIdGameState *)g_game_state)->room_hdr, ScdEventRoomHdr)->count;
    for (; p < end; p++) {
        if (p->flags & 1) {
            p->event_id = INVALID_IDX_U16;
        }
    }
}

void scd_reset_room_vm_state(void) {

    ScdRoomResetGameState *g = ((ScdRoomResetGameState *)g_game_state);
    u32 i;
    s32 *p;
    ScriptCtx *q;

    q = ((ScdRoomResetVmWork *)g_scd_vm_work)->ctx;
    i = 0;
    do {
        q->thread_id = i;
        q->active = 0;
        q->gosub_depth = 0;
        q->if_sp = -1;
        q->loop_sp = -1;
        q++;
        i++;
    } while (i < SCD_MAIN_THREAD_SLOTS_U);
    scd_clear_aot_table();
    g->scd_room_flags = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_0 = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_1 = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_2 = 0;
    g_rom_voice_volume = SCD_DEFAULT_VOICE_VOL;
    ((ScdRoomResetGameState *)g_game_state)->event_flags &= ~SCD_EVT_FLAG_RESET_B;
    ((ScdRoomResetGameState *)g_game_state)->event_flags &= ~SCD_EVT_FLAG_RESET_A;
    g->scd_timer_a = 0;
    g->scd_timer_b = 0;
    g->scd_var_a = -1;
    g->scd_var_b = -1;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_0 = INVALID_IDX_U8;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_1 = INVALID_IDX_U8;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_2 = INVALID_IDX_U8;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_id_a = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_id_b = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_bank = INVALID_IDX_U8;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->saved_enemy_ptr = ((ScdRoomResetGameState *)g_game_state)->active_enemy_ptr;
    p = g_bg_mask_cam_flags;
    i = SCD_BG_MASK_CAM_COUNT;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (((ScdRoomResetGameState *)g_game_state)->player_be_flg & SCD_PL_BE_FLAG_CLEAR_BIT) {
        ((ScdRoomResetGameState *)g_game_state)->player_be_flg &= ~SCD_PL_BE_FLAG_CLEAR_BIT;
    }
    ((ScdRoomResetGameState *)g_game_state)->pl_weapon_id &= SCD_WPN_ID_MASK;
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

void scd_load_thread_entry(ScdLoadThreadCtx *thread, s32 entry_idx) {

    u8 *base = F5_PTR_GET(g_scd_event_script_base_ptr[0], u8);
    u32 off = ((u16 *)base)[entry_idx];

    F5_PTR_SET(thread->pc, u8, base + off);
    thread->active = 1;
    F5_PTR_SET(thread->if_sp_ptr, u8, thread->if_stack[thread->gosub_depth]);
    thread->flags = 0;
    thread->if_sp = -1;
    thread->loop_sp = -1;
}

void scd_spawn_event_thread(u32 slot_idx, s32 entry_idx) {

    ScdSpawnVmWork *g = ((ScdSpawnVmWork *)g_scd_vm_work);
    ScdSpawnThreadSlot *p;
    s32 *q;
    s32 i;
    if (g->sub_mode == 0) {
        if (slot_idx >= SCD_MAIN_THREAD_SLOTS) {
            slot_idx = 2;
            while (g->slots[slot_idx].active != 0 && slot_idx != 9) {
                slot_idx++;
                if (slot_idx >= SCD_MAIN_THREAD_SLOTS) return;
            }
        }
    } else {
        if (slot_idx >= SCD_TOTAL_THREAD_SLOTS) {
            slot_idx = SCD_MAIN_THREAD_SLOTS;
            while (g->slots[slot_idx].active != 0 && slot_idx != SCD_SUB_THREAD_SLOT_LAST) {
                slot_idx++;
                if (slot_idx >= SCD_TOTAL_THREAD_SLOTS) return;
            }
        }
    }
    p = &g->slots[slot_idx];
    p->gosub_depth = 0;
    q = p->speed_regs;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)entry_idx << 1) & 1U) { g->slots[0].speed_regs[0] = i; scd_load_thread_entry((ScdLoadThreadCtx *)q, entry_idx); } else { scd_load_thread_entry((ScdLoadThreadCtx *)p, entry_idx); }
}

void scd_update_dynamic_col_anims(void) {

    u32 i;
    ScdOmodelAnimElem *p;
    u32 cnt = ((ScdOmodelAnimTable *)g_omodel_tex_anim_table)->cnt;

    if (cnt != 0) {
        i = 0;
        p = ((ScdOmodelAnimTable *)g_omodel_tex_anim_table)->arr;
        do {
            if (p->flags & SCD_OM_ANIM_PRE_FLAG) {
                omodel_pre_anim_noop(i, p);
            } else if (p->flags & SCD_OM_ANIM_POST_FLAG) {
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
    u32 count = F5_PTR_GET(((ScdGlintGameState *)g_game_state)->room_hdr, ScdGlintRoomHdr)->count;
    u32 i = 0;

    while (i < count) {
        ScdGlintOmodel *cur = &((ScdGlintOmodel *)g_omodel_array)[i++];
        if (cur->be_flg & 1) {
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

    if (((ScdFadeTrigGameState *)g_game_state)->event_flags & SCD_EVT_FLAG_ROOM_FADE) {
        fade_start_channel(SCD_FADE_CHAN_SPEC, SCD_FADE_STEP_IN, 2, 7);
        fade_set_channel_rect(2, SCD_FADE_RECT_W, 0, NULL);
    }
}

void scd_run_room_init_scripts(void) {

    scd_advance_prng();
    scd_reset_frame_triggers();
    scd_reset_room_vm_state();
    ((ScdInitRunVmWork *)g_scd_vm_work)->sub_mode = 0;
    ((ScdInitRunVmWork *)g_scd_vm_work)->script_base_ptr = F5_PTR_GET(((ScdInitRunGameState *)g_game_state)->room_hdr, ScdRoomScriptHdr)->init_script_ptr;
    scd_spawn_event_thread(0, 0);
    ((ScdInitRunVmWork *)g_scd_vm_work)->script_base_ptr = F5_PTR_GET(((ScdInitRunGameState *)g_game_state)->room_hdr, ScdRoomScriptHdr)->main_script_ptr;
    scd_spawn_event_thread(1, 0);
    scd_execute_all_threads();
    scd_resolve_enemy_se_pair();
    scd_update_dynamic_col_anims();
    scd_post_init_noop();
    scd_spawn_item_glint_fx();
}

void scd_run_room_main_scripts(void) {

    scd_check_room_fade_trigger();
    if (!(((ScdMainRunGameState *)g_game_state)->scenario_flags & SCD_SCEN_FLAG_PAUSE_MAIN)) {
        scd_advance_prng();
        ((ScdMainRunVmWork *)g_scd_vm_work)->sub_mode = 0;
        ((ScdMainRunVmWork *)g_scd_vm_work)->script_base_ptr = F5_PTR_GET(((ScdMainRunGameState *)g_game_state)->room_hdr, ScdMainScriptHdr)->main_script_ptr;
        scd_spawn_event_thread(0, 1);
        scd_execute_all_threads();
    }
}

void scd_execute_all_threads(void) {

    u32 i;

    for (i = 0; i < SCD_MAIN_THREAD_SLOTS_U; i++) {
        ScdExecThread *p = &((ScdExecThread *)g_scd_vm_work)[i];
        if (p->active == 0) {
            continue;
        }
    loop:
        scd_debug_trace_op_noop(*F5_PTR_GET(p->pc, u8));
        switch (F5_FPTR_GET(k_scd_opcode_handler_table[*F5_PTR_GET(p->pc, u8)], ScdOpcodeHandlerFn)(p)) {
        case SCD_EXEC_CONTINUE:
            goto loop;
        case SCD_EXEC_YIELD:
            continue;
        }
        if (p->if_sp[p->gosub_depth] < 0) {
            continue;
        }
        F5_PTR_POSTDEC(p->if_sp_ptr, F5_PTR_CELL(u8));
        F5_PTR_SET(p->pc, u8, F5_PTR_LOAD(F5_PTR_GET(p->if_sp_ptr, F5_PTR_CELL(u8)), u8));
        p->if_sp[p->gosub_depth]--;
        goto loop;
    }
    scd_reset_frame_triggers();
    scd_reset_actor_event_ids();
}

s32 scd_op_break_point(ScdWork *thread) {
    F5_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_nop(ScdWork *thread) {
    F5_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_evt_end(ScdEvtEndThread *thread) {
    s32 idx = thread->gosub_depth;

    if (idx != 0) {
        s32 x;
        u8 *p;
        idx -= 1;
        x = thread->ret_pc[idx];
        p = &thread->if_stack[idx * SCD_IF_STACK_FRAME_SIZE] + (thread->if_sp[idx] * 4 + 4);
        thread->gosub_depth = idx;
        thread->pc = x;
        F5_PTR_SET(thread->if_sp_ptr, void, p);
        return 1;
    }
    thread->active = 0;
    return 2;
}

s32 scd_op_evt_next(ScdWork *thread) {
    F5_PTR_POSTINC(thread->pc, u8);
    return 2;
}

s32 scd_op_evt_chain(ScdWork *thread) {
    scd_load_thread_entry((ScdLoadThreadCtx *)thread, F5_PTR_GET(thread->pc, u8)[3]);
    return 1;
}

s32 scd_op_evt_exec(ScdWork *thread) {
    u8 *p = F5_PTR_GET(thread->pc, u8);
    u32 a = p[1];
    u32 b = p[3];
    F5_PTR_SET(thread->pc, u8, p + 4);
    scd_spawn_event_thread(a, b);
    return 1;
}

s32 scd_op_evt_kill(ScdWork *thread) {
    ((ScdEvtKillThread *)g_scd_vm_work)[F5_PTR_GET(thread->pc, u8)[1]].active = 0;
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_if_start(ScdIfThread *thread) {
    F5_PTR_CELL(u8) *sp_ptr;
    ScdIfCmd *cmd = (ScdIfCmd *)F5_PTR_GET(thread->pc, u8) + 1;
    u8 c;
    u32 off;

    F5_PTR_SET(thread->pc, u8, (u8 *)cmd);
    c = thread->if_sp[thread->gosub_depth];
    off = cmd[-1].rel_ofs;
    thread->if_sp[thread->gosub_depth] = c + 1;
    sp_ptr = F5_PTR_GET(thread->if_sp_ptr, F5_PTR_CELL(u8));
    F5_PTR_SET(*sp_ptr, u8, (u8 *)cmd + off);
    F5_PTR_SET(thread->if_sp_ptr, F5_PTR_CELL(u8), sp_ptr + 1);
    return 1;
}

s32 scd_op_else_start(ScdIfThread *thread) {
    ScdIfCmd *cmd = (ScdIfCmd *)F5_PTR_GET(thread->pc, u8);

    F5_PTR_POSTDEC(thread->if_sp_ptr, F5_PTR_CELL(u8));
    F5_PTR_SET(thread->pc, u8, (u8 *)cmd + cmd->rel_ofs);
    thread->if_sp[thread->gosub_depth]--;
    return 1;
}

s32 scd_op_endif(ScdIfThread *thread) {
    F5_PTR_POSTDEC(thread->if_sp_ptr, F5_PTR_CELL(u8));
    F5_PTR_ADD(thread->pc, u8, 2);
    thread->if_sp[thread->gosub_depth]--;
    return 1;
}

s32 scd_op_sleep(ScdSleepThread *thread) {
    ScdSleepCmd *cmd = (ScdSleepCmd *)F5_PTR_POSTINC(thread->pc, u8);
    s32 idx = thread->gosub_depth;
    s8 sub;

    sub = ++thread->loop_sp[idx];
    thread->loop_cnt[idx][sub] = cmd->frames;
    return 1;
}

s32 scd_op_sleeping(ScdSleepThread *thread) {
    s8 idx;
    u16 cnt;

    idx = thread->gosub_depth;
    cnt = thread->loop_cnt[idx][thread->loop_sp[idx]] - 1;
    thread->loop_cnt[idx][thread->loop_sp[idx]] = cnt;
    if ((cnt << 16) == 0) {
        F5_PTR_ADD(thread->pc, u8, 3);
        thread->loop_sp[idx]--;
    }
    return 2;
}

s32 scd_op_wsleep(ScdWsleepThread *thread) {
    thread->loop_sp[thread->gosub_depth]++;
    F5_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_wsleeping(ScdWsleepThread *thread) {

    if (((ScdEventFlagGameState *)g_game_state)->event_flags & SCD_EVT_FLAG_WAIT_LOCK) {
        return 2;
    }
    if (g_msg_work.msg_flags & SCD_MSG_FLAG_ACTIVE) {
        return 2;
    }
    F5_PTR_ADD(thread->pc, u8, 1);
    thread->loop_sp[thread->gosub_depth]--;
    return 2;
}

s32 scd_op_for(ScdForThread *thread) {
    ScdForCmd *cmd = (ScdForCmd *)F5_PTR_GET(thread->pc, u8);
    s32 idx = thread->idx;
    s32 off;
    if (cmd->count != 0) {
        s8 sp;
        u16 cnt;
        thread->loop_sp[idx]++;
        sp = thread->loop_sp[idx];
        off = cmd->end_ofs;
        cnt = cmd->count;
        cmd++;
        thread->loop_cnt[idx][sp] = cnt;
        F5_PTR_SET(thread->pc, u8, (u8 *)cmd);
        F5_PTR_SET(thread->loop_end[idx][sp], u8, (u8 *)cmd + off);
        F5_PTR_SET(thread->loop_start[idx][sp], u8, (u8 *)cmd);
        thread->saved_if_sp[idx][sp] = thread->if_sp[idx];
    } else {
        u8 *base;
        off = cmd->end_ofs;
        base = (u8 *)cmd + off;
        F5_PTR_SET(thread->pc, u8, base + sizeof(*cmd));
    }
    return 1;
}

s32 scd_op_for2(ScdFor2Thread *thread) {

    ScriptOp *op = F5_PTR_GET(thread->pc, ScriptOp);
    s32 idx = thread->gosub_depth;
    s32 off;
    if (g_scd_work_vars[op->work_var_idx] != 0) {
        s8 depth = ++thread->loop_sp[idx];
        s32 tbl_idx = op->work_var_idx;
        off = op->end_ofs;
        op++;
        thread->loop_cnt[idx][depth] = g_scd_work_vars[tbl_idx];
        F5_PTR_SET(thread->pc, ScriptOp, op);
        F5_PTR_SET(thread->loop_end[idx][depth], u8, (u8 *)op + off);
        F5_PTR_SET(thread->loop_start[idx][depth], u8, (u8 *)op);
        thread->saved_if_sp[idx][depth] = thread->if_sp[idx];
    } else {
        u8 *base;
        off = op->end_ofs;
        base = (u8 *)op + off;
        F5_PTR_SET(thread->pc, ScriptOp, (ScriptOp *)(base + sizeof(*op)));
    }
    return 1;
}

s32 scd_op_next(ScdForThread *thread) {
    s8 idx;
    s8 sp;
    u16 cnt;

    idx = thread->idx;
    sp = thread->loop_sp[idx];
    cnt = thread->loop_cnt[idx][sp] - 1;
    thread->loop_cnt[idx][sp] = cnt;
    if ((cnt << 16) != 0) {
        F5_PTR_SET(thread->pc, u8, F5_PTR_GET(thread->loop_start[idx][sp], u8));
    } else {
        F5_PTR_ADD(thread->pc, u8, 2);
        thread->loop_sp[idx]--;
    }
    return 1;
}

s32 scd_op_while(ScdWhileThread *thread) {
    s32 idx = thread->idx;
    ScdWhileCmd *cmd = (ScdWhileCmd *)F5_PTR_GET(thread->pc, u8);
    s8 sp;
    s32 off;
    u8 *next;
    thread->loop_sp[idx]++;
    sp = thread->loop_sp[idx];
    off = cmd->end_ofs;
    F5_PTR_SET(thread->loop_start[idx][sp], u8, (u8 *)cmd);
    cmd++;
    next = (u8 *)cmd;
    F5_PTR_SET(thread->pc, u8, next);
    F5_PTR_SET(thread->loop_end[idx][sp], u8, next + off);
    thread->saved_if_sp[idx][sp] = thread->if_sp[idx];
    if (scd_eval_cond_expr((ScdCondThread *)thread, next, next[-3]) != 0) {
        return 1;
    }
    F5_PTR_SET(thread->pc, u8, F5_PTR_GET(thread->loop_end[idx][sp], u8));
    thread->loop_sp[idx]--;
    return 1;
}

s32 scd_op_ewhile(ScdEwhileThread *thread) {
    s8 idx = thread->gosub_depth;
    thread->pc = thread->loop_start[idx][thread->loop_sp[idx]];
    thread->loop_sp[idx]--;
    return 1;
}

s32 scd_op_do(ScdDoThread *thread) {
    ScdDoCmd *cmd = (ScdDoCmd *)F5_PTR_GET(thread->pc, u8);
    s8 idx = thread->gosub_depth;
    s8 cnt = ++thread->loop_sp[idx];
    s32 off = cmd->end_ofs;
    u8 *p;
    cmd++;
    p = (u8 *)cmd;
    F5_PTR_SET(thread->pc, u8, p);
    F5_PTR_SET(thread->loop_start[idx][cnt], u8, p);
    F5_PTR_SET(thread->loop_end[idx][cnt], u8, p + off);
    thread->saved_if_sp[idx][cnt] = thread->if_sp[idx];
    return 1;
}

s32 scd_op_edwhile(ScdEdwhileThread *thread) {
    u8 *p = F5_PTR_GET(thread->pc, u8) + 2;
    s32 idx;
    F5_PTR_SET(thread->pc, u8, p);
    idx = thread->gosub_depth;
    if (scd_eval_cond_expr((ScdCondThread *)thread, p, p[-1]) != 0) {
        F5_PTR_SET(thread->pc, u8, F5_PTR_GET(thread->loop_start[idx][thread->loop_sp[idx]], u8));
        return 1;
    }
    thread->loop_sp[idx]--;
    return 1;
}

s32 scd_eval_cond_expr(ScdCondThread *thread, u8 *cond_pc, u8 cond_len) {

    u8 *end = cond_pc + cond_len;
    s32 res = F5_FPTR_GET(k_scd_opcode_handler_table[*cond_pc], ScdOpcodeHandlerFn)(thread);

    cond_pc = F5_PTR_GET(thread->pc, u8);
    while (cond_pc != end) {
        u32 op = *(u16 *)cond_pc;
        s32 v;
        cond_pc += 2;
        F5_PTR_SET(thread->pc, u8, cond_pc);
        v = F5_FPTR_GET(k_scd_opcode_handler_table[*cond_pc], ScdOpcodeHandlerFn)(thread);
        cond_pc = F5_PTR_GET(thread->pc, u8);
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}

s32 scd_op_switch(ScdSwitchThread *thread) {

    s32 idx;
    u8 *p;
    u32 off;
    u32 var;
    s8 depth;
    s32 val;
    s32 target;

    idx = thread->gosub_depth;
    p = F5_PTR_GET(thread->pc, u8);
    off = ((ScdSwitchCmd *)p)->end_ofs;
    var = p[1];
    p += 4;
    depth = ++thread->loop_sp[idx];
    F5_PTR_SET(thread->loop_end[idx][depth], u8, p + off);
    thread->saved_if_sp[idx][depth] = thread->if_sp[idx];
    val = g_scd_work_vars[var];
    while (1) {
        if (*p == SCD_OP_DEFAULT_TAG) {
            p += 2;
            break;
        }
        if (*p == SCD_OP_ESWITCH_TAG) {
            thread->loop_sp[idx]--;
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
    F5_PTR_SET(thread->pc, u8, p);
    return 1;
}

s32 scd_op_case(ScdWork *thread) {
    F5_PTR_ADD(thread->pc, u8, 6);
    return 1;
}

s32 scd_op_default(ScdWork *thread) {
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_eswitch(ScdWsleepThread *thread) {
    thread->loop_sp[thread->gosub_depth]--;
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_goto(ScdGotoThread *thread) {
    s32 idx = thread->gosub_depth;
    ScdGotoCmd *cmd = F5_PTR_GET(thread->pc, ScdGotoCmd);
    u32 val = cmd->target_if_sp;
    u32 v2 = cmd->target_loop_sp;
    s32 v4 = cmd->rel_ofs;

    thread->if_sp[idx] = val;
    F5_PTR_SET(thread->if_sp_ptr, s32, &thread->if_stack[idx][val + 1]);
    thread->loop_sp[idx] = v2;
    F5_PTR_SET(thread->pc, ScdGotoCmd, (ScdGotoCmd *)((u8 *)cmd + v4));
    return 1;
}

s32 scd_op_gosub(ScdGosubThread *thread) {

    u8 *p;
    s32 idx;
    s32 b1;
    u32 off;

    p = F5_PTR_GET(thread->pc, u8);
    idx = thread->gosub_depth;
    b1 = p[1];
    p += 2;
    F5_PTR_SET(thread->ret_pc[idx], u8, p);
    idx++;
    thread->if_sp[idx] = -1;
    thread->loop_sp[idx] = -1;
    F5_PTR_SET(thread->if_sp_ptr, ScdIfStackFrame, &thread->if_stack[idx]);
    p = F5_PTR_GET(g_scd_event_script_base_ptr[0], u8);
    off = ((u16 *)p)[b1];
    thread->gosub_depth = idx;
    F5_PTR_SET(thread->pc, u8, p + off);
    return 1;
}

s32 scd_op_return(ScdReturnThread *thread) {
    u8 prev_depth;

    prev_depth = thread->gosub_depth - 1;
    thread->gosub_depth = prev_depth;
    thread->pc = thread->ret_pc[(s8) prev_depth];
    F5_PTR_SET(thread->if_sp_ptr, s32, &thread->if_stack[(s8) prev_depth][thread->if_sp[(s8) prev_depth] + 1]);
    return 1;
}

s32 scd_op_break(ScdBreakThread *thread) {
    s32 depth;
    s32 loop_idx;
    u8 val;

    depth = thread->gosub_depth;
    loop_idx = thread->loop_sp[depth];
    thread->pc = thread->loop_end[depth][loop_idx];
    val = thread->saved_if_sp[depth][loop_idx];
    thread->loop_sp[depth] = loop_idx - 1;
    thread->if_sp[depth] = val;
    return 1;
}

s32 scd_op_work_copy(ScdWorkCopyThread *thread) {

    u8 *p = F5_PTR_GET(thread->pc, u8);
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    F5_PTR_SET(thread->pc, u8, p);
    if (is16) {
        *(u16 *)(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].h;
    } else {
        *(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].b[1];
    }
    return 1;
}

s32 scd_op_rbj_reset(ScdWork *thread) {
    rdt_room_compact_models();
    g_scd_rbj_reset_flag.val = 1;
    F5_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_ck_flag(ScdCkFlagThread *thread) {
    u8 *p = F5_PTR_GET(thread->pc, u8);
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    F5_PTR_SET(thread->pc, u8, p + 4);
    return (((*(u32 *)((u8 *)F5_PTR_GET(k_scd_flag_bank_ptrs[b1], u32) + ((b2 >> 5) << 2))) & (S32_SIGN_BIT_U >> (b2 & BIT_MASK_5))) != 0) ^ (b3 == 0);
}

s32 scd_op_set_flag(ScdSetFlagThread *thread) {
    u8 *p = F5_PTR_GET(thread->pc, u8);
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = S32_SIGN_BIT_U;

    F5_PTR_SET(thread->pc, u8, p + 4);
    dst = &F5_PTR_GET(k_scd_flag_bank_ptrs[a], u32)[b >> 5];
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

s32 scd_op_cmp(ScdWork2 *thread) {

    ScdOp *p = F5_PTR_GET(thread->pc, ScdOp);
    u32 t = p->work_var_and_op;
    s32 imm = p->imm;
    s32 idx;
    s32 val;
    F5_PTR_SET(thread->pc, ScdOp, p + 1);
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

s32 scd_op_save(ScdSaveThread *thread) {

    ScdSaveCmd *cmd;
    u32 idx;
    s32 val;

    cmd = F5_PTR_GET(thread->pc, ScdSaveCmd);
    idx = cmd->work_var_idx;
    val = cmd->imm;
    F5_PTR_SET(thread->pc, ScdSaveCmd, cmd + 1);
    g_scd_work_vars[idx] = val;
    return 1;
}

s32 scd_op_copy(ScdCopyThread *thread) {

    u8 *p = F5_PTR_GET(thread->pc, u8);
    s32 dst = p[1];
    s32 src = p[2];

    F5_PTR_SET(thread->pc, u8, p + 3);
    ((u16 *)g_scd_work_vars)[dst] = ((u16 *)g_scd_work_vars)[src];
    return 1;
}

s32 scd_op_calc(ScdCalcThread *thread) {

    ScdCalcCmd *cmd = F5_PTR_GET(thread->pc, ScdCalcCmd);
    s32 a = cmd->alu_op;
    s32 b = cmd->dst_var;
    s32 c = cmd->imm;
    F5_PTR_SET(thread->pc, ScdCalcCmd, cmd + 1);
    scd_apply_alu_op(a, &((u16 *)g_scd_work_vars)[b], c);
    return 1;
}

s32 scd_op_calc2(ScdCalc2Thread *thread) {

    ScdCalc2Cmd *cmd = F5_PTR_GET(thread->pc, ScdCalc2Cmd);
    s32 val = g_scd_work_vars[cmd->src_var];
    s32 a = cmd->alu_op;
    s16 *p = &g_scd_work_vars[cmd->dst_var];
    F5_PTR_SET(thread->pc, ScdCalc2Cmd, cmd + 1);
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

s32 scd_op_rnd(ScdWork *thread) {
    F5_PTR_POSTINC(thread->pc, u8);
    scd_advance_prng();
    return 1;
}

s32 scd_op_cut_chg(ScdCutChgThread *thread) {

    ((ScdCutChgGameState *)g_game_state)->event_flags |= SCD_EVT_FLAG_CUT_LOCK;
    scd_set_active_cut(F5_PTR_GET(thread->pc, u8)[1] & BIT_MASK_7);
    ((ScdCutChgGameState *)g_game_state)->event_flags |= SCD_EVT_FLAG_CUT_CHANGED;
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_cut_old(ScdCutOldThread *thread) {

    scd_set_active_cut(g_scd_prev_camera_cut);
    ((ScdCutOldGameState *)g_game_state)->event_flags = (((ScdCutOldGameState *)g_game_state)->event_flags | SCD_EVT_FLAG_CUT_CHANGED) & ~SCD_EVT_FLAG_CUT_LOCK;
    F5_PTR_POSTINC(thread->pc, u8);
    if ((F5_PTR_ADDR(thread) << 1) & 1U) {
        F5_PTR_SET(thread->pc, u8, (u8 *)thread);
    }
    return 1;
}

void scd_set_active_cut(s32 cut_id) {

    u32 prev = ((ScdActiveCutGameState *)g_game_state)->cur_cut.b[1];
    ((ScdActiveCutGameState *)g_game_state)->cur_cut.s = cut_id;
    g_cam_cut_pending_flag = 1;
    g_scd_prev_camera_cut = prev;
    if (!(((ScdActiveCutGameState *)g_game_state)->game_flags & SCD_SCEN_FLAG_PAUSE_MAIN)) {
        camutil_switch_camera_cut(cut_id);
    }
}

s32 scd_op_cut_auto(ScdCutAutoThread *thread) {

    if (F5_PTR_GET(thread->pc, u8)[1] == 1) {
        ((ScdEventFlagGameState *)g_game_state)->event_flags &= ~SCD_EVT_FLAG_CUT_LOCK;
    } else {
        ((ScdEventFlagGameState *)g_game_state)->event_flags |= SCD_EVT_FLAG_CUT_LOCK;
    }
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_cut_replace(ScdCutReplaceThread *thread) {

    u8 *cmd = F5_PTR_GET(thread->pc, u8);
    ScdCamSwitchEntry *p = F5_PTR_GET(F5_PTR_GET(((ScdCutReplaceGameState *)g_game_state)->room_hdr, ScdCutReplaceRoomHdr)->cam_switches, ScdCamSwitchEntry);
    s32 a2 = cmd[1];
    s32 a1 = cmd[2];

    while (p->a != INVALID_IDX_U8) {
        if (p->a == a2) {
            p->a = a1;
        } else if (p->a == a1) {
            p->a = a2;
        }
        if (p->b == a2) {
            p->b = a1;
        } else if (p->b == a1) {
            p->b = a2;
        }
        p++;
    }
    if (!(((ScdCutReplaceGameState *)g_game_state)->game_flags & SCD_SCEN_FLAG_PAUSE_MAIN) && F5_PTR_GET(((ScdCutReplaceGameState *)g_game_state)->cur_cut_info, ScdCurCutInfo)->cur_cut_id == a2) {
        camutil_switch_camera_cut(a1);
    }
    F5_PTR_ADD(thread->pc, u8, 3);
    return 1;
}

s32 scd_op_cut_be_set(ScdCutBeThread *thread) {

    ScdCamBeEntry *p = F5_PTR_GET(F5_PTR_GET(((ScdCutBeGameState *)g_game_state)->room_hdr, ScdCutBeRoomHdr)->cam_switches, ScdCamBeEntry);
    s32 id = F5_PTR_GET(thread->pc, u8)[1];

    while (p->cut_id != id) {
        p++;
    }
    id = F5_PTR_GET(thread->pc, u8)[2];
    p += id;
    p->enable_flag = F5_PTR_GET(thread->pc, u8)[3];
    F5_PTR_ADD(thread->pc, u8, 4);
    return 1;
}

s32 scd_op_message_on(ScdMessageCmdThread *thread) {

    ScdMessageCmd *p = F5_PTR_GET(thread->pc, ScdMessageCmd);
    s32 a2 = p->param_a;
    s32 a1 = p->msg_id | SCD_MSG_ID_BASE_FLAG;
    u32 s0 = p->flag_hi << 16;

    F5_PTR_SET(thread->pc, ScdMessageCmd, p + 1);
    msg_open_dialogue(0, a1, a2, s0);
    ((ScdMessageGameState *)g_game_state)->scenario_flags |= s0;
    return 1;
}

s32 scd_op_aot_set(ScdAotSetThread *thread) {

    u8 idx = F5_PTR_GET(thread->pc, u8)[1];
    if (F5_PTR_GET(((ScdAotSetGameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((ScdAotSetGameState *)g_game_state)->aot_count += 1;
    }
    F5_PTR_SET(((ScdAotSetGameState *)g_game_state)->aot_ptrs[idx], void, F5_PTR_GET(thread->pc, u8) + 2);
    F5_PTR_ADD(thread->pc, u8, SCD_AOT_CMD_SIZE);
    return 1;
}

s32 scd_op_aot_set_4p(ScdAotSet4pThread *thread) {

    u8 idx = F5_PTR_GET(thread->pc, u8)[1];
    if (F5_PTR_GET(((ScdAotSet4pGameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((ScdAotSet4pGameState *)g_game_state)->aot_count += 1;
    }
    F5_PTR_SET(((ScdAotSet4pGameState *)g_game_state)->aot_ptrs[idx], void, F5_PTR_GET(thread->pc, u8) + 2);
    F5_PTR_GET(thread->pc, u8)[3] |= SCD_AOT_SAT_4P_FLAG;
    F5_PTR_ADD(thread->pc, u8, SCD_AOT_4P_CMD_SIZE);
    return 1;
}

s32 scd_op_door_aot_set(ScdDoorAotThread *thread) {

    u32 idx = F5_PTR_GET(thread->pc, u8)[1];
    if (F5_PTR_GET(((ScdDoorAotGameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((ScdDoorAotGameState *)g_game_state)->aot_count++;
    }
    F5_PTR_SET(((ScdDoorAotGameState *)g_game_state)->aot_ptrs[idx], void, F5_PTR_GET(thread->pc, u8) + 2);
    F5_PTR_ADD(thread->pc, u8, SCD_DOOR_AOT_CMD_SIZE);
    return 1;
}

s32 scd_op_door_aot_set_4p(ScdDoorAot4pThread *thread) {

    u32 idx = F5_PTR_GET(thread->pc, u8)[1];
    if (F5_PTR_GET(((ScdDoorAot4pGameState *)g_game_state)->aot_ptrs[idx], void) == NULL) {
        ((ScdDoorAot4pGameState *)g_game_state)->aot_count++;
    }
    F5_PTR_SET(((ScdDoorAot4pGameState *)g_game_state)->aot_ptrs[idx], void, F5_PTR_GET(thread->pc, u8) + 2);
    F5_PTR_GET(thread->pc, u8)[3] |= SCD_AOT_SAT_4P_FLAG;
    F5_PTR_ADD(thread->pc, u8, SCD_DOOR_AOT_4P_CMD_SIZE);
    return 1;
}

s32 scd_op_item_aot_set(ScriptObj *thread) {

    s32 pad[2];
    ScdItemAotGameState *g = ((ScdItemAotGameState *)g_game_state);
    ScdItemAotCmd *cmd = F5_PTR_GET(thread->pc, ScdItemAotCmd);
    u32 item_flag_bit = cmd->item_flag_bit;
    u32 omodel_id = cmd->omodel_id;
    u32 aot_idx;
    s32 tbl;

    F5_PTR_POSTINC(thread->pc, ScdItemAotCmd);
    aot_idx = cmd->aot_idx;
    if (F5_PTR_GET(g->aot_ptrs[aot_idx], u8) == NULL) {
        g->aot_count++;
    }
    F5_PTR_SET(g->aot_ptrs[aot_idx], u8, cmd->aot_body);
    if (g->stage_no >= 4) {
        tbl = k_scd_item_flag_bank_hi;
    } else {
        tbl = k_scd_item_flag_bank_lo;
    }
    if (bitflag_test(F5_PTR(void, tbl), item_flag_bit) != 0) {
        *F5_PTR_GET(g->aot_ptrs[aot_idx], u8) = 0;
        if (omodel_id < SCD_MAX_OMODELS_U) {
            g->omodels[omodel_id].be_flg = BE_FLAG_ACTIVE_U;
            g->omodels[omodel_id].item_glint_flags = 0;
        }
    } else {
        aot_idx = cmd->glint_flags;
        if (omodel_id < SCD_MAX_OMODELS_U) {
            g->omodels[omodel_id].item_glint_flags = aot_idx;
            if (aot_idx & 2) {
                g->omodels[omodel_id].be_flg = BE_FLAG_ACTIVE_U;
            }
        }
    }
    return 1;
}

s32 scd_op_item_aot_set_4p(ScdItemAot4pThread *thread) {

    ScdItemAot4pGameState *g = ((ScdItemAot4pGameState *)g_game_state);
    ScdItemAot4pCmd *p;
    u32 id;
    u32 idx;
    u32 flg;
    s32 pad[2];
    (void)&pad;

    p = F5_PTR_GET(thread->pc, ScdItemAot4pCmd);
    flg = p->item_flag_bit;
    id = p->omodel_id;
    p->aot_sat |= SCD_AOT_SAT_4P_FLAG;
    F5_PTR_SET(thread->pc, ScdItemAot4pCmd, p + 1);
    idx = p->aot_idx;
    if (F5_PTR_GET(g->aot_ptrs[idx], u8) == NULL) {
        g->aot_count++;
    }
    F5_PTR_SET(g->aot_ptrs[idx], u8, &p->aot_sce);
    if (bitflag_test(F5_PTR(void, g->stage_no >= 4 ? k_scd_item_flag_bank_hi : k_scd_item_flag_bank_lo), flg) != 0) {
        *F5_PTR_GET(g->aot_ptrs[idx], u8) = 0;
        if (id < SCD_MAX_OMODELS) {
            g->omodels[id].be_flg = BE_FLAG_ACTIVE;
            g->omodels[id].item_glint_flags = 0;
        }
    } else {
        idx = p->glint_flags;
        if (id < SCD_MAX_OMODELS) {
            g->omodels[id].item_glint_flags = idx;
            if (idx & 2) {
                g->omodels[id].be_flg = BE_FLAG_ACTIVE;
            }
        }
    }
    return 1;
}

s32 scd_op_aot_reset(ScdAotResetThread *thread) {

    ScdAotResetCmd *p = F5_PTR_GET(thread->pc, ScdAotResetCmd);
    s32 x = p->aot_idx;
    ScdAotResetEntry *obj = F5_PTR_GET(((ScdAotResetGameState *)g_game_state)->aot_ptrs[x], ScdAotResetEntry);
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
    F5_PTR_SET(thread->pc, ScdAotResetCmd, p + 1);
    return 1;
}

s32 scd_op_aot_on(ScdAotOnThread *thread) {

    u8 *p = F5_PTR_GET(((ScdAotOnGameState *)g_game_state)->aot_ptrs[F5_PTR_GET(thread->pc, u8)[1]], u8);
    u8 *a0;

    F5_PTR_SET(g_aot_cur_entry_ptr, u8, p);
    if (p[1] & SCD_AOT_SAT_4P_FLAG) {
        a0 = p + SCD_AOT_4P_DATA_OFFS;
    } else {
        a0 = p + SCD_AOT_RECT_DATA_OFFS;
    }
    F5_FPTR_GET(k_aot_handler_table[p[0]], k_aot_handler_table_PcFn)(a0, p);
    F5_PTR_ADD(thread->pc, u8, 2);
    return 1;
}

s32 scd_op_obj_model_set(ScdOmodelSetThread *thread) {



    ScriptCmd26 *cmd = F5_PTR_GET(thread->pc, ScriptCmd26);
    ScdOmodelSetGameState *g = ((ScdOmodelSetGameState *)g_game_state);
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
    om = &g->omodels[id];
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
    if (F5_PTR_GET(((ScdOmodelSetGameState *)g_game_state)->omodel_end, Omodel368) < om + 1) {
        F5_PTR_SET(((ScdOmodelSetGameState *)g_game_state)->omodel_end, Omodel368, om + 1);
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
        F5_PTR_SET(om->parent_mtx, void, (void *)&k_gte_identity_mtx);
        break;
    case SCD_PARENT_PLAYER:
        F5_PTR_SET(om->parent_mtx, void, g->player_local_mtx);
        break;
    case SCD_PARENT_ENEMY:
        F5_PTR_SET(om->parent_mtx, void, F5_PTR_GET(g->enemy_ptrs[parent_flag & BIT_MASK_6], ScdOmodelEnemyActor)->local_mtx);
        break;
    case SCD_PARENT_OMODEL:
        F5_PTR_SET(om->parent_mtx, void, g->omodels[parent_flag & BIT_MASK_6].world_mtx);
        break;
    }
    { RoomEntryB0 *base = F5_PTR_GET(F5_PTR_GET(g->room_hdr, RoomPtr)->omodel_table, RoomEntryB0); t0 = (s32)((u32)(id * SCD_ROOM_OMODEL_ENTRY_SIZE) + F5_PTR_ADDR(base)); }
    if (F5_PTR(RoomEntryB0, t0)->md1_valid != 0) {
        omodel_init_slot(id, F5_PTR(RoomEntryB0, t0)->md1_header);
    } else {
        om->be_flg = 0;
    }
    gte_rot_matrix_yxz(&om->rot_x, om->local_mtx);
    gte_comp_matrix_asm(F5_PTR_GET(om->parent_mtx, void), om->local_mtx, om->world_mtx);
    t0 = cmd->anim_flags;
    t1 = cmd->anim_param_a;
    t2 = cmd->anim_param_b;
    if (t0 & SCD_OM_TEX_ANIM_MASK) {
        ScdOmodelTexAnimEntry *e = &((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->entries[((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count];
        e->anim_flags = t0;
        e->anim_param_a = t1;
        e->anim_param_b = t2;
        e->anim_step = 0;
        F5_PTR_SET(e->omodel, Omodel368, om);
        F5_PTR_SET(om->tex_anim_entry, void, e);
        ((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count++;
    } else {
        F5_PTR_SET(om->tex_anim_entry, void, NULL);
    }
    omodel_update_bounds(om);
    F5_PTR_SET(thread->pc, ScriptCmd26, cmd + 1);
    return 1;
}

s32 scd_op_super_set(ScdSuperSetThread *thread) {

    ScdSuperSetCmd *t0 = F5_PTR_GET(thread->pc, ScdSuperSetCmd);
    ScdSuperTarget *a3 = F5_PTR_GET(thread->target_actor, ScdSuperTarget);
    ScdSuperSetGameState *g = ((ScdSuperSetGameState *)g_game_state);
    u32 a1 = t0->parent_spec;
    u32 a2 = t0->part_spec;
    ScdSuperActor *act;
    s32 x, y;

    switch (a1 & SCD_PARENT_KIND_MASK) {
    case SCD_PARENT_WORLD:
        F5_PTR_SET(a3->parent_mtx, void, (void *)&k_gte_identity_mtx);
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & SCD_SUPER_PART_FLAG) {
            act = &g->player_actor;
            F5_PTR_SET(a3->parent_mtx, void, F5_PTR_GET(act->parts, ScdSuperPart)[a2 & BIT_MASK_7].world_mtx);
        } else {
            F5_PTR_SET(a3->parent_mtx, void, g->player_actor.local_mtx);
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & SCD_SUPER_PART_FLAG) {
            act = F5_PTR_GET(g->enemy_ptrs[a1 - SCD_PARENT_ENEMY], ScdSuperActor);
            F5_PTR_SET(a3->parent_mtx, void, F5_PTR_GET(act->parts, ScdSuperPart)[a2 & BIT_MASK_7].world_mtx);
        } else {
            F5_PTR_SET(a3->parent_mtx, void, F5_PTR_GET(g->enemy_ptrs[a1 - SCD_PARENT_ENEMY], ScdSuperActor)->local_mtx);
        }
        break;
    case SCD_PARENT_OMODEL:
        F5_PTR_SET(a3->parent_mtx, void, g->omodels[a1 - SCD_PARENT_OMODEL].world_mtx);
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
    a3->rot_y = y;
    a3->rot_z = a1;
    F5_PTR_SET(thread->pc, ScdSuperSetCmd, t0 + 1);
    return 1;
}

s32 scd_op_super_on(ScdSuperOnThread *thread) {

    MATRIX m1;
    MATRIX m2;
    ScdSuperVec sv;
    ScdSuperVec v;
    MATRIX *mp;
    ScdSuperOnCmd *cmd;
    ScdSuperOnActor *ent;
    ScdSuperVec *svp;
    u32 a1, a2;

    cmd = F5_PTR_GET(thread->pc, ScdSuperOnCmd);
    a1 = cmd->parent_spec;
    a2 = cmd->part_spec;
    switch (a1 & SCD_PARENT_KIND_MASK) {
    case SCD_PARENT_WORLD:
        mp = &k_gte_identity_mtx;
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & SCD_SUPER_PART_FLAG) {
            ent = &g_player_actor;
            mp = &F5_PTR_GET(ent->parts, ScdSuperOnPart)[a2 & BIT_MASK_7].world_mtx;
        } else {
            mp = &g_player_actor.local_mtx;
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & SCD_SUPER_PART_FLAG) {
            ent = F5_PTR_GET(((ScdSuperOnGameState *)g_game_state)->arr[a1 - SCD_PARENT_ENEMY], ScdSuperOnActor);
            mp = &F5_PTR_GET(ent->parts, ScdSuperOnPart)[a2 & BIT_MASK_7].world_mtx;
        } else {
            mp = &F5_PTR_GET(((ScdSuperOnGameState *)g_game_state)->arr[a1 - SCD_PARENT_ENEMY], ScdSuperOnActor)->local_mtx;
        }
        break;
    case SCD_PARENT_OMODEL:
        mp = &((ScdSuperOnActor *)g_omodel_array)[a1 - SCD_PARENT_OMODEL].world_mtx;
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
    ent = F5_PTR_GET(thread->target_actor, ScdSuperOnActor);
    ent->local_mtx.t[0] = m2.t[0];
    ent->local_mtx.t[1] = m2.t[1];
    ent->local_mtx.t[2] = m2.t[2];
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
        ScdSuperOnCmd *npc;
        ent->rot_y = ry;
        z0 = sv.vz;
        if ((F5_PTR_ADDR(svp) << 1) & 1U) { ent->rot_x = z0; ent->rot_y = ry; ent->rot_x = ry; ent->rot_z = ry; }
        rz = z0 + ANGLE_90;
        ent->rot_z = rz;
        if ((F5_PTR_ADDR(ent) << 1) & 1U) { ent->rot_z = rz; ent->rot_y = ry; ent->rot_x = ry; ent->rot_z = ry; }
        npc = cmd + 1;
        F5_PTR_SET(thread->pc, ScdSuperOnCmd, npc);
        if ((F5_PTR_ADDR(cmd) << 1) & 1U) { ent->rot_y = ry; ent->rot_x = ry; ent->rot_z = ry; F5_PTR_SET(thread->pc, ScdSuperOnCmd, npc); }
    }
    return 1;
}

s32 scd_op_super_reset(ScdSuperResetThread *thread) {

    ScdSuperResetCmd *cmd;
    ScdActorWork *actor;
    s32 a, b, c;

    actor = F5_PTR_GET(thread->target_actor, ScdActorWork);
    cmd = F5_PTR_GET(thread->pc, ScdSuperResetCmd);
    F5_PTR_SET(actor->super_mtx, s32, (s32 *)&k_gte_identity_mtx);
    actor->pos_x = actor->old_pos_x;
    actor->pos_y = actor->old_pos_y;
    actor->pos_z = actor->old_pos_z;
    a = cmd->rot_x;
    b = cmd->rot_y;
    c = cmd->rot_z;
    actor->cdir_x = a;
    actor->cdir_y = b;
    actor->cdir_z = c;
    F5_PTR_SET(thread->pc, ScdSuperResetCmd, cmd + 1);
    return 1;
}

s32 scd_op_work_set(ScdWorkSetThread *thread) {

    s32 *z = thread->speed_regs;
    u8 *p;
    s32 cmd;
    s32 id;

    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;

    p = F5_PTR_GET(thread->pc, u8);
    cmd = p[1];
    id = ((s8 *)p)[2];
    F5_PTR_SET(thread->pc, u8, p + 3);

    switch (cmd) {
    case SCD_WORK_PLAYER:
        F5_PTR_SET(thread->target_actor, void, F5_PTR_GET(((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[0], void));
        break;
    case SCD_WORK_PARTNER:
        F5_PTR_SET(thread->target_actor, void, F5_PTR_GET(((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[1], void));
        break;
    case SCD_WORK_ENEMY:
        F5_PTR_SET(thread->target_actor, void, F5_PTR_GET(((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[id + 2], void));
        break;
    case SCD_WORK_OMODEL:
        F5_PTR_SET(thread->target_actor, void, &((ScdWorkSetOmodel *)g_omodel_array)[id]);
        break;
    case SCD_WORK_DOORTRANS:
        F5_PTR_SET(thread->target_actor, void, F5_PTR_GET(g_doortrans_obj_ptrs[id], void));
        break;
    }
    return 1;
}

s32 scd_op_parts_set(ScdPartsSetThread *thread) {

    s8 field_kind;
    u16 value;
    ScdPartsSetCmd *cmd;
    ScdPartSlot *part;

    cmd = F5_PTR_GET(thread->pc, ScdPartsSetCmd);
    field_kind = cmd->field_kind;
    value = cmd->value;
    part = &F5_PTR_GET(F5_PTR_GET(thread->target_actor, ScdPartsActor)->parts, ScdPartSlot)[cmd->part_idx];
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
    F5_PTR_POSTINC(thread->pc, ScdPartsSetCmd);
    return 1;
}

s32 scd_op_speed_set(ScdSpeedSetThread *thread) {
    ScdSpeedSetCmd *p = F5_PTR_GET(thread->pc, ScdSpeedSetCmd);
    u32 idx = p->reg_idx;
    u16 val = p->value;
    F5_PTR_SET(thread->pc, ScdSpeedSetCmd, p + 1);
    idx[thread->speed_words] = val;
    return 1;
}

s32 scd_op_add_speed(ScdAddSpeedThread *thread) {
    s32 dx = thread->spd_x;
    ScdAddSpeedActor *sub = F5_PTR_GET(thread->target_actor, ScdAddSpeedActor);
    s32 dy = thread->spd_y;
    s32 dz = thread->spd_z;
    s32 rx, ry, rz;

    sub->pos_x += dx;
    sub->pos_y += dy;
    sub->pos_z += dz;
    rx = thread->rot_spd_x;
    ry = thread->rot_spd_y;
    rz = thread->rot_spd_z;
    sub->rot_x += rx;
    sub->rot_y += ry;
    sub->rot_z += rz;
    thread->pc++;
    return 1;
}

s32 scd_op_add_aspeed(ScdAddAspeedThread *thread) {
    thread->spd_x += thread->acc_x;
    thread->spd_y += thread->acc_y;
    thread->spd_z += thread->acc_z;
    thread->rot_spd_x += thread->rot_acc_x;
    thread->rot_spd_y += thread->rot_acc_y;
    thread->rot_spd_z += thread->rot_acc_z;
    F5_PTR_POSTINC(thread->pc, u8);
    return 1;
}

s32 scd_op_pos_set(ScdPosSetThread *thread) {
    ScdPosSetCmd *a = F5_PTR_GET(thread->pc, ScdPosSetCmd);
    ScdPosSetActor *b = F5_PTR_GET(thread->target_actor, ScdPosSetActor);
    s32 x = a->pos_x;
    s32 y = a->pos_y;
    s32 z = a->pos_z;

    b->pos_x = x;
    b->pos_y = y;
    b->pos_z = z;
    F5_PTR_SET(thread->pc, ScdPosSetCmd, a + 1);
    return 1;
}

s32 scd_op_dir_set(ScdDirSetThread *thread) {
    ScdDirSetCmd *cmd = F5_PTR_GET(thread->pc, ScdDirSetCmd);
    ScdDirSetActor *dst = F5_PTR_GET(thread->target_actor, ScdDirSetActor);
    s32 x = cmd->rot_x;
    s32 y = cmd->rot_y;
    s32 z = cmd->rot_z;
    dst->rot_x = x;
    dst->rot_y = y;
    dst->rot_z = z;
    F5_PTR_SET(thread->pc, ScdDirSetCmd, cmd + 1);
    return 1;
}

s32 scd_op_member_set(ScdMemberSetThread *thread) {
    ScdMemberSetCmd *cmd;

    cmd = F5_PTR_GET(thread->pc, ScdMemberSetCmd);
    scd_write_actor_member(F5_PTR_GET(thread->target_actor, u8), cmd->member_id, cmd->value);
    F5_PTR_POSTINC(thread->pc, ScdMemberSetCmd);
    return 1;
}

s32 scd_op_member_set2(ScdMemberCalcThread *thread) {

    u8 *p = F5_PTR_GET(thread->pc, u8);
    scd_write_actor_member(F5_PTR(u8, thread->target_actor), p[1], g_scd_work_vars[p[2]]);
    F5_PTR_ADD(thread->pc, u8, 3);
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

s32 scd_op_member_copy(ScdMemberCalcThread *thread) {

    s8 *p;
    s32 idx;
    s32 a1;

    p = (s8 *)F5_PTR_GET(thread->pc, u8);
    idx = p[1];
    a1 = p[2];
    p += 3;
    F5_PTR_SET(thread->pc, u8, (u8 *)p);
    g_scd_work_vars[idx] = scd_read_actor_member(F5_PTR(u8, thread->target_actor), a1);
    return 1;
}

s32 scd_op_member_cmp(ScdMemberCmpThread *thread) {
    ScdMemberCmpCmd *cmd = F5_PTR_GET(thread->pc, ScdMemberCmpCmd);
    u32 op = cmd->member_and_op;
    s32 val = cmd->imm;
    s32 lhs;

    F5_PTR_SET(thread->pc, ScdMemberCmpCmd, cmd + 1);
    lhs = scd_read_actor_member(F5_PTR(u8, thread->target_actor), op >> 8);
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

s32 scd_op_member_calc(ScdMemberCalcThread *thread) {
    ScdMemberCalcCmd *cmd = (ScdMemberCalcCmd *)F5_PTR_GET(thread->pc, u8);
    u32 v1 = cmd->op_and_member;
    s32 v2 = cmd->imm;

    scd_apply_alu_op(v1 >> 8, scd_get_actor_member_ptr(F5_PTR(u8, thread->target_actor), v1 & BYTE_MASK), v2);
    F5_PTR_ADD(thread->pc, u8, 6);
    return 1;
}

s32 scd_op_member_calc2(ScdMemberCalc2Thread *thread) {

    u16 *tmp = (u16 *)scd_get_actor_member_ptr(F5_PTR(u8, thread->target_actor), F5_PTR_GET(thread->pc, u8)[2]);
    scd_apply_alu_op(F5_PTR_GET(thread->pc, u8)[1], tmp, g_scd_work_vars[F5_PTR_GET(thread->pc, u8)[3]]);
    F5_PTR_ADD(thread->pc, u8, 4);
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

s32 scd_op_dir_ck(ScdDirCkThread *thread) {
    ScdDirCkCmd *cmd;

    cmd = F5_PTR_ADD(thread->pc, ScdDirCkCmd, 1);
    return actor_calc_turn_step_xz(F5_PTR_GET(thread->target_actor, void), cmd[-1].target_x, cmd[-1].target_z, cmd[-1].cone_half) == 0;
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

    if (((ScdRandItemGameState *)g_game_state)->stage_room.s == 0 || ((ScdRandItemGameState *)g_game_state)->stage_room.w == SCD_STAGE_ROOM_INTRO_SKIP) {
        return;
    }
    if (((ScdRandItemGameState *)g_game_state)->player_char_id == SCD_RAND_SKIP_CHAR_HUNK || ((ScdRandItemGameState *)g_game_state)->player_char_id == SCD_RAND_SKIP_CHAR_TOFU) {
        g_scd_rand_last_char_id = ((ScdRandItemGameState *)g_game_state)->player_char_id;
        return;
    }
    if (g_scd_rand_last_char_id == SCD_RAND_SKIP_CHAR_HUNK || g_scd_rand_last_char_id == SCD_RAND_SKIP_CHAR_TOFU) {
        g_scd_rand_last_char_id = ((ScdRandItemGameState *)g_game_state)->player_char_id;
        return;
    }

    idx = 0;
    count = 0;
    saved_rng = g_lcg_rng_seed;
    total = ((ScdRandItemGameState *)g_game_state)->aot_count;
    char_idx = ((ScdRandItemGameState *)g_game_state)->event_flags >> 31;
    g_scd_rand_last_char_id = ((ScdRandItemGameState *)g_game_state)->player_char_id;

    while (1) {
        ItemObj *item;
        u8 *entry = NULL;

        if (count >= total) {
            break;
        }
        item = F5_PTR_GET(((ScdRandItemGameState *)g_game_state)->aot_ptrs[idx++], ItemObj);

        if (item == NULL) {
            continue;
        }
        do { count++; } while (0);
        if (item->aot_sce != 2) {
            continue;
        }

        g_lcg_rng_seed = k_scd_rand_seed_table[((ScdRandItemGameState *)g_game_state)->rand_seed_flags >> 4] * item->item_flag_bit * SCD_LCG_MULT + SCD_LCG_INC;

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
            { f32 r; RAND_ROUND(r, 9.0, 0.0); r_idx = (s32)r; entry = F5_PTR_GET(F5_PTR_GET(k_scd_rand_item_table_ptrs[char_idx | ((F5_PTR_ADDR(item) << 1) & 1U)], RandTable)->ammo_tbl, u8) + r_idx * 2; }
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
            { f32 r; RAND_ROUND(r, 7.0, 0.0); r_idx = (s32)r; entry = F5_PTR_GET(F5_PTR_GET(k_scd_rand_item_table_ptrs[char_idx | ((F5_PTR_ADDR(item) << 1) & 1U)], RandTable)->herb_tbl, u8) + r_idx * 2; }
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
                s32 has_obj = ((ScdRandItemGameState *)g_game_state)->omodel_flags[slot].be_flg;
                RoomEntryB0 *base = F5_PTR_GET(g_rdt_rand_item_omd_buf, RoomEntryB0);
                if (base != NULL && has_obj != 0) {
                    omodel_init_slot(slot, base[entry[1]].md1_header);
                }
            }
        }
    }

    g_lcg_rng_seed = saved_rng;
}
