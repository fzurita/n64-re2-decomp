#include "types.h"
#include "re2_constants.h"

#define PC_RPD_PAD_CONFIRM            0x1000
#define PC_RPD_PAD_TRIG_HI            0xF0
#define PC_RPD_PAD_TRIG_LO            0x0F
#define PC_TERM_WORK_SIZE             0x5320
#define ITEM_ID_RPD_KEYCARD           0x35
#define COMMON_FLAG_RPD_LOCKS_OPEN    0x46
#define PC_RPD_KEYCARD_MSG_ID         0x100
#define PC_RPD_KEYCARD_MSG_MODE       7
#define MSG_PROMPT_FLAGS_DEFAULT      0xFF000000
#define MSG_DIALOG_FLAG_ACTIVE        0x80
#define MSG_DIALOG_FLAG_CANCEL        0x01
#define SYS_FLAG_SCENARIO_B           0x40000000
#define ZAPPING_FLAG_RPD_SHUTTER      0x11
#define PC_RPD_CAM_CUT_SHUTTER_1      9
#define PC_RPD_CAM_CUT_SHUTTER_2      2
#define PC_RPD_CAM_CUT_SCENARIO_B     12
#define PC_RPD_CUTSCENE_WAIT_FRAMES   60
#define SFX_RPD_LOCK_RELEASE          0x02120000
#define PC_TERM_SPRITE_OT_Z           0x16C

enum PcRpdInputMode {
    PC_RPD_INPUT_CONFIRM = 0,
    PC_RPD_INPUT_ANY_KEY = 1
};

enum PcRpdSubState {
    PC_RPD_STATE_INIT            = 0,
    PC_RPD_STATE_PRINT_HEADER    = 1,
    PC_RPD_STATE_CHECK_STATUS    = 2,
    PC_RPD_STATE_CARD_KEY_HINT   = 3,
    PC_RPD_STATE_PROMPT_KEYCARD  = 4,
    PC_RPD_STATE_WAIT_KEYCARD    = 5,
    PC_RPD_STATE_CHECK_ID_CARD   = 6,
    PC_RPD_STATE_UNLOCK_CUTSCENE = 7,
    PC_RPD_STATE_PRINT_RELEASED  = 8,
    PC_RPD_STATE_PRESS_ANY_KEY   = 9,
    PC_RPD_STATE_READ_INPUT      = 10,
    PC_RPD_STATE_CLOSE           = 11
};

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;

typedef struct {
    u8 pad00[0x1825E];
    u16 pad_trig;
    u8 pad18260[4];
    u32 pad_press;
    u8 pad18268[0x1C];
    F5_PTR_CELL(u8) work_heap_ptr;
    u8 pad18288[0x17B8];
    u8 char_slot_flags;
    u8 pad19A41[0x1B];
    u32 system_flags;
    u8 pad19A60[0x74F9];
    u8 pc_sub_state;
    u8 pc_exit_mode;
    u8 pad20F5B[0x6A1];
    s16 cur_camera_cut;
    u8 pad215FE[0x21A];
    ItemSlot inventory_slots[12];
} GameStateRpdLockView;

typedef struct {
    u8 pad00[0x2D9];
    u8 cancel_requested;
} PcTermWorkRpdView;

typedef struct {
    u8 pad00[0xD00C];
    u8 dialog_flags;
    u8 padD00D[2];
    u8 item_prompt_id;
} MsgWork;

extern u8 k_str_rpd_door_lock_hdr[];
extern u8 k_str_rpd_doors_released[];
extern u8 k_str_rpd_doors_locked[];
extern u8 k_str_rpd_card_key_hint[];
extern u8 k_str_rpd_newline[];
extern u8 k_str_rpd_checking_id_card[];
extern u8 k_str_rpd_lock_released_ok[];
extern u8 k_str_rpd_press_any_key[];
extern GameStateRpdLockView g_game_state;
extern u32 g_common_flags;
extern u32 g_zapping_event_flags;
extern MsgWork g_msg_work;
extern F5_PTR_CELL(PcTermWorkRpdView) g_pc_term_work_ptr;
extern u8 k_pc_rpd_text_blob[];
extern u16 k_pc_rpd_text_offsets[];
extern u32 g_pc_rpd_stream_advance_flag;
extern u32 g_pc_rpd_stream_done_flag;
extern u8 g_pc_rpd_task_state;
extern u8 g_pc_rpd_keycard_slot;
extern F5_PTR_CELL(u8) g_pc_rpd_prompt_str_ptr;
extern F5_PTR_CELL(u8) g_pc_rpd_status_str_ptr;

void main_set_room_camera_cut(s32);
void msg_open_dialogue(s32, s32, s32, u32);
void task_sleep(s32);
s32 pc_term_read_input_line(s32, s32);
s32 pc_term_update_window_anim(void);
void pc_term_print_stream(s32, u8 *, u32 *);
void pc_term_clear_screen_buf(void);
void pc_term_build_glyph_entries(s32);
void pc_term_render_sprites(s32);
void pc_term_open_session(s32, s32);
void pc_term_close_session(s32);
void sndmgr_queue_sfx_3d(s32, s32);
void bitflag_set(u32 *, s32);
s32 bitflag_test(u32 *, s32);
s32 statcore_find_item_slot(s32);
void statcore_compact_inventory(void);

void pc_rpd_door_lock_task(void) {
    PcTermWorkRpdView *work = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkRpdView);
    u32 state;
    s32 i;

    if (pc_term_update_window_anim() == 0) {
        switch (g_pc_rpd_task_state) {
        case PC_RPD_INPUT_CONFIRM:
            if (g_pc_rpd_stream_done_flag != 0 && (g_game_state.pad_press & PC_RPD_PAD_CONFIRM)) {
                g_pc_rpd_stream_advance_flag = 1;
            }
            break;
        case PC_RPD_INPUT_ANY_KEY:
            if (g_pc_rpd_stream_done_flag != 0) {
                if (g_game_state.pad_trig & PC_RPD_PAD_TRIG_HI) {
                    g_pc_rpd_stream_advance_flag = 1;
                }
                if (g_game_state.pad_trig & PC_RPD_PAD_TRIG_LO) {
                    g_pc_rpd_stream_advance_flag = 1;
                }
            }
            break;
        }
        if (g_pc_rpd_stream_advance_flag != 0) {
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, 0);
            F5_PTR_SET(g_pc_rpd_prompt_str_ptr, u8, 0);
        }
        state = g_game_state.pc_sub_state;
        switch (state) {
        case PC_RPD_STATE_INIT:
            F5_PTR_SET(g_pc_term_work_ptr, PcTermWorkRpdView, (PcTermWorkRpdView *)F5_PTR_GET(g_game_state.work_heap_ptr, u8));
            F5_PTR_ADD(g_game_state.work_heap_ptr, u8, PC_TERM_WORK_SIZE);
            work = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkRpdView);
            pc_term_open_session(g_game_state.char_slot_flags >> 4, 1);
            g_pc_rpd_keycard_slot = statcore_find_item_slot(ITEM_ID_RPD_KEYCARD);
            if ((s8)g_pc_rpd_keycard_slot < 0) {
                g_pc_rpd_keycard_slot = statcore_find_item_slot(ITEM_ID_RPD_KEYCARD);
            }
            g_pc_rpd_stream_done_flag = 0;
            g_pc_rpd_stream_advance_flag = 0;
            g_game_state.pc_sub_state = PC_RPD_STATE_PRINT_HEADER;

        case PC_RPD_STATE_PRINT_HEADER:
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[0]]);
            pc_term_print_stream(1, k_str_rpd_door_lock_hdr, &g_pc_rpd_stream_done_flag);
            if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                g_game_state.pc_sub_state = PC_RPD_STATE_CHECK_STATUS;
            }
            break;

        case PC_RPD_STATE_CHECK_STATUS:
            if (bitflag_test(&g_common_flags, COMMON_FLAG_RPD_LOCKS_OPEN) != 0) {
                F5_PTR_SET(g_pc_rpd_prompt_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[1]]);
                F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[2]]);
                pc_term_print_stream(1, k_str_rpd_doors_released, &g_pc_rpd_stream_done_flag);
                if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                    g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
                }
            } else {
                F5_PTR_SET(g_pc_rpd_prompt_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[3]]);
                F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[4]]);
                pc_term_print_stream(1, k_str_rpd_doors_locked, &g_pc_rpd_stream_done_flag);
                if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                    g_game_state.pc_sub_state = PC_RPD_STATE_CARD_KEY_HINT;
                }
            }
            break;

        case PC_RPD_STATE_CARD_KEY_HINT:
            F5_PTR_SET(g_pc_rpd_prompt_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[5]]);
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[6]]);
            pc_term_print_stream(1, k_str_rpd_card_key_hint, &g_pc_rpd_stream_done_flag);
            if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                if (bitflag_test(&g_common_flags, COMMON_FLAG_RPD_LOCKS_OPEN) != 0) {
                    g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
                } else {
                    g_game_state.pc_sub_state = PC_RPD_STATE_PROMPT_KEYCARD;
                }
            }
            break;

        case PC_RPD_STATE_PROMPT_KEYCARD:
            if (statcore_find_item_slot(ITEM_ID_RPD_KEYCARD) >= 0) {
                g_msg_work.item_prompt_id = ITEM_ID_RPD_KEYCARD;
                msg_open_dialogue(0, PC_RPD_KEYCARD_MSG_ID, PC_RPD_KEYCARD_MSG_MODE, MSG_PROMPT_FLAGS_DEFAULT);
            } else {
                g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
            }
            g_game_state.pc_sub_state = PC_RPD_STATE_WAIT_KEYCARD;
            break;

        case PC_RPD_STATE_WAIT_KEYCARD:
            if (!(g_msg_work.dialog_flags & MSG_DIALOG_FLAG_ACTIVE)) {
                if (statcore_find_item_slot(ITEM_ID_RPD_KEYCARD) >= 0) {
                    if (!(g_msg_work.dialog_flags & MSG_DIALOG_FLAG_CANCEL)) {
                        s32 idx;
                        bitflag_set(&g_common_flags, COMMON_FLAG_RPD_LOCKS_OPEN);
                        idx = statcore_find_item_slot(ITEM_ID_RPD_KEYCARD);
                        g_game_state.inventory_slots[idx].id = 0;
                        g_game_state.inventory_slots[idx].qty = 0;
                        g_game_state.inventory_slots[idx].flag = 0;
                        statcore_compact_inventory();
                        g_game_state.pc_sub_state = PC_RPD_STATE_CHECK_ID_CARD;
                    } else {
                        pc_term_print_stream(0, k_str_rpd_newline, &g_pc_rpd_stream_done_flag);
                        pc_term_clear_screen_buf();
                        g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
                    }
                } else {
                    g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
                    pc_term_print_stream(0, k_str_rpd_newline, &g_pc_rpd_stream_done_flag);
                }
            }
            break;

        case PC_RPD_STATE_CHECK_ID_CARD:
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[7]]);
            pc_term_print_stream(1, k_str_rpd_checking_id_card, &g_pc_rpd_stream_done_flag);
            if (g_pc_rpd_stream_done_flag != 0) {
                g_game_state.pc_sub_state = PC_RPD_STATE_UNLOCK_CUTSCENE;
            }
            break;

        case PC_RPD_STATE_UNLOCK_CUTSCENE:
            {
                s32 saved = g_game_state.cur_camera_cut;
                if (!(g_game_state.system_flags & SYS_FLAG_SCENARIO_B) || bitflag_test(&g_zapping_event_flags, ZAPPING_FLAG_RPD_SHUTTER) == 0) {
                    main_set_room_camera_cut(PC_RPD_CAM_CUT_SHUTTER_1);
                    for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                        task_sleep(1);
                    }
                    sndmgr_queue_sfx_3d(SFX_RPD_LOCK_RELEASE, 0);
                    for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                        task_sleep(1);
                    }
                }
                main_set_room_camera_cut(PC_RPD_CAM_CUT_SHUTTER_2);
                for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                    task_sleep(1);
                }
                sndmgr_queue_sfx_3d(SFX_RPD_LOCK_RELEASE, 0);
                for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                    task_sleep(1);
                }
                if (g_game_state.system_flags & SYS_FLAG_SCENARIO_B) {
                    main_set_room_camera_cut(PC_RPD_CAM_CUT_SCENARIO_B);
                    for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                        task_sleep(1);
                    }
                    sndmgr_queue_sfx_3d(SFX_RPD_LOCK_RELEASE, 0);
                    for (i = 0; i < PC_RPD_CUTSCENE_WAIT_FRAMES; i++) {
                        task_sleep(1);
                    }
                }
                main_set_room_camera_cut(saved);
                g_game_state.pc_sub_state = PC_RPD_STATE_PRINT_RELEASED;
            }
            break;

        case PC_RPD_STATE_PRINT_RELEASED:
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[8]]);
            pc_term_print_stream(1, k_str_rpd_lock_released_ok, &g_pc_rpd_stream_done_flag);
            if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
            }
            break;

        case PC_RPD_STATE_PRESS_ANY_KEY:
            F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, &k_pc_rpd_text_blob[k_pc_rpd_text_offsets[9]]);
            pc_term_print_stream(1, k_str_rpd_press_any_key, &g_pc_rpd_stream_done_flag);
            g_pc_rpd_task_state = PC_RPD_INPUT_ANY_KEY;
            if (g_pc_rpd_stream_done_flag & g_pc_rpd_stream_advance_flag) {
                pc_term_clear_screen_buf();
                g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
                g_pc_rpd_task_state = PC_RPD_INPUT_CONFIRM;
            }
            break;

        case PC_RPD_STATE_READ_INPUT:
            if (pc_term_read_input_line(0, 2) != 0) {
                pc_term_clear_screen_buf();
                g_game_state.pc_exit_mode = 2;
                g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
            }
            break;

        case PC_RPD_STATE_CLOSE:
            pc_term_close_session(1);
            return;
        }

        if (work->cancel_requested == 1) {
            work->cancel_requested = 0;
            g_game_state.pc_sub_state = PC_RPD_STATE_CLOSE;
        }
    }

    if ((g_pc_rpd_stream_advance_flag & g_pc_rpd_stream_done_flag) || state != g_game_state.pc_sub_state) {
        F5_PTR_SET(g_pc_rpd_status_str_ptr, u8, 0);
        g_pc_rpd_stream_done_flag = 0;
        g_pc_rpd_stream_advance_flag = 0;
        F5_PTR_SET(g_pc_rpd_prompt_str_ptr, u8, 0);
    }
    pc_term_build_glyph_entries(1);
    pc_term_render_sprites(PC_TERM_SPRITE_OT_Z);
}
