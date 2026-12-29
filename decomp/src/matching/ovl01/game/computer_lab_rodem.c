/* Merged Pure-C TU: ovl01/game/ovl01_mod_155 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
    u8 pad18260[4];
    s32 f18264;
    u8 pad18268[0x1C];
    u8 *f18284;
    u8 pad18288[0x17B8];
    u8 f19A40;
    u8 pad19A41[0x1B];
    s32 f19A5C;
    u8 pad19A60[0x74F9];
    u8 f20F59;
    s8 f20F5A;
} Sys5497C;
typedef struct {
    u8 pad0[0x2D9];
    u8 f2D9;
    u8 pad2DA[0xA];
    u8 f2E4;
} Work5497C;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
} S_800e9174;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[0x2D1];
    u8 f2D5;
    u8 pad2D6[2];
    u8 f2D8;
    u8 pad2D9;
    u8 f2DA;
    u8 f2DB;
    u8 f2DC;
    u8 f2DD;
    u8 pad2DE[0x22];
    u8 f300[0x16C][0x10];
} S_10d940;
typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
    u8 pad20F5C[0x6A1];
    u8 f215FD;
} S_800c76b0;
typedef struct {
    u16 d[8];
} Entry16;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[0x20F58 - 0x18288];
    u8 f20f58;
    u8 f20f59;
    u8 pad2[1];
    u8 f20f5b;
} S550ecG;
typedef struct {
    u8 pad[0xE];
    u8 fe;
} S550ecE;
typedef struct {
    u8 pad[0x2DD];
    u8 f2dd;
} S550ecObj;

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
extern u8 *g_arena_asset_work_buf;
extern Entry16 k_pc_term_sprite_defs[0x16C];
extern s32 g_pc_term_font_tex;
extern s32 g_pad_menu_mode_stack;

extern s32 pc_term_read_input_line(s32, s32);
extern s32 pc_term_update_window_anim(void);
extern void pc_term_print_stream(s32, void *, s32 *);
extern void pc_term_clear_screen_buf(void);
extern void pc_term_build_glyph_entries(s32);
extern void pc_term_render_sprites(s32);
extern s32 re2_strcmp(void *, void *);
extern void bitflag_set(void *, s32);
extern void main_set_room_camera_cut(s32);
extern void prim_load_rom_tex(void *, void *, s32, s32);
extern void task_sleep(s32);
extern s32 pc_term_step_border_anim(s32, s32, s32, s32);
extern void pc_term_unpack_sprite_entry(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern void task_exit(void);
extern void task_resume(s32);
void pc_term_open_session(s32 arg0, s32 arg1);
void pc_term_close_session(s32 arg0);

void pc_rodem_registry_task(void) {
    extern Sys5497C g_game_state;
    extern Work5497C *g_pc_term_work_ptr;

    Work5497C *w;
    s32 state;

    w = g_pc_term_work_ptr;
    if (pc_term_update_window_anim() == 0) {
        switch (g_pc_rodem_task_state) {
        case 0:
            if (g_pc_rodem_stream_done_flag != 0 && (g_game_state.f18264 & 0x1000)) {
                g_pc_rodem_stream_advance_flag = 1;
            }
            break;
        case 1:
            if (g_pc_rodem_stream_done_flag != 0) {
                if (g_game_state.f1825E & 0xF0) {
                    g_pc_rodem_stream_advance_flag = 1;
                }
                if (g_game_state.f1825E & 0xF) {
                    g_pc_rodem_stream_advance_flag = 1;
                }
            }
            break;
        }
        if (g_pc_rodem_stream_advance_flag != 0) {
            g_pc_rodem_state = 0;
            g_pc_rodem_prev_state = 0;
        }
        state = g_game_state.f20F59;
        switch (state) {
        case 0:
            g_pc_term_work_ptr = (Work5497C *)g_game_state.f18284;
            w = g_pc_term_work_ptr;
            g_game_state.f18284 = (u8 *)w + 0x5320;
            if (g_game_state.f19A5C & 0x200) {
                pc_term_open_session(g_game_state.f19A40 >> 4, 0);
                pc_term_print_stream(0, &k_str_rodem_reg_fingerprint_nl, &g_pc_rodem_stream_done_flag);
            } else {
                pc_term_open_session(g_game_state.f19A40 >> 4, 1);
            }
            g_pc_rodem_stream_done_flag = 0;
            g_pc_rodem_stream_advance_flag = 0;
            if (g_game_state.f19A5C & 0x200) {
                g_game_state.f20F59 = 8;
                break;
            }
            g_game_state.f20F59 = 1;
            /* fallthrough */
        case 1:
            pc_term_print_stream(1, &k_str_rodem_system_hdr, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                g_game_state.f20F59 = 2;
            }
            break;
        case 2:
            g_pc_rodem_state = 0xC;
            pc_term_print_stream(1, &k_str_rodem_staff_registry, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f20F59 = 3;
            }
            break;
        case 3:
            g_pc_rodem_state = 2;
            pc_term_print_stream(1, &k_str_rodem_accessing, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                g_game_state.f20F59 = 4;
            }
            break;
        case 4:
            g_pc_rodem_state = 3;
            pc_term_print_stream(1, &k_str_rodem_enter_username, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f20F59 = 5;
                g_game_state.f20F5A = 1;
            }
            break;
        case 5:
            if (pc_term_read_input_line(8, 0) != 0) {
                g_game_state.f20F5A = 2;
                if (re2_strcmp(&w->f2E4, &k_str_rodem_guest_name_nemesis) == 0) {
                    g_game_state.f20F59 = 7;
                    pc_term_clear_screen_buf();
                } else {
                    g_game_state.f20F59 = 6;
                }
            }
            break;
        case 6:
            g_pc_rodem_state = 4;
            pc_term_print_stream(1, &k_str_rodem_name_not_found, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f20F59 = 4;
            }
            break;
        case 7:
            g_pc_rodem_state = 6;
            pc_term_print_stream(1, &k_str_rodem_reg_fingerprint, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f19A5C |= 0x200;
                bitflag_set(&g_common_flags, 0x5B);
                g_game_state.f20F59 = 0xC;
            }
            break;
        case 8:
            g_pc_rodem_state = 8;
            pc_term_print_stream(1, &k_str_rodem_please_wait, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag != 0) {
                g_game_state.f20F59 = 9;
            }
            break;
        case 9:
            g_pc_rodem_state = 9;
            pc_term_print_stream(1, &k_str_rodem_reg_complete, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f20F59 = 0xA;
            }
            break;
        case 10:
            g_pc_rodem_prev_state = 0xA;
            g_pc_rodem_state = 0xB;
            pc_term_print_stream(1, &k_str_rodem_guest_24h_notice, &g_pc_rodem_stream_done_flag);
            if (g_pc_rodem_stream_done_flag & g_pc_rodem_stream_advance_flag) {
                g_game_state.f19A5C &= ~0x200;
                pc_term_close_session(1);
                return;
            }
            break;
        case 11:
            pc_term_close_session(1);
            return;
        case 12:
            pc_term_close_session(0);
            return;
        }
        if (w->f2D9 == 1) {
            w->f2D9 = 0;
            g_game_state.f20F59 = 0xB;
        }
    }
    if ((g_pc_rodem_stream_advance_flag & g_pc_rodem_stream_done_flag) || (state != g_game_state.f20F59)) {
        g_pc_rodem_state = 0;
        g_pc_rodem_stream_done_flag = 0;
        g_pc_rodem_stream_advance_flag = 0;
        g_pc_rodem_prev_state = 0;
    }
    pc_term_build_glyph_entries(1);
    pc_term_render_sprites(0x16C);
}

void pc_term_open_session(s32 arg0, s32 arg1) {
    extern S_800c76b0 g_game_state;
    extern S_800e9174 g_screen_fade_ctrl;
    extern S_10d940 *g_pc_term_work_ptr;

    S_10d940 *p;
    u32 i;

    g_screen_fade_ctrl.fE = 0;
    p = g_pc_term_work_ptr;
    prim_load_rom_tex(g_arena_asset_work_buf + 0x3B800, &g_pc_term_font_tex, 0x14D4, 1);
    g_screen_fade_ctrl.fE = 0;
    pc_term_clear_screen_buf();
    for (i = 0; i < 0x16C; i++) {
        pc_term_unpack_sprite_entry(p->f300[i], &k_pc_term_sprite_defs[i]);
    }
    p->f2DA = 0x40;
    p->f2DB = 4;
    p->f3 = 0;
    p->f2 = 0;
    p->f2D5 = 0;
    p->f2D8 = 0;
    p->f2DC = 0;
    p->f2DD = g_game_state.f215FD;
    main_set_room_camera_cut(arg0);
    task_sleep(1);
    if (arg1 != 0) {
        sndmgr_queue_sfx_3d(0x02060000, 0);
        g_game_state.f20F5B = 0;
        while (pc_term_step_border_anim(0xC, 0xA, 0xFC, 0x8B) != 0) {
            pc_term_render_sprites(0x16C);
            task_sleep(1);
        }
    }
}

void pc_term_close_session(s32 arg0) {
    extern S550ecG g_game_state;
    extern S550ecE g_screen_fade_ctrl;
    extern S550ecObj *g_pc_term_work_ptr;

    S550ecObj *p = g_pc_term_work_ptr;

    if (arg0 != 0) {
        sndmgr_queue_sfx_3d(0x02070000, 0);
        g_game_state.f20f5b = 1;
        while (pc_term_step_border_anim(0xC, 0xA, 0xFC, 0x8B) != 0) {
            task_sleep(1);
        }
    }
    g_game_state.f20f58 = 0;
    g_game_state.f20f59 = 0;
    g_game_state.f18284 -= 0x5320;
    main_set_room_camera_cut(p->f2dd);
    g_screen_fade_ctrl.fe = 2;
    g_pad_menu_mode_stack <<= 1;
    task_resume(0);
    g_screen_fade_ctrl.fe = 2;
    task_exit();
}
