/* ovl01/game/scd_vm_core.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_enums.h"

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
    ScdEnemySeActor **enemy_list_end;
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
    ScdResetRoomHdr *room_hdr;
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
    u8 pad0[0x1827C];
    ScdEventRoomHdr *room_hdr;
    u8 pad1[0xC];
    ScdEventActorSlot **enemy_list_end;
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
    u8 *pc;
    u8 pad2[0xA0];
    u8 if_stack[4][0x20];
    u8 *if_sp_ptr;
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
    ScdGlintRoomHdr *room_hdr;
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
    ScdRoomScriptHdr *room_hdr;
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
    ScdMainScriptHdr *room_hdr;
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
    u8 *pc;
    u8 pad20[0x120];
    u8 **if_sp_ptr;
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
    void *if_sp_ptr;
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
    u8 *pc;
    u8 pad3[0x80];
    u16 loop_cnt[4][4];
} ScdSleepThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad1[5];
    u8 loop_sp[4];
    u8 pad2[0x10];
    u8 *pc;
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
    u8 *pc; u8 *loop_start[4][4]; u8 *loop_end[4][4]; u16 loop_cnt[4][4];
} ScdForThread;
typedef struct { u8 op, pad; s16 end_ofs; s16 count; } ScdForCmd;
typedef struct { u8 op; u8 pad; s16 end_ofs; u8 unused; u8 var_idx; } ScriptOp;
typedef struct { u8 pad0[2]; s8 gosub_depth; u8 pad3; u8 if_sp[4]; u8 loop_sp[4]; u8 saved_if_sp[4][4]; ScriptOp *pc; u8 *loop_start[4][4]; u8 *loop_end[4][4]; u16 loop_cnt[4][4]; } ScdFor2Thread;
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 if_sp[4]; s8 loop_sp[4]; u8 saved_if_sp[4][4];
    u8 *pc; u8 *loop_start[4][4]; u8 *loop_end[4][4]; u16 loop_cnt[4][4];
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
    u8 *pc;
    u8 *loop_start[4][4];
    u8 *loop_end[4][4];
} ScdDoThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3[5];
    s8 loop_sp[4];
    u8 padC[0x10];
    u8 *pc;
    u8 *loop_start[4][4];
} ScdEdwhileThread;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdCondThread;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad3;
    u8 if_sp[4];
    u8 loop_sp[4];
    u8 saved_if_sp[4][4];
    u8 *pc;
    u8 pad20[0x40];
    u8 *loop_end[4][4];
} ScdSwitchThread;
typedef struct {
    u8 op;
    u8 target_if_sp;
    u8 target_loop_sp;
    u8 pad;
    s16 rel_ofs;
} ScdGotoCmd;
typedef struct {
    u8 pad0[2];
    s8 gosub_depth;
    u8 pad1[1];
    u8 if_sp[4];
    u8 loop_sp[4];
    u8 pad2[0x10];
    ScdGotoCmd *pc;
    u8 pad3[0xA0];
    s32 if_stack[4][8];
    s32 *if_sp_ptr;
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
    u8 *pc;
    u8 pad20[0xA0];
    ScdIfStackFrame if_stack[4];
    ScdIfStackFrame *if_sp_ptr;
    u8 *ret_pc[4];
} ScdGosubThread;
typedef struct {
    u8 pad0[2];
    u8 gosub_depth;
    u8 pad3[1];
    s8 if_sp[0x18];
    s32 pc;
    u8 pad20[0x120];
    s32 *if_sp_ptr;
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
    u8 *pc;
} ScdWorkCopyThread;
typedef union {
    u16 h;
    u8 b[2];
} ScdWorkVarWord;
typedef struct { u8 pad[0x1C]; u8 *pc; } ScdCkFlagThread;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
} ScdSetFlagThread;
typedef struct { u8 pad00[0x1C]; u8 *pc; } ScdWork;
typedef struct { u8 op; u8 pad; u16 var_and_op; s16 imm; } ScdOp;
typedef struct { u8 pad00[0x1C]; ScdOp *pc; } ScdWork2;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    ScdCalcCmd *pc;
} ScdCalcThread;
typedef struct {
    u8 op;
    u8 alu_op;
    u8 dst_var;
    u8 src_var;
} ScdCalc2Cmd;
typedef struct {
    u8 pad[0x1C];
    ScdCalc2Cmd *pc;
} ScdCalc2Thread;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
} ScdCutChgGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdCutChgThread;
typedef struct {
    u8 pad[0x19A5C];
    s32 event_flags;
} ScdCutOldGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    u8 *pc;
} ScdCutAutoThread;
typedef struct {
    u8 pad0[2];
    u8 a;
    u8 b;
    u8 pad4[0x10];
} ScdCamSwitchEntry;
typedef struct {
    u8 pad0[0x28];
    ScdCamSwitchEntry *cam_switches;
} ScdCutReplaceRoomHdr;
typedef struct {
    u8 pad0[2];
    u8 cur_cut_id;
} ScdCurCutInfo;
typedef struct {
    u8 pad0[0x1827C];
    ScdCutReplaceRoomHdr *room_hdr;
    u8 pad18280[0x14];
    ScdCurCutInfo *cur_cut_info;
    u8 pad18298[0x17A4];
    u32 game_flags;
} ScdCutReplaceGameState;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
} ScdCutReplaceThread;
typedef struct {
    u8 enable_flag;
    u8 unused_1;
    u8 cut_id;
    u8 pad[0x11];
} ScdCamBeEntry;
typedef struct {
    u8 pad[0x28];
    ScdCamBeEntry *cam_switches;
} ScdCutBeRoomHdr;
typedef struct {
    u8 pad[0x1827C];
    ScdCutBeRoomHdr *room_hdr;
} ScdCutBeGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdCutBeThread;
typedef struct {
    u8 pad[0x19A60];
    u32 scenario_flags;
} ScdMessageGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdMessageThread;
typedef struct {
    u8 pad0[0x184B0];
    void *aot_ptrs[256];
    u8 pad1[0x20F54 - 0x184B0 - 256 * 4];
    u8 aot_count;
} ScdAotSetGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdAotSetThread;
typedef struct {
    u8 pad0[0x184B0];
    void *aot_ptrs[256];
    u8 pad1[0x20F54 - 0x184B0 - 256 * 4];
    u8 aot_count;
} ScdAotSet4pGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdAotSet4pThread;
typedef struct {
    u8 pad0[0x184B0];
    void *aot_ptrs[256];
    u8 pad1[0x86A4];
    u8 aot_count;
} ScdDoorAotGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdDoorAotThread;
typedef struct {
    u8 pad0[0x184B0];
    void *aot_ptrs[256];
    u8 pad1[0x86A4];
    u8 aot_count;
} ScdDoorAot4pGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
} ScdDoorAot4pThread;
typedef struct {
    u32 be_flg;
    u8 pad4[0x1DD];
    u8 item_glint_flags;
    u8 pad1E2[0x186];
} ScdItemAotOmodel;
typedef struct {
    u8 pad0[0x184B0];
    u8 *aot_ptrs[32];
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
    ScdItemAotCmd *pc;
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
    ScdItemAot4pCmd *pc;
} ScdItemAot4pThread;
typedef struct {
    u32 be_flg;
    u8 pad04[0x1DD];
    u8 item_glint_flags;
    u8 pad1E2[0x368 - 0x1E2];
} ScdItemAot4pOmodel;
typedef struct {
    u8 pad0[0x184B0];
    u8 *aot_ptrs[64];
    u8 pad185B0[0x1A248 - 0x185B0];
    ScdItemAot4pOmodel omodels[32];
    u8 pad20F48[0x20F54 - 0x20F48];
    u8 aot_count;
    u8 pad20F55[0x215F8 - 0x20F55];
    s16 stage_no;
} ScdItemAot4pGameState;
typedef struct { s16 x; s16 y; s16 z; } Vec3s;
typedef struct { u8 sce; u8 sat; u8 pad2[0xA]; Vec3s data_rect; u8 pad12[2]; Vec3s data_4p; } ScdAotResetEntry;
typedef struct { u8 pad0[0x184B0]; ScdAotResetEntry *aot_ptrs[256]; } ScdAotResetGameState;
typedef struct { u8 op; s8 aot_idx; u8 new_sce; u8 new_sat; s16 x; s16 y; s16 z; } ScdAotResetCmd;
typedef struct { u8 pad[0x1C]; ScdAotResetCmd *pc; } ScdAotResetThread;
typedef struct {
    u8 pad[0x184B0];
    u8 *aot_ptrs[256];
} ScdAotOnGameState;
typedef struct {
    u8 pad[0x1C];
    u8 *pc;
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
    ScriptCmd26 *pc;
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
    void *parent_mtx;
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
    void *tex_anim_entry;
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
    RoomEntryB0 *omodel_table;
} RoomPtr;
typedef struct {
    u8 pad0[0x1827C];
    RoomPtr *room_hdr;
    u8 pad18280[0x1814];
    u8 player_local_mtx[0x2A4];
    u8 *enemy_ptrs[0x144];
    Omodel368 omodels[32];
    Omodel368 *omodel_end;
} ScdOmodelSetGameState;
typedef struct {
    u8 anim_flags;
    u8 anim_step;
    u8 anim_param_a;
    u8 anim_param_b;
    u8 pad04[0x14];
    Omodel368 *omodel;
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
    ScdSuperPart *parts;
} ScdSuperActor;
typedef struct {
    u8 pad0[0x44];
    u8 world_mtx[0x324];
} ScdSuperOmodel;
typedef struct {
    u8 pad0[0x19A80];
    ScdSuperActor player_actor;
    u8 pad19CB8[0x80];
    ScdSuperActor *enemy_ptrs[16];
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
    u16 pad6A;
    u8 pad6C[4];
    void *parent_mtx;
} ScdSuperTarget;
typedef struct {
    u8 op, pad, parent_spec, part_spec;
    s16 pos_x, pos_y, pos_z, rot_x, rot_y, rot_z;
} ScdSuperSetCmd;
typedef struct {
    u8 pad0[0x1C];
    ScdSuperSetCmd *pc;
    u8 pad20[0x134];
    ScdSuperTarget *target_actor;
} ScdSuperSetThread;
typedef struct {
    s16 m[3][3];
    s16 pad;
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
    ScdSuperOnPart *parts;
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
    ScdSuperOnCmd *pc;
    u8 pad20[0x134];
    ScdSuperOnActor *target_actor;
} ScdSuperOnThread;
typedef struct {
    u8 pad0[0x19D38];
    ScdSuperOnActor *arr[64];
} ScdSuperOnGameState;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
    u8 pad20[0x134];
    void *target_actor;
    s32 speed_regs[6];
} ScdWorkSetThread;
typedef struct {
    u8 pad0[0x19D38];
    void *enemy_ptrs[16];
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
    ScdSpeedSetCmd *pc;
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
    ScdAddSpeedActor *target_actor;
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
    ScdPosSetCmd *pc;
    u8 pad20[0x134];
    ScdPosSetActor *target_actor;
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
    ScdDirSetCmd *pc;
    u8 pad20[0x134];
    ScdDirSetActor *target_actor;
} ScdDirSetThread;
typedef struct {
    u16 op_pad;
    u16 member_and_op;
    s16 imm;
} ScdMemberCmpCmd;
typedef struct {
    u8 pad0[0x1C];
    ScdMemberCmpCmd *pc;
    u8 pad1[0x154 - 0x20];
    s32 target_actor;
} ScdMemberCmpThread;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
    u8 pad1[0x154 - 0x20];
    s32 target_actor;
} ScdMemberCalcThread;
typedef struct {
    u8 pad0[0x1C];
    u8 *pc;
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
    ItemObj *aot_ptrs[64];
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
    u8 *ammo_tbl;
    u8 *herb_tbl;
} RandTable;

extern s32 g_scd_vm_prng_seed;
extern ScdEnemySeActor *g_npc_enemy_ptr_list[];
extern Pair2 k_scd_enemy_se_pair_table[];
extern u8 g_scd_frame_trigger_latch;
extern u16 g_player_event_id;
extern u8 g_rom_voice_volume;
extern s32 g_bg_mask_cam_flags[64];
extern s32 g_aot_trigger_table[];
extern ScdMsgWorkView g_msg_work;
extern u8 g_scd_rbj_reset_flag;
extern u32 *k_scd_flag_bank_ptrs[];
extern u16 g_scd_member_is_u8_flag;
extern u8 g_scd_prev_camera_cut;
extern u8 g_cam_cut_pending_flag;
extern s32 k_scd_item_flag_bank_lo;
extern s32 k_scd_item_flag_bank_hi;
extern s32 (*k_aot_handler_table[])(u8 *, u8 *);
extern u8 *g_aot_cur_entry_ptr;
extern ScdSuperOnActor g_player_actor;
extern void *g_doortrans_obj_ptrs[];
extern s32 g_lcg_rng_seed;
extern u8 *g_rdt_rand_item_omd_buf;
extern s32 g_scd_rand_last_char_id;
extern RandTable *k_scd_rand_item_table_ptrs[2];
extern s32 k_scd_rand_seed_table[];

extern void omodel_pre_anim_noop(s32, ScdOmodelAnimElem *);
extern void omodel_post_anim_noop(s32, ScdOmodelAnimElem *);
extern void esp_spawn_basic(u32, s32, s32 *, SVECTOR *);
extern s32 fade_start_channel();
extern s32 fade_set_channel_rect();
extern void rdt_room_compact_models();
extern void camutil_switch_camera_cut(s32);
extern s32 msg_open_dialogue(s32, s32, s32, u32);
extern s32 bitflag_test(s32, u32);
extern void omodel_update_bounds(Omodel368 *);
extern void gte_apply_matrix_sv_asm(MATRIX *, ScdSuperVec *, ScdSuperVec *);
extern s32 wpn_vec_to_yaw_pitch(ScdSuperVec *, ScdSuperVec *);
extern s32 actor_calc_turn_step_xz();
typedef s32 (*ScdOpcodeHandlerFn)(void *);
extern u16 camutil_bswap16(s16);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void omodel_init_slot();
extern u8 g_game_state[];
extern u8 g_omodel_array[];
extern u8 g_omodel_tex_anim_table[];
extern u8 *g_scd_event_script_base_ptr[1];
extern u8 g_scd_vm_work[];
extern s16 g_scd_work_vars[];
extern MATRIX k_gte_identity_mtx;
extern ScdOpcodeHandlerFn k_scd_opcode_handler_table[];
void scd_clear_aot_table(void);
void scd_execute_all_threads(void);
s32 scd_eval_cond_expr(ScdCondThread *arg0, u8 *arg1, u8 arg2);
void scd_apply_alu_op(u32 arg0, u16 *arg1, s32 arg2);
void scd_set_active_cut(s32 arg0);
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
    s32 *super_mtx;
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

void scd_write_actor_member(u8 *arg0, s32 arg1, s32 arg2);
s32 scd_read_actor_member(u8 *arg0, s32 arg1);
void *scd_get_actor_member_ptr(u8 *arg0, s32 arg1);

void scd_init_all_threads(void) {

    s32 i;
    ScdThreadInit *p = (ScdThreadInit *)g_scd_vm_work;

    i = 14;
    do {
        i--;
        p->thread_id = i;
        p->active = 0;
        p->gosub_depth = 0;
        p->if_sp = -1;
        p->loop_sp = -1;
        p++;
    } while (i != 0);
    g_scd_vm_prng_seed = 0x138201C3;
}

void scd_debug_init_noop(void) {

}

void scd_debug_trace_op_noop(u8 arg0) {

}

s32 scd_get_enemy_motion_group(s32 arg0) {
    if (arg0 == 0x10) {
        return 0x10;
    }
    return 0x80;
}

void scd_resolve_enemy_se_pair(void) {

    s32 swap;
    Pair2 *p;
    s32 idx;
    u32 target;
    ScdEnemySeActor **ep;

    if ((((ScdSePairVmWork *)g_scd_vm_work)->u.w & 0xFFFF0000U) == 0) {
        ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = 0xFF;
        return;
    }
    swap = 0;
    p = k_scd_enemy_se_pair_table;
    target = ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_a;
    for (idx = 0; p->a != 0xFF; p++, idx++) {
        if (p->a == target && (((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == 0 || ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == p->b)) {
            goto found;
        }
        if (p->b == target && (((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == 0 || ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b == p->a)) {
            goto found_swap;
        }
    }
    ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = 0xFF;
    return;
found_swap:
    swap = 1;
found:
    ((ScdSePairGameState *)g_game_state)->enemy_se_pair_idx = idx;
    for (ep = g_npc_enemy_ptr_list; ep != ((ScdSePairGameState *)g_game_state)->enemy_list_end; ep++) {
        ScdEnemySeActor *e = *ep;
        if (e->be_flg & 1) {
            if (e->se_group_id == ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_a) {
                if (swap == 1) {
                    e->be_flg |= 0x2000;
                }
            } else if (e->se_group_id == ((ScdSePairVmWork *)g_scd_vm_work)->u.b.se_id_b && swap == 0) {
                e->be_flg |= 0x2000;
            }
        }
    }
}

void scd_advance_prng(void) {

    u32 temp_v1;
    u32 temp_a0;

    temp_a0 = ((ScdPrngVmWork *)g_scd_vm_work)->prng_state * 2;
    temp_v1 = ((((ScdPrngVmWork *)g_scd_vm_work)->prng_state + (temp_a0 >> 16)) & 0xFFFF) + (temp_a0 & 0xFFFF0000);
    ((ScdPrngVmWork *)g_scd_vm_work)->prng_state = temp_v1;
    ((ScdPrngGameState *)g_game_state)->scd_prng_val = (s16)temp_v1;
}

void scd_reset_room_objects(void) {

    ScdResetObjGameState *g = ((ScdResetObjGameState *)g_game_state);
    ScdResetOmodel *p;
    s32 i;
    g->aot_work_a = 0;
    g->aot_work_b = 0;
    p = g->omodels;
    for (i = 32; i != 0; i--) {
        p->be_flg = 0;
        p->item_glint_flags = 0;
        p++;
    }
    for (i = g->room_hdr->omodel_count; i != 0; i--) {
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

    ScdEventActorSlot **pp;
    ScdEventActorSlot *p;
    ScdEventActorSlot *end;
    g_player_event_id = 0xFFFF;
    for (pp = (ScdEventActorSlot **)((u8 *)&g_player_event_id + 0x2B6); pp != ((ScdEventIdGameState *)g_game_state)->enemy_list_end; pp++) {
        if ((*pp)->flags & 1) {
            (*pp)->event_id = 0xFFFF;
        }
    }
    p = (ScdEventActorSlot *)g_omodel_array;
    end = p + ((ScdEventIdGameState *)g_game_state)->room_hdr->count;
    for (; p < end; p++) {
        if (p->flags & 1) {
            p->event_id = 0xFFFF;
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
    } while (i < 10U);
    scd_clear_aot_table();
    g->scd_room_flags = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_0 = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_1 = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->se_slot_2 = 0;
    g_rom_voice_volume = 0x78;
    ((ScdRoomResetGameState *)g_game_state)->event_flags &= ~0x800;
    ((ScdRoomResetGameState *)g_game_state)->event_flags &= ~0x400;
    g->scd_timer_a = 0;
    g->scd_timer_b = 0;
    g->scd_var_a = -1;
    g->scd_var_b = -1;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_0 = 0xFF;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_1 = 0xFF;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->bgm_slot_2 = 0xFF;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_id_a = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_id_b = 0;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->enemy_se_bank = 0xFF;
    ((ScdRoomResetVmWork *)g_scd_vm_work)->saved_enemy_ptr = ((ScdRoomResetGameState *)g_game_state)->active_enemy_ptr;
    p = g_bg_mask_cam_flags;
    i = 0x40;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (((ScdRoomResetGameState *)g_game_state)->player_be_flg & 0x400) {
        ((ScdRoomResetGameState *)g_game_state)->player_be_flg &= ~0x400;
    }
    ((ScdRoomResetGameState *)g_game_state)->pl_weapon_id &= 0xFFF;
}

void scd_clear_aot_table(void) {

    s32 *var_v0;
    s32 var_v1;

    var_v0 = g_aot_trigger_table;
    var_v1 = 0x20;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    g_game_state[0x20F54] = 0;
}

void scd_load_thread_entry(ScdLoadThreadCtx *arg0, s32 arg1) {

    u8 *base = g_scd_event_script_base_ptr[0];
    u32 off = ((u16 *)base)[arg1];

    arg0->pc = base + off;
    arg0->active = 1;
    arg0->if_sp_ptr = arg0->if_stack[arg0->gosub_depth];
    arg0->flags = 0;
    arg0->if_sp = -1;
    arg0->loop_sp = -1;
}

void scd_spawn_event_thread(u32 arg0, s32 arg1) {

    ScdSpawnVmWork *g = ((ScdSpawnVmWork *)g_scd_vm_work);
    ScdSpawnThreadSlot *p;
    s32 *q;
    s32 i;
    if (g->sub_mode == 0) {
        if (arg0 >= 10) {
            arg0 = 2;
            while (g->slots[arg0].active != 0 && arg0 != 9) {
                arg0++;
                if (arg0 >= 10) return;
            }
        }
    } else {
        if (arg0 >= 14) {
            arg0 = 10;
            while (g->slots[arg0].active != 0 && arg0 != 13) {
                arg0++;
                if (arg0 >= 14) return;
            }
        }
    }
    p = &g->slots[arg0];
    p->gosub_depth = 0;
    q = p->speed_regs;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)arg1 << 1) & 1U) { g->slots[0].speed_regs[0] = i; scd_load_thread_entry(q, arg1); } else { scd_load_thread_entry(p, arg1); }
}

void scd_update_dynamic_col_anims(void) {

    u32 i;
    ScdOmodelAnimElem *p;
    u32 cnt = ((ScdOmodelAnimTable *)g_omodel_tex_anim_table)->cnt;

    if (cnt != 0) {
        i = 0;
        p = ((ScdOmodelAnimTable *)g_omodel_tex_anim_table)->arr;
        do {
            if (p->flags & 0x80) {
                omodel_pre_anim_noop(i, p);
            } else if (p->flags & 0x40) {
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
    u32 count = ((ScdGlintGameState *)g_game_state)->room_hdr->count;
    u32 i = 0;

    while (i < count) {
        ScdGlintOmodel *cur = &((ScdGlintOmodel *)g_omodel_array)[i++];
        if (cur->be_flg & 1) {
            u32 v = cur->item_glint_flags;
            if (v & 0x80) {
                v = (v & 0x60) >> 5;
                sv.vx = 0;
                sv.vy = -90;
                sv.vz = 0;
                if (v == 0) {
                    v = 1;
                }
                esp_spawn_basic((((v * 8) + 7) << 16) | 0x05002800, 0, cur->world_mtx, &sv);
            }
        }
    }
}

void scd_check_room_fade_trigger(void) {

    if (((ScdFadeTrigGameState *)g_game_state)->event_flags & 0x80000) {
        fade_start_channel(0x102, -0x8000, 2, 7);
        fade_set_channel_rect(2, 0x1800, 0, 0);
    }
}

void scd_run_room_init_scripts(void) {

    scd_advance_prng();
    scd_reset_frame_triggers();
    scd_reset_room_vm_state();
    ((ScdInitRunVmWork *)g_scd_vm_work)->sub_mode = 0;
    ((ScdInitRunVmWork *)g_scd_vm_work)->script_base_ptr = ((ScdInitRunGameState *)g_game_state)->room_hdr->init_script_ptr;
    scd_spawn_event_thread(0, 0);
    ((ScdInitRunVmWork *)g_scd_vm_work)->script_base_ptr = ((ScdInitRunGameState *)g_game_state)->room_hdr->main_script_ptr;
    scd_spawn_event_thread(1, 0);
    scd_execute_all_threads();
    scd_resolve_enemy_se_pair();
    scd_update_dynamic_col_anims();
    scd_post_init_noop();
    scd_spawn_item_glint_fx();
}

void scd_run_room_main_scripts(void) {

    scd_check_room_fade_trigger();
    if (!(((ScdMainRunGameState *)g_game_state)->scenario_flags & 0x02000000)) {
        scd_advance_prng();
        ((ScdMainRunVmWork *)g_scd_vm_work)->sub_mode = 0;
        ((ScdMainRunVmWork *)g_scd_vm_work)->script_base_ptr = ((ScdMainRunGameState *)g_game_state)->room_hdr->main_script_ptr;
        scd_spawn_event_thread(0, 1);
        scd_execute_all_threads();
    }
}

void scd_execute_all_threads(void) {

    u32 i;

    for (i = 0; i < 10U; i++) {
        ScdExecThread *p = &((ScdExecThread *)g_scd_vm_work)[i];
        if (p->active == 0) {
            continue;
        }
    loop:
        scd_debug_trace_op_noop(*p->pc);
        switch (k_scd_opcode_handler_table[*p->pc](p)) {
        case SCD_EXEC_CONTINUE:
            goto loop;
        case SCD_EXEC_YIELD:
            continue;
        }
        if (p->if_sp[p->gosub_depth] < 0) {
            continue;
        }
        p->if_sp_ptr--;
        p->pc = *p->if_sp_ptr;
        p->if_sp[p->gosub_depth]--;
        goto loop;
    }
    scd_reset_frame_triggers();
    scd_reset_actor_event_ids();
}

s32 scd_op_break_point(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_nop(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_evt_end(ScdEvtEndThread *arg0) {
    s32 idx = arg0->gosub_depth;

    if (idx != 0) {
        s32 x;
        u8 *p;
        idx -= 1;
        x = arg0->ret_pc[idx];
        p = &arg0->if_stack[idx * 0x20] + (arg0->if_sp[idx] * 4 + 4);
        arg0->gosub_depth = idx;
        arg0->pc = x;
        arg0->if_sp_ptr = p;
        return 1;
    }
    arg0->active = 0;
    return 2;
}

s32 scd_op_evt_next(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 2;
}

s32 scd_op_evt_chain(s32 arg0) {
    scd_load_thread_entry(arg0, (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (3))));
    return 1;
}

s32 scd_op_evt_exec(void *arg0) {
    u8 *p = (*(u8 **)((s8 *)(arg0) + 0x1C));
    u32 a = p[1];
    u32 b = p[3];
    (*(u8 **)((s8 *)(arg0) + 0x1C)) = p + 4;
    scd_spawn_event_thread(a, b);
    return 1;
}

s32 scd_op_evt_kill(void *arg0) {

    ((ScdEvtKillThread *)g_scd_vm_work)[(*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1)))].active = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}

s32 scd_op_if_start(void *arg0) {
    void **temp_v0;
    u8 *temp_a1;
    u8 *temp_v1;
    u8 c;
    u32 off;

    temp_v1 = *(u8 **)((s8 *)arg0 + 0x1C) + 4;
    temp_a1 = (u8 *)arg0 + *(s8 *)((s8 *)arg0 + 2);
    *(u8 **)((s8 *)arg0 + 0x1C) = temp_v1;
    c = temp_a1[4];
    off = *(u16 *)(temp_v1 - 2);
    temp_a1[4] = c + 1;
    temp_v0 = *(void ***)((s8 *)arg0 + 0x140);
    *temp_v0 = temp_v1 + off;
    *(void ***)((s8 *)arg0 + 0x140) = temp_v0 + 1;
    return 1;
}

s32 scd_op_else_start(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_v1) + (*(u16 *)((s8 *)(temp_v1) + (2))));
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 scd_op_endif(void *arg0) {
    void *temp_a0;

    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}

s32 scd_op_sleep(ScdSleepThread *arg0) {
    u8 *p = arg0->pc++;
    s32 idx = arg0->gosub_depth;
    s8 sub;

    sub = ++arg0->loop_sp[idx];
    arg0->loop_cnt[idx][sub] = *(u16 *)(p + 2);
    return 1;
}

s32 scd_op_sleeping(void *arg0) {
    s8 temp_v0;
    u16 temp_v0_2;
    void *temp_a1;
    void *temp_v1;

    temp_v0 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a1 = (unsigned char *)(arg0) + temp_v0;
    temp_v1 = (unsigned char *)(arg0) + (((*(s8 *)((s8 *)(temp_a1) + (8))) * 2) + (temp_v0 * 8));
    temp_v0_2 = (*(u16 *)((s8 *)(temp_v1) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v1) + (0xA0))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 3);
        (*(s8 *)((s8 *)(temp_a1) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a1) + (8))) - 1);
    }
    return 2;
}

s32 scd_op_wsleep(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) + 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_wsleeping(ScdWsleepThread *arg0) {

    if (((ScdEventFlagGameState *)g_game_state)->event_flags & 0x20) {
        return 2;
    }
    if (g_msg_work.msg_flags & 0x80) {
        return 2;
    }
    arg0->pc += 1;
    arg0->loop_sp[arg0->gosub_depth]--;
    return 2;
}

s32 scd_op_for(ScdForThread *arg0) {
    ScdForCmd *cmd = (ScdForCmd *)arg0->pc;
    s32 idx = arg0->idx;
    s32 off;
    if (cmd->count != 0) {
        s8 sp;
        u16 cnt;
        arg0->loop_sp[idx]++;
        sp = arg0->loop_sp[idx];
        off = cmd->end_ofs;
        cnt = cmd->count;
        cmd++;
        arg0->loop_cnt[idx][sp] = cnt;
        arg0->pc = (u8 *)cmd;
        arg0->loop_end[idx][sp] = (u8 *)cmd + off;
        arg0->loop_start[idx][sp] = (u8 *)cmd;
        arg0->saved_if_sp[idx][sp] = arg0->if_sp[idx];
    } else {
        off = cmd->end_ofs;
        arg0->pc = (u8 *)cmd + off + 6;
    }
    return 1;
}

s32 scd_op_for2(ScdFor2Thread *arg0) {

    ScriptOp *op = arg0->pc;
    s32 idx = arg0->gosub_depth;
    s32 off;
    if (g_scd_work_vars[op->var_idx] != 0) {
        s8 depth = ++arg0->loop_sp[idx];
        s32 tbl_idx = op->var_idx;
        off = op->end_ofs;
        op = (ScriptOp *)((u8 *)op + 6);
        arg0->loop_cnt[idx][depth] = g_scd_work_vars[tbl_idx];
        arg0->pc = op;
        arg0->loop_end[idx][depth] = (u8 *)op + off;
        arg0->loop_start[idx][depth] = (u8 *)op;
        arg0->saved_if_sp[idx][depth] = arg0->if_sp[idx];
    } else {
        off = op->end_ofs;
        arg0->pc = (ScriptOp *)((u8 *)op + off + 6);
    }
    return 1;
}

s32 scd_op_next(void *arg0) {
    s8 temp_a1;
    s8 temp_a3;
    u16 temp_v1;
    void *temp_a2;
    void *temp_v0;

    temp_a1 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a2 = (unsigned char *)(arg0) + temp_a1;
    temp_a3 = (*(s8 *)((s8 *)(temp_a2) + (8)));
    temp_v0 = (unsigned char *)(arg0) + ((temp_a3 * 2) + (temp_a1 * 8));
    temp_v1 = (*(u16 *)((s8 *)(temp_v0) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v0) + (0xA0))) = temp_v1;
    if ((temp_v1 << 0x10) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) (*(s32 *)((s8 *)(((unsigned char *)(arg0) + ((temp_a1 * 0x10) + (temp_a3 * 4)))) + (0x20)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
        (*(s8 *)((s8 *)(temp_a2) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a2) + (8))) - 1);
    }
    return 1;
}

s32 scd_op_while(ScdWhileThread *arg0) {
    s32 idx = arg0->idx;
    ScdWhileCmd *cmd = (ScdWhileCmd *)arg0->pc;
    s8 sp;
    s32 off;
    u8 *next;
    arg0->loop_sp[idx]++;
    sp = arg0->loop_sp[idx];
    off = cmd->end_ofs;
    arg0->loop_start[idx][sp] = (u8 *)cmd;
    next = (u8 *)cmd + 4;
    arg0->pc = next;
    arg0->loop_end[idx][sp] = next + off;
    arg0->saved_if_sp[idx][sp] = arg0->if_sp[idx];
    if (scd_eval_cond_expr(arg0, next, next[-3]) != 0) {
        return 1;
    }
    arg0->pc = arg0->loop_end[idx][sp];
    arg0->loop_sp[idx]--;
    return 1;
}

s32 scd_op_ewhile(ScdEwhileThread *arg0) {
    s8 idx = arg0->gosub_depth;
    arg0->pc = arg0->loop_start[idx][arg0->loop_sp[idx]];
    arg0->loop_sp[idx]--;
    return 1;
}

s32 scd_op_do(ScdDoThread *arg0) {
    u8 *p = arg0->pc;
    s8 idx = arg0->gosub_depth;
    s8 cnt = ++arg0->loop_sp[idx];
    s32 off = *(s16 *)(p + 2);
    p += 4;
    arg0->pc = p;
    arg0->loop_start[idx][cnt] = p;
    arg0->loop_end[idx][cnt] = p + off;
    arg0->saved_if_sp[idx][cnt] = arg0->if_sp[idx];
    return 1;
}

s32 scd_op_edwhile(ScdEdwhileThread *arg0) {
    u8 *p = arg0->pc + 2;
    s32 idx;
    arg0->pc = p;
    idx = arg0->gosub_depth;
    if (scd_eval_cond_expr(arg0, p, p[-1]) != 0) {
        arg0->pc = arg0->loop_start[idx][arg0->loop_sp[idx]];
        return 1;
    }
    arg0->loop_sp[idx]--;
    return 1;
}

s32 scd_eval_cond_expr(ScdCondThread *arg0, u8 *arg1, u8 arg2) {

    u8 *end = arg1 + arg2;
    s32 res = k_scd_opcode_handler_table[*arg1](arg0);

    arg1 = arg0->pc;
    while (arg1 != end) {
        u32 op = *(u16 *)arg1;
        s32 v;
        arg1 += 2;
        arg0->pc = arg1;
        v = k_scd_opcode_handler_table[*arg1](arg0);
        arg1 = arg0->pc;
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}

s32 scd_op_switch(ScdSwitchThread *arg0) {

    s32 idx;
    u8 *p;
    u32 off;
    u32 var;
    s8 depth;
    s32 val;
    s32 target;

    idx = arg0->gosub_depth;
    p = arg0->pc;
    off = *(u16 *)(p + 2);
    var = p[1];
    p += 4;
    depth = ++arg0->loop_sp[idx];
    arg0->loop_end[idx][depth] = p + off;
    arg0->saved_if_sp[idx][depth] = arg0->if_sp[idx];
    val = g_scd_work_vars[var];
    while (1) {
        if (*p == 21) {
            p += 2;
            break;
        }
        if (*p == 22) {
            arg0->loop_sp[idx]--;
            p += 2;
            break;
        }
        off = *(u16 *)(p + 2);
        target = *(s16 *)(p + 4);
        p += 6;
        if (val == target) {
            break;
        }
        p += off;
    }
    arg0->pc = p;
    return 1;
}

s32 scd_op_case(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 6);
    return 1;
}

s32 scd_op_default(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_eswitch(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_v1) + (8))) = (u8) ((*(u8 *)((s8 *)(temp_v1) + (8))) - 1);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

s32 scd_op_goto(ScdGotoThread *arg0) {
    s32 idx = arg0->gosub_depth;
    ScdGotoCmd *cmd = arg0->pc;
    u32 val = cmd->target_if_sp;
    u32 v2 = cmd->target_loop_sp;
    s32 v4 = cmd->rel_ofs;

    arg0->if_sp[idx] = val;
    arg0->if_sp_ptr = &arg0->if_stack[idx][val + 1];
    arg0->loop_sp[idx] = v2;
    arg0->pc = (ScdGotoCmd *)((u8 *)cmd + v4);
    return 1;
}

s32 scd_op_gosub(ScdGosubThread *arg0) {

    u8 *p;
    s32 idx;
    s32 b1;
    u32 off;

    p = arg0->pc;
    idx = arg0->gosub_depth;
    b1 = p[1];
    p += 2;
    arg0->ret_pc[idx] = p;
    idx++;
    arg0->if_sp[idx] = -1;
    arg0->loop_sp[idx] = -1;
    arg0->if_sp_ptr = &arg0->if_stack[idx];
    p = g_scd_event_script_base_ptr[0];
    off = ((u16 *)p)[b1];
    arg0->gosub_depth = idx;
    arg0->pc = p + off;
    return 1;
}

s32 scd_op_return(ScdReturnThread *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->gosub_depth - 1;
    arg0->gosub_depth = temp_v1;
    arg0->pc = arg0->ret_pc[(s8) temp_v1];
    arg0->if_sp_ptr = (s32 *) ((unsigned char *)(((unsigned char *)(arg0) + (((s8) temp_v1 << 5) + 0xC0))) + ((arg0->if_sp[(s8) temp_v1] * 4) + 4));
    return 1;
}

s32 scd_op_break(ScdBreakThread *arg0) {
    s32 temp_v1;
    s32 temp_a2;
    u8 val;

    temp_v1 = arg0->gosub_depth;
    temp_a2 = arg0->loop_sp[temp_v1];
    arg0->pc = arg0->loop_end[temp_v1][temp_a2];
    val = arg0->saved_if_sp[temp_v1][temp_a2];
    arg0->loop_sp[temp_v1] = temp_a2 - 1;
    arg0->if_sp[temp_v1] = val;
    return 1;
}

s32 scd_op_work_copy(ScdWorkCopyThread *arg0) {

    u8 *p = arg0->pc;
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    arg0->pc = p;
    if (is16) {
        *(u16 *)(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].h;
    } else {
        *(p + off) = ((ScdWorkVarWord *)g_scd_work_vars)[idx].b[1];
    }
    return 1;
}

s32 scd_op_rbj_reset(void *arg0) {
    rdt_room_compact_models();
    g_scd_rbj_reset_flag = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_ck_flag(ScdCkFlagThread *arg0) {
    u8 *p = arg0->pc;
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    arg0->pc = p + 4;
    return (((*(u32 *)((u8 *)k_scd_flag_bank_ptrs[b1] + ((b2 >> 5) << 2))) & (0x80000000U >> (b2 & 0x1F))) != 0) ^ (b3 == 0);
}

s32 scd_op_set_flag(ScdSetFlagThread *arg0) {
    u8 *p = arg0->pc;
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = 0x80000000U;

    arg0->pc = p + 4;
    dst = &k_scd_flag_bank_ptrs[a][b >> 5];
    bit = b & 0x1F;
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

s32 scd_op_cmp(ScdWork *arg0) {

    u8 *p = arg0->pc;
    u32 t = *(u16 *)(p + 2);
    s32 imm = *(s16 *)(p + 4);
    s32 idx;
    s32 val;
    arg0->pc = p + 6;
    idx = t >> 8;
    val = g_scd_work_vars[idx];

    switch (t & 0xFF) {
    case SCD_CMP_EQ: return val == imm;
    case SCD_CMP_GT: return val > imm;
    case SCD_CMP_GE: return val >= imm;
    case SCD_CMP_LT: return val < imm;
    case SCD_CMP_LE: return val <= imm;
    case SCD_CMP_NE: return val != imm;
    case SCD_CMP_AND: return (val & imm) != 0;
    }
}

s32 scd_op_save(void *arg0) {

    u8 *temp_v0;
    u32 idx;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    val = *(s16 *)(temp_v0 + 2);
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 4;
    g_scd_work_vars[idx] = val;
    return 1;
}

s32 scd_op_copy(ScdCopyThread *arg0) {

    u8 *p = arg0->pc;
    s32 dst = p[1];
    s32 src = p[2];

    arg0->pc = p + 3;
    ((u16 *)g_scd_work_vars)[dst] = ((u16 *)g_scd_work_vars)[src];
    return 1;
}

s32 scd_op_calc(ScdCalcThread *arg0) {

    ScdCalcCmd *cmd = arg0->pc;
    s32 a = cmd->alu_op;
    s32 b = cmd->dst_var;
    s32 c = cmd->imm;
    arg0->pc = cmd + 1;
    scd_apply_alu_op(a, &((u16 *)g_scd_work_vars)[b], c);
    return 1;
}

s32 scd_op_calc2(ScdCalc2Thread *arg0) {

    ScdCalc2Cmd *cmd = arg0->pc;
    s32 val = g_scd_work_vars[cmd->src_var];
    s32 a = cmd->alu_op;
    s16 *p = &g_scd_work_vars[cmd->dst_var];
    arg0->pc = cmd + 1;
    scd_apply_alu_op(a, p, val);
    return 1;
}

void scd_apply_alu_op(u32 arg0, u16 *arg1, s32 arg2) {

    u16 val;

    if (g_scd_member_is_u8_flag == 0) {
        switch (arg0) {
        case SCD_CALC_ADD:
            *arg1 += arg2;
            break;
        case SCD_CALC_SUB:
            *arg1 -= arg2;
            break;
        case SCD_CALC_MUL:
            *arg1 = (s16)*arg1 * arg2;
            break;
        case SCD_CALC_DIV:
            *arg1 = (s16)*arg1 / arg2;
            break;
        case SCD_CALC_MOD:
            *arg1 = (s16)*arg1 % arg2;
            break;
        case SCD_CALC_OR:
            *arg1 |= arg2;
            break;
        case SCD_CALC_AND:
            *arg1 &= arg2;
            break;
        case SCD_CALC_XOR:
            *arg1 ^= arg2;
            break;
        case SCD_CALC_NOT:
            *arg1 = ~*arg1;
            break;
        case SCD_CALC_LSL:
            *arg1 <<= arg2;
            break;
        case SCD_CALC_LSR:
            *arg1 = (s32)*arg1 >> arg2;
            break;
        case SCD_CALC_ASR:
            *arg1 = (s16)*arg1 >> arg2;
            break;
        }
    } else {
        val = camutil_bswap16((s16)*arg1);
        switch (arg0) {
        case SCD_CALC_ADD:
            val += arg2;
            break;
        case SCD_CALC_SUB:
            val -= arg2;
            break;
        case SCD_CALC_MUL:
            val = (s16)val * arg2;
            break;
        case SCD_CALC_DIV:
            val = (s16)val / arg2;
            break;
        case SCD_CALC_MOD:
            val = (s16)val % arg2;
            break;
        case SCD_CALC_OR:
            val |= arg2;
            break;
        case SCD_CALC_AND:
            val &= arg2;
            break;
        case SCD_CALC_XOR:
            val ^= arg2;
            break;
        case SCD_CALC_NOT:
            val = ~*arg1;
            break;
        case SCD_CALC_LSL:
            val <<= arg2;
            break;
        case SCD_CALC_LSR:
            val = (s32)val >> arg2;
            break;
        case SCD_CALC_ASR:
            val = (s16)val >> arg2;
            break;
        }
        *arg1 = camutil_bswap16((s16)val);
        g_scd_member_is_u8_flag = 0;
    }
}

s32 scd_op_rnd(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    scd_advance_prng();
    return 1;
}

s32 scd_op_cut_chg(ScdCutChgThread *arg0) {

    ((ScdCutChgGameState *)g_game_state)->event_flags |= 0x100;
    scd_set_active_cut(arg0->pc[1] & 0x7F);
    ((ScdCutChgGameState *)g_game_state)->event_flags |= 0x100000;
    arg0->pc += 2;
    return 1;
}

s32 scd_op_cut_old(ScdCutOldThread *arg0) {

    scd_set_active_cut(g_scd_prev_camera_cut);
    ((ScdCutOldGameState *)g_game_state)->event_flags = (((ScdCutOldGameState *)g_game_state)->event_flags | 0x100000) & ~0x100;
    arg0->pc++;
    if (((u32)arg0 << 1) & 1U) {
        arg0->pc = (u8 *)arg0;
    }
    return 1;
}

void scd_set_active_cut(s32 arg0) {

    u32 prev = ((ScdActiveCutGameState *)g_game_state)->cur_cut.b[1];
    ((ScdActiveCutGameState *)g_game_state)->cur_cut.s = arg0;
    g_cam_cut_pending_flag = 1;
    g_scd_prev_camera_cut = prev;
    if (!(((ScdActiveCutGameState *)g_game_state)->game_flags & 0x02000000)) {
        camutil_switch_camera_cut(arg0);
    }
}

s32 scd_op_cut_auto(ScdCutAutoThread *arg0) {

    if (arg0->pc[1] == 1) {
        ((ScdEventFlagGameState *)g_game_state)->event_flags &= ~0x100;
    } else {
        ((ScdEventFlagGameState *)g_game_state)->event_flags |= 0x100;
    }
    arg0->pc += 2;
    return 1;
}

s32 scd_op_cut_replace(ScdCutReplaceThread *arg0) {

    u8 *cmd = arg0->pc;
    ScdCamSwitchEntry *p = ((ScdCutReplaceGameState *)g_game_state)->room_hdr->cam_switches;
    s32 a2 = cmd[1];
    s32 a1 = cmd[2];

    while (p->a != 0xFF) {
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
    if (!(((ScdCutReplaceGameState *)g_game_state)->game_flags & 0x02000000) && ((ScdCutReplaceGameState *)g_game_state)->cur_cut_info->cur_cut_id == a2) {
        camutil_switch_camera_cut(a1);
    }
    arg0->pc += 3;
    return 1;
}

s32 scd_op_cut_be_set(ScdCutBeThread *arg0) {

    ScdCamBeEntry *p = ((ScdCutBeGameState *)g_game_state)->room_hdr->cam_switches;
    s32 id = arg0->pc[1];

    while (p->cut_id != id) {
        p++;
    }
    id = arg0->pc[2];
    p += id;
    p->enable_flag = arg0->pc[3];
    arg0->pc += 4;
    return 1;
}

s32 scd_op_message_on(ScdMessageThread *arg0) {

    u8 *p = arg0->pc;
    s32 a2 = p[2];
    s32 a1 = p[3] | 0x300;
    u32 s0 = *(u16 *)(p + 4) << 16;

    arg0->pc = p + 6;
    msg_open_dialogue(0, a1, a2, s0);
    ((ScdMessageGameState *)g_game_state)->scenario_flags |= s0;
    return 1;
}

s32 scd_op_aot_set(ScdAotSetThread *arg0) {

    u8 idx = arg0->pc[1];
    if (((ScdAotSetGameState *)g_game_state)->aot_ptrs[idx] == NULL) {
        ((ScdAotSetGameState *)g_game_state)->aot_count += 1;
    }
    ((ScdAotSetGameState *)g_game_state)->aot_ptrs[idx] = arg0->pc + 2;
    arg0->pc += 0x14;
    return 1;
}

s32 scd_op_aot_set_4p(ScdAotSet4pThread *arg0) {

    u8 idx = arg0->pc[1];
    if (((ScdAotSet4pGameState *)g_game_state)->aot_ptrs[idx] == NULL) {
        ((ScdAotSet4pGameState *)g_game_state)->aot_count += 1;
    }
    ((ScdAotSet4pGameState *)g_game_state)->aot_ptrs[idx] = arg0->pc + 2;
    arg0->pc[3] |= 0x80;
    arg0->pc += 0x1C;
    return 1;
}

s32 scd_op_door_aot_set(ScdDoorAotThread *arg0) {

    u32 idx = arg0->pc[1];
    if (((ScdDoorAotGameState *)g_game_state)->aot_ptrs[idx] == NULL) {
        ((ScdDoorAotGameState *)g_game_state)->aot_count++;
    }
    ((ScdDoorAotGameState *)g_game_state)->aot_ptrs[idx] = arg0->pc + 2;
    arg0->pc += 0x20;
    return 1;
}

s32 scd_op_door_aot_set_4p(ScdDoorAot4pThread *arg0) {

    u32 idx = arg0->pc[1];
    if (((ScdDoorAot4pGameState *)g_game_state)->aot_ptrs[idx] == NULL) {
        ((ScdDoorAot4pGameState *)g_game_state)->aot_count++;
    }
    ((ScdDoorAot4pGameState *)g_game_state)->aot_ptrs[idx] = arg0->pc + 2;
    arg0->pc[3] |= 0x80;
    arg0->pc += 0x28;
    return 1;
}

s32 scd_op_item_aot_set(ScriptObj *arg0) {

    s32 pad[2];
    ScdItemAotGameState *g = ((ScdItemAotGameState *)g_game_state);
    ScdItemAotCmd *cmd = arg0->pc;
    u32 item_flag_bit = cmd->item_flag_bit;
    u32 omodel_id = cmd->omodel_id;
    u32 aot_idx;
    s32 tbl;

    arg0->pc++;
    aot_idx = cmd->aot_idx;
    if (g->aot_ptrs[aot_idx] == NULL) {
        g->aot_count++;
    }
    g->aot_ptrs[aot_idx] = cmd->aot_body;
    if (g->stage_no >= 4) {
        tbl = k_scd_item_flag_bank_hi;
    } else {
        tbl = k_scd_item_flag_bank_lo;
    }
    if (bitflag_test(tbl, item_flag_bit) != 0) {
        *g->aot_ptrs[aot_idx] = 0;
        if (omodel_id < 32U) {
            g->omodels[omodel_id].be_flg = 0x80000000U;
            g->omodels[omodel_id].item_glint_flags = 0;
        }
    } else {
        aot_idx = cmd->glint_flags;
        if (omodel_id < 32U) {
            g->omodels[omodel_id].item_glint_flags = aot_idx;
            if (aot_idx & 2) {
                g->omodels[omodel_id].be_flg = 0x80000000U;
            }
        }
    }
    return 1;
}

s32 scd_op_item_aot_set_4p(ScdItemAot4pThread *arg0) {

    ScdItemAot4pGameState *g = ((ScdItemAot4pGameState *)g_game_state);
    ScdItemAot4pCmd *p;
    u32 id;
    u32 idx;
    u32 flg;
    s32 pad[2];
    (void)&pad;

    p = arg0->pc;
    flg = p->item_flag_bit;
    id = p->omodel_id;
    p->aot_sat |= 0x80;
    arg0->pc = p + 1;
    idx = p->aot_idx;
    if (g->aot_ptrs[idx] == NULL) {
        g->aot_count++;
    }
    g->aot_ptrs[idx] = &p->aot_sce;
    if (bitflag_test(g->stage_no >= 4 ? k_scd_item_flag_bank_hi : k_scd_item_flag_bank_lo, flg) != 0) {
        *g->aot_ptrs[idx] = 0;
        if (id < 0x20) {
            g->omodels[id].be_flg = 0x80000000;
            g->omodels[id].item_glint_flags = 0;
        }
    } else {
        idx = p->glint_flags;
        if (id < 0x20) {
            g->omodels[id].item_glint_flags = idx;
            if (idx & 2) {
                g->omodels[id].be_flg = 0x80000000;
            }
        }
    }
    return 1;
}

s32 scd_op_aot_reset(ScdAotResetThread *arg0) {

    ScdAotResetCmd *p = arg0->pc;
    s32 x = p->aot_idx;
    ScdAotResetEntry *obj = ((ScdAotResetGameState *)g_game_state)->aot_ptrs[x];
    if (obj != NULL) {
        u8 flag;
        s32 y, z;
        obj->sce = p->new_sce;
        x = obj->sat;
        flag = x & 0x80;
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
    arg0->pc = p + 1;
    return 1;
}

s32 scd_op_aot_on(ScdAotOnThread *arg0) {

    u8 *p = ((ScdAotOnGameState *)g_game_state)->aot_ptrs[arg0->pc[1]];
    u8 *a0;

    g_aot_cur_entry_ptr = p;
    if (p[1] & 0x80) {
        a0 = p + 0x14;
    } else {
        a0 = p + 0xC;
    }
    k_aot_handler_table[p[0]](a0, p);
    arg0->pc += 2;
    return 1;
}

s32 scd_op_obj_model_set(ScdOmodelSetThread *arg0) {



    ScriptCmd26 *cmd = arg0->pc;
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
    if (((ScdOmodelSetGameState *)g_game_state)->omodel_end < om + 1) {
        ((ScdOmodelSetGameState *)g_game_state)->omodel_end = om + 1;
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
    if (t0 & 0x20) {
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
    switch ((u32)(parent_flag & 0xC0)) {
    case SCD_PARENT_WORLD:
        om->parent_mtx = (void *)&k_gte_identity_mtx;
        break;
    case SCD_PARENT_PLAYER:
        om->parent_mtx = g->player_local_mtx;
        break;
    case SCD_PARENT_ENEMY:
        om->parent_mtx = g->enemy_ptrs[parent_flag & 0x3F] + 0x14;
        break;
    case SCD_PARENT_OMODEL:
        om->parent_mtx = g->omodels[parent_flag & 0x3F].world_mtx;
        break;
    }
    { RoomEntryB0 *base = g->room_hdr->omodel_table; t0 = (s32)((u32)(id * 0xB0) + (u32)base); }
    if (((RoomEntryB0 *)t0)->md1_valid != 0) {
        omodel_init_slot(id, ((RoomEntryB0 *)t0)->md1_header);
    } else {
        om->be_flg = 0;
    }
    gte_rot_matrix_yxz(&om->rot_x, om->local_mtx);
    gte_comp_matrix_asm(om->parent_mtx, om->local_mtx, om->world_mtx);
    t0 = cmd->anim_flags;
    t1 = cmd->anim_param_a;
    t2 = cmd->anim_param_b;
    if (t0 & 0xC0) {
        ScdOmodelTexAnimEntry *e = &((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->entries[((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count];
        e->anim_flags = t0;
        e->anim_param_a = t1;
        e->anim_param_b = t2;
        e->anim_step = 0;
        e->omodel = om;
        om->tex_anim_entry = e;
        ((ScdOmodelTexAnimTable *)g_omodel_tex_anim_table)->count++;
    } else {
        om->tex_anim_entry = NULL;
    }
    omodel_update_bounds(om);
    arg0->pc = (ScriptCmd26 *)((u8 *)cmd + 0x26);
    return 1;
}

s32 scd_op_super_set(ScdSuperSetThread *arg0) {

    ScdSuperSetCmd *t0 = arg0->pc;
    ScdSuperTarget *a3 = arg0->target_actor;
    ScdSuperSetGameState *g = ((ScdSuperSetGameState *)g_game_state);
    u32 a1 = t0->parent_spec;
    u32 a2 = t0->part_spec;
    ScdSuperActor *act;
    s32 x, y;

    switch (a1 & 0xC0) {
    case SCD_PARENT_WORLD:
        a3->parent_mtx = (void *)&k_gte_identity_mtx;
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & 0x80) {
            act = &g->player_actor;
            a3->parent_mtx = act->parts[a2 & 0x7F].world_mtx;
        } else {
            a3->parent_mtx = g->player_actor.local_mtx;
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & 0x80) {
            act = g->enemy_ptrs[a1 - 0x80];
            a3->parent_mtx = act->parts[a2 & 0x7F].world_mtx;
        } else {
            a3->parent_mtx = g->enemy_ptrs[a1 - 0x80]->local_mtx;
        }
        break;
    case SCD_PARENT_OMODEL:
        a3->parent_mtx = g->omodels[a1 - 0xC0].world_mtx;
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
    arg0->pc = t0 + 1;
    return 1;
}

s32 scd_op_super_on(ScdSuperOnThread *arg0) {

    MATRIX m1;
    MATRIX m2;
    ScdSuperVec sv;
    ScdSuperVec v;
    MATRIX *mp;
    ScdSuperOnCmd *cmd;
    ScdSuperOnActor *ent;
    ScdSuperVec *svp;
    u32 a1, a2;

    cmd = arg0->pc;
    a1 = cmd->parent_spec;
    a2 = cmd->part_spec;
    switch (a1 & 0xC0) {
    case SCD_PARENT_WORLD:
        mp = &k_gte_identity_mtx;
        break;
    case SCD_PARENT_PLAYER:
        if (a2 & 0x80) {
            ent = &g_player_actor;
            mp = &ent->parts[a2 & 0x7F].world_mtx;
        } else {
            mp = &g_player_actor.local_mtx;
        }
        break;
    case SCD_PARENT_ENEMY:
        if (a2 & 0x80) {
            ent = ((ScdSuperOnGameState *)g_game_state)->arr[a1 - 0x80];
            mp = &ent->parts[a2 & 0x7F].world_mtx;
        } else {
            mp = &((ScdSuperOnGameState *)g_game_state)->arr[a1 - 0x80]->local_mtx;
        }
        break;
    case SCD_PARENT_OMODEL:
        mp = &((ScdSuperOnActor *)g_omodel_array)[a1 - 0xC0].world_mtx;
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
    ent = arg0->target_actor;
    ent->local_mtx.t[0] = m2.t[0];
    ent->local_mtx.t[1] = m2.t[1];
    ent->local_mtx.t[2] = m2.t[2];
    sv.vx = 1000;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&m2, svp, &v);
    wpn_vec_to_yaw_pitch(&v, svp);
    ent->rot_x = sv.vx;
    ent->rot_y = sv.vy;
    ent->rot_z = sv.vz + 0x400;
    arg0->pc = cmd + 1;
    return 1;
}

s32 scd_op_super_reset(void *arg0) {

    ScdSuperResetCmd *cmd;
    ScdActorWork *actor;
    s32 a, b, c;

    actor = (*(ScdActorWork **)((s8 *)(arg0) + (0x154)));
    cmd = (*(ScdSuperResetCmd **)((s8 *)(arg0) + (0x1C)));
    actor->super_mtx = (void *)&k_gte_identity_mtx;
    actor->pos_x = actor->old_pos_x;
    actor->pos_y = actor->old_pos_y;
    actor->pos_z = actor->old_pos_z;
    a = cmd->rot_x;
    b = cmd->rot_y;
    c = cmd->rot_z;
    actor->cdir_x = a;
    actor->cdir_y = b;
    actor->cdir_z = c;
    (*(ScdSuperResetCmd **)((s8 *)(arg0) + (0x1C))) = cmd + 1;
    return 1;
}

s32 scd_op_work_set(ScdWorkSetThread *arg0) {

    s32 *z = arg0->speed_regs;
    u8 *p;
    s32 cmd;
    s32 id;

    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;

    p = arg0->pc;
    cmd = p[1];
    id = ((s8 *)p)[2];
    arg0->pc = p + 3;

    switch (cmd) {
    case SCD_WORK_PLAYER:
        arg0->target_actor = ((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[0];
        break;
    case SCD_WORK_PARTNER:
        arg0->target_actor = ((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[1];
        break;
    case SCD_WORK_ENEMY:
        arg0->target_actor = ((ScdWorkSetGameState *)g_game_state)->enemy_ptrs[id + 2];
        break;
    case SCD_WORK_OMODEL:
        arg0->target_actor = &((ScdWorkSetOmodel *)g_omodel_array)[id];
        break;
    case SCD_WORK_DOORTRANS:
        arg0->target_actor = g_doortrans_obj_ptrs[id];
        break;
    }
    return 1;
}

s32 scd_op_parts_set(s32 arg0) {

    s8 temp_a1;
    u16 temp_a0_2;
    void *temp_a0;
    void *temp_s0;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a1 = (*(s8 *)((s8 *)(temp_a0) + (3)));
    temp_a0_2 = (*(u16 *)((s8 *)(temp_a0) + (4)));
    temp_s0 = (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(s8 *)((s8 *)(temp_a0) + (2))) * 0x178);
    switch (temp_a1) {
    case SCD_PART_FIELD_BE_FLAG_LO:
        (*(u16 *)((s8 *)(temp_s0) + (2))) = temp_a0_2;
        break;
    case SCD_PART_FIELD_BE_FLAG_HI:
        (*(u16 *)(temp_s0)) = temp_a0_2;
        break;
    case SCD_PART_FIELD_COLOR_RG:
        (*(u16 *)((s8 *)(temp_s0) + (0x60))) = temp_a0_2;
        (*(s16 *)((s8 *)(temp_s0) + (0xCC))) = camutil_bswap16((s16) temp_a0_2);
        break;
    case SCD_PART_FIELD_COLOR_B:
        (*(s8 *)((s8 *)(temp_s0) + (0x62))) = (s8) temp_a0_2;
        (*(s8 *)((s8 *)(temp_s0) + (0xCE))) = (s8) temp_a0_2;
        break;
    case SCD_PART_FIELD_ROT_X:
        (*(u16 *)((s8 *)(temp_s0) + (0x58))) = temp_a0_2;
        break;
    case SCD_PART_FIELD_ROT_Y:
        (*(u16 *)((s8 *)(temp_s0) + (0x5A))) = temp_a0_2;
        break;
    case SCD_PART_FIELD_ROT_Z:
        (*(u16 *)((s8 *)(temp_s0) + (0x5C))) = temp_a0_2;
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}

s32 scd_op_speed_set(ScdSpeedSetThread *arg0) {
    ScdSpeedSetCmd *p = arg0->pc;
    u32 idx = p->reg_idx;
    u16 val = p->value;
    arg0->pc = p + 1;
    *(u16 *)((u32)(idx * 2) + (u32)arg0 + 0x158) = val;
    return 1;
}

s32 scd_op_add_speed(ScdAddSpeedThread *arg0) {
    s32 dx = arg0->spd_x;
    ScdAddSpeedActor *sub = arg0->target_actor;
    s32 dy = arg0->spd_y;
    s32 dz = arg0->spd_z;
    s32 rx, ry, rz;

    sub->pos_x += dx;
    sub->pos_y += dy;
    sub->pos_z += dz;
    rx = arg0->rot_spd_x;
    ry = arg0->rot_spd_y;
    rz = arg0->rot_spd_z;
    sub->rot_x += rx;
    sub->rot_y += ry;
    sub->rot_z += rz;
    arg0->pc++;
    return 1;
}

s32 scd_op_add_aspeed(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x158))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x158))) + (*(u16 *)((s8 *)(arg0) + (0x164))));
    (*(u16 *)((s8 *)(arg0) + (0x15A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15A))) + (*(u16 *)((s8 *)(arg0) + (0x166))));
    (*(u16 *)((s8 *)(arg0) + (0x15C))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15C))) + (*(u16 *)((s8 *)(arg0) + (0x168))));
    (*(u16 *)((s8 *)(arg0) + (0x15E))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15E))) + (*(u16 *)((s8 *)(arg0) + (0x16A))));
    (*(u16 *)((s8 *)(arg0) + (0x160))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x160))) + (*(u16 *)((s8 *)(arg0) + (0x16C))));
    (*(u16 *)((s8 *)(arg0) + (0x162))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x162))) + (*(u16 *)((s8 *)(arg0) + (0x16E))));
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}

s32 scd_op_pos_set(ScdPosSetThread *arg0) {
    ScdPosSetCmd *a = arg0->pc;
    ScdPosSetActor *b = arg0->target_actor;
    s32 x = a->pos_x;
    s32 y = a->pos_y;
    s32 z = a->pos_z;

    b->pos_x = x;
    b->pos_y = y;
    b->pos_z = z;
    arg0->pc = a + 1;
    return 1;
}

s32 scd_op_dir_set(ScdDirSetThread *arg0) {
    ScdDirSetCmd *cmd = arg0->pc;
    ScdDirSetActor *dst = arg0->target_actor;
    s32 x = cmd->rot_x;
    s32 y = cmd->rot_y;
    s32 z = cmd->rot_z;
    dst->rot_x = x;
    dst->rot_y = y;
    dst->rot_z = z;
    arg0->pc = cmd + 1;
    return 1;
}

s32 scd_op_member_set(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    scd_write_actor_member((*(s32 *)((s8 *)(arg0) + (0x154))), (*(u8 *)((s8 *)(temp_v0) + (1))), (*(s16 *)((s8 *)(temp_v0) + (2))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}

s32 scd_op_member_set2(void *arg0) {

    u8 *temp_a1 = *(u8 **)((s8 *)arg0 + 0x1C);
    scd_write_actor_member(*(s32 *)((s8 *)arg0 + 0x154), temp_a1[1], g_scd_work_vars[temp_a1[2]]);
    *(u8 **)((s8 *)arg0 + 0x1C) += 3;
    return 1;
}

void scd_write_actor_member(u8 *arg0, s32 arg1, s32 arg2) {
    ScdActorWork *actor = (ScdActorWork *)arg0;

    switch (arg1) {
    case SCD_MEM_BE_FLAG_HI:
        actor->be_flag_hi = arg2;
        break;
    case SCD_MEM_BE_FLAG_LO:
        actor->be_flag_lo = arg2;
        break;
    case SCD_MEM_ROUTINE_0:
        actor->routine_0 = arg2;
        break;
    case SCD_MEM_ROUTINE_1:
        actor->routine_1 = arg2;
        break;
    case SCD_MEM_ROUTINE_2:
        actor->routine_2 = arg2;
        break;
    case SCD_MEM_ROUTINE_3:
        actor->routine_3 = arg2;
        break;
    case SCD_MEM_ID:
        actor->id = arg2;
        break;
    case SCD_MEM_MODEL_TYPE:
        actor->model_type = arg2;
        break;
    case SCD_MEM_TYPE:
        actor->type = arg2;
        break;
    case SCD_MEM_OBJ_NO:
        actor->obj_no = arg2;
        break;
    case SCD_MEM_STATUS_FLG:
        actor->status_flag = arg2;
        break;
    case SCD_MEM_POS_X:
        actor->pos_x = arg2;
        break;
    case SCD_MEM_POS_Y:
        actor->pos_y = arg2;
        break;
    case SCD_MEM_POS_Z:
        actor->pos_z = arg2;
        break;
    case SCD_MEM_CDIR_X:
        actor->cdir_x = arg2;
        break;
    case SCD_MEM_CDIR_Y:
        actor->cdir_y = arg2;
        break;
    case SCD_MEM_CDIR_Z:
        actor->cdir_z = arg2;
        break;
    case SCD_MEM_FLOOR_NO:
        actor->floor_no = arg2;
        break;
    case SCD_MEM_LIFE:
        actor->life = arg2;
        break;
    case SCD_MEM_NECK_POS_Y:
        actor->neck_pos_y = arg2;
        break;
    case SCD_MEM_TARGET_X:
        actor->target_x = arg2;
        break;
    case SCD_MEM_TARGET_Z:
        actor->target_z = arg2;
        break;
    case SCD_MEM_NECK_ANGLE:
        actor->neck_angle = arg2;
        break;
    case SCD_MEM_FREE_0:
        actor->free_0 = arg2;
        break;
    case SCD_MEM_FREE_1:
        actor->free_1 = arg2;
        break;
    case SCD_MEM_FREE_2:
        actor->free_2 = arg2;
        break;
    case SCD_MEM_FREE_3:
        actor->free_3 = arg2;
        break;
    case SCD_MEM_SPEED_X_B:
        actor->speed_x.byte_val = arg2;
        break;
    case SCD_MEM_SPEED_X_H:
        actor->speed_x.half_val = arg2;
        break;
    case SCD_MEM_SPEED_Y:
        actor->speed_y = arg2;
        break;
    case SCD_MEM_SPEED_Z:
        actor->speed_z = arg2;
        break;
    case SCD_MEM_MOVE_NO:
        actor->move_no = arg2;
        break;
    case SCD_MEM_COL_OFS_X:
        actor->col_ofs_x = arg2;
        break;
    case SCD_MEM_COL_OFS_Y:
        actor->col_ofs_y = arg2;
        break;
    case SCD_MEM_COL_OFS_Z:
        actor->col_ofs_z = arg2;
        break;
    case SCD_MEM_COL_SIZE_X:
        actor->col_size_x = arg2;
        break;
    case SCD_MEM_COL_SIZE_Y:
        actor->col_size_y = arg2;
        break;
    case SCD_MEM_COL_SIZE_Z:
        actor->col_size_z = arg2;
        break;
    case SCD_MEM_WATER_LVL:
        actor->water_level = arg2;
        break;
    case SCD_MEM_DEST_X:
        actor->dest_x = arg2;
        break;
    case SCD_MEM_DEST_Z:
        actor->dest_z = arg2;
        break;
    case SCD_MEM_EXTRA_0:
        actor->extra_0 = arg2;
        break;
    case SCD_MEM_EXTRA_1:
        actor->extra_1 = arg2;
        break;
    case SCD_MEM_DAMAGE_CNT:
        actor->damage_cnt = arg2;
        break;
    }
}

s32 scd_op_member_copy(void *arg0) {

    s8 *temp_v0;
    s32 idx;
    s32 a1;

    temp_v0 = (*(s8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    a1 = temp_v0[2];
    (*(s8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 3;
    g_scd_work_vars[idx] = scd_read_actor_member((*(s32 *)((s8 *)(arg0) + (0x154))), a1);
    return 1;
}

s32 scd_op_member_cmp(ScdMemberCmpThread *arg0) {
    ScdMemberCmpCmd *cmd = arg0->pc;
    u32 op = cmd->member_and_op;
    s32 val = cmd->imm;
    s32 lhs;

    arg0->pc = cmd + 1;
    lhs = scd_read_actor_member(arg0->target_actor, op >> 8);
    switch (op & 0xFF) {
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

s32 scd_read_actor_member(u8 *arg0, s32 arg1) {
    ScdActorWork *actor = (ScdActorWork *)arg0;

    switch (arg1) {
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

s32 scd_op_member_calc(ScdMemberCalcThread *arg0) {
    u8 *p = arg0->pc;
    u32 v1 = *(u16 *)(p + 2);
    s32 v2 = *(s16 *)(p + 4);

    scd_apply_alu_op(v1 >> 8, scd_get_actor_member_ptr(arg0->target_actor, v1 & 0xFF), v2);
    arg0->pc += 6;
    return 1;
}

s32 scd_op_member_calc2(ScdMemberCalc2Thread *arg0) {

    s32 tmp = scd_get_actor_member_ptr(arg0->target_actor, arg0->pc[2]);
    scd_apply_alu_op(arg0->pc[1], tmp, g_scd_work_vars[arg0->pc[3]]);
    arg0->pc += 4;
    return 1;
}

void *scd_get_actor_member_ptr(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case SCD_MEM_BE_FLAG_HI:
        return arg0 + 0x000;
    case SCD_MEM_BE_FLAG_LO:
        return arg0 + 0x002;
    case SCD_MEM_ROUTINE_0:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x004;
    case SCD_MEM_ROUTINE_1:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x005;
    case SCD_MEM_ROUTINE_2:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x006;
    case SCD_MEM_ROUTINE_3:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x007;
    case SCD_MEM_ID:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x008;
    case SCD_MEM_MODEL_TYPE:
        return arg0 + 0x1AA;
    case SCD_MEM_TYPE:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x00A;
    case SCD_MEM_OBJ_NO:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x00B;
    case SCD_MEM_STATUS_FLG:
        return arg0 + 0x010;
    case SCD_MEM_POS_X:
        return arg0 + 0x028;
    case SCD_MEM_POS_Y:
        return arg0 + 0x02C;
    case SCD_MEM_POS_Z:
        return arg0 + 0x030;
    case SCD_MEM_CDIR_X:
        return arg0 + 0x064;
    case SCD_MEM_CDIR_Y:
        return arg0 + 0x066;
    case SCD_MEM_CDIR_Z:
        return arg0 + 0x068;
    case SCD_MEM_FLOOR_NO:
        return arg0 + 0x1A2;
    case SCD_MEM_LIFE:
        return arg0 + 0x1F0;
    case SCD_MEM_NECK_POS_Y:
        return arg0 + 0x25E;
    case SCD_MEM_TARGET_X:
        return arg0 + 0x260;
    case SCD_MEM_TARGET_Z:
        return arg0 + 0x262;
    case SCD_MEM_NECK_ANGLE:
        return arg0 + 0x268;
    case SCD_MEM_FREE_0:
        return arg0 + 0x270;
    case SCD_MEM_FREE_1:
        return arg0 + 0x272;
    case SCD_MEM_FREE_2:
        return arg0 + 0x274;
    case SCD_MEM_FREE_3:
        return arg0 + 0x276;
    case SCD_MEM_SPEED_X_B:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x1E0;
    case SCD_MEM_SPEED_X_H:
        return arg0 + 0x1E0;
    case SCD_MEM_SPEED_Y:
        return arg0 + 0x1E2;
    case SCD_MEM_SPEED_Z:
        return arg0 + 0x1E4;
    case SCD_MEM_MOVE_NO:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x1EA;
    case SCD_MEM_COL_OFS_X:
        return arg0 + 0x130;
    case SCD_MEM_COL_OFS_Y:
        return arg0 + 0x134;
    case SCD_MEM_COL_OFS_Z:
        return arg0 + 0x132;
    case SCD_MEM_COL_SIZE_X:
        return arg0 + 0x136;
    case SCD_MEM_COL_SIZE_Y:
        return arg0 + 0x13A;
    case SCD_MEM_COL_SIZE_Z:
        return arg0 + 0x138;
    case SCD_MEM_WATER_LVL:
        return arg0 + 0x27A;
    case SCD_MEM_DEST_X:
        return arg0 + 0x1B4;
    case SCD_MEM_DEST_Z:
        return arg0 + 0x1B6;
    case SCD_MEM_EXTRA_0:
        return arg0 + 0x2B4;
    case SCD_MEM_EXTRA_1:
        return arg0 + 0x2B6;
    case SCD_MEM_DAMAGE_CNT:
        g_scd_member_is_u8_flag++;
        return arg0 + 0x26F;
    }
}

s32 scd_op_dir_ck(void *arg0) {
    void *temp_v0;

    temp_v0 = (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = temp_v0;
    return actor_calc_turn_step_xz((*(s32 *)((s8 *)(arg0) + (0x154))), (*(s16 *)((s8 *)(temp_v0) + (-6))), (*(s16 *)((s8 *)(temp_v0) + (-4))), (*(s16 *)((s8 *)(temp_v0) + (-2)))) == 0;
}

#define RAND_ROUND(out, scale, bias) \
    { \
        f32 v, av, frac; \
        g_lcg_rng_seed = g_lcg_rng_seed * 0x41C64E6D + 0x3039; \
        v = (f32)((((f64)(((g_lcg_rng_seed >> 16) & 0x7FFF) % 32767) / 32767.0) * (scale)) + (bias)); \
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

    if (((ScdRandItemGameState *)g_game_state)->stage_room.s == 0 || ((ScdRandItemGameState *)g_game_state)->stage_room.w == 0x10000) {
        return;
    }
    if (((ScdRandItemGameState *)g_game_state)->player_char_id == 14 || ((ScdRandItemGameState *)g_game_state)->player_char_id == 15) {
        g_scd_rand_last_char_id = ((ScdRandItemGameState *)g_game_state)->player_char_id;
        return;
    }
    if (g_scd_rand_last_char_id == 14 || g_scd_rand_last_char_id == 15) {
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
        item = ((ScdRandItemGameState *)g_game_state)->aot_ptrs[idx++];

        if (item == NULL) {
            continue;
        }
        do { count++; } while (0);
        if (item->aot_sce != 2) {
            continue;
        }

        g_lcg_rng_seed = k_scd_rand_seed_table[((ScdRandItemGameState *)g_game_state)->rand_seed_flags >> 4] * item->item_flag_bit * 0x41C64E6D + 0x3039;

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
            { f32 r; RAND_ROUND(r, 9.0, 0.0); r_idx = (s32)r; entry = k_scd_rand_item_table_ptrs[char_idx | (((u32)item << 1) & 1U)]->ammo_tbl + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x26) {
                item->item_qty = 1;
            }
            break;
        case SCD_ITEM_FIRST_AID_SPRAY:
        case SCD_ITEM_GREEN_HERB:
        case SCD_ITEM_RED_HERB:
        case SCD_ITEM_BLUE_HERB:
            { f32 r; RAND_ROUND(r, 7.0, 0.0); r_idx = (s32)r; entry = k_scd_rand_item_table_ptrs[char_idx | (((u32)item << 1) & 1U)]->herb_tbl + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x14) {
                RAND_ROUND(item->item_qty, 15.0, 15.0);
            }
            break;
        default:
            continue;
        }

        if (entry != NULL) {
            u32 slot = item->omodel_id;
            item->item_id = entry[0];
            if (slot < 0x20U) {
                s32 has_obj = ((ScdRandItemGameState *)g_game_state)->omodel_flags[slot].be_flg;
                u8 *base = g_rdt_rand_item_omd_buf;
                if (base != NULL && has_obj != 0) {
                    omodel_init_slot(slot, base + entry[1] * 0xB0 + 8, base, entry);
                }
            }
        }
    }

    g_lcg_rng_seed = saved_rng;
}
