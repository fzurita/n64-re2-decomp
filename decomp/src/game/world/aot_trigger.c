/* game/world/aot_trigger.c (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define AOT_FRONT_PROBE_DIST          0x26C
#define AOT_SAT_ACTION_REQ            0x10
#define AOT_SAT_CHECK_FRONT           0x20
#define AOT_SAT_CHECK_BODY            0x40
#define AOT_SAT_IS_QUAD               0x80
#define AOT_FLOOR_ANY_FLAG            0x80
#define AOT_SUPER_HAS_PARENT          0x80
#define AOT_SUPER_IS_ENEMY            0x40

#define AOT_PARTNER_HOLD_MASK         0x90000000
#define AOT_PARTNER_BUSY_FLG          0x2000
#define AOT_DOOR_LOCKED_FLAG          0x80
#define AOT_DOOR_KEY_UNLOCK_SELF      0xFE
#define AOT_DOOR_KEY_MSG_BASE         0x4C
#define AOT_DOOR_MSG_UNLOCKED         0xA
#define AOT_DOOR_MSG_JAMMED           0xB

#define AOT_MSG_PRESET_SYS            0x100
#define AOT_MSG_PRESET_ROOM_BASE      0x300
#define AOT_MSG_FLAGS_STOP_ALL        0xFF000000
#define AOT_MSG_FLAGS_STOP_ALL_S32    (-0x01000000)
#define AOT_MSG_STATUS_ACTIVE         0x80
#define AOT_STOP_FLG_ALL              0xFF000000
#define AOT_STOP_FLG_EVENT_LOCK       0x02000000
#define AOT_STOP_FLG_ITEMBOX          0x7F000000

#define AOT_SFX_ITEMBOX_OPEN          0x02150000
#define AOT_SFX_DOOR_LOCKED           0x02160000
#define AOT_SFX_DOOR_UNLOCK_KEY       0x02250000
#define AOT_SFX_DOOR_UNLATCH          0x02260000
#define AOT_SFX_LOCKPICK_UNLOCK       0x02270000
#define AOT_SFX_CABINET_OPEN          0x02280000

#define AOT_SYS_FLG_EASY_INK          0x40
#define AOT_SYS_FLG_SAVE_MENU         0x40000
#define AOT_ITEM_INK_RIBBON           0x1E
#define AOT_ITEM_SMALL_KEY            0x1F
#define AOT_ITEM_LOCKPICK             0x30
#define AOT_STATUS_FLG_MENU           0x8000
#define AOT_STATUS_FLG_LOCKPICK       0x40
#define AOT_STATUS_FLG_LOCKPICK_BUSY  0x8040
#define AOT_STATUS_FLG_LOCKPICK_REWARD 0x100
#define AOT_STATUS_FLG_ACTION_BTN     0x200000
#define AOT_BE_FLG_TELEPORTED         0x20000
#define AOT_BE_FLG_CABINET_OPEN       0x11
#define AOT_FLAG_WORD_OFS_MASK        0x1C
#define AOT_DMG_KNOCKBACK_SPEED       0xC8
#define AOT_DMG_RUMBLE_CH             0xA
#define AOT_DMG_RUMBLE_AMP            0x96
#define AOT_ITEMBOX_LID_MID_ROT       (-399)
#define AOT_LOCKPICK_CAM_QUAD_MIN     (-0x7FBC)
#define AOT_LOCKPICK_CAM_QUAD_MAX     (-0x7F58)
#define AOT_LOCKPICK_DELAY_FRAMES     0x23
#define AOT_SCE_TYPE_WATER            7
#define AOT_FLR_DISABLED_FLAG         0x80
#define AOT_FLR_DEFAULT_SOUND         29
#define AOT_RECT_PAYLOAD_OFFSET       12
#define AOT_FLR_ENTRY_SIZE            12

typedef enum AotTypewriterStep {
    AOT_TYPEWRITER_CHECK_RIBBON = 0,
    AOT_TYPEWRITER_WAIT_PROMPT = 1
} AotTypewriterStep;

typedef enum AotItemBoxStep {
    AOT_ITEMBOX_START_OPEN = 0,
    AOT_ITEMBOX_LID_ACCEL = 1,
    AOT_ITEMBOX_LID_DECEL = 2,
    AOT_ITEMBOX_WAIT_FINISH = 3
} AotItemBoxStep;

typedef enum AotLockpickStep {
    AOT_LOCKPICK_IDLE = 0,
    AOT_LOCKPICK_PROMPT_UNLOCK = 1,
    AOT_LOCKPICK_WAIT_UNLOCK_MSG = 2,
    AOT_LOCKPICK_WAIT_STATUS_CLOSE = 4,
    AOT_LOCKPICK_OPEN_REWARD = 5
} AotLockpickStep;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVEC;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;
typedef struct {
    union {
        u32 w;
        struct {
            u16 x;
            u16 z;
        } s;
    } off;
    u16 p[8];
} AotBox;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 nfloor;
    u8 super_idx;
    u16 x0;
    u16 z0;
    u16 x1;
    u16 z1;
    u16 x2;
    u16 z2;
    u16 x3;
    u16 z3;
    u8 quad_payload[1];
} AotEntry;
typedef struct {
    u8 pad00[0xB];
    s8 hit_aot_idx;
    u8 pad0C[0x1C];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x13A];
    u8 floor_id;
} AotTriggerActor;
typedef struct {
    u8 pad00[0x2A];
    u16 pos_x_lo;
    u8 pad2C[6];
    u16 pos_z_lo;
    u8 pad34[0x334];
} AotParentModel;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(AotTriggerActor) cur_actor;
    u8 pad1828C[0x224];
    F5_PTR_CELL(AotEntry) aot_ptrs[32];
    u8 pad18530[0x1808];
    F5_PTR_CELL(AotParentModel) enemy_ptrs[64];
    u8 pad19E38[0x410];
    AotParentModel omodel_array[32];
    u8 pad20F48[0xC];
    u8 aot_count;
    u8 pad20F55[0x673];
    s16 front_hit_aot;
    s16 body_hit_aot;
} AotTriggerGameState;
typedef struct {
    u8 pad[0x215C8];
    u16 front_hit_aot;
    u16 body_hit_aot;
} AotRestoreGameState;
typedef struct {
    u8 pad0[0xF];
    u8 lock_flag;
    u8 key_item_id;
} AotDoorParam;
typedef struct {
    u32 be_flg;
    u8 pad4[0x2B4];
    u16 status_flg;
} AotPartnerActor;
typedef struct {
    u8 pad0[0x184A8];
    F5_PTR_CELL(AotDoorParam) cur_door_aot;
    u8 pad184AC[0x15B0];
    u32 status_flg;
    u32 stop_flg;
    u8 pad19A64[0x29C];
    s32 door_lock_block;
    u8 pad19D04[0x38];
    F5_PTR_CELL(AotPartnerActor) partner_actor;
    u8 pad19D40[0x722D];
    s8 door_task_state;
    u8 pad20F6E[0x306];
    F5_PTR_CELL(void) aot_sub_task;
    u8 pad21278[0x598];
    u32 door_unlock_flags;
} AotDoorGameState;
typedef struct {
    u8 pad0[0xD00F];
    u8 msg_item_id;
} AotDoorMsgWork;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} AotInvSlot;
typedef struct {
    u8 pad0[0x19A60];
    u32 stop_flg;
    u8 pad19A64[0x659C];
    u8 save_buf_pad[0xF6D];
    u8 door_task_state;
    u8 pad20F6E[0x306];
    s32 aot_sub_task;
    u8 pad21278[0x5A0];
    AotInvSlot inv_slots[4];
} AotDiscardGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_status;
} AotDiscardMsgWork;
typedef struct {
    u8 pad0[0x18530];
    s32 cur_pickup_aot;
    u8 pad1[0x19A3C - 0x18534];
    s32 system_flg;
    u8 pad2[0x19A5C - 0x19A40];
    s32 status_flg;
    s32 stop_flg;
    u8 pad3[0x19A85 - 0x19A64];
    s8 player_routine;
    s8 player_sub_routine;
    u8 pad4[0x20F55 - 0x19A87];
    u8 pickup_item_id;
} AotPickupGameState;
typedef struct {
    u8 pad[0xD00F];
    u8 msg_item_id;
} AotPickupMsgWork;
typedef struct {
    u8 mode_req;
    u8 pad[0x43];
    s32 saved_stop_flg;
} AotPickupLoopCtrl;
typedef struct {
    u8 item_type;
    u8 item_id;
    s16 quantity;
    u8 pad[3];
    u8 pickup_mode;
} AotPickupParam;
typedef struct {
    u8 pad[0x19A60];
    s32 stop_flg;
} AotEventGameState;
typedef struct {
    u16 msg_id;
    u16 preset_ofs;
    u16 flags;
} AotMsgParam;
typedef struct {
    u16 thread_id;
    u8 pad02;
    u8 scd_id;
} AotEventParam;
typedef struct {
    u16 bank_id;
    u16 bit_idx;
    u16 value;
} AotFlagChgParam;
typedef struct {
    u8 pad00[0x1A8];
    u16 water_level;
} AotWaterActor;
typedef struct {
    u8 pad[0x18288];
    F5_PTR_CELL(AotWaterActor) cur_actor;
} AotWaterGameState;
typedef struct {
    s32 be_flg;
    u8 pad[0x24];
    s32 pos[3];
} AotMoveTargetActor;
typedef struct {
    u8 pad[0x18288];
    F5_PTR_CELL(AotMoveTargetActor) cur_actor;
} AotMoveActorGameState;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;
typedef struct {
    u8 pad0[0x19A60];
    u32 stop_flg;
    u8 pad1[0x750A];
    u8 sub_task_step;
    u8 pad2[0x309];
    F5_PTR_CELL(void) sub_task_fn;
    u8 pad3[0x20F];
    u8 typewriter_room_id;
} AotTypewriterGameState;
typedef struct {
    u8 pad[0xD];
    u8 room_save_id;
} AotTypewriterEntry;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad1[0x20];
    s32 stop_flg;
    u8 pad2[0x750A];
    u8 sub_task_step;
    u8 pad3[0x309];
    s32 sub_task_fn;
} AotTypewriterTaskGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_status;
} AotTypewriterMsgWork;
typedef struct {
    u8 pad0[0x20F5F];
    u8 itembox_omodel_idx;
    u8 pad1[0xE];
    s8 sub_task_step;
    u8 pad2[0x21278 - 0x20F6F];
    F5_PTR_CELL(void) sub_task_fn;
} AotItemBoxGameState;
typedef struct {
    u8 pad[0xD];
    u8 omodel_idx;
    u8 reserved;
    u8 box_id;
} AotItemBoxEntry;
typedef struct {
    u8 pad0[0x68];
    s16 lid_rot_z;
    u8 pad6A[0x368 - 0x6A];
} AotItemBoxModel;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u32 stop_flg;
    u8 pad19A64[0x1A248 - 0x19A64];
    AotItemBoxModel omodel_array[32];
    u8 pad20F48[0x20F5F - 0x20F48];
    u8 itembox_omodel_idx;
    u8 pad20F60[0x20F6E - 0x20F60];
    u8 sub_task_step;
    u8 pad20F6F[0x21278 - 0x20F6F];
    u32 sub_task_fn;
} AotItemBoxTaskGameState;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad8[0x22];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x178];
    s16 knockback_speed;
    u8 pad1E2[0xE];
    u16 damage_flags;
    s16 hp;
    u8 pad1F4[0x7B];
    u8 invuln_flags;
} AotDamageActor;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(AotDamageActor) cur_actor;
} AotDamageGameState;
typedef struct {
    u8 pad0[4];
    u16 rect_x;
    u16 rect_z;
    u16 rect_w;
    u16 rect_h;
} AotDamageRectEntry;
typedef struct {
    u8 damage_type;
    u8 hit_anim;
    u16 damage_amount;
} AotDamageParam;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flg;
    s32 stop_flg;
} AotStatusGameState;
typedef struct {
    u8 mode_req;
    u8 pad[0x43];
    s32 saved_stop_flg;
} AotStatusLoopCtrl;
typedef struct {
    u16 unlock_flag_bit;
    u16 reward_aot_idx;
    u16 camera_cut_id;
} AotLockpickParam;
typedef struct {
    u8 pad0[0x10];
    u16 item_flag_bit;
    u8 omodel_idx;
} AotRewardEntry;
typedef struct {
    u8 pad0[4];
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
    s16 x2;
    s16 z2;
    s16 x3;
    s16 z3;
} AotCameraQuad;
typedef struct {
    u32 be_flg;
    u8 pad4[0x364];
} AotCabinetModel;
typedef struct {
    u8 pad0[0x18294];
    F5_PTR_CELL(AotCameraQuad) cur_camera_quad;
    u8 pad18298[0x218];
    F5_PTR_CELL(AotRewardEntry) aot_ptrs[32];
    s32 cur_lockpick_aot;
    u8 pad18534[0x1528];
    u32 status_flg;
    u32 stop_flg;
    u8 pad19A64[0x28B];
    u8 event_busy;
    u8 pad19CF0[0x558];
    AotCabinetModel omodel_array[1];
    u8 pad1A5B0[0x69BD];
    s8 door_task_state;
    u8 pad20F6E[0x306];
    F5_PTR_CELL(void) aot_sub_task;
    u8 pad21278[0x380];
    s16 stage_id;
    u8 pad215FA[0x9E];
    u32 item_flags_a[8];
    u32 item_flags_b[8];
    u8 pad216D8[0x138];
    u32 door_unlock_flags;
    u8 pad21814[0x2C];
    u8 special_item_id;
} AotLockpickGameState;
typedef struct {
    u32 value;
} AotSavedStopFlags;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} AotTaskInvSlot;
typedef struct {
    u8 item_type;
    u8 item_id;
    u16 quantity;
    u8 pad4[2];
    u8 omodel_idx;
} AotRewardCmd;
typedef struct {
    u8 pad0[0xC];
    u16 cmd_id;
    u16 cmd_arg;
} AotScriptHeader;
typedef struct {
    u32 be_flg;
    u8 pad4[0x364];
} AotTaskCabinetModel;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(u8) aot_ptrs[32];
    F5_PTR_CELL(u8) cur_lockpick_aot;
    u8 pad18534[0x1528];
    u32 status_flg;
    u8 pad19A60[0x7E8];
    AotTaskCabinetModel omodel_array[16];
    u8 pad1D8C8[0x368D];
    u8 pickup_item_id;
    u8 pad20F56[0x17];
    u8 door_task_state;
    u8 pad20F6E[0x306];
    u32 aot_sub_task;
    u8 pad21278[0x388];
    s16 cur_camera_cut;
    u8 pad21602[0x20E];
    u8 door_unlock_flags[8];
    AotTaskInvSlot slots[10];
    u8 special_item_id;
} AotLockpickTaskGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_status;
    u8 padD00D[2];
    u8 msg_item_id;
} AotLockpickMsgWork;
typedef struct {
    u8 mode;
} AotStatusScreenMode;
typedef struct {
    u8 mode_req;
} AotTaskLoopCtrl;
typedef struct {
    u8 pad[0x19A40];
    u8 computer_id;
} AotComputerGameState;
typedef struct {
    u8 param0;
    u8 terminal_id;
    u8 param2;
    u8 bank_id;
} AotComputerParam;
typedef struct {
    u32 be_flg;
    u8 pad4[0x1A4];
    s16 water_level;
    u8 pad1AA[0x1BE];
} AotUpdateActor;
typedef struct {
    u8 pad0[2];
    u8 omodel_count;
} AotRdtHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(AotRdtHeader) rdt_hdr;
    u8 pad18280[0xC];
    F5_PTR_CELL(F5_PTR_CELL(AotUpdateActor)) enemy_list_end;
    u8 pad18290[0x17CC];
    u32 status_flg;
    u8 pad19A60[0x1C8];
    s16 hit_counter;
    u8 pad19C2A[0x48];
    s16 room_state;
    u8 pad19C74[0xC8];
    F5_PTR_CELL(AotUpdateActor) partner_actor;
} AotUpdateGameState;
typedef struct {
    u8 pad0[0x2C0];
    F5_PTR_CELL(AotUpdateActor) enemy_ptrs[1];
} AotPlayerActorRef;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s32 pad;
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 pad2[2];
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
    s16 x2;
    s16 z2;
    s16 x3;
    s16 z3;
    s16 water_height;
} AotWaterEntry;
typedef struct {
    u8 pad0[0x184B0];
    F5_PTR_CELL(AotWaterEntry) aot_ptrs[64];
    u8 pad185B0[0x89A4];
    u8 aot_count;
} AotWaterHeightGameState;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[9];
    u8 sound_type;
    s16 floor_flags;
} FlrFootstepEntry;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(void) flr_table_ptr;
} FlrRdtHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(FlrRdtHeader) rdt_hdr;
} FlrFootstepGameState;

typedef s32 (*AotHandlerFn)(void *);

extern u8 g_game_state[];
extern u8 g_msg_work[];
extern u8 g_gameloop_ctrl[];
extern F5_PTR_CELL(void) g_aot_cur_entry_ptr;
extern u32 g_gameloop_saved_status_flags;
extern u8 g_stat_work_screen_mode;
extern F5_FPTR_CELL(AotHandlerFn) k_aot_handler_table[];
extern s32 g_aot_saved_hit_idx_a;
extern s32 g_aot_saved_hit_idx_b;
extern u16 g_aot_saved_hit_idx_a_lo;
extern u16 g_aot_saved_hit_idx_b_lo;
extern s32 g_aot_discard_key_slot;
extern F5_PTR_CELL(u8) k_scd_flag_bank_ptrs[];
extern u8 g_stat_work_itembox_id;
extern s16 g_aot_itembox_lid_vel;
extern s16 g_aot_itembox_lid_accel;
extern F5_PTR_CELL(AotItemBoxModel) g_aot_itembox_omodel_ptr;
extern s32 g_aot_lockpick_item_slot;
extern F5_PTR_CELL(AotRewardCmd) g_aot_lockpick_reward_cmd;
extern F5_PTR_CELL(u8) g_aot_lockpick_saved_scd_ptr;
extern AotPlayerActorRef g_player_actor;
extern AotUpdateActor g_omodel_array[];

extern void camutil_rotate_vec_y(s16, SVEC *, SVEC *);
extern s32 statcore_find_item_slot(s32);
extern void statcore_compact_inventory(void);
extern void scd_spawn_event_thread(u32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void bitflag_set(void *, u32);
extern s32 bitflag_test(void *, s32);
extern void camutil_switch_camera_cut(s32);
extern s32 geom2d_point_in_quad(void *, void *);
extern s32 geom2d_point_in_rect(void *, void *);
extern s32 msg_open_dialogue(u32, u16, s32, s32);
extern void sndmgr_queue_sfx_3d(u32, void *);
void aot_door_key_discard_task(void);
void aot_typewriter_save_task(void);
void aot_item_box_open_task(void);
void aot_lockpick_cabinet_task(void);

s32 aot_check_actor_triggers(AotTriggerActor *actor, s32 sat_mask, s32 action_flag) {
    SVEC sv;
    VEC v;
    AotBox box;
    u32 count;
    u32 total;
    s32 idx;
    AotEntry *aot;

    sv.x = AOT_FRONT_PROBE_DIST;
    sv.z = 0;
    camutil_rotate_vec_y(actor->rot_y, &sv, &sv);
    count = 0;
    v.x = sv.x + actor->pos_x;
    v.z = sv.z + actor->pos_z;
    F5_PTR_SET(((AotTriggerGameState *)g_game_state)->cur_actor, AotTriggerActor, actor);
    total = ((AotTriggerGameState *)g_game_state)->aot_count;

    if (total != 0) {
        idx = 0;
        do {
            F5_PTR_SET(g_aot_cur_entry_ptr, void, aot = F5_PTR_GET(((AotTriggerGameState *)g_game_state)->aot_ptrs[idx++], AotEntry));
            if (aot != NULL) {
                g_aot_saved_hit_idx_a = ((AotTriggerGameState *)g_game_state)->front_hit_aot;
                g_aot_saved_hit_idx_b = ((AotTriggerGameState *)g_game_state)->body_hit_aot;
                count++;
                if ((aot->sat_flags & sat_mask) && (aot->sat_flags & AOT_SAT_ACTION_REQ) == action_flag && ((aot->nfloor & AOT_FLOOR_ANY_FLAG) || actor->floor_id == aot->nfloor)) {
                    if (aot->super_idx & AOT_SUPER_HAS_PARENT) {
                        if (aot->super_idx & AOT_SUPER_IS_ENEMY) {
                            box.off.s.x = F5_PTR_GET(((AotTriggerGameState *)g_game_state)->enemy_ptrs[aot->super_idx & BIT_MASK_6], AotParentModel)->pos_x_lo;
                            box.off.s.z = F5_PTR_GET(((AotTriggerGameState *)g_game_state)->enemy_ptrs[aot->super_idx & BIT_MASK_6], AotParentModel)->pos_z_lo;
                        } else {
                            box.off.s.x = ((AotTriggerGameState *)g_game_state)->omodel_array[aot->super_idx & BIT_MASK_6].pos_x_lo;
                            box.off.s.z = ((AotTriggerGameState *)g_game_state)->omodel_array[aot->super_idx & BIT_MASK_6].pos_z_lo;
                        }
                    } else {
                        box.off.w = 0;
                    }

                    if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                        box.p[0] = box.off.s.x + aot->x0;
                        box.p[1] = box.off.s.z + aot->z0;
                        box.p[2] = box.off.s.x + aot->x1;
                        box.p[3] = box.off.s.z + aot->z1;
                        box.p[4] = box.off.s.x + aot->x2;
                        box.p[5] = box.off.s.z + aot->z2;
                        box.p[6] = box.off.s.x + aot->x3;
                        box.p[7] = box.off.s.z + aot->z3;
                    } else {
                        box.p[0] = box.off.s.x + aot->x0;
                        box.p[1] = box.off.s.z + aot->z0;
                        box.p[2] = aot->x1;
                        box.p[3] = aot->z1;
                    }

                    if (aot->sat_flags & AOT_SAT_CHECK_BODY) {
                        s32 res;
                        if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                            res = geom2d_point_in_quad(&actor->pos_x, &box);
                        } else {
                            res = geom2d_point_in_rect(&actor->pos_x, box.p);
                        }
                        if (res != 0) {
                            ((AotTriggerGameState *)g_game_state)->body_hit_aot = idx - 1;
                            goto hit;
                        }
                    }
                    if (aot->sat_flags & AOT_SAT_CHECK_FRONT) {
                        s32 res;
                        if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                            res = geom2d_point_in_quad(&v, &box);
                        } else {
                            res = geom2d_point_in_rect(&v, box.p);
                        }
                        if (res != 0) {
                            ((AotTriggerGameState *)g_game_state)->front_hit_aot = idx - 1;
hit:
                            if (action_flag != 0) {
                                if (aot->sce_type != 0) {
                                    actor->hit_aot_idx = idx - 1;
                                    if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                                        return F5_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(aot->quad_payload);
                                    } else {
                                        return F5_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(&aot->x2);
                                    }
                                }
                            } else {
                                actor->hit_aot_idx = idx - 1;
                                if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                                    F5_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(aot->quad_payload);
                                } else {
                                    F5_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(&aot->x2);
                                }
                            }
                        }
                    }
                }
            }
        } while (count < total);
    }

    if ((F5_PTR_ADDR(actor) << 1) & 1U) { count += 1; g_aot_saved_hit_idx_a = count; g_aot_saved_hit_idx_b = count; }

    return 0;
}

s32 aot_restore_last_hit(void) {
    ((AotRestoreGameState *)g_game_state)->front_hit_aot = g_aot_saved_hit_idx_a_lo;
    ((AotRestoreGameState *)g_game_state)->body_hit_aot = g_aot_saved_hit_idx_b_lo;
    return 0;
}

s32 aot_exec_door(void *param) {
    AotDoorGameState *g = (AotDoorGameState *)g_game_state;
    AotDoorParam *p;
    s32 key;
    s32 slot;

    p = (AotDoorParam *)param;
    if (g->door_lock_block != 0) {
        return 0;
    }
    if ((g->status_flg & AOT_PARTNER_HOLD_MASK) == AOT_PARTNER_HOLD_MASK && (F5_PTR_GET(g->partner_actor, AotPartnerActor)->be_flg & 1) && (F5_PTR_GET(g->partner_actor, AotPartnerActor)->status_flg & AOT_PARTNER_BUSY_FLG)) {
        msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 8, AOT_MSG_FLAGS_STOP_ALL);
        return 0;
    }
    if ((p->lock_flag & AOT_DOOR_LOCKED_FLAG) && bitflag_test(&g->door_unlock_flags, p->lock_flag & BIT_MASK_6) == 0) {
        key = p->key_item_id;
        if (key == AOT_DOOR_KEY_UNLOCK_SELF) {
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, AOT_DOOR_MSG_UNLOCKED, AOT_MSG_FLAGS_STOP_ALL);
            sndmgr_queue_sfx_3d(AOT_SFX_DOOR_UNLATCH, NULL);
            goto set_flag;
        }
        if (key == INVALID_IDX_U8) {
            sndmgr_queue_sfx_3d(AOT_SFX_DOOR_LOCKED, NULL);
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, AOT_DOOR_MSG_JAMMED, AOT_MSG_FLAGS_STOP_ALL);
            return 0;
        }
        slot = statcore_find_item_slot(key);
        if (slot >= 0) {
            ((AotDoorMsgWork *)g_msg_work)->msg_item_id = key;
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 5, AOT_MSG_FLAGS_STOP_ALL);
            sndmgr_queue_sfx_3d(AOT_SFX_DOOR_UNLOCK_KEY, NULL);
            F5_PTR_SET(g->aot_sub_task, void, &aot_door_key_discard_task);
            g->door_task_state = slot + 1;
        set_flag:
            bitflag_set(&g->door_unlock_flags, p->lock_flag & BIT_MASK_6);
            return 0;
        }
        sndmgr_queue_sfx_3d(AOT_SFX_DOOR_LOCKED, NULL);
        msg_open_dialogue(0, AOT_MSG_PRESET_SYS, key - AOT_DOOR_KEY_MSG_BASE, AOT_MSG_FLAGS_STOP_ALL);
        return 0;
    }
    g_gameloop_ctrl[0] = 1;
    F5_PTR_SET(((AotDoorGameState *)g_game_state)->cur_door_aot, AotDoorParam, (AotDoorParam *)param);
    ((AotDoorGameState *)g_game_state)->stop_flg |= AOT_STOP_FLG_ALL;
    return 0;
}

void aot_door_key_discard_task(void) {
    AotDiscardGameState *p = (AotDiscardGameState *)g_game_state;
    s32 mode = p->door_task_state;

    if (mode == 0) {
        u8 st = ((AotDiscardMsgWork *)g_msg_work)->msg_status;
        if (!(st & AOT_MSG_STATUS_ACTIVE)) {
            if (!(st & 1)) {
                p->inv_slots[g_aot_discard_key_slot].item_id = 0;
                p->inv_slots[g_aot_discard_key_slot].size_flag = 0;
                statcore_compact_inventory();
            } else {
                p->inv_slots[g_aot_discard_key_slot].quantity = 1;
            }
            p->aot_sub_task = 0;
        }
    } else {
        g_aot_discard_key_slot = mode - 1;
        if (!(((AotDiscardMsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE)) {
            if (--p->inv_slots[g_aot_discard_key_slot].quantity == 0) {
                msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 9, AOT_MSG_FLAGS_STOP_ALL);
                p->stop_flg |= AOT_STOP_FLG_ALL;
            } else {
                p->aot_sub_task = 0;
            }
            p->door_task_state = 0;
        }
    }
}

s32 aot_exec_item_pickup(AotPickupParam *param) {
    u8 val = param->item_id;
    s32 t;

    ((AotPickupMsgWork *)g_msg_work)->msg_item_id = val;
    t = (s32)F5_PTR_ADDR(F5_PTR_GET(g_aot_cur_entry_ptr, void));
    ((AotPickupGameState *)g_game_state)->pickup_item_id = val;
    ((AotPickupGameState *)g_game_state)->cur_pickup_aot = t;
    if ((((AotPickupGameState *)g_game_state)->system_flg & AOT_SYS_FLG_EASY_INK) && val == AOT_ITEM_INK_RIBBON) {
        param->quantity = 2;
    }
    if (param->pickup_mode & 1) {
        ((AotPickupGameState *)g_game_state)->player_routine = 6;
        ((AotPickupGameState *)g_game_state)->player_sub_routine = 0;
        return 1;
    } else {
        g_stat_work_screen_mode = 2;
        ((AotPickupLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
        ((AotPickupLoopCtrl *)g_gameloop_ctrl)->saved_stop_flg = ((AotPickupGameState *)g_game_state)->stop_flg;
        ((AotPickupGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_MENU;
        return 0;
    }
}

s32 aot_exec_noop(void) {
    return 0;
}

s32 aot_exec_message(AotMsgParam *param) {
    msg_open_dialogue(0, (param->preset_ofs + AOT_MSG_PRESET_ROOM_BASE) & HALFWORD_MASK, param->msg_id, param->flags << 16);
    return 0;
}

s32 aot_exec_event_script(AotEventParam *param) {
    if (!(((AotEventGameState *)g_game_state)->stop_flg & AOT_STOP_FLG_EVENT_LOCK)) {
        scd_spawn_event_thread(param->thread_id, param->scd_id);
    }
    return 0;
}

s32 aot_exec_flag_chg(AotFlagChgParam *param) {
    s32 *flag_word;
    u16 bit_idx;

    bit_idx = param->bit_idx;
    flag_word = (s32 *)(F5_PTR_GET(k_scd_flag_bank_ptrs[param->bank_id], u8) + ((bit_idx >> 3) & AOT_FLAG_WORD_OFS_MASK));
    if (param->value != 0) {
        *flag_word |= S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5);
    } else {
        *flag_word &= ~(S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5));
    }
    return 0;
}

s32 aot_exec_water_level(u16 *water_level) {
    F5_PTR_GET(((AotWaterGameState *)g_game_state)->cur_actor, AotWaterActor)->water_level = *water_level;
    return 0;
}

s32 aot_exec_move_actor(Vec16 *delta) {
    s32 *pos = F5_PTR_GET(((AotMoveActorGameState *)g_game_state)->cur_actor, AotMoveTargetActor)->pos;
    pos[0] += delta->x;
    pos[1] += delta->y;
    pos[2] += delta->z;
    F5_PTR_GET(((AotMoveActorGameState *)g_game_state)->cur_actor, AotMoveTargetActor)->be_flg |= AOT_BE_FLG_TELEPORTED;
    return 0;
}

s32 aot_exec_typewriter(void) {
    F5_PTR_SET(((AotTypewriterGameState *)g_game_state)->sub_task_fn, void, &aot_typewriter_save_task);
    ((AotTypewriterGameState *)g_game_state)->sub_task_step = 0;
    ((AotTypewriterGameState *)g_game_state)->typewriter_room_id = F5_PTR_GET(g_aot_cur_entry_ptr, AotTypewriterEntry)->room_save_id;
    g_gameloop_saved_status_flags = ((AotTypewriterGameState *)g_game_state)->stop_flg;
    ((AotTypewriterGameState *)g_game_state)->stop_flg |= AOT_STOP_FLG_ALL;
    return 0;
}

void aot_typewriter_save_task(void) {
    AotTypewriterTaskGameState *g = (AotTypewriterTaskGameState *)g_game_state;

    switch (g->sub_task_step) {
    case AOT_TYPEWRITER_CHECK_RIBBON:
        if (statcore_find_item_slot(AOT_ITEM_INK_RIBBON) >= 0) {
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 1, AOT_MSG_FLAGS_STOP_ALL_S32);
            g->sub_task_step = 1;
        } else {
            g->stop_flg = g_gameloop_saved_status_flags;
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 0, AOT_MSG_FLAGS_STOP_ALL_S32);
            g->sub_task_fn = 0;
            g->sub_task_step = 0;
        }
        break;
    case AOT_TYPEWRITER_WAIT_PROMPT:
        if (!(((AotTypewriterMsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE)) {
            if (!(((AotTypewriterMsgWork *)g_msg_work)->msg_status & 1)) {
                g_gameloop_ctrl[0] = 1;
                g->system_flg |= AOT_SYS_FLG_SAVE_MENU;
            } else {
                g->stop_flg = g_gameloop_saved_status_flags;
            }
            g->sub_task_fn = 0;
            g->sub_task_step = 0;
        }
        break;
    }
}

s32 aot_exec_item_box(void) {
    ((AotItemBoxGameState *)g_game_state)->itembox_omodel_idx = F5_PTR_GET(g_aot_cur_entry_ptr, AotItemBoxEntry)->omodel_idx;
    g_stat_work_itembox_id = F5_PTR_GET(g_aot_cur_entry_ptr, AotItemBoxEntry)->box_id;
    F5_PTR_SET(((AotItemBoxGameState *)g_game_state)->sub_task_fn, void, &aot_item_box_open_task);
    ((AotItemBoxGameState *)g_game_state)->sub_task_step = 0;
    return 0;
}

void aot_item_box_open_task(void) {
    AotItemBoxTaskGameState *g = (AotItemBoxTaskGameState *)g_game_state;

    switch (g->sub_task_step) {
    case AOT_ITEMBOX_START_OPEN:
        g_aot_itembox_lid_vel = 1;
        g_aot_itembox_lid_accel = 3;
        g_gameloop_saved_status_flags = g->stop_flg;
        g->stop_flg |= AOT_STOP_FLG_ITEMBOX;
        sndmgr_queue_sfx_3d(AOT_SFX_ITEMBOX_OPEN, NULL);
        g->sub_task_step = 1;
        F5_PTR_SET(g_aot_itembox_omodel_ptr, AotItemBoxModel, &g->omodel_array[g->itembox_omodel_idx]);
    case AOT_ITEMBOX_LID_ACCEL:
        F5_PTR_GET(g_aot_itembox_omodel_ptr, AotItemBoxModel)->lid_rot_z -= g_aot_itembox_lid_vel;
        g_aot_itembox_lid_vel += g_aot_itembox_lid_accel;
        if (F5_PTR_GET(g_aot_itembox_omodel_ptr, AotItemBoxModel)->lid_rot_z < AOT_ITEMBOX_LID_MID_ROT) {
            g->sub_task_step = 2;
            g_aot_itembox_lid_accel *= -1;
        }
        break;
    case AOT_ITEMBOX_LID_DECEL:
        F5_PTR_GET(g_aot_itembox_omodel_ptr, AotItemBoxModel)->lid_rot_z -= g_aot_itembox_lid_vel;
        g_aot_itembox_lid_vel += g_aot_itembox_lid_accel;
        if (g_aot_itembox_lid_vel <= 0) {
            g_stat_work_screen_mode = 1;
            g_gameloop_ctrl[0] = 1;
            g_aot_itembox_lid_vel = 0;
            g->sub_task_step = 3;
            g->status_flg |= AOT_STATUS_FLG_MENU;
        } else {
            break;
        }
    case AOT_ITEMBOX_WAIT_FINISH:
        g_aot_itembox_lid_vel++;
        if (g_aot_itembox_lid_vel >= 7) {
            F5_PTR_GET(g_aot_itembox_omodel_ptr, AotItemBoxModel)->lid_rot_z = 0;
            g->sub_task_step = 0;
            g->sub_task_fn = 0;
        }
        break;
    }
}

s32 aot_exec_damage_zone(AotDamageParam *param) {
    if (!(F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->invuln_flags & AOT_MSG_STATUS_ACTIVE)) {
        if (F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->damage_flags & 2) {
            F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->damage_flags &= ~2;
        } else {
            F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->invuln_flags |= AOT_MSG_STATUS_ACTIVE;
            F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->hp -= param->damage_amount;
            if (F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->hp < 0) {
                if (F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_0 != 3) {
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_0 = 3;
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_1 = 0;
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_2 = 0;
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_3 = 0;
                }
            } else {
                s32 ang;
                F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_0 = 2;
                F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_1 = param->hit_anim;
                F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_2 = 0;
                F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->routine_3 = 0;
                ang = actor_atan2_xz(
                    (s16)(F5_PTR_GET(g_aot_cur_entry_ptr, AotDamageRectEntry)->rect_x + (F5_PTR_GET(g_aot_cur_entry_ptr, AotDamageRectEntry)->rect_w >> 1)),
                    (s16)(F5_PTR_GET(g_aot_cur_entry_ptr, AotDamageRectEntry)->rect_z + (F5_PTR_GET(g_aot_cur_entry_ptr, AotDamageRectEntry)->rect_h >> 1)),
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->pos_x_lo,
                    F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->pos_z_lo
                );
                ang -= F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->rot_y;
                F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor)->knockback_speed = AOT_DMG_KNOCKBACK_SPEED;
                actor_apply_local_vel_xz(F5_PTR_GET(((AotDamageGameState *)g_game_state)->cur_actor, AotDamageActor), ang);
                pad_rumble_add_small(4, 0);
                pad_rumble_add_large(AOT_DMG_RUMBLE_CH, AOT_DMG_RUMBLE_AMP, 0);
            }
        }
    }
    return 1;
}

s32 aot_exec_status_screen(void) {
    g_stat_work_screen_mode = 0;
    ((AotStatusLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
    ((AotStatusLoopCtrl *)g_gameloop_ctrl)->saved_stop_flg = ((AotStatusGameState *)g_game_state)->stop_flg;
    ((AotStatusGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_MENU;
    return 0;
}

s32 aot_exec_lockpick_cabinet(AotLockpickParam *param) {
    AotLockpickGameState *g = (AotLockpickGameState *)g_game_state;

    if (F5_PTR_GET(g->aot_sub_task, void) == NULL && g->event_busy == 0 && !(g->status_flg & AOT_STATUS_FLG_LOCKPICK_BUSY)) {
        if ((F5_PTR_ADDR(param) << 1) & 1U) { s32 t0 = param->unlock_flag_bit; s32 t1 = param->reward_aot_idx; F5_PTR_SET(g_aot_cur_entry_ptr, void, F5_PTR(void, t0 + t1)); }
        if (bitflag_test((g->stage_id >= 4) ? g->item_flags_b : g->item_flags_a, F5_PTR_GET(g->aot_ptrs[param->reward_aot_idx], AotRewardEntry)->item_flag_bit) == 0) {
            if (bitflag_test(&g->door_unlock_flags, param->unlock_flag_bit) == 0) {
                if (statcore_find_item_slot(AOT_ITEM_SMALL_KEY) >= 0 || g->special_item_id == AOT_ITEM_LOCKPICK) {
                    g->cur_lockpick_aot = (s32)F5_PTR_ADDR(F5_PTR_GET(g_aot_cur_entry_ptr, void));
                    g->door_task_state = 1;
                    F5_PTR_SET(g->aot_sub_task, void, &aot_lockpick_cabinet_task);
                } else {
                    msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 2, AOT_MSG_FLAGS_STOP_ALL);
                }
            } else {
                g->cur_lockpick_aot = (s32)F5_PTR_ADDR(F5_PTR_GET(g_aot_cur_entry_ptr, void));
                sndmgr_queue_sfx_3d(AOT_SFX_CABINET_OPEN, NULL);
                g->omodel_array[F5_PTR_GET(g->aot_ptrs[param->reward_aot_idx], AotRewardEntry)->omodel_idx].be_flg |= AOT_BE_FLG_CABINET_OPEN;
                camutil_switch_camera_cut(param->camera_cut_id);
                ((AotSavedStopFlags *)&g_gameloop_saved_status_flags)->value = ((AotLockpickGameState *)g_game_state)->stop_flg;
                ((AotLockpickGameState *)g_game_state)->stop_flg |= AOT_STOP_FLG_ALL;
                ((AotLockpickGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_LOCKPICK;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->x0 = AOT_LOCKPICK_CAM_QUAD_MIN;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->x1 = AOT_LOCKPICK_CAM_QUAD_MIN;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->x2 = AOT_LOCKPICK_CAM_QUAD_MAX;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->x3 = AOT_LOCKPICK_CAM_QUAD_MAX;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->z0 = AOT_LOCKPICK_CAM_QUAD_MIN;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->z1 = AOT_LOCKPICK_CAM_QUAD_MAX;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->z2 = AOT_LOCKPICK_CAM_QUAD_MAX;
                F5_PTR_GET(g->cur_camera_quad, AotCameraQuad)->z3 = AOT_LOCKPICK_CAM_QUAD_MIN;
                g->door_task_state = AOT_LOCKPICK_DELAY_FRAMES;
                F5_PTR_SET(g->aot_sub_task, void, &aot_lockpick_cabinet_task);
            }
        } else {
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 4, AOT_MSG_FLAGS_STOP_ALL);
        }
    }
    return 0;
}

void aot_lockpick_cabinet_task(void) {
    AotLockpickTaskGameState *g = (AotLockpickTaskGameState *)g_game_state;
    u8 *cmd = F5_PTR_GET(g->cur_lockpick_aot, u8) + AOT_RECT_PAYLOAD_OFFSET;

    switch (g->door_task_state) {
        case AOT_LOCKPICK_IDLE:
            break;
        case AOT_LOCKPICK_PROMPT_UNLOCK:
            if (g->special_item_id == AOT_ITEM_LOCKPICK) {
                ((AotLockpickMsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_LOCKPICK;
            } else {
                g_aot_lockpick_item_slot = statcore_find_item_slot(AOT_ITEM_SMALL_KEY);
                ((AotLockpickMsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_SMALL_KEY;
            }
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 3, AOT_MSG_FLAGS_STOP_ALL);
            g->door_task_state = 2;
            break;
        case AOT_LOCKPICK_WAIT_UNLOCK_MSG:
            if (((AotLockpickMsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE) {
                break;
            }
            if (!(((AotLockpickMsgWork *)g_msg_work)->msg_status & 1)) {
                bitflag_set(g->door_unlock_flags, *(u16 *)cmd);
                sndmgr_queue_sfx_3d(AOT_SFX_LOCKPICK_UNLOCK, NULL);
                if (g->special_item_id == AOT_ITEM_LOCKPICK) {
                    ((AotLockpickMsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_LOCKPICK;
                } else {
                    ((AotLockpickMsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_SMALL_KEY;
                    g->slots[g_aot_lockpick_item_slot].quantity--;
                    if (g->slots[g_aot_lockpick_item_slot].quantity == 0) {
                        g->slots[g_aot_lockpick_item_slot].size_flag = 0;
                        g->slots[g_aot_lockpick_item_slot].item_id = 0;
                    }
                    statcore_compact_inventory();
                }
                msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 5, AOT_MSG_FLAGS_STOP_ALL);
            }
            g->aot_sub_task = 0;
            g->door_task_state = 0;
            break;
        case AOT_LOCKPICK_WAIT_STATUS_CLOSE:
            if (((AotLockpickTaskGameState *)g_game_state)->status_flg & AOT_STATUS_FLG_MENU) {
                break;
            }
            camutil_switch_camera_cut(g->cur_camera_cut);
            ((AotLockpickTaskGameState *)g_game_state)->status_flg &= ~AOT_STATUS_FLG_LOCKPICK_REWARD;
            g->omodel_array[F5_PTR_GET(g_aot_lockpick_reward_cmd, AotRewardCmd)->omodel_idx].be_flg &= ~AOT_BE_FLG_CABINET_OPEN;
            g->aot_sub_task = 0;
            g->door_task_state = 0;
            break;
        case AOT_LOCKPICK_OPEN_REWARD:
            F5_PTR_SET(g_aot_lockpick_saved_scd_ptr, u8, F5_PTR_GET(g->cur_lockpick_aot, u8));
            F5_PTR_SET(g_aot_lockpick_reward_cmd, AotRewardCmd, (AotRewardCmd *)(F5_PTR_GET(g->aot_ptrs[((u16 *)cmd)[1]], u8) + AOT_RECT_PAYLOAD_OFFSET));
            F5_PTR_SET(g->cur_lockpick_aot, u8, F5_PTR_GET(g->aot_ptrs[((u16 *)cmd)[1]], u8));
            ((AotStatusScreenMode *)&g_stat_work_screen_mode)->mode = 2;
            ((AotLockpickTaskGameState *)g_game_state)->status_flg = (((AotLockpickTaskGameState *)g_game_state)->status_flg & ~AOT_STATUS_FLG_LOCKPICK) | AOT_STATUS_FLG_MENU;
            ((AotTaskLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
            ((AotLockpickTaskGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_LOCKPICK_REWARD;
            g->pickup_item_id = ((AotLockpickMsgWork *)g_msg_work)->msg_item_id = F5_PTR_GET(g_aot_lockpick_reward_cmd, AotRewardCmd)->item_id;
            g->door_task_state--;
            break;
        default:
            g->door_task_state--;
            break;
    }
}

s32 aot_exec_computer_terminal(AotComputerParam *param) {
    u8 b3 = param->bank_id;
    u8 b1 = param->terminal_id;
    g_gameloop_ctrl[0] = 7;
    ((AotComputerGameState *)g_game_state)->computer_id = b1 + (b3 << 4);
    return 0;
}

void aot_update_all_actors(void) {
    F5_PTR_CELL(AotUpdateActor) *pp;
    AotUpdateActor *p;
    AotUpdateActor *end;

    if (((AotUpdateGameState *)g_game_state)->room_state >= 0) {
        ((AotUpdateGameState *)g_game_state)->hit_counter = 0;
        if (((AotUpdateGameState *)g_game_state)->status_flg & AOT_STATUS_FLG_ACTION_BTN) {
            aot_check_actor_triggers((AotTriggerActor *)&g_player_actor, 1, AOT_SAT_ACTION_REQ);
        }
        aot_check_actor_triggers((AotTriggerActor *)&g_player_actor, 1, 0);
        for (pp = g_player_actor.enemy_ptrs; pp != F5_PTR_GET(((AotUpdateGameState *)g_game_state)->enemy_list_end, F5_PTR_CELL(AotUpdateActor)); pp++) {
            p = F5_PTR_GET(*pp, AotUpdateActor);
            if (p->be_flg & 1) {
                p->water_level = 0;
                aot_check_actor_triggers((AotTriggerActor *)p, 2, 0);
            }
        }
        p = g_omodel_array;
        end = &p[F5_PTR_GET(((AotUpdateGameState *)g_game_state)->rdt_hdr, AotRdtHeader)->omodel_count];
        while (p < end) {
            if (p->be_flg & 1) {
                p->water_level = 0;
                aot_check_actor_triggers((AotTriggerActor *)p, 4, 0);
            }
            p++;
        }
        if (F5_PTR_GET(((AotUpdateGameState *)g_game_state)->partner_actor, AotUpdateActor)->be_flg & 1) {
            F5_PTR_GET(((AotUpdateGameState *)g_game_state)->partner_actor, AotUpdateActor)->water_level = 0;
            aot_check_actor_triggers((AotTriggerActor *)F5_PTR_GET(((AotUpdateGameState *)g_game_state)->partner_actor, AotUpdateActor), 8, 0);
        }
    }
}

s16 aot_get_water_height_at(s32 pos_x, s32 pos_z) {
    Vec32 pt;
    Quad16 q;
    u32 count = ((AotWaterHeightGameState *)g_game_state)->aot_count;
    u32 found = 0;
    s32 idx = 0;

    pt.x = pos_x;
    pt.y = 0;
    pt.z = pos_z;

    while (found < count) {
        AotWaterEntry *e = F5_PTR_GET(((AotWaterHeightGameState *)g_game_state)->aot_ptrs[idx++], AotWaterEntry);
        if (e != NULL) {
            found++;
            if (e->sce_type == AOT_SCE_TYPE_WATER) {
                if (e->sat_flags & AOT_SAT_IS_QUAD) {
                    q.x0 = e->x0;
                    q.z0 = e->z0;
                    q.x1 = e->x1;
                    q.z1 = e->z1;
                    q.x2 = e->x2;
                    q.z2 = e->z2;
                    q.x3 = e->x3;
                    q.z3 = e->z3;
                    if (geom2d_point_in_quad(&pt, &q) != 0) {
                        return e->water_height;
                    }
                } else {
                    if (geom2d_point_in_rect(&pt, &e->x0) != 0) {
                        return e->x2;
                    }
                }
            }
        }
    }
    return 0;
}

u8 flr_get_footstep_type_at(s32 pos_x, s32 pos_z, s32 floor_id) {
    VECTOR v;
    u8 *p = F5_PTR_GET(F5_PTR_GET(((FlrFootstepGameState *)g_game_state)->rdt_hdr, FlrRdtHeader)->flr_table_ptr, void);
    s32 cnt = *(s16 *)p;

    p += 2;
    p += cnt * AOT_FLR_ENTRY_SIZE;
    v.vx = pos_x;
    v.vz = pos_z;
    while (--cnt != -1) {
        s32 val;
        p -= AOT_FLR_ENTRY_SIZE;
        val = ((FlrFootstepEntry *)p)->floor_flags;
        if (!(val & AOT_FLR_DISABLED_FLAG) && floor_id == (val & BIT_MASK_7)) {
            if (geom2d_point_in_rect(&v, p) != 0) {
                return ((FlrFootstepEntry *)p)->sound_type;
            }
        }
    }
    return AOT_FLR_DEFAULT_SOUND;
}
