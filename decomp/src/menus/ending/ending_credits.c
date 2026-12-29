/* menus/ending/ending_credits.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ENDING_LCG_MULT             0x41C64E6D
#define ENDING_LCG_ADD              0x3039
#define ENDING_LCG_MOD              32767
#define ENDING_LCG_MOD_D            32767.0
#define ENDING_RAND_SPAN_D          14.0
#define ENDING_COSTUME_LEON_A       15
#define ENDING_COSTUME_CLAIRE_A     16
#define ENDING_COSTUME_EXTRA        17
#define ENDING_SYS_FLAG_TOFU        1
#define ENDING_SYS_FLAG_EXTRA       8
#define ENDING_SCEN_FLAG_B_SIDE     0x40000000
#define ENDING_SCEN_FLAG_CARRY_MASK 0xC4000000
#define ENDING_SCEN_BIT_EXTRA       6
#define ENDING_RAND_SEED_HI_MASK    0xF0
#define ENDING_EXTRA_START_X        (-0x1CFF)
#define ENDING_EXTRA_START_Z        (-0x5FAC)
#define ENDING_SCEN_B_START_X       (-0x4600)
#define ENDING_SCEN_B_START_Z       (-0x54DA)
#define ENDING_SCEN_B_START_ROT     0x190
#define ENDING_SCEN_A_START_X       0x4972
#define ENDING_SCEN_A_START_Z       (-0xC5C)
#define ENDING_CHAR_HUNK            0x0C
#define ENDING_CHAR_TOFU            0x0D
#define ENDING_HP_NORMAL            0xC8
#define ENDING_HP_TOFU              0x190
#define ENDING_ZAP_BIT_13           0x13
#define ENDING_ZAP_BIT_14           0x14
#define ENDING_UNLOCK_SMG           0x10
#define ENDING_UNLOCK_ROCKET        0x20
#define ENDING_UNLOCK_GATLING       0x40
#define ENDING_UNLOCK_BIT_GATLING   0x12
#define ENDING_TPL_ARCHIVE_ID       0x1F94
#define ENDING_DMA_ALIGN_MASK       (~7)
#define CREDITS_1BPP_ROW_BYTES      40
#define CREDITS_LINE_PIXELS_U       0x140U
#define CREDITS_RGB5551_WHITE       0xFFFF
#define CREDITS_RGB5551_R_SHIFT     11
#define CREDITS_CHUNK_COUNT         9
#define CREDITS_RGB_ZBUF_OFFSET     0x17700
#define CREDITS_PAUSE_COUNT         3U

typedef struct {
    u8 id;
    u8 qty;
    u8 part_id;
    u8 pad;
} Slot;
typedef struct {
    u8 pad0[0x18539];
    u8 sound_mode;
    u8 pad1853A[0x19A3C - 0x1853A];
    u32 sys_flags;
    u8 pad19A40[0x19A4A - 0x19A40];
    u8 scenario_slot;
    u8 pad19A4B[0x19A5C - 0x19A4B];
    s32 scenario_flags;
    u8 pad19A60[0x19A88 - 0x19A60];
    u8 player_char_id;
    u8 pad19A89[0x19AA8 - 0x19A89];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19AE6 - 0x19AB4];
    s16 player_rot_y;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 player_hp;
    u8 pad19C74[0x19D34 - 0x19C74];
    s16 active_em_count;
    u8 room_em_flag;
    u8 pad19D37[0x21480 - 0x19D37];
    s32 play_time;
    s32 save_count;
    u8 inv_slot_count;
    u8 saved_sound_mode;
    u8 saved_char_id;
    u8 saved_costume_id;
    u8 saved_se_vol;
    u8 saved_bgm_vol;
    u8 saved_ctrl_scheme;
    u8 saved_extra_flag;
    s16 saved_ink_ribbons;
    u16 saved_clear_count;
    s32 saved_scenario_flags;
    u8 pad21498[2];
    s16 saved_max_hp;
    u16 saved_rank_flags;
    s16 saved_equip_slot;
    u16 saved_partner_id;
    u8 pad214A2[6];
    s32 saved_unlock_flags;
    u8 pad214AC[0x215F8 - 0x214AC];
    s16 stage_id;
    s16 room_id;
    s16 cut_id;
    u8 pad215FE[6];
    s16 player_max_hp;
    u8 pad21606[0x21808 - 0x21606];
    s32 zapping_flags;
    s32 zapping_flags2;
    u8 pad21810[0x21844 - 0x21810];
    Slot inv[16];
    u8 pad21884[0x2195E - 0x21884];
    u8 clear_scenario_num;
    u8 clear_sub_flag;
    s16 saved_hp;
    u8 randomizer_seed;
} GameState;
typedef struct {
    u8 pad0[0x1C];
    u16 rank_flags;
    u8 pad1E[2];
    u16 clear_count;
    u8 pad22[0x388 - 0x22];
    s32 zapping_flags;
    s32 zapping_flags2;
    u8 pad390[0x4DE - 0x390];
    u8 clear_scenario_num;
} EndingClearSnapshot;
typedef struct {
    u8 data[0x6EC];
} Copy6EC;
typedef struct {
    u8 pad00[0x18284];
    s32 scratch_buf_ptr;
    u8 pad18288[0x17C2];
    u8 scenario_slot;
    u8 pad19A4B[0x11];
    u32 scenario_flags;
    u8 pad19A60[0x7820];
    union {
        Copy6EC block;
        struct {
            u8 pad00[0x6E2];
            u8 randomizer_seed;
            u8 scenario_carry[8];
            u8 scenario_carry_end;
        } s;
    } u;
} EndingTemplateGameState;
typedef enum CreditsLineType {
    CREDITS_LINE_1BPP  = 0,
    CREDITS_LINE_RGB   = 1,
    CREDITS_LINE_BLANK = 2
} CreditsLineType;

typedef struct {
    s32 rom_entry_id;
    u32 line_count;
    s32 line_type;
} CreditsChunkDesc;
typedef struct {
    u32 rom_entry_id;
    u32 line_count;
    u32 line_type;
} CreditsScrollChunk;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    s32 target_line;
    s32 hold_frames;
} CreditsPauseEntry;
typedef struct {
    s16 level;
    u8 pad02[0x2A];
} EndingFadeChannel;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x200];
        s32 fb_clear_arg;
    } s18000;
} CreditsClearGameState;

extern u8 g_pad_control_scheme;
extern s32 g_lcg_rng_seed;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern u8 g_ending_keep_files_flag;
extern u16 g_ending_unlock_flags;
extern EndingClearSnapshot g_ending_clear_data_snapshot;
extern s32 g_ending_snapshot_clear_flags;
extern s32 g_arena_room_scratch_buf;
extern s32 g_ending_scenario_tpl_load_ctx;
extern u16 k_ending_backdrop_img_ids[];
extern u8 g_ending_backdrop_loaded_flag;
extern EndingFadeChannel g_fade_channels[];
extern s32 g_gfx_zbuf_addr;
extern u8 g_gfx_cur_fb_idx;
extern CreditsPauseEntry k_ending_credits_pause_lines[];
extern F5_PTR_CELL(u16) g_gfx_fb_addr_0;
extern F5_PTR_CELL(u16) g_gfx_fb_addr_1;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;
extern u8 g_game_state[];
extern CreditsChunkDesc k_ending_credits_chunks[];
extern u32 g_ending_credits_loaded_chunk;
extern s32 g_ending_credits_chunk_buf;

extern s32 osGetCount(void);
extern void bitflag_set(void *, s32);
extern s32 bitflag_test(void *, s32);
extern void statcore_init_player_inventory(void);
extern void statcore_init_session_flags(void);
extern void main_queue_bg_image(u16);
extern void fade_set_bg_clear_mode(s32, s32);
extern void *gfx_clear_framebuffers(void *);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void task_sleep(s32);
void ending_load_scenario_template(void);

static inline s32 rand_1_15(void) {
    s32 r;
    f32 f, a, frac;

    g_lcg_rng_seed = g_lcg_rng_seed * ENDING_LCG_MULT + ENDING_LCG_ADD;
    r = (g_lcg_rng_seed >> 16) & S16_MAX_VAL;
    f = (f32)((((f64)(r % ENDING_LCG_MOD) / ENDING_LCG_MOD_D) * ENDING_RAND_SPAN_D) + 1.0);
    a = f < 0.0f ? -f : f;
    frac = a;
    frac = frac - (f32)(s32)frac;
    if ((f64)frac > 0.5) {
        if ((f64)f > 0.0) {
            f = (f32)((f64)f + (1.0 - (f64)frac));
        } else {
            f = f - frac;
        }
    } else {
        if ((f64)f >= 0.0) {
            f = f - frac;
        } else {
            f = (f32)((f64)f - (1.0 - (f64)frac));
        }
    }
    return (s32)f;
}

void ending_prep_next_scenario_save(void) {
    u8 tab[5] = {
        ENDING_COSTUME_LEON_A, ENDING_COSTUME_CLAIRE_A,
        ENDING_COSTUME_LEON_A, ENDING_COSTUME_CLAIRE_A,
        ENDING_COSTUME_EXTRA
    };
    GameState *g = (GameState *)g_game_state;
    s32 idx;

    if (g->sys_flags & ENDING_SYS_FLAG_EXTRA) {
        g->scenario_slot = 4;
    } else if (g->scenario_flags & ENDING_SCEN_FLAG_B_SIDE) {
        g->scenario_slot = 1;
        if (g->scenario_flags < 0) {
            g->scenario_slot = 3;
        }
    } else {
        g->scenario_slot = 0;
        if (g->scenario_flags < 0) {
            g->scenario_slot = 2;
        }
    }

    if (g->randomizer_seed & ENDING_RAND_SEED_HI_MASK) {
        u8 prev;
        s32 val;

        g_lcg_rng_seed = osGetCount();
        prev = g->randomizer_seed >> 4;
        val = rand_1_15();
        while (1) {
            if (prev != (u8)val) {
                break;
            }
            val = rand_1_15();
        }
        g->randomizer_seed = (g->randomizer_seed & BIT_MASK_4) | (val << 4);
    }

    ending_load_scenario_template();

    if (((GameState *)g_game_state)->sys_flags & ENDING_SYS_FLAG_EXTRA) {
        g->stage_id = 2;
        g->room_id = 4;
        g->cut_id = 3;
        g->player_pos_x = ENDING_EXTRA_START_X;
        g->player_pos_z = ENDING_EXTRA_START_Z;
        g->player_pos_y = 0;
        g->player_rot_y = ANGLE_180;
        if (((GameState *)g_game_state)->sys_flags & ENDING_SYS_FLAG_TOFU) {
            g->player_char_id = ENDING_CHAR_TOFU;
            g->saved_char_id = ENDING_CHAR_TOFU;
            g->player_max_hp = ENDING_HP_TOFU;
            g->saved_max_hp = ENDING_HP_TOFU;
            g->player_hp = ENDING_HP_TOFU;
            g->saved_hp = ENDING_HP_TOFU;
        } else {
            g->player_char_id = ENDING_CHAR_HUNK;
            g->saved_char_id = ENDING_CHAR_HUNK;
            g->player_max_hp = ENDING_HP_NORMAL;
            g->saved_max_hp = ENDING_HP_NORMAL;
            g->player_hp = ENDING_HP_NORMAL;
            g->saved_hp = ENDING_HP_NORMAL;
        }
    } else {
        if (((GameState *)g_game_state)->scenario_flags & ENDING_SCEN_FLAG_B_SIDE) {
            g->room_id = 4;
            g->stage_id = 0;
            g->cut_id = 0;
            g->player_pos_x = ENDING_SCEN_B_START_X;
            g->player_pos_z = ENDING_SCEN_B_START_Z;
            g->player_pos_y = 0;
            g->player_rot_y = ENDING_SCEN_B_START_ROT;
        } else {
            g->stage_id = 0;
            g->room_id = 0;
            g->cut_id = 0;
            g->player_pos_x = ENDING_SCEN_A_START_X;
            g->player_pos_z = ENDING_SCEN_A_START_Z;
            g->player_pos_y = 0;
            g->player_rot_y = ANGLE_180;
        }
        g->player_char_id = PL_CHAR_LEON;
        g->saved_char_id = PL_CHAR_LEON;
        if (((GameState *)g_game_state)->scenario_flags < 0) {
            g->player_char_id = PL_CHAR_CLAIRE;
            g->saved_char_id = PL_CHAR_CLAIRE;
        }
        g->player_max_hp = ENDING_HP_NORMAL;
        g->saved_max_hp = ENDING_HP_NORMAL;
        g->player_hp = ENDING_HP_NORMAL;
        g->saved_hp = ENDING_HP_NORMAL;
        g->clear_sub_flag = 0;
    }

    g_ending_keep_files_flag = 1;
    statcore_init_player_inventory();
    statcore_init_session_flags();
    g_ending_keep_files_flag = 0;

    g->play_time = 0;
    g->inv_slot_count = 8;
    g->saved_sound_mode = g->sound_mode;
    g->saved_costume_id = tab[((GameState *)g_game_state)->scenario_slot];
    g->saved_se_vol = g_snd_se_master_vol;
    g->saved_bgm_vol = g_snd_bgm_master_vol;
    g->saved_ctrl_scheme = g_pad_control_scheme;
    g->saved_extra_flag = 0;
    g->room_em_flag = 0;
    g->saved_ink_ribbons = 0;
    g->active_em_count = 0;
    g->saved_clear_count = g_ending_clear_data_snapshot.clear_count;
    {
        s32 mask = g->scenario_flags & ENDING_SCEN_FLAG_CARRY_MASK;
        g->saved_scenario_flags = mask;
        g->scenario_flags = mask;
    }

    if (((GameState *)g_game_state)->sys_flags & ENDING_SYS_FLAG_EXTRA) {
        bitflag_set(&g->scenario_flags, ENDING_SCEN_BIT_EXTRA);
        bitflag_set(&g->saved_scenario_flags, ENDING_SCEN_BIT_EXTRA);
    }
    if (((GameState *)g_game_state)->sys_flags & ENDING_SYS_FLAG_TOFU) {
        bitflag_set(&g->scenario_flags, ENDING_SCEN_BIT_EXTRA);
        bitflag_set(&g->saved_scenario_flags, ENDING_SCEN_BIT_EXTRA);
    }

    g->saved_equip_slot = 0;
    g->saved_partner_id = INVALID_IDX_U16;

    if (!(((GameState *)g_game_state)->sys_flags & ENDING_SYS_FLAG_EXTRA)) {
        g->saved_rank_flags = g_ending_clear_data_snapshot.rank_flags;
        if (((GameState *)g_game_state)->scenario_flags & ENDING_SCEN_FLAG_B_SIDE) {
            g->save_count = 0;
            g->clear_scenario_num = g_ending_clear_data_snapshot.clear_scenario_num;
            g->zapping_flags = g_ending_clear_data_snapshot.zapping_flags;
            g->zapping_flags2 = g_ending_clear_data_snapshot.zapping_flags2;
        } else {
            g->save_count = 0;
            g->clear_scenario_num = g_ending_clear_data_snapshot.clear_scenario_num + 1;
            if (bitflag_test(&g_ending_clear_data_snapshot.zapping_flags, ENDING_ZAP_BIT_14) != 0) {
                bitflag_set(&g->zapping_flags, ENDING_ZAP_BIT_14);
            }
            if (bitflag_test(&g_ending_clear_data_snapshot.zapping_flags, ENDING_ZAP_BIT_13) != 0) {
                bitflag_set(&g->zapping_flags, ENDING_ZAP_BIT_13);
            }
        }
        idx = 2;
        g->saved_unlock_flags = g_ending_snapshot_clear_flags & 1;
        if (g_ending_unlock_flags & ENDING_UNLOCK_SMG) {
            g->inv[idx].id = WPN_SMG;
            g->inv[idx].qty = INVALID_IDX_U8;
            g->inv[idx].part_id = 1;
            idx++;
        }
        if (g_ending_unlock_flags & ENDING_UNLOCK_ROCKET) {
            g->inv[idx].id = WPN_ROCKET_LAUNCHER;
            g->inv[idx].qty = INVALID_IDX_U8;
            g->inv[idx].part_id = 1;
            idx++;
        }
        if (g_ending_unlock_flags & ENDING_UNLOCK_GATLING) {
            bitflag_set(&g->saved_unlock_flags, ENDING_UNLOCK_BIT_GATLING);
            g->inv[idx].id = WPN_GATLING_GUN;
            g->inv[idx].qty = 1;
            g->inv[idx].part_id = 1;
        }
    }
}

void ending_load_scenario_template(void) {
    u8 saved_arr[9];
    u8 saved_62;
    s32 i;
    Copy6EC *buf;
    EndingTemplateGameState *g = (EndingTemplateGameState *)g_game_state;

    buf = F5_PTR(Copy6EC, (g_arena_room_scratch_buf + 7) & ENDING_DMA_ALIGN_MASK);
    g->scratch_buf_ptr = g_arena_room_scratch_buf;
    rom_archive_load_entry(ENDING_TPL_ARCHIVE_ID, buf, 0, &g_ending_scenario_tpl_load_ctx);

    buf = &buf[g->scenario_slot];
    saved_62 = g->u.s.randomizer_seed;
    for (i = 0; i < 8; i++) {
        saved_arr[i] = ((EndingTemplateGameState *)g_game_state)->u.s.scenario_carry[i];
    }
    saved_arr[8] = ((EndingTemplateGameState *)g_game_state)->u.s.scenario_carry_end;

    g->u.block = *buf;

    ((EndingTemplateGameState *)g_game_state)->u.s.randomizer_seed = saved_62;
    if (((EndingTemplateGameState *)g_game_state)->scenario_flags & ENDING_SCEN_FLAG_B_SIDE) {
        for (i = 0; i < 8; i++) {
            ((EndingTemplateGameState *)g_game_state)->u.s.scenario_carry[i] = saved_arr[i];
        }
        ((EndingTemplateGameState *)g_game_state)->u.s.scenario_carry_end = saved_arr[8];
    } else {
        ((EndingTemplateGameState *)g_game_state)->u.s.scenario_carry_end = INVALID_IDX_U8;
    }
}

void ending_load_backdrop(u8 backdrop_idx) {
    s32 s0;
    main_queue_bg_image(k_ending_backdrop_img_ids[backdrop_idx]);
    if (s0 == -1) {
        g_ending_backdrop_loaded_flag |= 1;
    }
}

void ending_set_fade_level(s32 chan_idx, s32 level, s32 unused_a, s32 unused_b) {
    s32 ofs;

    ofs = chan_idx * (s32)sizeof(EndingFadeChannel);
    ((EndingFadeChannel *)(ofs + (u8 *)g_fade_channels))->level = (s16)level;
}

void ending_credits_unpack_1bpp_line(u16 **dst_ptr, u8 **src_ptr) {
    u16 *dst = *dst_ptr;
    u8 *src = *src_ptr;
    u32 i;
    u32 j;

    for (i = 0; i < CREDITS_1BPP_ROW_BYTES; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = ((src[i] >> j) & 1) ? CREDITS_RGB5551_WHITE : 1;
        }
    }
    src += CREDITS_1BPP_ROW_BYTES;
    *src_ptr = src;
    *dst_ptr = dst;
}

void ending_credits_unpack_rgb_line(s16 **dst_ptr, u8 **src_ptr) {
    s16 *dst;
    u32 col;
    u8 *src;
    u8 unused_r;
    u8 unused_g;
    u8 unused_b;
    u8 *src_gb;

    col = 0;
    src = *src_ptr;
    dst = *dst_ptr;
    src_gb = src + 1;
    do {
        u32 b = src_gb[1] >> 3;
        u32 g = src_gb[0] >> 3;
        u32 r = (*src) >> 3;
        src_gb += 3;
        src += 3;
        col += 1;
        *dst = ((b << 1) + (g << 6) + (r << CREDITS_RGB5551_R_SHIFT)) | 1;
        dst += 1;
    } while (col < CREDITS_LINE_PIXELS_U);
    *dst_ptr = dst;
    *src_ptr = src;
}

void ending_credits_clear_line(s16 **dst_ptr) {
    s16 *dst;
    u32 col;

    dst = *dst_ptr;
    col = 0;
    do {
        *dst = 0;
        col += 1;
        dst += 1;
    } while (col < CREDITS_LINE_PIXELS_U);
    *dst_ptr = dst;
}

u32 ending_credits_get_line_type(u32 line_idx) {
    u32 i;
    u32 acc;

    acc = 0;
    for (i = 0; i < CREDITS_CHUNK_COUNT; i++) {
        if (line_idx >= acc && line_idx < acc + k_ending_credits_chunks[i].line_count) {
            if (g_ending_credits_loaded_chunk != i) {
                s32 type = k_ending_credits_chunks[i].line_type;
                s32 c2;
                do { c2 = CREDITS_LINE_BLANK; } while (0);
                if (type != c2) {
                    s32 dst = g_gfx_zbuf_addr;
                    s32 *p;
                    if (type != CREDITS_LINE_1BPP) {
                        dst += CREDITS_RGB_ZBUF_OFFSET;
                    }
                    do { p = &g_ending_credits_chunk_buf; } while (0);
                    *p = dst;
                    rom_archive_load_entry(k_ending_credits_chunks[i].rom_entry_id, F5_PTR(void, g_ending_credits_chunk_buf), 0, 0);
                    g_ending_credits_loaded_chunk = i;
                }
            }
            return k_ending_credits_chunks[i].line_type;
        }
        acc += k_ending_credits_chunks[i].line_count;
    }
    return -1;
}

void ending_credits_hold_frames(s32 frame_cnt) {
    s32 rem_frames;
    s32 next_fb_idx;
    rem_frames = frame_cnt - 1;
    next_fb_idx = (g_gfx_cur_fb_idx == 0);
    while (rem_frames != 0) {
        g_gfx_cur_fb_idx = next_fb_idx;
        task_sleep(1);
        rem_frames -= 1;
    }
}

void ending_credits_check_pause(s32 line_idx) {
    u32 idx;
    CreditsPauseEntry *entry;

    idx = 0;
    entry = k_ending_credits_pause_lines;
    do {
        idx += 1;
        if (line_idx == entry->target_line) {
            ending_credits_hold_frames(entry->hold_frames);
        }
        entry += 1;
    } while (idx < CREDITS_PAUSE_COUNT);
}

void ending_run_credits_scroll(void) {
    u32 total;
    u32 i;
    u16 *src;
    u16 *dst;
    u64 *s;
    u64 *d;
    u32 j;
    u16 *line_ptr;

    g_ending_credits_loaded_chunk = -1;
    total = 0;
    fade_set_bg_clear_mode(1, 0);
    for (i = 0; i < CREDITS_CHUNK_COUNT; i++) {
        total += k_ending_credits_chunks[i].line_count;
    }
    i = 0;
    while (1) {
        if (i < total) {
        if (g_gfx_cur_fb_idx == 0) {
            src = F5_PTR_GET(g_gfx_fb_addr_0, u16);
        } else {
            src = F5_PTR_GET(g_gfx_fb_addr_1, u16);
        }
        if (g_gfx_cur_fb_idx == 0) {
            dst = F5_PTR_GET(g_gfx_fb_addr_1, u16);
        } else {
            dst = F5_PTR_GET(g_gfx_fb_addr_0, u16);
        }
        s = (u64 *)(src + g_n64_sched_vi_width);
        d = (u64 *)dst;
        for (j = 0; j < ((u32)(g_n64_sched_vi_width * (g_n64_sched_vi_height - 1)) >> 2); j += 4) {
            d[j + 0] = s[j + 0];
            d[j + 1] = s[j + 1];
            d[j + 2] = s[j + 2];
            d[j + 3] = s[j + 3];
        }
        line_ptr = dst + (g_n64_sched_vi_width * g_n64_sched_vi_height - g_n64_sched_vi_width);
        switch (ending_credits_get_line_type(i)) {
        case CREDITS_LINE_1BPP:
            ending_credits_unpack_1bpp_line(&line_ptr, (u8 **)&g_ending_credits_chunk_buf);
            break;
        case CREDITS_LINE_RGB:
            ending_credits_unpack_rgb_line((s16 **)&line_ptr, (u8 **)&g_ending_credits_chunk_buf);
            break;
        case CREDITS_LINE_BLANK:
            ending_credits_clear_line((s16 **)&line_ptr);
            break;
        }
        task_sleep(1);
        ending_credits_check_pause(i);
        i++;
        } else {
            break;
        }
    }
    ((CreditsClearGameState *)g_game_state)->s18000.fb_clear_arg = (s32)F5_PTR_ADDR(gfx_clear_framebuffers(F5_PTR(void, ((CreditsClearGameState *)g_game_state)->s18000.fb_clear_arg)));
    task_sleep(1);
}
