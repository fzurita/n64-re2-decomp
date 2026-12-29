/* game/ui/computer_lab_rodem.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define RODEM_PAD_CONFIRM_MASK      0x1000
#define RODEM_PAD_DPAD_MASK         0xF0
#define RODEM_PAD_BTN_MASK          BIT_MASK_4
#define RODEM_SYS_FLAG_FINGERPRINT  0x200
#define RODEM_COMMON_FLAG_REG_DONE  0x5B
#define RODEM_SPRITE_COUNT          0x16C
#define RODEM_FONT_WORK_OFFSET      0x3B800
#define RODEM_FONT_ROM_ID           0x14D4
#define RODEM_TEXT_SCALE_X          0x40
#define RODEM_TEXT_SCALE_Y          4
#define RODEM_SFX_SESSION_OPEN      0x02060000
#define RODEM_SFX_SESSION_CLOSE     0x02070000
#define RODEM_BORDER_X              12
#define RODEM_BORDER_Y              10
#define RODEM_BORDER_W              252
#define RODEM_BORDER_H              139
#define RODEM_WORK_HEAP_SIZE        0x5320

typedef enum RodemInputMode {
    RODEM_INPUT_CONFIRM = 0,
    RODEM_INPUT_ANY_KEY = 1
} RodemInputMode;

typedef enum RodemSubState {
    RODEM_STEP_INIT            = 0,
    RODEM_STEP_SYSTEM_HDR      = 1,
    RODEM_STEP_STAFF_REGISTRY  = 2,
    RODEM_STEP_ACCESSING       = 3,
    RODEM_STEP_ENTER_USERNAME  = 4,
    RODEM_STEP_READ_INPUT      = 5,
    RODEM_STEP_NAME_NOT_FOUND  = 6,
    RODEM_STEP_REG_FINGERPRINT = 7,
    RODEM_STEP_PLEASE_WAIT     = 8,
    RODEM_STEP_REG_COMPLETE    = 9,
    RODEM_STEP_GUEST_24H       = 10,
    RODEM_STEP_CLOSE_ANIM      = 11,
    RODEM_STEP_CLOSE_IMMEDIATE = 12
} RodemSubState;

typedef struct {
    u8 pad0[0x1825E];
    u16 pad_trig;
    u8 pad18260[4];
    s32 pad_press;
    u8 pad18268[0x1C];
    F5_PTR_CELL(void) work_heap_ptr;
    u8 pad18288[0x17B8];
    u8 char_slot_flags;
    u8 pad19A41[0x1B];
    s32 system_flags;
    u8 pad19A60[0x74F9];
    u8 pc_sub_state;
    s8 pc_input_mode;
} GameStateRodemView;
typedef struct {
    u8 pad0[0x2D9];
    u8 cancel_requested;
    u8 pad2DA[0xA];
    u8 input_line_buf;
    u8 pad2E5[0x5320 - 0x2E5];
} PcTermWorkRodemView;
typedef struct {
    u8 pad0[0xE];
    u8 fade_mode;
} ScreenFadeCtrlOpenView;
typedef struct {
    u8 pad0[2];
    u8 cursor_col;
    u8 cursor_row;
    u8 pad4[0x2D1];
    u8 stream_char_idx;
    u8 pad2D6[2];
    u8 input_len;
    u8 pad2D9;
    u8 text_scale_x;
    u8 text_scale_y;
    u8 scroll_offset;
    u8 saved_camera_cut;
    u8 pad2DE[0x22];
    u8 sprite_slots[0x16C][0x10];
} PcTermWorkOpenView;
typedef struct {
    u8 pad0[0x20F5B];
    u8 border_anim_dir;
    u8 pad20F5C[0x6A1];
    u8 cur_camera_cut_lo;
} GameStateTermOpenView;
typedef struct {
    u16 d[8];
} PcTermSpriteDef;
typedef struct {
    u8 pad0[0x18284];
    s32 work_heap_addr;
    u8 pad1[0x20F58 - 0x18288];
    u8 pc_active_flag;
    u8 pc_sub_state;
    u8 pad2[1];
    u8 border_anim_dir;
} GameStateTermCloseView;
typedef struct {
    u8 pad[0xE];
    u8 fade_mode;
} ScreenFadeCtrlCloseView;
typedef struct {
    u8 pad[0x2DD];
    u8 saved_camera_cut;
} PcTermWorkCloseView;

extern s32 k_str_rodem_reg_fingerprint_nl;
extern s32 k_str_rodem_system_hdr;
extern s32 k_str_rodem_staff_registry;
extern s32 k_str_rodem_accessing;
extern s32 k_str_rodem_enter_username;
extern s32 k_str_rodem_guest_name_nemesis;
extern s32 k_str_rodem_name_not_found;
extern s32 k_str_rodem_reg_fingerprint;
extern s32 k_str_rodem_please_wait;
extern s32 k_str_rodem_reg_complete;
extern s32 k_str_rodem_guest_24h_notice;
extern s32 g_common_flags;
extern s32 g_pc_rodem_stream_advance_flag;
extern s32 g_pc_rodem_stream_done_flag;
extern u8 g_pc_rodem_task_state;
extern u8 g_pc_rodem_prev_state;
extern u8 g_pc_rodem_state;
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern PcTermSpriteDef k_pc_term_sprite_defs[0x16C];
extern s32 g_pc_term_font_tex;
extern s32 g_pad_menu_mode_stack;
extern u8 g_game_state[];
extern ScreenFadeCtrlOpenView g_screen_fade_ctrl;
extern F5_PTR_CELL(void) g_pc_term_work_ptr;

extern s32 pc_term_read_input_line(s32, s32);
extern s32 pc_term_update_window_anim(void);
extern s32 pc_term_print_stream(s32, void *, s32 *);
extern void pc_term_clear_screen_buf(void);
extern void pc_term_build_glyph_entries(s32);
extern void pc_term_render_sprites(s32);
extern s32 re2_strcmp(void *, void *);
extern void bitflag_set(void *, s32);
extern void main_set_room_camera_cut(s32);
extern void *prim_load_rom_tex(void *, void *, s32, s32);
extern void task_sleep(s32);
extern s32 pc_term_step_border_anim(s32, s32, s32, s32);
extern void pc_term_unpack_sprite_entry(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
extern void task_exit(void);
extern void task_resume(s32);
void pc_term_open_session(s32 camera_cut, s32 play_open_anim);
void pc_term_close_session(s32 play_close_anim);

void pc_rodem_registry_task(void) {
    PcTermWorkRodemView *w;
    s32 state;

    w = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkRodemView);
    if (pc_term_update_window_anim() == 0) {
        switch (g_pc_rodem_task_state) {
        case RODEM_INPUT_CONFIRM:
            if (g_pc_rodem_stream_done_flag != 0 && (((GameStateRodemView *)g_game_state)->pad_press & RODEM_PAD_CONFIRM_MASK)) {
                g_pc_rodem_stream_advance_flag = 1;
            }
            break;
        case RODEM_INPUT_ANY_KEY:
            if (g_pc_rodem_stream_done_flag != 0) {
                if (((GameStateRodemView *)g_game_state)->pad_trig & RODEM_PAD_DPAD_MASK) {
                    g_pc_rodem_stream_advance_flag = 1;
                }
                if (((GameStateRodemView *)g_game_state)->pad_trig & RODEM_PAD_BTN_MASK) {
                    g_pc_rodem_stream_advance_flag = 1;
                }
            }
            break;
        }
        if (g_pc_rodem_stream_advance_flag != 0) {
            g_pc_rodem_state = 0;
            g_pc_rodem_prev_state = 0;
        }
        state = ((GameStateRodemView *)g_game_state)->pc_sub_state;
        switch (state) {
        case RODEM_STEP_INIT:
            F5_PTR_SET(g_pc_term_work_ptr, void, F5_PTR_GET(((GameStateRodemView *)g_game_state)->work_heap_ptr, void));
            w = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkRodemView);
            F5_PTR_SET(((GameStateRodemView *)g_game_state)->work_heap_ptr, void, w + 1);
            if (((GameStateRodemView *)g_game_state)->system_flags & RODEM_SYS_FLAG_FINGERPRINT) {
                pc_term_open_session(((GameStateRodemView *)g_game_state)->char_slot_flags >> 4, 0);
                pc_term_print_stream(0, &k_str_rodem_reg_fingerprint_nl, &g_pc_rodem_stream_done_flag);
            } else {
                pc_term_open_session(((GameStateRodemView *)g_game_state)->char_slot_flags >> 4, 1);
            }
            g_pc_rodem_stream_done_flag = 0;
            g_pc_rodem_stream_advance_flag = 0;
            if (((GameStateRodemView *)g_game_state)->system_flags & RODEM_SYS_FLAG_FINGERPRINT) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_PLEASE_WAIT;
                break;
            }
            ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_SYSTEM_HDR;
            /* fallthrough */
        case RODEM_STEP_SYSTEM_HDR:
            pc_term_print_stream(1, &k_str_rodem_system_hdr, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_STAFF_REGISTRY;
            }
            break;
        case RODEM_STEP_STAFF_REGISTRY:
            g_pc_rodem_state = RODEM_STEP_CLOSE_IMMEDIATE;
            pc_term_print_stream(1, &k_str_rodem_staff_registry, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_ACCESSING;
            }
            break;
        case RODEM_STEP_ACCESSING:
            g_pc_rodem_state = RODEM_STEP_STAFF_REGISTRY;
            pc_term_print_stream(1, &k_str_rodem_accessing, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_ENTER_USERNAME;
            }
            break;
        case RODEM_STEP_ENTER_USERNAME:
            g_pc_rodem_state = RODEM_STEP_ACCESSING;
            pc_term_print_stream(1, &k_str_rodem_enter_username, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_READ_INPUT;
                ((GameStateRodemView *)g_game_state)->pc_input_mode = 1;
            }
            break;
        case RODEM_STEP_READ_INPUT:
            if (pc_term_read_input_line(8, 0) != 0) {
                ((GameStateRodemView *)g_game_state)->pc_input_mode = 2;
                if (re2_strcmp(&w->input_line_buf, &k_str_rodem_guest_name_nemesis) == 0) {
                    ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_REG_FINGERPRINT;
                    pc_term_clear_screen_buf();
                } else {
                    ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_NAME_NOT_FOUND;
                }
            }
            break;
        case RODEM_STEP_NAME_NOT_FOUND:
            g_pc_rodem_state = RODEM_STEP_ENTER_USERNAME;
            pc_term_print_stream(1, &k_str_rodem_name_not_found, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_ENTER_USERNAME;
            }
            break;
        case RODEM_STEP_REG_FINGERPRINT:
            g_pc_rodem_state = RODEM_STEP_NAME_NOT_FOUND;
            pc_term_print_stream(1, &k_str_rodem_reg_fingerprint, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->system_flags |= RODEM_SYS_FLAG_FINGERPRINT;
                bitflag_set(&g_common_flags, RODEM_COMMON_FLAG_REG_DONE);
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_CLOSE_IMMEDIATE;
            }
            break;
        case RODEM_STEP_PLEASE_WAIT:
            g_pc_rodem_state = RODEM_STEP_PLEASE_WAIT;
            pc_term_print_stream(1, &k_str_rodem_please_wait, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_REG_COMPLETE;
            }
            break;
        case RODEM_STEP_REG_COMPLETE:
            g_pc_rodem_state = RODEM_STEP_REG_COMPLETE;
            pc_term_print_stream(1, &k_str_rodem_reg_complete, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_GUEST_24H;
            }
            break;
        case RODEM_STEP_GUEST_24H:
            g_pc_rodem_prev_state = RODEM_STEP_GUEST_24H;
            g_pc_rodem_state = RODEM_STEP_CLOSE_ANIM;
            pc_term_print_stream(1, &k_str_rodem_guest_24h_notice, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                ((GameStateRodemView *)g_game_state)->system_flags &= ~RODEM_SYS_FLAG_FINGERPRINT;
                pc_term_close_session(1);
                return;
            }
            break;
        case RODEM_STEP_CLOSE_ANIM:
            pc_term_close_session(1);
            return;
        case RODEM_STEP_CLOSE_IMMEDIATE:
            pc_term_close_session(0);
            return;
        }
        if (w->cancel_requested == 1) {
            w->cancel_requested = 0;
            ((GameStateRodemView *)g_game_state)->pc_sub_state = RODEM_STEP_CLOSE_ANIM;
        }
    }
    if ((g_pc_rodem_stream_advance_flag & g_pc_rodem_stream_done_flag) || (state != ((GameStateRodemView *)g_game_state)->pc_sub_state)) {
        g_pc_rodem_state = 0;
        g_pc_rodem_stream_done_flag = 0;
        g_pc_rodem_stream_advance_flag = 0;
        g_pc_rodem_prev_state = 0;
    }
    pc_term_build_glyph_entries(1);
    pc_term_render_sprites(RODEM_SPRITE_COUNT);
}

void pc_term_open_session(s32 camera_cut, s32 play_open_anim) {
    PcTermWorkOpenView *p;
    u32 i;

    g_screen_fade_ctrl.fade_mode = 0;
    p = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkOpenView);
    prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + RODEM_FONT_WORK_OFFSET, &g_pc_term_font_tex, RODEM_FONT_ROM_ID, 1);
    g_screen_fade_ctrl.fade_mode = 0;
    pc_term_clear_screen_buf();
    for (i = 0; i < RODEM_SPRITE_COUNT; i++) {
        pc_term_unpack_sprite_entry(p->sprite_slots[i], &k_pc_term_sprite_defs[i]);
    }
    p->text_scale_x = RODEM_TEXT_SCALE_X;
    p->text_scale_y = RODEM_TEXT_SCALE_Y;
    p->cursor_row = 0;
    p->cursor_col = 0;
    p->stream_char_idx = 0;
    p->input_len = 0;
    p->scroll_offset = 0;
    p->saved_camera_cut = ((GameStateTermOpenView *)g_game_state)->cur_camera_cut_lo;
    main_set_room_camera_cut(camera_cut);
    task_sleep(1);
    if (play_open_anim != 0) {
        sndmgr_queue_sfx_3d(RODEM_SFX_SESSION_OPEN, NULL);
        ((GameStateTermOpenView *)g_game_state)->border_anim_dir = 0;
        while (pc_term_step_border_anim(RODEM_BORDER_X, RODEM_BORDER_Y, RODEM_BORDER_W, RODEM_BORDER_H) != 0) {
            pc_term_render_sprites(RODEM_SPRITE_COUNT);
            task_sleep(1);
        }
    }
}

void pc_term_close_session(s32 play_close_anim) {
    PcTermWorkCloseView *p = F5_PTR_GET(g_pc_term_work_ptr, PcTermWorkCloseView);

    if (play_close_anim != 0) {
        sndmgr_queue_sfx_3d(RODEM_SFX_SESSION_CLOSE, NULL);
        ((GameStateTermCloseView *)g_game_state)->border_anim_dir = 1;
        while (pc_term_step_border_anim(RODEM_BORDER_X, RODEM_BORDER_Y, RODEM_BORDER_W, RODEM_BORDER_H) != 0) {
            task_sleep(1);
        }
    }
    ((GameStateTermCloseView *)g_game_state)->pc_active_flag = 0;
    ((GameStateTermCloseView *)g_game_state)->pc_sub_state = 0;
    ((GameStateTermCloseView *)g_game_state)->work_heap_addr -= RODEM_WORK_HEAP_SIZE;
    main_set_room_camera_cut(p->saved_camera_cut);
    g_screen_fade_ctrl.fade_mode = 2;
    g_pad_menu_mode_stack <<= 1;
    task_resume(0);
    g_screen_fade_ctrl.fade_mode = 2;
    task_exit();
}
