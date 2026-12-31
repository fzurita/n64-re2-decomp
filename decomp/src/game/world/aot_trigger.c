/* game/world/aot_trigger.c (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
} AotVec16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} AotVec32;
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
    s32 pad;
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} AotQuad16;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 nfloor;
    u8 super_idx;
    Re2I16 x0;
    Re2I16 z0;
    Re2I16 x1;
    Re2I16 z1;
    union {
        struct {
            Re2I16 x2;
            Re2I16 z2;
            Re2I16 x3;
            Re2I16 z3;
            union {
                u8 quad_payload[2];
                s16 water_height;
            } tail;
        } quad;
        struct {
            RE2_BE_PAIR(u8 unk_0c, u8 omodel_or_save_id);
            RE2_BE_PAIR(u8 reserved, u8 box_id);
        } rect_obj;
    } u;
} AotEntry;
typedef struct {
    u32 be_flg;
    u8 pad_04[0x24];
    RE2_BE_PAIR(u16 pos_x_hi, u16 pos_x_lo);
    u8 pad_2c[0x4];
    RE2_BE_PAIR(u16 pos_z_hi, u16 pos_z_lo);
    u8 pad_34[0x34];
    s16 lid_rot_z;
    u8 pad_6a[0x13E];
    s16 water_level;
    u8 pad_1aa[0x1BE];
} AotOmodelSlot;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} AotInvSlot;
typedef struct {
    u8 pad_0[0x18288];
    RE2_PTR_CELL(Re2Actor) cur_actor;
    u8 pad_1828c[0x8];
    RE2_PTR_CELL(AotQuad16) cur_camera_quad;
    u8 pad_18298[0x218];
    RE2_PTR_CELL(AotEntry) aot_ptrs[32];
    RE2_PTR_CELL(u8) cur_lockpick_aot;
    u8 pad_18534[0x1528];
    u32 status_flg;
    u32 stop_flg;
    u8 pad_19a64[0x28B];
    u8 event_busy;
    u8 pad_19cf0[0x48];
    RE2_PTR_CELL(AotOmodelSlot) enemy_ptrs[64];
    u8 pad_19e38[0x410];
    AotOmodelSlot omodel_array[32];
    u8 pad_20f48[0xC];
    u8 aot_count;
    u8 pickup_item_id;
    u8 pad_20f56[0x9];
    u8 itembox_omodel_idx;
    u8 pad_20f60[0xD];
    Re2I8 door_task_state;
    u8 sub_task_step;
    u8 pad_20f6f[0x305];
    RE2_PTR_CELL(void) aot_sub_task;
    RE2_PTR_CELL(void) sub_task_fn;
    u8 pad_2127c[0x34C];
    s16 front_hit_aot;
    s16 body_hit_aot;
    u8 pad_215cc[0x2C];
    s16 stage_id;
    u8 pad_215fa[0x6];
    s16 cur_camera_cut;
    u8 pad_21602[0x96];
    u32 item_flags_a[8];
    u32 item_flags_b[8];
    u8 pad_216d8[0x138];
    u32 door_unlock_flags;
    u8 pad_21814[0x4];
    AotInvSlot inv_slots[10];
    u8 special_item_id;
} AotGameState;
typedef struct {
    u8 pad0[0xF];
    u8 lock_flag;
    u8 key_item_id;
} AotDoorParam;
typedef struct {
    RE2_BE_PAIR(u8 item_type, u8 item_id);
    s16 quantity;
    u8 pad[3];
    u8 pickup_mode;
} AotPickupParam;
typedef struct {
    u16 msg_id;
    u16 preset_ofs;
    u16 flags;
} AotMsgParam;
typedef struct {
    u16 thread_id;
    RE2_BE_PAIR(u8 pad02, u8 scd_id);
} AotEventParam;
typedef struct {
    u16 bank_id;
    u16 bit_idx;
    u16 value;
} AotFlagChgParam;
typedef struct {
    RE2_BE_PAIR(u8 damage_type, u8 hit_anim);
    u16 damage_amount;
} AotDamageParam;
typedef struct {
    u16 unlock_flag_bit;
    u16 reward_aot_idx;
    u16 camera_cut_id;
} AotLockpickParam;
typedef struct {
    RE2_BE_PAIR(u8 item_type, u8 item_id);
    u16 quantity;
    u8 pad4[2];
    u8 omodel_idx;
} AotRewardCmd;
typedef struct {
    RE2_BE_PAIR(u8 param0, u8 terminal_id);
    RE2_BE_PAIR(u8 param2, u8 bank_id);
} AotComputerParam;
typedef struct {
    s16 x;
    s16 z;
    s16 w;
    s16 h;
    u8 unk_8;
    u8 sound_type;
    s16 floor_flags;
} FlrFootstepEntry;

typedef s32 (*AotHandlerFn)(void *);

extern u8 g_game_state[];
extern u8 g_msg_work[];
extern u8 g_gameloop_ctrl[];
extern RE2_PTR_CELL(void) g_aot_cur_entry_ptr;
extern u32 g_gameloop_saved_status_flags;
extern u8 g_stat_work_screen_mode;
extern RE2_FPTR_CELL(AotHandlerFn) k_aot_handler_table[];
extern s32 g_aot_saved_hit_idx_a;
extern s32 g_aot_saved_hit_idx_b;
extern u16 g_aot_saved_hit_idx_a_lo;
extern u16 g_aot_saved_hit_idx_b_lo;
extern s32 g_aot_discard_key_slot;
extern RE2_PTR_CELL(u8) k_scd_flag_bank_ptrs[];
extern u8 g_stat_work_itembox_id;
extern s16 g_aot_itembox_lid_vel;
extern s16 g_aot_itembox_lid_accel;
extern RE2_PTR_CELL(AotOmodelSlot) g_aot_itembox_omodel_ptr;
extern s32 g_aot_lockpick_item_slot;
extern RE2_PTR_CELL(AotRewardCmd) g_aot_lockpick_reward_cmd;
extern RE2_PTR_CELL(u8) g_aot_lockpick_saved_scd_ptr;
extern Re2Actor g_player_actor;
extern AotOmodelSlot g_omodel_array[];

extern void camutil_rotate_vec_y(s16, AotVec16 *, AotVec16 *);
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

s32 aot_check_actor_triggers(Re2Actor *actor, s32 sat_mask, s32 action_flag) {
    AotVec16 sv;
    AotVec32 v;
    AotBox box;
    u32 count;
    u32 total;
    s32 idx;
    AotEntry *aot;

    sv.x = AOT_FRONT_PROBE_DIST;
    sv.z = 0;
    camutil_rotate_vec_y(actor->rot_y.s, &sv, &sv);
    count = 0;
    v.x = sv.x + actor->pos_x.w;
    v.z = sv.z + actor->pos_z.w;
    RE2_PTR_SET(((AotGameState *)g_game_state)->cur_actor, Re2Actor, actor);
    total = ((AotGameState *)g_game_state)->aot_count;

    if (total != 0) {
        idx = 0;
        do {
            RE2_PTR_SET(g_aot_cur_entry_ptr, void, aot = RE2_PTR_GET(((AotGameState *)g_game_state)->aot_ptrs[idx++], AotEntry));
            if (aot != NULL) {
                g_aot_saved_hit_idx_a = ((AotGameState *)g_game_state)->front_hit_aot;
                g_aot_saved_hit_idx_b = ((AotGameState *)g_game_state)->body_hit_aot;
                count++;
                if ((aot->sat_flags & sat_mask) && (aot->sat_flags & AOT_SAT_ACTION_REQ) == action_flag && ((aot->nfloor & AOT_FLOOR_ANY_FLAG) || actor->floor_no == aot->nfloor)) {
                    if (aot->super_idx & AOT_SUPER_HAS_PARENT) {
                        if (aot->super_idx & AOT_SUPER_IS_ENEMY) {
                            box.off.s.x = RE2_PTR_GET(((AotGameState *)g_game_state)->enemy_ptrs[aot->super_idx & BIT_MASK_6], AotOmodelSlot)->pos_x_lo;
                            box.off.s.z = RE2_PTR_GET(((AotGameState *)g_game_state)->enemy_ptrs[aot->super_idx & BIT_MASK_6], AotOmodelSlot)->pos_z_lo;
                        } else {
                            box.off.s.x = ((AotGameState *)g_game_state)->omodel_array[aot->super_idx & BIT_MASK_6].pos_x_lo;
                            box.off.s.z = ((AotGameState *)g_game_state)->omodel_array[aot->super_idx & BIT_MASK_6].pos_z_lo;
                        }
                    } else {
                        box.off.w = 0;
                    }

                    if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                        box.p[0] = box.off.s.x + aot->x0.u;
                        box.p[1] = box.off.s.z + aot->z0.u;
                        box.p[2] = box.off.s.x + aot->x1.u;
                        box.p[3] = box.off.s.z + aot->z1.u;
                        box.p[4] = box.off.s.x + aot->u.quad.x2.u;
                        box.p[5] = box.off.s.z + aot->u.quad.z2.u;
                        box.p[6] = box.off.s.x + aot->u.quad.x3.u;
                        box.p[7] = box.off.s.z + aot->u.quad.z3.u;
                    } else {
                        box.p[0] = box.off.s.x + aot->x0.u;
                        box.p[1] = box.off.s.z + aot->z0.u;
                        box.p[2] = aot->x1.u;
                        box.p[3] = aot->z1.u;
                    }

                    if (aot->sat_flags & AOT_SAT_CHECK_BODY) {
                        s32 res;
                        if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                            res = geom2d_point_in_quad(&actor->pos_x.w, &box);
                        } else {
                            res = geom2d_point_in_rect(&actor->pos_x.w, box.p);
                        }
                        if (res != 0) {
                            ((AotGameState *)g_game_state)->body_hit_aot = idx - 1;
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
                            ((AotGameState *)g_game_state)->front_hit_aot = idx - 1;
hit:
                            if (action_flag != 0) {
                                if (aot->sce_type != 0) {
                                    actor->sce_no = idx - 1;
                                    if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                                        return RE2_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(aot->u.quad.tail.quad_payload);
                                    } else {
                                        return RE2_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(&aot->u.quad.x2);
                                    }
                                }
                            } else {
                                actor->sce_no = idx - 1;
                                if (aot->sat_flags & AOT_SAT_IS_QUAD) {
                                    RE2_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(aot->u.quad.tail.quad_payload);
                                } else {
                                    RE2_FPTR_GET(k_aot_handler_table[aot->sce_type], AotHandlerFn)(&aot->u.quad.x2);
                                }
                            }
                        }
                    }
                }
            }
        } while (count < total);
    }

    if ((RE2_PTR_ADDR(actor) << 1) & 1U) { count += 1; g_aot_saved_hit_idx_a = count; g_aot_saved_hit_idx_b = count; }

    return 0;
}

s32 aot_restore_last_hit(void) {
    ((Re2GameState *)g_game_state)->aot_trig_0 = g_aot_saved_hit_idx_a_lo;
    ((Re2GameState *)g_game_state)->aot_trig_1 = g_aot_saved_hit_idx_b_lo;
    return 0;
}

s32 aot_exec_door(void *param) {
    Re2GameState *g = (Re2GameState *)g_game_state;
    AotDoorParam *p;
    s32 key;
    s32 slot;

    p = (AotDoorParam *)param;
    if (g->door_lock_block != 0) {
        return 0;
    }
    if ((g->status_flg & AOT_PARTNER_HOLD_MASK) == AOT_PARTNER_HOLD_MASK && (RE2_PTR_GET(g->target_actor_ptrs[1], Re2Actor)->be_flg & 1) && (RE2_PTR_GET(g->target_actor_ptrs[1], Re2Actor)->ai_flags_2b8 & AOT_PARTNER_BUSY_FLG)) {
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
            ((Re2MsgWork *)g_msg_work)->msg_item_id = key;
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 5, AOT_MSG_FLAGS_STOP_ALL);
            sndmgr_queue_sfx_3d(AOT_SFX_DOOR_UNLOCK_KEY, NULL);
            RE2_PTR_SET(g->aot_sub_task, void, &aot_door_key_discard_task);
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
    RE2_PTR_SET(((Re2GameState *)g_game_state)->active_door, AotDoorParam, (AotDoorParam *)param);
    ((Re2GameState *)g_game_state)->scenario_flags |= AOT_STOP_FLG_ALL;
    return 0;
}

void aot_door_key_discard_task(void) {
    AotGameState *p = (AotGameState *)g_game_state;
    s32 mode = p->door_task_state.u;

    if (mode == 0) {
        u8 st = ((Re2MsgWork *)g_msg_work)->msg_status;
        if (!(st & AOT_MSG_STATUS_ACTIVE)) {
            if (!(st & 1)) {
                p->inv_slots[g_aot_discard_key_slot].item_id = 0;
                p->inv_slots[g_aot_discard_key_slot].size_flag = 0;
                statcore_compact_inventory();
            } else {
                p->inv_slots[g_aot_discard_key_slot].quantity = 1;
            }
            RE2_PTR_SET(p->aot_sub_task, void, NULL);
        }
    } else {
        g_aot_discard_key_slot = mode - 1;
        if (!(((Re2MsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE)) {
            if (--p->inv_slots[g_aot_discard_key_slot].quantity == 0) {
                msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 9, AOT_MSG_FLAGS_STOP_ALL);
                p->stop_flg |= AOT_STOP_FLG_ALL;
            } else {
                RE2_PTR_SET(p->aot_sub_task, void, NULL);
            }
            p->door_task_state.u = 0;
        }
    }
}

s32 aot_exec_item_pickup(AotPickupParam *param) {
    u8 val = param->item_id;
    void *t;

    ((Re2MsgWork *)g_msg_work)->msg_item_id = val;
    t = RE2_PTR_GET(g_aot_cur_entry_ptr, void);
    ((Re2GameState *)g_game_state)->pickup_item_id = val;
    RE2_PTR_SET(((Re2GameState *)g_game_state)->aot_ptrs[32], void, t);
    if ((((Re2GameState *)g_game_state)->sys_flags & AOT_SYS_FLG_EASY_INK) && val == AOT_ITEM_INK_RIBBON) {
        param->quantity = 2;
    }
    if (param->pickup_mode & 1) {
        ((Re2GameState *)g_game_state)->pl_r_no_1 = 6;
        ((Re2GameState *)g_game_state)->player_routine_2 = 0;
        return 1;
    } else {
        g_stat_work_screen_mode = 2;
        ((Re2GameLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
        ((Re2GameLoopCtrl *)g_gameloop_ctrl)->saved_stop_flg = ((Re2GameState *)g_game_state)->scenario_flags;
        ((Re2GameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_MENU;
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
    if (!(((Re2GameState *)g_game_state)->scenario_flags & AOT_STOP_FLG_EVENT_LOCK)) {
        scd_spawn_event_thread(param->thread_id, param->scd_id);
    }
    return 0;
}

s32 aot_exec_flag_chg(AotFlagChgParam *param) {
    s32 *flag_word;
    u16 bit_idx;

    bit_idx = param->bit_idx;
    flag_word = (s32 *)(RE2_PTR_GET(k_scd_flag_bank_ptrs[param->bank_id], u8) + ((bit_idx >> 3) & AOT_FLAG_WORD_OFS_MASK));
    if (param->value != 0) {
        *flag_word |= S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5);
    } else {
        *flag_word &= ~(S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5));
    }
    return 0;
}

s32 aot_exec_water_level(u16 *water_level) {
    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->water_y = *water_level;
    return 0;
}

s32 aot_exec_move_actor(AotVec16 *delta) {
    s32 *pos = &RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->pos_x.w;
    pos[0] += delta->x;
    pos[1] += delta->y;
    pos[2] += delta->z;
    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->be_flg |= AOT_BE_FLG_TELEPORTED;
    return 0;
}

s32 aot_exec_typewriter(void) {
    RE2_PTR_SET(((Re2GameState *)g_game_state)->sub_task_fn, void, &aot_typewriter_save_task);
    ((Re2GameState *)g_game_state)->sub_task_step = 0;
    ((Re2GameState *)g_game_state)->stage_id = RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->u.rect_obj.omodel_or_save_id;
    g_gameloop_saved_status_flags = ((Re2GameState *)g_game_state)->scenario_flags;
    ((Re2GameState *)g_game_state)->scenario_flags |= AOT_STOP_FLG_ALL;
    return 0;
}

void aot_typewriter_save_task(void) {
    Re2GameState *g = (Re2GameState *)g_game_state;

    switch (g->sub_task_step) {
    case AOT_TYPEWRITER_CHECK_RIBBON:
        if (statcore_find_item_slot(AOT_ITEM_INK_RIBBON) >= 0) {
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 1, AOT_MSG_FLAGS_STOP_ALL_S32);
            g->sub_task_step = 1;
        } else {
            g->scenario_flags = g_gameloop_saved_status_flags;
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 0, AOT_MSG_FLAGS_STOP_ALL_S32);
            RE2_PTR_SET(g->sub_task_fn, void, NULL);
            g->sub_task_step = 0;
        }
        break;
    case AOT_TYPEWRITER_WAIT_PROMPT:
        if (!(((Re2MsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE)) {
            if (!(((Re2MsgWork *)g_msg_work)->msg_status & 1)) {
                g_gameloop_ctrl[0] = 1;
                g->sys_flags |= AOT_SYS_FLG_SAVE_MENU;
            } else {
                g->scenario_flags = g_gameloop_saved_status_flags;
            }
            RE2_PTR_SET(g->sub_task_fn, void, NULL);
            g->sub_task_step = 0;
        }
        break;
    }
}

s32 aot_exec_item_box(void) {
    ((Re2GameState *)g_game_state)->itembox_omodel_idx = RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->u.rect_obj.omodel_or_save_id;
    g_stat_work_itembox_id = RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->u.rect_obj.box_id;
    RE2_PTR_SET(((Re2GameState *)g_game_state)->sub_task_fn, void, &aot_item_box_open_task);
    ((Re2GameState *)g_game_state)->sub_task_step = 0;
    return 0;
}

void aot_item_box_open_task(void) {
    AotGameState *g = (AotGameState *)g_game_state;

    switch (g->sub_task_step) {
    case AOT_ITEMBOX_START_OPEN:
        g_aot_itembox_lid_vel = 1;
        g_aot_itembox_lid_accel = 3;
        g_gameloop_saved_status_flags = g->stop_flg;
        g->stop_flg |= AOT_STOP_FLG_ITEMBOX;
        sndmgr_queue_sfx_3d(AOT_SFX_ITEMBOX_OPEN, NULL);
        g->sub_task_step = 1;
        RE2_PTR_SET(g_aot_itembox_omodel_ptr, AotOmodelSlot, &g->omodel_array[g->itembox_omodel_idx]);
    case AOT_ITEMBOX_LID_ACCEL:
        RE2_PTR_GET(g_aot_itembox_omodel_ptr, AotOmodelSlot)->lid_rot_z -= g_aot_itembox_lid_vel;
        g_aot_itembox_lid_vel += g_aot_itembox_lid_accel;
        if (RE2_PTR_GET(g_aot_itembox_omodel_ptr, AotOmodelSlot)->lid_rot_z < AOT_ITEMBOX_LID_MID_ROT) {
            g->sub_task_step = 2;
            g_aot_itembox_lid_accel *= -1;
        }
        break;
    case AOT_ITEMBOX_LID_DECEL:
        RE2_PTR_GET(g_aot_itembox_omodel_ptr, AotOmodelSlot)->lid_rot_z -= g_aot_itembox_lid_vel;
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
            RE2_PTR_GET(g_aot_itembox_omodel_ptr, AotOmodelSlot)->lid_rot_z = 0;
            g->sub_task_step = 0;
            RE2_PTR_SET(g->sub_task_fn, void, NULL);
        }
        break;
    }
}

s32 aot_exec_damage_zone(AotDamageParam *param) {
    if (!(RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->invuln_timer & AOT_MSG_STATUS_ACTIVE)) {
        if (RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->target_dist & 2) {
            RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->target_dist &= ~2;
        } else {
            RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->invuln_timer |= AOT_MSG_STATUS_ACTIVE;
            RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->hp -= param->damage_amount;
            if (RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->hp < 0) {
                if (RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_0 != 3) {
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_0 = 3;
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_1 = 0;
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_2 = 0;
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_3 = 0;
                }
            } else {
                s32 ang;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_0 = 2;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_1 = param->hit_anim;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_2 = 0;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->routine.bytes.routine_3 = 0;
                ang = actor_atan2_xz(
                    (s16)(RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->x0.u + (RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->x1.u >> 1)),
                    (s16)(RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->z0.u + (RE2_PTR_GET(g_aot_cur_entry_ptr, AotEntry)->z1.u >> 1)),
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->pos_x.s.lo,
                    RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->pos_z.s.lo
                );
                ang -= RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->rot_y.s;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->vel_x = AOT_DMG_KNOCKBACK_SPEED;
                actor_apply_local_vel_xz(RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor), ang);
                pad_rumble_add_small(4, 0);
                pad_rumble_add_large(AOT_DMG_RUMBLE_CH, AOT_DMG_RUMBLE_AMP, 0);
            }
        }
    }
    return 1;
}

s32 aot_exec_status_screen(void) {
    g_stat_work_screen_mode = 0;
    ((Re2GameLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
    ((Re2GameLoopCtrl *)g_gameloop_ctrl)->saved_stop_flg = ((Re2GameState *)g_game_state)->scenario_flags;
    ((Re2GameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_MENU;
    return 0;
}

s32 aot_exec_lockpick_cabinet(AotLockpickParam *param) {
    AotGameState *g = (AotGameState *)g_game_state;

    if (RE2_PTR_GET(g->aot_sub_task, void) == NULL && g->event_busy == 0 && !(g->status_flg & AOT_STATUS_FLG_LOCKPICK_BUSY)) {
        if ((RE2_PTR_ADDR(param) << 1) & 1U) { s32 t0 = param->unlock_flag_bit; s32 t1 = param->reward_aot_idx; RE2_PTR_SET(g_aot_cur_entry_ptr, void, RE2_PTR(void, t0 + t1)); }
        if (bitflag_test((g->stage_id >= 4) ? g->item_flags_b : g->item_flags_a, RE2_PTR_GET(g->aot_ptrs[param->reward_aot_idx], Re2AotEntry)->item_flag_bit) == 0) {
            if (bitflag_test(&g->door_unlock_flags, param->unlock_flag_bit) == 0) {
                if (statcore_find_item_slot(AOT_ITEM_SMALL_KEY) >= 0 || g->special_item_id == AOT_ITEM_LOCKPICK) {
                    RE2_PTR_SET(g->cur_lockpick_aot, u8, RE2_PTR_GET(g_aot_cur_entry_ptr, u8));
                    g->door_task_state.s = 1;
                    RE2_PTR_SET(g->aot_sub_task, void, &aot_lockpick_cabinet_task);
                } else {
                    msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 2, AOT_MSG_FLAGS_STOP_ALL);
                }
            } else {
                RE2_PTR_SET(g->cur_lockpick_aot, u8, RE2_PTR_GET(g_aot_cur_entry_ptr, u8));
                sndmgr_queue_sfx_3d(AOT_SFX_CABINET_OPEN, NULL);
                g->omodel_array[RE2_PTR_GET(g->aot_ptrs[param->reward_aot_idx], Re2AotEntry)->omodel_id].be_flg |= AOT_BE_FLG_CABINET_OPEN;
                camutil_switch_camera_cut(param->camera_cut_id);
                ((Re2Word32 *)&g_gameloop_saved_status_flags)->u = ((AotGameState *)g_game_state)->stop_flg;
                ((AotGameState *)g_game_state)->stop_flg |= AOT_STOP_FLG_ALL;
                ((AotGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_LOCKPICK;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->x0 = AOT_LOCKPICK_CAM_QUAD_MIN;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->x1 = AOT_LOCKPICK_CAM_QUAD_MIN;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->x2 = AOT_LOCKPICK_CAM_QUAD_MAX;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->x3 = AOT_LOCKPICK_CAM_QUAD_MAX;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->z0 = AOT_LOCKPICK_CAM_QUAD_MIN;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->z1 = AOT_LOCKPICK_CAM_QUAD_MAX;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->z2 = AOT_LOCKPICK_CAM_QUAD_MAX;
                RE2_PTR_GET(g->cur_camera_quad, AotQuad16)->z3 = AOT_LOCKPICK_CAM_QUAD_MIN;
                g->door_task_state.s = AOT_LOCKPICK_DELAY_FRAMES;
                RE2_PTR_SET(g->aot_sub_task, void, &aot_lockpick_cabinet_task);
            }
        } else {
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 4, AOT_MSG_FLAGS_STOP_ALL);
        }
    }
    return 0;
}

void aot_lockpick_cabinet_task(void) {
    AotGameState *g = (AotGameState *)g_game_state;
    u8 *cmd = RE2_PTR_GET(g->cur_lockpick_aot, u8) + AOT_RECT_PAYLOAD_OFFSET;

    switch (g->door_task_state.u) {
        case AOT_LOCKPICK_IDLE:
            break;
        case AOT_LOCKPICK_PROMPT_UNLOCK:
            if (g->special_item_id == AOT_ITEM_LOCKPICK) {
                ((Re2MsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_LOCKPICK;
            } else {
                g_aot_lockpick_item_slot = statcore_find_item_slot(AOT_ITEM_SMALL_KEY);
                ((Re2MsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_SMALL_KEY;
            }
            msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 3, AOT_MSG_FLAGS_STOP_ALL);
            g->door_task_state.u = 2;
            break;
        case AOT_LOCKPICK_WAIT_UNLOCK_MSG:
            if (((Re2MsgWork *)g_msg_work)->msg_status & AOT_MSG_STATUS_ACTIVE) {
                break;
            }
            if (!(((Re2MsgWork *)g_msg_work)->msg_status & 1)) {
                bitflag_set(&g->door_unlock_flags, *(u16 *)cmd);
                sndmgr_queue_sfx_3d(AOT_SFX_LOCKPICK_UNLOCK, NULL);
                if (g->special_item_id == AOT_ITEM_LOCKPICK) {
                    ((Re2MsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_LOCKPICK;
                } else {
                    ((Re2MsgWork *)g_msg_work)->msg_item_id = AOT_ITEM_SMALL_KEY;
                    g->inv_slots[g_aot_lockpick_item_slot].quantity--;
                    if (g->inv_slots[g_aot_lockpick_item_slot].quantity == 0) {
                        g->inv_slots[g_aot_lockpick_item_slot].size_flag = 0;
                        g->inv_slots[g_aot_lockpick_item_slot].item_id = 0;
                    }
                    statcore_compact_inventory();
                }
                msg_open_dialogue(0, AOT_MSG_PRESET_SYS, 5, AOT_MSG_FLAGS_STOP_ALL);
            }
            RE2_PTR_SET(g->aot_sub_task, void, NULL);
            g->door_task_state.u = 0;
            break;
        case AOT_LOCKPICK_WAIT_STATUS_CLOSE:
            if (((AotGameState *)g_game_state)->status_flg & AOT_STATUS_FLG_MENU) {
                break;
            }
            camutil_switch_camera_cut(g->cur_camera_cut);
            ((AotGameState *)g_game_state)->status_flg &= ~AOT_STATUS_FLG_LOCKPICK_REWARD;
            g->omodel_array[RE2_PTR_GET(g_aot_lockpick_reward_cmd, AotRewardCmd)->omodel_idx].be_flg &= ~AOT_BE_FLG_CABINET_OPEN;
            RE2_PTR_SET(g->aot_sub_task, void, NULL);
            g->door_task_state.u = 0;
            break;
        case AOT_LOCKPICK_OPEN_REWARD:
            RE2_PTR_SET(g_aot_lockpick_saved_scd_ptr, u8, RE2_PTR_GET(g->cur_lockpick_aot, u8));
            RE2_PTR_SET(g_aot_lockpick_reward_cmd, AotRewardCmd, (AotRewardCmd *)(RE2_PTR_GET(g->aot_ptrs[((u16 *)cmd)[1]], u8) + AOT_RECT_PAYLOAD_OFFSET));
            RE2_PTR_SET(g->cur_lockpick_aot, u8, RE2_PTR_GET(g->aot_ptrs[((u16 *)cmd)[1]], u8));
            ((Re2I8 *)&g_stat_work_screen_mode)->u = 2;
            ((AotGameState *)g_game_state)->status_flg = (((AotGameState *)g_game_state)->status_flg & ~AOT_STATUS_FLG_LOCKPICK) | AOT_STATUS_FLG_MENU;
            ((Re2GameLoopCtrl *)g_gameloop_ctrl)->mode_req = 1;
            ((AotGameState *)g_game_state)->status_flg |= AOT_STATUS_FLG_LOCKPICK_REWARD;
            g->pickup_item_id = ((Re2MsgWork *)g_msg_work)->msg_item_id = RE2_PTR_GET(g_aot_lockpick_reward_cmd, AotRewardCmd)->item_id;
            g->door_task_state.u--;
            break;
        default:
            g->door_task_state.u--;
            break;
    }
}

s32 aot_exec_computer_terminal(AotComputerParam *param) {
    u8 b3 = param->bank_id;
    u8 b1 = param->terminal_id;
    g_gameloop_ctrl[0] = 7;
    ((Re2GameState *)g_game_state)->char_slot_flags = b1 + (b3 << 4);
    return 0;
}

void aot_update_all_actors(void) {
    RE2_PTR_CELL(AotOmodelSlot) *pp;
    AotOmodelSlot *p;
    AotOmodelSlot *end;

    if (((Re2GameState *)g_game_state)->pl_hp >= 0) {
        ((Re2GameState *)g_game_state)->pl_poison_cnt = 0;
        if (((Re2GameState *)g_game_state)->status_flg & AOT_STATUS_FLG_ACTION_BTN) {
            aot_check_actor_triggers(&g_player_actor, 1, AOT_SAT_ACTION_REQ);
        }
        aot_check_actor_triggers(&g_player_actor, 1, 0);
        for (pp = (RE2_PTR_CELL(AotOmodelSlot) *)&g_player_actor.combat_timer; pp != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(AotOmodelSlot)); pp++) {
            p = RE2_PTR_GET(*pp, AotOmodelSlot);
            if (p->be_flg & 1) {
                p->water_level = 0;
                aot_check_actor_triggers((Re2Actor *)p, 2, 0);
            }
        }
        p = g_omodel_array;
        end = &p[RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->count];
        while (p < end) {
            if (p->be_flg & 1) {
                p->water_level = 0;
                aot_check_actor_triggers((Re2Actor *)p, 4, 0);
            }
            p++;
        }
        if (RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], AotOmodelSlot)->be_flg & 1) {
            RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], AotOmodelSlot)->water_level = 0;
            aot_check_actor_triggers((Re2Actor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], AotOmodelSlot), 8, 0);
        }
    }
}

RE2_RET_ABI(s32, s16) aot_get_water_height_at(s32 pos_x, s32 pos_z) {
    AotVec32 pt;
    AotQuad16 q;
    u32 count = ((Re2GameState *)g_game_state)->aot_count;
    u32 found = 0;
    s32 idx = 0;

    pt.x = pos_x;
    pt.y = 0;
    pt.z = pos_z;

    while (found < count) {
        AotEntry *e = RE2_PTR_GET(((Re2GameState *)g_game_state)->aot_ptrs[idx++], AotEntry);
        if (e != NULL) {
            found++;
            if (e->sce_type == AOT_SCE_TYPE_WATER) {
                if (e->sat_flags & AOT_SAT_IS_QUAD) {
                    q.x0 = e->x0.s;
                    q.z0 = e->z0.s;
                    q.x1 = e->x1.s;
                    q.z1 = e->z1.s;
                    q.x2 = e->u.quad.x2.s;
                    q.z2 = e->u.quad.z2.s;
                    q.x3 = e->u.quad.x3.s;
                    q.z3 = e->u.quad.z3.s;
                    if (geom2d_point_in_quad(&pt, &q) != 0) {
                        return e->u.quad.tail.water_height;
                    }
                } else {
                    if (geom2d_point_in_rect(&pt, &e->x0) != 0) {
                        return e->u.quad.x2.s;
                    }
                }
            }
        }
    }
    return 0;
}

u8 flr_get_footstep_type_at(s32 pos_x, s32 pos_z, s32 floor_id) {
    AotVec32 v;
    u8 *p = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->floor_table, void);
    s32 cnt = *(s16 *)p;

    p += 2;
    p += cnt * AOT_FLR_ENTRY_SIZE;
    v.x = pos_x;
    v.z = pos_z;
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
