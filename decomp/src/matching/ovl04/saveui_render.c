/* Merged Pure-C TU: ovl04/ovl04_mod_03 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 f0A;
    u8 f0B;
    u8 padC[8];
    u32 f14;
    u8 pad18[8];
    u16 f20;
    u8 pad22[0x5E];
} SaveSlot;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04[0x11];
    u8 f15;
    u8 f16;
    u8 f17;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f18;
    s16 f1A;
    u8 pad1C[3];
    u8 f1F;
    u32 f20;
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
    u8 pad2C[0x9C8];
    SaveSlot slots[15];
} Work04;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect46f98;
typedef struct {
    u8 pad0[0x18204];
    void *f18204;
} GameState;
typedef struct {
    u8 pad0[0x2148A];
    u8 unk_2148A;
    u8 unk_2148B;
    u8 pad1[0x21494 - 0x2148C];
    s32 unk_21494;
    u8 pad2[0x214A0 - 0x21498];
    u16 unk_214A0;
} GlobalC76B0;
typedef struct {
    u8 pad_0[0x18534];
    s32 unk_18534;
    u8 pad_18538;
    u8 unk_18539;
    u8 pad_1853A[0x19A3C - 0x1853A];
    s32 unk_19A3C;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 unk_19A5C;
    u8 pad_19A60[0x19A88 - 0x19A60];
    u8 unk_19A88;
    u8 pad_19A89[0x19AAA - 0x19A89];
    u16 unk_19AAA;
    u16 pad_19AAC;
    u16 unk_19AAE;
    u16 pad_19AB0;
    u16 unk_19AB2;
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    u16 unk_19AE6;
    u8 pad_19AE8[0x19C72 - 0x19AE8];
    u16 unk_19C72;
    u8 pad_19C74[0x19D34 - 0x19C74];
    u16 unk_19D34;
    u8 unk_19D36;
    u8 pad_19D37[0x21480 - 0x19D37];
    s32 unk_21480;
    u8 pad_21484[0x21489 - 0x21484];
    u8 unk_21489;
    u8 unk_2148A;
    u8 pad_2148B;
    u8 unk_2148C;
    u8 unk_2148D;
    u8 unk_2148E;
    u8 unk_2148F;
    u16 unk_21490;
    u16 pad_21492;
    s32 unk_21494;
    u8 unk_21498;
    u8 unk_21499;
    u16 unk_2149A;
    u8 pad_2149C[0x214A2 - 0x2149C];
    u16 unk_214A2;
    u16 unk_214A4;
    u16 unk_214A6;
    u8 pad_214A8[0x2195C - 0x214A8];
    u16 unk_2195C;
} GlobalC76B0_u7;
typedef struct {
    u8 pad[8];
    u8 unk_8;
    u8 pad9;
    u8 unk_A;
} Global12BF98;
typedef struct {
    u8 pad0[0x18539];
    u8 unk18539;
    u8 pad1[0x1502];
    s32 unk19A3C;
    u8 pad2[0x1C];
    s32 unk19A5C;
    u8 pad3[0x212];
    u16 unk19C72;
    u8 pad4[0xC0];
    u16 unk19D34;
    u8 unk19D36;
    u8 pad5[0x7752];
    u8 unk21489;
    u8 pad6[2];
    u8 unk2148C;
    u8 unk2148D;
    u8 unk2148E;
    u8 unk2148F;
    u16 unk21490;
    u8 pad7[2];
    s32 unk21494;
    u8 unk21498;
    u8 unk21499;
    u16 unk2149A;
} S_800c76b0;
typedef struct {
    u8 pad[8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
} S_8012bf98;
typedef struct {
    u8 b[6];
} Str6;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    s32 f00;
    void *f04;
} MsgCmd;
typedef struct {
    u32 f00;
    void *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    union {
        Chunk32 c;
        struct {
            u32 f14;
            s32 f18;
            s16 f1C;
            u8 f1E[4];
            u8 f22[0x12];
        } s;
    } u;
    void *f34;
    void *f38;
} SaveReq;
typedef struct {
    u8 pad00[8];
    s32 checksum;
    Chunk32 hdr;
    u8 body[0x7F8];
} SaveSlot_u12;

extern s32 k_saveui_cursor_glyph_str;
extern u8 k_saveui_msg_text_pool[];
extern u16 k_saveui_msg_text_offsets[];
extern u8 g_saveui_prev_blink_state;
extern s32 g_saveui_io_progress_step;
extern u16 k_saveui_msg_probing_offset;
extern u8 k_saveui_label_claire_b[];
extern u8 k_saveui_label_leon_b[];
extern u8 k_saveui_label_claire_a[];
extern u8 k_saveui_label_leon_a[];
extern u8 k_saveui_label_hunk[];
extern u8 k_saveui_label_tofu[];
extern u8 k_saveui_label_pad_space[];
extern u8 k_saveui_label_arrange_tag[];
extern u8 k_saveui_stage_names[];
extern u8 g_pad_control_scheme;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern s32 g_save_sram_mode_flag;
extern Str6 k_saveui_note_name_prefix;
extern volatile s32 g_saveui_pak_io_result;
extern MsgCmd g_saveui_sipak_req;
extern SaveReq g_saveui_fileio_param;
extern void *g_saveui_fileio_reply_mq_ptr;
extern s32 g_saveui_reply_mesg_queue;
extern SaveSlot_u12 g_saveui_sram_slots[];

extern void fade_set_channel_rect(s32, s32, s32, void *);
extern void *prim_draw_tile(void *, Rect46f98 *);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern s16 saveui_get_text_width(s32);
extern s32 saveui_read_save_file();
extern s32 saveui_filter_dir_entries();
extern s32 saveui_check_device_ready();
extern s32 saveui_read_device_dir();
extern s32 task_sleep();
extern s32 n64_sched_wait_retrace();
extern s32 se_bank_apply_master_volume();
extern void bgm_ctrl_set_stereo_mode();
extern void osRecvMesg(void *, s32, s32);
extern void osSendMesg(void *, s32, s32);
extern void memcpy(void *, void *, u32);
extern void re2_memset(void *, s32, s32);
extern void re2_strncpy(void *, void *, s32);
extern void re2_strcpy(void *, s32);
extern void sipak_send_request_msg(void *);
extern s32 sram_write_and_verify(void);
extern s32 sram_calc_checksum(void *, s32);
void saveui_draw_cursor(s32 arg0, s32 arg1);

void saveui_render_screen(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void msg_printf_large(s32, s32, s32, s32, void *, s32);
    extern void font_draw_encoded_str(s32, s32, u8 *, s32);
    extern void camutil_byte_copy(void *, void *, s32);
    extern s16 saveui_get_text_center_x(s32);
    extern GameState g_game_state;
    extern Work04 *g_saveui_work_ptr;

    u8 buf[0x48];
    Rect46f98 box;
    Work04 *p = g_saveui_work_ptr;
    s32 fade_flag = 0;

    switch (arg0) {
    case 2:
        if (arg1 == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(5), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[5]], 0x4002);
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x90, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[0]], 0x4002);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(6), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[6]], 0x4002);
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x90, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[1]], 0x4002);
        }
        font_draw_encoded_str(saveui_get_text_center_x(3), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(3), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(3) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 15:
        font_draw_encoded_str(saveui_get_text_center_x(8), 0xB2, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[8]], 0x4012);
        font_draw_encoded_str(0x8B, 0xC4, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[9]], 0x4002);
        font_draw_encoded_str(0x8B, 0xD6, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[10]], 0x4002);
        saveui_draw_cursor(0x7B, arg2 * 0x12 + 0xC4);
        msg_printf_large(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, p->f1F * 0x14 + 0x38, 3, 0, &k_saveui_cursor_glyph_str, 0);
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 16:
    case 17:
        {
            u32 i;
            {
                u8 c = p->f18.b.lo + p->f18.b.lo * 2 + (p->f18.h >> 1);
                box.a = c;
                box.g = c;
                box.b = c;
                box.r = c;
            }
            box.x = p->f24;
            box.y = p->f26;
            box.w = p->f28;
            box.h = p->f2A;
            g_game_state.f18204 = prim_draw_tile(g_game_state.f18204, &box);
            for (i = 0; i < (p->f1A != 0 ? 6U : 5U); i++) {
                u32 slot;
                s32 y;
                s32 color = 0;
                if (arg0 == 17) {
                    slot = i + p->f15 - 1;
                } else {
                    slot = i + p->f15;
                }
                if (slot < 9U) {
                    buf[0] = 0;
                } else {
                    buf[0] = (slot + 1) / 10 + 12;
                }
                buf[1] = (slot + 1) % 10 + 12;
                buf[2] = 0xFE;
                {
                    s32 x = ((0x68 - saveui_get_text_width(0x21)) / 2) + 2;
                    y = i * 20 + 0x38;
                    font_draw_encoded_str(x, p->f1A + y, buf, 0x4002);
                }
                buf[0] = 1;
                buf[1] = 0xFE;
                font_draw_encoded_str(((0x68 - saveui_get_text_width(0x21)) / 2) + 0x19, p->f1A + y, buf, 2);
                if (p->f04[slot] < 15U) {
                    SaveSlot *s = &p->slots[slot];
                    u8 *q;
                    u8 len;
                    u32 k;
                    if (s->f14 & 0x40000000) {
                        if (s->f0A & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[33]], 14);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[32]], 14);
                            color = 4;
                        }
                    } else {
                        if (s->f0A & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[31]], 14);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[30]], 14);
                            color = 4;
                        }
                    }
                    if (s->f14 & 0x04000000) {
                        color = 0;
                    }
                    if (s->f0A == 12) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[34]], 14);
                        color = 3;
                    }
                    if (s->f0A == 13) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[35]], 14);
                        color = 0;
                    }
                    for (q = buf, len = 0; *q != 0xFE; q++, len++) {
                    }
                    k = len;
                    camutil_byte_copy(&buf[k], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[36]], 4);
                    buf[k + 1] += s->f20 / 10;
                    buf[k + 2] += s->f20 % 10;
                    camutil_byte_copy(&buf[k + 4], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[s->f0B + 37]], 24);
                    if (arg0 == 9 && i == (u32)arg2) {
                        u8 done = 0;
                        if (p->f02 == 1) {
                            done = (buf[p->f03 + 1] == 0xFE);
                        }
                        if (p->f03 >= 0) {
                            if ((u8)(buf[p->f03] + 0x12) < 3U) {
                                p->f03++;
                            }
                            if (g_saveui_prev_blink_state != p->f03) {
                                if (buf[p->f03] != 0) {
                                    sndmgr_queue_sfx_3d(0x02220000, 0);
                                } else {
                                    sndmgr_queue_sfx_3d(0x02240000, 0);
                                    p->f02 = 10;
                                }
                            }
                            buf[p->f03 + 1] = 0xFE;
                        } else {
                            buf[0] = 0xFE;
                        }
                        if (p->f03 >= (s32)len) {
                            s16 w1 = saveui_get_text_width(0x21);
                            s16 w2 = saveui_get_text_width(0x21);
                            s32 x = (0x68 - w1) / 2;
                            s32 x2 = w2 + 0x25;
                            s32 y0;
                            s32 y2;
                            y0 = p->f1A;
                            y2 = i * 20 + 0x38;
                            font_draw_encoded_str(x + x2, y0 + y2, &buf[len], 0x4002);
                        }
                        if (done != 0) {
                            p->f03 = -2;
                        }
                    } else {
                        s16 w1 = saveui_get_text_width(0x21);
                        s16 w2 = saveui_get_text_width(0x21);
                        s32 x = (0x68 - w1) / 2;
                        s32 x2 = w2 + 0x25;
                        s32 y0;
                        s32 y2;
                        y0 = p->f1A;
                        y2 = i * 20 + 0x38;
                        font_draw_encoded_str(x + x2, y0 + y2, &buf[len], 0x4002);
                    }
                    buf[len] = 0xFE;
                } else {
                    if (p->f20 == 0x1E000) {
                        color = 3;
                    }
                    camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[17]], 15);
                }
                {
                    s32 x2 = ((0x68 - saveui_get_text_width(0x21)) / 2) + 0x25;
                    s32 y2 = i * 20 + 0x38;
                    font_draw_encoded_str(x2, p->f1A + y2, buf, (color << 4) | 0x4002);
                }
            }
            if (p->f00 == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
            }
            if (arg0 != 14 && arg0 != 15 && arg0 != 9) {
                saveui_draw_cursor(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, arg2 * 20 + 0x38);
            }
            if (arg0 == 14 && (arg3 == 2 || arg3 == 3 || arg3 == 7 || arg3 == 8)) {
                msg_printf_large(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, p->f1F * 20 + 0x38, 3, 0, &k_saveui_cursor_glyph_str, 0);
            }
            fade_flag = 1;
            if (arg0 != 9) {
                buf[0] = 0xFE;
                buf[1] = 0xFE;
                p->f16++;
                if (p->f16 >= 0x20U) {
                    p->f16 = 0;
                }
                if (p->f16 < 0x10U || p->f1A != 0) {
                    if (p->f15 != 0) {
                        buf[0] = 0x9C;
                        font_draw_encoded_str(0x99, 0x24, buf, 2);
                    }
                    if (p->f15 < 10U) {
                        buf[0] = 0x0B;
                        font_draw_encoded_str(0x99, 0x9C, buf, 2);
                    }
                }
            }
        }
        break;
    case 12:
        if (p->f00 == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
        }
        font_draw_encoded_str(saveui_get_text_center_x(11), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[11]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(13), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[12]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(13), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[13]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(13) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 1:
        font_draw_encoded_str(saveui_get_text_center_x(15), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[14]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(15), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[15]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(15) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 3:
        if (arg3 != 4) {
            if (g_saveui_work_ptr->f00 == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
            }
        }
        font_draw_encoded_str(saveui_get_text_center_x(arg3 + 20), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[arg3 + 20]], 0x4012);
        break;
    case 20:
        font_draw_encoded_str(saveui_get_text_center_x(18), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[18]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(18), 0x54, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[19]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(10), 0x74, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[9]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(10), 0x8C, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[10]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(10) - 0x10, arg2 * 0x18 + 0x74);
        break;
    case 0:
    case 4:
    case 5:
    case 11:
    case 13:
    case 18:
    case 19:
        break;
    }

    if (fade_flag != 0) {
        p->f18.h += 3;
        if (p->f18.h > 30) {
            p->f18.h = 30;
        }
    } else {
        p->f18.h = 0;
    }
    g_saveui_prev_blink_state = p->f03;
    fade_set_channel_rect(3, p->f18.h << 7, 0, &p->f24);
}

void saveui_draw_cursor(s32 arg0, s32 arg1) {
    extern s32 msg_printf_large();
    extern u8 *g_saveui_work_ptr;

    if (g_saveui_work_ptr[1] == 0) {
        msg_printf_large(arg0, arg1, 0, 0, &k_saveui_cursor_glyph_str, 0);
    }
}

void saveui_map_slot_indices(u8 *arg0) {
    extern u8 *g_saveui_work_ptr;

    u32 i;
    u8 *base;
    u8 *ent;

    for (i = 0; i < 0xFU; i++) {
        arg0[i] = 0xF;
    }
    for (i = 0; i < 0xFU; i++) {
        s32 y;
        base = g_saveui_work_ptr;
        if (i >= base[0x176]) {
            break;
        }
        ent = base + i * 0x16;
        y = ent[0x3E];
        y -= 0x1A;
        arg0[(y * 10 + ent[0x3F]) - 0x1A] = i;
    }
}

s32 saveui_load_slot_headers(u8 *arg0) {
    extern s32 camutil_byte_copy();
    extern u8 *g_saveui_work_ptr;

    u8 *s1;
    u32 i;
    s32 off;
    s32 res;

    s1 = g_saveui_work_ptr;
    g_saveui_io_progress_step = 6;
    saveui_filter_dir_entries(*s1, s1 + 0x2C, 0xFEED, 0xDEADBEEF);
    g_saveui_io_progress_step = 7;
    saveui_map_slot_indices(arg0);
    g_saveui_io_progress_step = 8;
    if (s1[0x176] != 0) {
        g_saveui_io_progress_step = 9;
        i = 0;
        while (i < 0xFU) {
            if (arg0[i] != 0xF) {
                g_saveui_io_progress_step = 0xA;
                res = saveui_read_save_file(s1 + 0x3F4, s1 + (arg0[i] * 0x16 + 0x2C), 0xFEED, 0xDEADBEEF, 0x80, 0x200);
                g_saveui_io_progress_step = 0xB;
                if (res != 0) {
                    goto fail;
                }
                camutil_byte_copy(s1 + (i * 0x80 + 0x9F4), s1 + 0x3F4, 0x80);
            }
            i++;
        }
        return 0;
    }
fail:
    g_saveui_io_progress_step = 0xC;
    res = saveui_check_device_ready(*s1);
    g_saveui_io_progress_step = 0xD;
    if (res != 0) {
        if (res == 3) {
            return 3;
        }
        res = saveui_read_device_dir(*s1);
        g_saveui_io_progress_step = 0xE;
        return res;
    }
    return 0;
}

s32 saveui_check_card_removed(s32 arg0) {
    return 0;
}

s32 saveui_probe_devices(void) {
    extern s32 font_draw_encoded_str();
    extern s16 saveui_get_text_center_x();

    s32 a;

    font_draw_encoded_str((s16)saveui_get_text_center_x(7), 0xC0, &k_saveui_msg_text_pool[k_saveui_msg_probing_offset], 0x4002);
    task_sleep(2);
    do {
        a = saveui_check_device_ready(0) & 1;
    } while (0);
    return a | ((saveui_check_device_ready(1) & 1) << 1);
}

void saveui_format_slot_label(u8 *arg0, s32 arg1, u8 arg2) {
    extern s32 camutil_byte_copy();
    extern GlobalC76B0 g_game_state;

    GlobalC76B0 *g = &g_game_state;
    u8 s2;
    u8 a0;

    s2 = arg2 + 1;
    a0 = g->unk_2148A;
    if (a0 != 0xC && a0 != 0xD) {
        if (g->unk_21494 & 0x40000000) {
            if (a0 & 1) {
                camutil_byte_copy(arg0, k_saveui_label_claire_b, 0x2E);
            } else {
                camutil_byte_copy(arg0, k_saveui_label_leon_b, 0x2E);
            }
        } else {
            if (a0 & 1) {
                camutil_byte_copy(arg0, k_saveui_label_claire_a, 0x2E);
            } else {
                camutil_byte_copy(arg0, k_saveui_label_leon_a, 0x2E);
            }
        }
    } else {
        if (a0 == 0xC) {
            camutil_byte_copy(arg0, k_saveui_label_hunk, 0x2E);
        } else {
            camutil_byte_copy(arg0, k_saveui_label_tofu, 0x2E);
        }
    }
    if (s2 >= 0xAU) {
        arg0[0x13] += (u32)s2 / 10U;
    } else {
        camutil_byte_copy(arg0 + 0x12, k_saveui_label_pad_space, 2);
    }
    if (g->unk_21494 & 0x04000000) {
        camutil_byte_copy(arg0 + 0x10, k_saveui_label_arrange_tag, 2);
    }
    arg0[0x15] += (u32)s2 % 10U;
    arg0[0x29] += (u32)g->unk_214A0 / 10U;
    arg0[0x2B] += (u32)g->unk_214A0 % 10U;
    camutil_byte_copy(arg0 + 0x2E, &k_saveui_stage_names[g->unk_2148B * 0x1D], 0x1B);
}

void saveui_pack_game_state(void) {
    extern GlobalC76B0_u7 g_game_state;
    extern Global12BF98 g_stat_work;

    GlobalC76B0_u7 *g = &g_game_state;

    g->unk_2148A = g->unk_19A88;
    g->unk_214A2 = g->unk_19AAA;
    g->unk_214A4 = g->unk_19AAE;
    g->unk_214A6 = g->unk_19AB2;
    g->unk_2195C = g->unk_19AE6;
    if (g->unk_19A3C & 0x200000) {
        g->unk_21480 = 0;
    } else {
        g->unk_21480 += n64_sched_wait_retrace(-1) - g->unk_18534;
        g->unk_18534 = n64_sched_wait_retrace(-1);
    }
    g->unk_21498 = g_stat_work.unk_A;
    g->unk_21499 = g_stat_work.unk_8;
    if (g_game_state.unk_19A3C & 0x20) {
        g_game_state.unk_19A5C |= 0x04000000;
    }
    g->unk_21494 = g->unk_19A5C;
    g->unk_2149A = g->unk_19C72;
    g->unk_2148F = g->unk_19D36;
    g->unk_21490 = g->unk_19D34;
    g->unk_2148C = g_snd_se_master_vol;
    g->unk_2148D = g_snd_bgm_master_vol;
    g->unk_21489 = g->unk_18539;
    g->unk_2148E = g_pad_control_scheme;
}

void saveui_unpack_game_state(void) {
    extern S_800c76b0 g_game_state;
    extern S_8012bf98 g_stat_work;

    g_game_state.unk19A5C = g_game_state.unk21494;
    if (g_game_state.unk21494 & 0x04000000) {
        g_game_state.unk19A3C |= 0x20;
    }
    bgm_ctrl_set_stereo_mode(g_game_state.unk21489);
    g_stat_work.unkA = g_game_state.unk21498;
    g_stat_work.unk8 = g_game_state.unk21499;
    g_game_state.unk19C72 = g_game_state.unk2149A;
    g_game_state.unk19D36 = g_game_state.unk2148F;
    g_game_state.unk19D34 = g_game_state.unk21490;
    g_snd_se_master_vol = g_game_state.unk2148C;
    g_snd_bgm_master_vol = g_game_state.unk2148D;
    se_bank_apply_master_volume(1);
    g_game_state.unk18539 = g_game_state.unk21489;
    g_pad_control_scheme = g_game_state.unk2148E;
}

void saveui_clear_events_noop(void) {

}

void saveui_pak_stub_init(void) {

}

void saveui_pak_stub_close(void) {

}

s32 saveui_write_save_file(u8 *arg0, u8 arg1, u8 *arg2, u16 arg3, s32 arg4, s32 arg5, u32 arg6) {
    extern u8 *g_saveui_work_ptr;

    u8 pad[0x200];
    u8 buf[0x20];
    s32 idx;

    *(Str6 *)buf = k_saveui_note_name_prefix;
    re2_memset(buf + 6, 0, 0x1A);
    arg0[3] = (arg6 / 0x2000) + ((arg6 % 0x2000) != 0);
    re2_strcpy(arg0 + 4, arg5);
    g_saveui_sipak_req.f00 = 7;
    g_saveui_sipak_req.f04 = &g_saveui_fileio_param;
    g_saveui_fileio_param.f00 = arg1;
    g_saveui_fileio_param.f04 = (void *)&g_saveui_pak_io_result;
    g_saveui_fileio_param.u.s.f14 = arg6;
    g_saveui_fileio_param.u.s.f18 = arg4;
    g_saveui_fileio_param.u.s.f1C = arg3;
    re2_strncpy(g_saveui_fileio_param.u.s.f22, arg2, 0x10);
    re2_strncpy(g_saveui_fileio_param.u.s.f1E, arg2 + 0x10, 4);
    g_saveui_fileio_param.f0C = 1;
    g_saveui_fileio_param.f08 = 0;
    g_saveui_fileio_param.f34 = arg0;
    g_saveui_fileio_param.f38 = &g_saveui_reply_mesg_queue;
    if (*g_saveui_work_ptr == 0) {
        Chunk32 *hdr;
        s32 csum;
        SaveSlot_u12 *b;
        idx = (arg2[0x12] - 0x1A) * 10 + (arg2[0x13] - 0x1A);
        {
            u8 *hbase = (u8 *)&g_saveui_sram_slots[0].hdr;
            hdr = (Chunk32 *)(hbase + idx * (s32)sizeof(SaveSlot_u12));
        }
        *hdr = g_saveui_fileio_param.u.c;
        memcpy(g_saveui_sram_slots[idx].body, g_saveui_fileio_param.f34, g_saveui_fileio_param.u.s.f14);
        csum = sram_calc_checksum(hdr, 0x820);
        b = g_saveui_sram_slots;
        b[idx].checksum = csum;
        if (g_save_sram_mode_flag != 0) {
            if (((u32)b << 1) & 1U) { sipak_send_request_msg(b); }
            if (sram_write_and_verify() != 0) {
                do { g_saveui_pak_io_result = 0xB; } while (0);
            } else {
                g_saveui_pak_io_result = 0;
            }
        } else {
            g_saveui_pak_io_result = 0;
        }
        osSendMesg(g_saveui_fileio_reply_mq_ptr, 0, 0);
        return g_saveui_pak_io_result;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    osRecvMesg(&g_saveui_reply_mesg_queue, 0, 1);
    return g_saveui_pak_io_result;
}
