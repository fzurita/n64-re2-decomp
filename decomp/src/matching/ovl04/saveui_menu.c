/* Merged Pure-C TU: ovl04/ovl04_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 stick_x;
    u8 stick_y;
    u16 buttons;
} PadSample;
typedef struct {
    u32 capacity;
    PadSample *buf;
    u32 head;
    u32 tail;
} PadRing;
typedef struct {
    PadRing *ring;
} PadHandle;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u8 b[21];
} Name21;
typedef union {
    struct {
        u8 name[16];
        u8 ext[4];
        u8 pad[2];
    } info;
    Name21 full_name;
} PfsEntry;
typedef struct {
    PfsEntry entries[15];
    u8 count;
    u8 pad14B[1];
    s32 total_size;
    s32 sizes[16];
} PfsList;
typedef struct {
    u32 w[0x6EC / 4];
} SaveData;
typedef struct {
    u8 pad0[0x80];
} SaveSlot;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04[0x10];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    s16 f18;
    s16 f1A;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u32 f20;
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
    PfsList pfs;
    u8 pad1BC[0x38];
    SaveData save_data;
    u8 pad8E0[0x114];
    SaveSlot slots[15];
} Work04;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} InvSlot;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x17D0];
    u32 f19A3C;
    u8 pad19A40[8];
    u8 f19A48;
    u8 pad19A49[0x7A41];
    u8 f2148A;
    u8 pad2148B[0xE];
    u8 f21499;
    u8 pad2149A[6];
    u16 f214A0;
    u8 pad214A2[0x376];
    InvSlot f21818[16];
} GameState_u1;
typedef struct {
    u8 pad00[0x15];
    s8 f15;
    s8 f16;
    s8 f17;
    s16 f18;
    s16 f1A;
    u8 pad1C[8];
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
} Work;
typedef struct {
    s16 x, y, w, h;
} Rect;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_800c76b0;
typedef struct {
    u8 pad[0xE];
    s8 fE;
    s8 fF;
} S_800e9174;

extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_main_active_bg_id;
extern s32 g_pad_menu_mode_stack;
extern s32 g_saveui_saved_video_mode;
extern s32 g_saveui_saved_bg_image_main;
extern s8 k_font_glyph_kern_width_table[];
extern u8 k_saveui_msg_text_pool[];
extern u16 k_saveui_msg_text_offsets[];
extern u8 k_saveui_wide_glyph_chars[];
extern s32 g_debug_hud_enable;
extern s32 g_debug_perf_meter_enable;
extern s32 g_pad_ring_mgr;
extern s32 g_pl_cheat_invincible_flag;
extern s32 g_stat_cheat_inf_ammo_flag;
extern s32 g_saveui_cpak_enable_flag;
extern u32 k_saveui_cheat_invuln_seq[];
extern u32 k_saveui_cheat_ammo_seq[];
extern u32 k_saveui_cheat_mode1_seq[];
extern u32 k_saveui_cheat_mode2_seq[];
extern u32 k_saveui_cheat_debug_p4_seq[];
extern s32 g_saveui_cheat_ammo_pos;
extern s32 g_saveui_cheat_invuln_pos;
extern s32 g_saveui_cheat_debug_p4_pos;
extern s32 g_saveui_cheat_mode1_pos;
extern s32 g_saveui_cheat_mode2_pos;
extern SaveData g_save_data_buf;
extern u8 g_save_slot_summary_buf[];
extern u8 g_player_inventory_slots[];
extern u8 k_saveui_confirm_blink_delays[];
extern s32 g_saveui_last_menu_state;
extern s32 g_saveui_io_progress_step;
extern u8 g_saveui_reply_mesg_buf[];
extern u8 g_saveui_reply_mesg_queue[];
extern s32 g_saveui_saved_bg_image_menu;
extern u8 g_screen_overlay_mode;
extern S_800e9174 g_screen_fade_ctrl;

extern s32 gfx_get_video_mode_idx();
extern s32 main_queue_video_mode();
extern s32 main_request_bg_zbuf_clear();
extern s32 task_exit();
extern s32 task_suspend();
extern s32 task_resume();
extern PadHandle *pad_ring_get_port(s32, u32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void font_draw_encoded_str(s32, s32, u8 *, s32);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern void re2_strcpy(void *, void *);
extern void camutil_byte_copy(void *, void *, s32);
extern s32 statcore_find_item_slot(s32);
extern void statcore_compact_inventory(void);
extern void saveui_render_screen(s32, s32, s32, s32);
extern s32 saveui_load_slot_headers(u8 *);
extern s32 saveui_check_card_removed(s32);
extern s32 saveui_probe_devices(void);
extern void saveui_format_slot_label(u8 *, void *, u8);
extern void saveui_pack_game_state(void);
extern void saveui_unpack_game_state(void);
extern s32 saveui_write_save_file(void *, s32, void *, u16, u32, void *, s32);
extern u8 saveui_read_save_file(void *, void *, u16, u32, s32, s32);
extern void saveui_filter_dir_entries(s32, PfsList *, u16, u32);
extern s32 saveui_check_device_ready(s32);
extern s32 saveui_read_device_dir(s32);
extern s32 saveui_format_device(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void camutil_zero_words(void *, s32);
extern s32 fade_stop_channel();
void saveui_run_menu(void);
void saveui_fade_in(void);
void saveui_fade_out(s32 arg0);

void saveui_main(void) {
    extern s32 main_queue_bg_image();

    g_pad_menu_mode_stack = (g_pad_menu_mode_stack * 2) | 1;
    *(s32 *)((s32)&g_saveui_saved_video_mode) = gfx_get_video_mode_idx();
    *(s32 *)((s32)&g_saveui_saved_bg_image_main) = g_main_active_bg_id;
    task_suspend(0);
    saveui_run_menu();
    task_resume(0);
    g_main_cached_bg1_id = -1;
    g_main_cached_bg0_id = -1;
    g_pad_menu_mode_stack = (s32) ((u32) g_pad_menu_mode_stack >> 1);
    main_queue_video_mode(*(s32 *)((s32)&g_saveui_saved_video_mode), -1);
    main_queue_bg_image(*(s32 *)((s32)&g_saveui_saved_bg_image_main));
    main_request_bg_zbuf_clear();
    task_exit();
}

u32 saveui_get_text_center_x(s32 arg0) {
    s32 sum;
    u32 i;
    u8 *p;

    sum = 0;
    p = k_saveui_msg_text_pool + k_saveui_msg_text_offsets[arg0];
    while (1) {
        if (*p >= 0xEEU) {
            for (i = 0; i < 6U; i++) {
                if (*p == k_saveui_wide_glyph_chars[i]) {
                    if (i == 0) {
                        return (u32)(0x140 - sum) >> 1;
                    }
                    p++;
                    break;
                }
            }
            p++;
        } else {
            if (*p < 0x57U) {
                sum += k_font_glyph_kern_width_table[*p * 2 + 1];
            } else {
                sum += 0xE;
            }
            p++;
        }
    }
}

s32 saveui_get_text_width(s32 arg0) {
    s32 sum;
    u8 *p;
    u32 i;

    sum = 0;
    p = &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[arg0]];
    while (1) {
        if (*p >= 0xEE) {
            for (i = 0; i < 6; i++) {
                if (*p == k_saveui_wide_glyph_chars[i]) {
                    if (i == 0) {
                        return sum;
                    }
                    p++;
                    break;
                }
            }
        } else {
            if (*p < 0x57) {
                sum += k_font_glyph_kern_width_table[*p * 2 + 1];
            } else {
                sum += 0xE;
            }
        }
        p++;
    }
}

static __inline__ u32 ring_count(PadRing *r) {
    u32 t = r->tail;
    u32 h = r->head;
    if (t == h) {
        return 0;
    } else if (h < t) {
        return t - h;
    } else {
        return r->capacity - (h - t);
    }
}

static __inline__ PadSample *ring_get_back(PadRing *r, u32 back) {
    u32 count = ring_count(r);
    if (count < back) {
        return NULL;
    }
    {
        u32 idx = back + 1;
        u32 pos;
        if (r->tail < idx) {
            pos = r->capacity - (idx - r->tail);
        } else {
            pos = r->tail - idx;
        }
        return &r->buf[pos];
    }
}

static __inline__ u16 pad_btn_at_u16(PadHandle *p, u32 back, u16 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 pad_btn_at_u32(PadHandle *p, u32 back, u32 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ int btn_pressed_u16(PadHandle *p, u16 mask) {
    int res = 0;
    if (pad_btn_at_u16(p, 1, mask) == 0 && pad_btn_at_u16(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int btn_pressed_u32(PadHandle *p, u32 mask) {
    int res = 0;
    if (pad_btn_at_u32(p, 1, mask) == 0 && pad_btn_at_u32(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int btn_pressed_c_right(PadHandle *p) {
    int res = 0;
    u32 mask = 1;
    if (pad_btn_at_u32(p, 1, mask) == 0 && pad_btn_at_u32(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int any_btn_pressed(PadHandle *p) {
    int res = 0;
    if (btn_pressed_u16(p, 0x800) ||
        btn_pressed_u16(p, 0x400) ||
        btn_pressed_u16(p, 0x200) ||
        btn_pressed_u16(p, 0x100) ||
        btn_pressed_u16(p, 0x20)  ||
        btn_pressed_u16(p, 0x10)  ||
        btn_pressed_u16(p, 0x8)   ||
        btn_pressed_c_right(p)    ||
        btn_pressed_u16(p, 0x2)   ||
        btn_pressed_u16(p, 0x4)) {
        res = 1;
    }
    return res;
}

s32 saveui_check_cheat_codes(void) {
    extern GameState g_game_state;

    PadHandle *pad;
    s32 any;

    pad = pad_ring_get_port(g_pad_ring_mgr, 0);
    any = 0;
    if (any_btn_pressed(pad)) {
        any = 1;
    }

    if (btn_pressed_u32(pad, k_saveui_cheat_invuln_seq[g_saveui_cheat_invuln_pos])) {
        g_saveui_cheat_invuln_pos++;
        if (k_saveui_cheat_invuln_seq[g_saveui_cheat_invuln_pos] == 0) {
            g_game_state.s18000.f1A3C |= 9;
            return 1;
        }
    } else if (any) {
        g_saveui_cheat_invuln_pos = 0;
    }

    if (btn_pressed_u32(pad, k_saveui_cheat_ammo_seq[g_saveui_cheat_ammo_pos])) {
        g_saveui_cheat_ammo_pos++;
        if (k_saveui_cheat_ammo_seq[g_saveui_cheat_ammo_pos] == 0) {
            g_game_state.s18000.f1A3C = (g_game_state.s18000.f1A3C | 8) & ~1;
            return 1;
        }
    } else if (any) {
        g_saveui_cheat_ammo_pos = 0;
    }

    if (btn_pressed_u32(pad, k_saveui_cheat_mode1_seq[g_saveui_cheat_mode1_pos])) {
        g_saveui_cheat_mode1_pos++;
        if (k_saveui_cheat_mode1_seq[g_saveui_cheat_mode1_pos] == 0) {
            g_pl_cheat_invincible_flag = 1;
            return 1;
        }
    } else if (any) {
        g_saveui_cheat_mode1_pos = 0;
    }

    if (btn_pressed_u32(pad, k_saveui_cheat_mode2_seq[g_saveui_cheat_mode2_pos])) {
        g_saveui_cheat_mode2_pos++;
        if (k_saveui_cheat_mode2_seq[g_saveui_cheat_mode2_pos] == 0) {
            g_stat_cheat_inf_ammo_flag = 1;
            return 1;
        }
    } else if (any) {
        g_saveui_cheat_mode2_pos = 0;
    }

    pad = pad_ring_get_port(g_pad_ring_mgr, 3);
    any = 0;
    if (pad != NULL && any_btn_pressed(pad)) {
        any = 1;
    }

    if (pad != NULL && btn_pressed_u32(pad, k_saveui_cheat_debug_p4_seq[g_saveui_cheat_debug_p4_pos])) {
        g_saveui_cheat_debug_p4_pos++;
        if (k_saveui_cheat_debug_p4_seq[g_saveui_cheat_debug_p4_pos] == 0) {
            g_debug_perf_meter_enable = 1;
            g_debug_hud_enable = 1;
            g_saveui_cpak_enable_flag = 1;
            return 1;
        }
    } else if (any) {
        g_saveui_cheat_debug_p4_pos = 0;
    }

    return 0;
}

static const Name21 default_name = { {
    0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21,
    0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
    0x2A, 0x2B, 0x1A, 0x1A, 0x00
} };

void saveui_run_menu(void) {
    extern void main_queue_bg_image(s32);
    extern void task_sleep(s32);
    extern GameState_u1 g_game_state;
    extern Work04 *g_saveui_work_ptr;

    PfsList pfs;
    u8 icon_buf[0x48];
    u8 item_bak[0x2C];
    u8 name_bak[0x16];
    u8 rep_timer;
    u8 blink_cnt;
    u8 prev_cur;
    u8 f1499_bak;
    u8 is_load;
    u8 saved_cur;
    u8 state = 0;
    u8 cur = 0;
    u8 max_cur;
    u8 err;
    Work04 *p = g_saveui_work_ptr;

    blink_cnt = 0;
    osCreateMesgQueue(g_saveui_reply_mesg_queue, g_saveui_reply_mesg_buf, 0x1E);
    g_saveui_saved_bg_image_menu = g_main_active_bg_id;
    main_queue_bg_image(0xFDA);
    {
        s32 flags = g_game_state.f19A3C;
        g_game_state.f19A3C = flags & ~0x400;
        if (flags & 0x400) {
            is_load = 1;
        } else {
            is_load = 0;
        }
    }
    task_sleep(1);
    saveui_fade_in();
    p->f17 = 1;
    p->f1C = 0;
    p->f1E = 0;

    while (1) {
        if (is_load != 0 && saveui_check_cheat_codes() != 0) {
            err = 1;
            goto exit_loop;
        }
        p->f1D = 0;
        if (p->f17 == 0) {
            if (g_game_state.f1825E & 0x5000) {
                rep_timer = 6;
                goto do_input;
            }
            if (rep_timer == 0) {
                rep_timer = 2;
            do_input:
                if (state == 2) {
                    if (g_game_state.f1825C & 0x1000) {
                        blink_cnt = 0;
                        cur--;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                    if (g_game_state.f1825C & 0x4000) {
                        blink_cnt = 0;
                        cur++;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                    if ((s8)cur < 0) {
                        cur = max_cur;
                    }
                    if (cur > max_cur) {
                        cur = 0;
                    }
                } else {
                    if (state == 6) {
                        if ((g_game_state.f1825C & 0x1000) && cur == 0) {
                            if (p->f15 != 0) {
                                state = 16;
                                p->f15--;
                                blink_cnt = 0;
                                p->f1A = -20;
                                sndmgr_queue_sfx_3d(0x04040000, 0);
                                goto clamp_cur;
                            }
                            if (g_game_state.f1825E & 0x1000) {
                                state = 18;
                                cur = 4;
                                blink_cnt = 0;
                                p->f15 = 10;
                                p->f17 = 1;
                                sndmgr_queue_sfx_3d(0x04040000, 0);
                                goto clamp_cur;
                            }
                        }
                        if ((g_game_state.f1825C & 0x4000) && cur == 4) {
                            if (p->f15 < 10) {
                                state = 17;
                                p->f15++;
                                blink_cnt = 0;
                                sndmgr_queue_sfx_3d(0x04040000, 0);
                                goto clamp_cur;
                            }
                            if (g_game_state.f1825E & 0x4000) {
                                state = 18;
                                cur = 0;
                                blink_cnt = 0;
                                p->f15 = 0;
                                p->f17 = 1;
                                sndmgr_queue_sfx_3d(0x04040000, 0);
                                goto clamp_cur;
                            }
                        }
                    }
                    if ((g_game_state.f1825C & 0x1000) && cur != 0) {
                        blink_cnt = 0;
                        cur--;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                    if ((g_game_state.f1825C & 0x4000) && cur < max_cur) {
                        blink_cnt = 0;
                        cur++;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
            clamp_cur:
                if (max_cur != 0 && cur > max_cur) {
                    cur = max_cur;
                }
                p->f01 = 0;
            } else {
                rep_timer--;
            }
        }
        if (cur != prev_cur) {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        p->f01 = blink_cnt >> 4;
        g_saveui_last_menu_state = state;
        prev_cur = cur;

        switch (state) {
        case 0:
            {
                s32 r = saveui_probe_devices();
                if (r == 1 || r == 2) {
                    p->f00 = r & 1;
                    state = 4;
                } else if (r == 3) {
                    p->f00 = 0;
                    state = 3;
                    err = 4;
                } else {
                    state = 2;
                    p->f17 = 0;
                    cur = 0;
                }
            }
            break;
        case 1:
            max_cur = 1;
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                if (cur == 1) {
                    goto cancel_exit;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
                state = 0;
                p->f17 = 1;
                cur = 0;
            } else if (g_game_state.f18268 & 0x2000) {
                goto cancel_exit;
            }
            break;
        case 2:
            max_cur = 2;
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                if (cur == 2) {
                    goto cancel_exit;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
                state = 4;
                p->f00 = cur;
                p->f17 = 1;
            } else if (g_game_state.f18268 & 0x2000) {
                goto cancel_exit;
            }
            break;
        case 3:
            max_cur = 0;
            cur = 0;
            if ((g_game_state.f18268 & 0x3000) || (g_game_state.f18258 & 0x800)) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                state = 1;
                p->f17 = 0;
                p->f1A = 0;
                p->f15 = 0;
            }
            break;
        case 4:
            font_draw_encoded_str((s16)saveui_get_text_center_x(7), 0xC0, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[7]], 0x4002);
            state = 5;
            task_sleep(1);
            break;
        case 5:
            g_saveui_io_progress_step = 0;
            p->f17 = 0;
            g_saveui_io_progress_step = 1;
            max_cur = 5;
            err = saveui_check_device_ready(p->f00);
            g_saveui_io_progress_step = 2;
            if (err != 0) {
                switch (err) {
                case 1:
                case 2:
                    state = 3;
                    err = 4;
                    break;
                case 3:
                    state = 3;
                    err = 1;
                    break;
                }
                break;
            }
            g_saveui_io_progress_step = 3;
            err = saveui_read_device_dir(p->f00);
            if (err == 0) {
                g_saveui_io_progress_step = 4;
                err = saveui_load_slot_headers(p->f04);
                g_saveui_io_progress_step = 5;
                saveui_filter_dir_entries(p->f00, &pfs, 0, 0);
                p->f20 = pfs.total_size;
            }
            g_saveui_io_progress_step = 6;
            switch (err) {
            case 0:
                if (is_load == 1 && p->pfs.count == 0) {
                    err = 3;
                    state = 3;
                } else if (is_load == 0 && p->pfs.count == 0 && p->f20 == 0x1E000) {
                    err = 2;
                    state = 3;
                } else {
                    state = 6;
                    cur = g_game_state.f19A48 & 0xF;
                    p->f15 = g_game_state.f19A48 >> 4;
                }
                break;
            case 1:
                state = 3;
                err = 4;
                break;
            case 2:
                if (is_load == 1) {
                    state = 3;
                    err = 9;
                } else {
                    cur = 1;
                    state = 12;
                }
                break;
            case 3:
                state = 3;
                err = 1;
                break;
            }
            break;
        case 6:
            max_cur = 4;
            g_game_state.f19A48 = (p->f15 << 4) | cur;
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                saveui_filter_dir_entries(p->f00, &pfs, 0xFEED, 0xDEADBEEF);
                saved_cur = cur;
                if (pfs.count == 0) {
                    err = saveui_check_device_ready(p->f00);
                    if (err != 0) {
                        state = 3;
                        err = 4;
                        break;
                    }
                }
                p->f17 = 1;
                state = 7;
            } else if (g_game_state.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                state = 19;
            } else {
                goto check_card_removed;
            }
            break;
        case 7:
            cur = saved_cur;
            if (is_load == 0) {
                u8 idx;
                re2_strcpy(name_bak, pfs.entries[cur + p->f15].info.name);
                for (idx = 0; idx < 0x16; idx++) {
                    pfs.entries[cur + p->f15].info.name[idx] = 0;
                }
                (&pfs.entries[cur + p->f15])->full_name = default_name;
                pfs.entries[cur + p->f15].info.ext[2] += (cur + p->f15) / 10;
                pfs.entries[cur + p->f15].info.ext[3] += (cur + p->f15) % 10;
                pfs.entries[cur + p->f15].info.pad[0] = 0;
                if (p->f04[cur + p->f15] < 15U) {
                    state = 15;
                    p->f1F = cur;
                    cur = 1;
                    p->f17 = 0;
                } else if (p->f20 == 0x1E000) {
                    err = 2;
                    state = 14;
                    p->f1F = cur;
                } else {
                    state = 8;
                }
            } else {
                if (p->f04[cur + p->f15] == 15) {
                    state = 14;
                    err = 3;
                    p->f17 = 0;
                    p->f1F = cur;
                } else {
                    font_draw_encoded_str((s16)saveui_get_text_center_x(16), 0xCA, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[16]], 0x4002);
                    state = 10;
                }
            }
            break;
        case 8:
            camutil_byte_copy(item_bak, g_player_inventory_slots, 0x2C);
            f1499_bak = g_game_state.f21499;
            {
                s32 slot_idx = statcore_find_item_slot(0x1E);
                cur = saved_cur;
                g_game_state.f21818[slot_idx].b1--;
                if (g_game_state.f21818[slot_idx].b1 == 0) {
                    g_game_state.f21818[slot_idx].b0 = 0;
                    g_game_state.f21818[slot_idx].b2 = 0;
                    statcore_compact_inventory();
                }
            }
            g_game_state.f214A0++;
            saveui_pack_game_state();
            {
                u8 *sbuf = g_save_slot_summary_buf;
                camutil_byte_copy(&p->slots[cur + p->f15], sbuf, 0x80);
                saveui_format_slot_label(icon_buf, sbuf - 0x200, cur + p->f15);
                err = saveui_write_save_file(sbuf - 0x200, p->f00, &pfs.entries[cur + p->f15], 0xFEED, 0xDEADBEEF, icon_buf, 0x800);
            }
            if (err != 0) {
                g_game_state.f214A0--;
                camutil_byte_copy(g_player_inventory_slots, item_bak, 0x2C);
                err = 5;
                g_game_state.f21499 = f1499_bak;
                state = 3;
                p->f17 = 0;
                break;
            }
            p->f04[cur + p->f15] = 0;
            p->f03 = -1;
            p->f14 = 0;
            state = 9;
            p->f02 = k_saveui_confirm_blink_delays[0] >> 1;
        case 9:
            p->f02--;
            if (p->f02 == 0) {
                p->f03++;
                if (p->f03 < 0) {
                    goto finish_exit;
                }
                p->f14++;
                p->f02 = k_saveui_confirm_blink_delays[p->f14] >> 1;
            }
            break;
        case 10:
            state = 11;
            break;
        case 11:
            cur = saved_cur;
            if (saveui_read_save_file(&p->save_data, &p->pfs.entries[p->f04[cur + p->f15]], 0xFEED, 0xDEADBEEF, 0x800, 0) != 0) {
                err = 6;
                state = 14;
                p->f1F = cur;
                p->f17 = 0;
                break;
            }
            g_save_data_buf = p->save_data;
            if (g_game_state.f2148A == 12 || g_game_state.f2148A == 13) {
                g_game_state.f19A3C = (g_game_state.f19A3C & ~1) | 8;
                if (g_game_state.f2148A == 13) {
                    g_game_state.f19A3C |= 1;
                }
                err = 1;
                goto exit_loop;
            }
            saveui_unpack_game_state();
            goto finish_exit;
        case 12:
            max_cur = 1;
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                if (cur != 0) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    cur = 0;
                    state = 1;
                } else {
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                    state = 13;
                }
                break;
            } else if (g_game_state.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                state = 0;
                p->f17 = 1;
                cur = 0;
            }
            goto check_card_removed;
        case 13:
            {
                u8 r = saveui_check_device_ready(p->f00);
                if (r == 0) {
                    err = saveui_read_device_dir(p->f00);
                    if (err == 2 && saveui_format_device(p->f00) == 0) {
                        state = 4;
                        g_game_state.f19A48 = 0;
                        p->f17 = 1;
                    } else {
                        err = 0;
                        state = 3;
                    }
                } else {
                    err = (r == 1) ? 4 : 0;
                    cur = 0;
                    state = 3;
                }
            }
            break;
        case 14:
            max_cur = 0;
            cur = 0;
            if ((g_game_state.f18268 & 0x3000) || (g_game_state.f18258 & 0x800)) {
                p->f17 = 0;
                sndmgr_queue_sfx_3d(0x04040000, 0);
                if (err == 2) {
                    state = 1;
                    p->f1A = 0;
                    p->f15 = 0;
                } else {
                    state = 6;
                    cur = p->f1F;
                    max_cur = cur;
                }
            }
            {
                s32 idx = err + 20;
                s16 x = saveui_get_text_center_x(idx);
                u16 *tbl = k_saveui_msg_text_offsets;
                u16 *ptr = tbl + idx;
                u8 *base = k_saveui_msg_text_pool;
                font_draw_encoded_str(x, 0xC4, base + *ptr, 0x4012);
            }
            goto check_card_removed;
        case 15:
            max_cur = 1;
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                if (cur == 0) {
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                    state = 8;
                    blink_cnt = 0;
                    p->f17 = 1;
                } else {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    state = 6;
                }
                cur = p->f1F;
                max_cur = cur;
                break;
            } else if (g_game_state.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                cur = p->f1F;
                state = 6;
                max_cur = cur;
            }
        check_card_removed:
            if (saveui_check_card_removed(p->f00) != 0) {
                p->f00 = 0;
                state = 3;
                err = 4;
            }
            break;
        case 16:
            p->f1A += 20;
            if (p->f1A == 0) {
                state = 6;
            }
            break;
        case 17:
            p->f1A -= 20;
            if (p->f1A == -20) {
                p->f1A = 0;
                state = 6;
            }
            break;
        case 18:
            state = 6;
            p->f17 = 0;
            break;
        case 19:
            if (saveui_check_device_ready(p->f00 ^ 1) != 0) {
                p->f1C = 1;
                goto cancel_exit;
            }
            cur = 0;
            state = 0;
            break;
        case 20:
            max_cur = 1;
            if (g_game_state.f18268 & 0x1000) {
                if (cur == 0) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    goto finish_exit;
                }
                cur = 0;
                sndmgr_queue_sfx_3d(0x04060000, 0);
                state = cur;
            }
            if (g_game_state.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                state = 0;
            }
            break;
        }
    render_frame:
        saveui_render_screen(state, is_load, cur, err);
        p->f1E = 0;
        task_sleep(1);
    }

cancel_exit:
    if (p->f1C == 0) {
        sndmgr_queue_sfx_3d(0x04050000, 0);
    }
exit_loop:
    if (is_load == 0 && (g_game_state.f19A3C & 0x200000)) {
        state = 20;
        cur = 1;
        goto render_frame;
    }
    if (is_load == 1) {
        g_game_state.f19A3C |= 0x400;
    }
finish_exit:
    saveui_fade_out(is_load);
}

void saveui_fade_in(void) {
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern s32 fade_is_channel_done(s32);
    extern void task_sleep(s32);
    extern Work *g_saveui_work_ptr;

    Rect r;

    fade_start_channel(0x103, 0, 7, 1);
    fade_set_channel_rect(3, 0, 0, 0);
    camutil_zero_words(g_saveui_work_ptr, 0x45D);
    g_screen_overlay_mode = 2;
    fade_set_bg_clear_mode(0, 1);
    fade_start_channel(0x200, -0x1800, 7, 1);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    r.x = (0x68 - (s16)saveui_get_text_width(0x21)) / 2;
    r.w = 0x140 - ((0x68 - (s16)saveui_get_text_width(0x21)) / 2) * 2;
    g_saveui_work_ptr->f18 = 0;
    g_saveui_work_ptr->f24 = ((0x68 - (s16)saveui_get_text_width(0x21)) / 2) - 4;
    g_saveui_work_ptr->f26 = 0x32;
    g_saveui_work_ptr->f28 = (s16)saveui_get_text_width(0x21) + 0xE2;
    g_saveui_work_ptr->f2A = 0x6A;
    g_saveui_work_ptr->f15 = 0;
    g_saveui_work_ptr->f1A = 0;
    g_saveui_work_ptr->f16 = 0;
    g_saveui_work_ptr->f17 = 0;
    task_sleep(2);
}

void saveui_fade_out(s32 arg0) {
    extern s32 main_queue_bg_image();
    extern s32 fade_start_channel();
    extern s32 fade_set_channel_rect();
    extern s32 fade_is_channel_done();
    extern s32 task_sleep();
    extern S_800c76b0 g_game_state;

    fade_stop_channel(3);
    fade_start_channel(0x200, 0x1800, 7, 1);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    main_queue_bg_image(g_saveui_saved_bg_image_menu);
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
    task_sleep(1);
    if (arg0 == 0 && !(g_game_state.f19A3C & 0x200000)) {
        g_screen_fade_ctrl.fE = 2;
        g_screen_fade_ctrl.fF = 2;
    }
}
