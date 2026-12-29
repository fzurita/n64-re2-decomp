/* Merged Pure-C TU: ovl07/ovl07_mod_02 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 id;
    u8 qty;
    u8 f02;
    u8 pad;
} Slot;
typedef struct {
    u8 pad0[0x18539];
    u8 f18539;
    u8 pad1853A[0x19A3C - 0x1853A];
    u32 f19A3C;
    u8 pad19A40[0x19A4A - 0x19A40];
    u8 f19A4A;
    u8 pad19A4B[0x19A5C - 0x19A4B];
    s32 f19A5C;
    u8 pad19A60[0x19A88 - 0x19A60];
    u8 f19A88;
    u8 pad19A89[0x19AA8 - 0x19A89];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19AE6 - 0x19AB4];
    s16 f19AE6;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 f19C72;
    u8 pad19C74[0x19D34 - 0x19C74];
    s16 f19D34;
    u8 f19D36;
    u8 pad19D37[0x21480 - 0x19D37];
    s32 f21480;
    s32 f21484;
    u8 f21488;
    u8 f21489;
    u8 f2148A;
    u8 f2148B;
    u8 f2148C;
    u8 f2148D;
    u8 f2148E;
    u8 f2148F;
    s16 f21490;
    u16 f21492;
    s32 f21494;
    u8 pad21498[2];
    s16 f2149A;
    u16 f2149C;
    s16 f2149E;
    u16 f214A0;
    u8 pad214A2[6];
    s32 f214A8;
    u8 pad214AC[0x215F8 - 0x214AC];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
    u8 pad215FE[6];
    s16 f21604;
    u8 pad21606[0x21808 - 0x21606];
    s32 f21808;
    s32 f2180C;
    u8 pad21810[0x21844 - 0x21810];
    Slot inv[16];
    u8 pad21884[0x2195E - 0x21884];
    u8 f2195E;
    u8 f2195F;
    s16 f21960;
    u8 f21962;
} GameState;
typedef struct {
    u8 pad0[0x1C];
    u16 f1C;
    u8 pad1E[2];
    u16 f20;
    u8 pad22[0x388 - 0x22];
    s32 f388;
    s32 f38C;
    u8 pad390[0x4DE - 0x390];
    u8 f4DE;
} Ovl07Dat;
typedef struct {
    u8 data[0x6EC];
} Copy6EC;
typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x11];
    u32 f19A5C;
    u8 pad19A60[0x7820];
    union {
        Copy6EC block;
        struct {
            u8 pad00[0x6E2];
            u8 f21962;
            u8 f21963[8];
            u8 f2196B;
        } s;
    } u;
} GState;
typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} Entry;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Entry07;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x200];
        s32 f200;
    } s18000;
} GameState_u1;

extern u8 g_pad_control_scheme;
extern s32 g_lcg_rng_seed;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern u8 g_ending_keep_files_flag;
extern u16 g_ending_unlock_flags;
extern Ovl07Dat g_ending_clear_data_snapshot;
extern s32 g_ending_snapshot_clear_flags;
extern s32 g_arena_room_scratch_buf;
extern s32 g_ending_scenario_tpl_load_ctx;
extern u16 k_ending_backdrop_img_ids[];
extern u8 g_ending_backdrop_loaded_flag;
extern s16 g_fade_channels;
extern s32 g_gfx_zbuf_addr;
extern u8 g_gfx_cur_fb_idx;
extern s32 k_ending_credits_pause_lines;
extern u16 *g_gfx_fb_addr_0;
extern u16 *g_gfx_fb_addr_1;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;

extern s32 osGetCount(void);
extern void bitflag_set(void *, s32);
extern s32 bitflag_test(void *, s32);
extern void statcore_init_player_inventory(void);
extern void statcore_init_session_flags(void);
extern void main_queue_bg_image(u16);
extern void fade_set_bg_clear_mode(s32, s32);
extern s32 gfx_clear_framebuffers(s32);
void ending_load_scenario_template(void);

static inline s32 rand_1_15(void) {
    s32 r;
    f32 f, a, frac;

    g_lcg_rng_seed = g_lcg_rng_seed * 0x41C64E6D + 0x3039;
    r = (g_lcg_rng_seed >> 16) & 0x7FFF;
    f = (f32)((((f64)(r % 32767) / 32767.0) * 14.0) + 1.0);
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
    extern GameState g_game_state;

    u8 tab[5] = { 15, 16, 15, 16, 17 };
    GameState *g = &g_game_state;
    s32 idx;

    if (g->f19A3C & 8) {
        g->f19A4A = 4;
    } else if (g->f19A5C & 0x40000000) {
        g->f19A4A = 1;
        if (g->f19A5C < 0) {
            g->f19A4A = 3;
        }
    } else {
        g->f19A4A = 0;
        if (g->f19A5C < 0) {
            g->f19A4A = 2;
        }
    }

    if (g->f21962 & 0xF0) {
        u8 prev;
        s32 val;

        g_lcg_rng_seed = osGetCount();
        prev = g->f21962 >> 4;
        val = rand_1_15();
        while (1) {
            if (prev != (u8)val) {
                break;
            }
            val = rand_1_15();
        }
        g->f21962 = (g->f21962 & 0xF) | (val << 4);
    }

    ending_load_scenario_template();

    if (g_game_state.f19A3C & 8) {
        g->f215F8 = 2;
        g->f215FA = 4;
        g->f215FC = 3;
        g->f19AA8 = -0x1CFF;
        g->f19AB0 = -0x5FAC;
        g->f19AAC = 0;
        g->f19AE6 = 0x800;
        if (g_game_state.f19A3C & 1) {
            g->f19A88 = 0xD;
            g->f2148A = 0xD;
            g->f21604 = 0x190;
            g->f2149A = 0x190;
            g->f19C72 = 0x190;
            g->f21960 = 0x190;
        } else {
            g->f19A88 = 0xC;
            g->f2148A = 0xC;
            g->f21604 = 0xC8;
            g->f2149A = 0xC8;
            g->f19C72 = 0xC8;
            g->f21960 = 0xC8;
        }
    } else {
        if (g_game_state.f19A5C & 0x40000000) {
            g->f215FA = 4;
            g->f215F8 = 0;
            g->f215FC = 0;
            g->f19AA8 = -0x4600;
            g->f19AB0 = -0x54DA;
            g->f19AAC = 0;
            g->f19AE6 = 0x190;
        } else {
            g->f215F8 = 0;
            g->f215FA = 0;
            g->f215FC = 0;
            g->f19AA8 = 0x4972;
            g->f19AB0 = -0xC5C;
            g->f19AAC = 0;
            g->f19AE6 = 0x800;
        }
        g->f19A88 = 0;
        g->f2148A = 0;
        if (g_game_state.f19A5C < 0) {
            g->f19A88 = 1;
            g->f2148A = 1;
        }
        g->f21604 = 0xC8;
        g->f2149A = 0xC8;
        g->f19C72 = 0xC8;
        g->f21960 = 0xC8;
        g->f2195F = 0;
    }

    g_ending_keep_files_flag = 1;
    statcore_init_player_inventory();
    statcore_init_session_flags();
    g_ending_keep_files_flag = 0;

    g->f21480 = 0;
    g->f21488 = 8;
    g->f21489 = g->f18539;
    g->f2148B = tab[g_game_state.f19A4A];
    g->f2148C = g_snd_se_master_vol;
    g->f2148D = g_snd_bgm_master_vol;
    g->f2148E = g_pad_control_scheme;
    g->f2148F = 0;
    g->f19D36 = 0;
    g->f21490 = 0;
    g->f19D34 = 0;
    g->f21492 = g_ending_clear_data_snapshot.f20;
    {
        s32 mask = g->f19A5C & 0xC4000000;
        g->f21494 = mask;
        g->f19A5C = mask;
    }

    if (g_game_state.f19A3C & 8) {
        bitflag_set(&g->f19A5C, 6);
        bitflag_set(&g->f21494, 6);
    }
    if (g_game_state.f19A3C & 1) {
        bitflag_set(&g->f19A5C, 6);
        bitflag_set(&g->f21494, 6);
    }

    g->f2149E = 0;
    g->f214A0 = 0xFFFF;

    if (!(g_game_state.f19A3C & 8)) {
        g->f2149C = g_ending_clear_data_snapshot.f1C;
        if (g_game_state.f19A5C & 0x40000000) {
            g->f21484 = 0;
            g->f2195E = g_ending_clear_data_snapshot.f4DE;
            g->f21808 = g_ending_clear_data_snapshot.f388;
            g->f2180C = g_ending_clear_data_snapshot.f38C;
        } else {
            g->f21484 = 0;
            g->f2195E = g_ending_clear_data_snapshot.f4DE + 1;
            if (bitflag_test(&g_ending_clear_data_snapshot.f388, 0x14) != 0) {
                bitflag_set(&g->f21808, 0x14);
            }
            if (bitflag_test(&g_ending_clear_data_snapshot.f388, 0x13) != 0) {
                bitflag_set(&g->f21808, 0x13);
            }
        }
        idx = 2;
        g->f214A8 = g_ending_snapshot_clear_flags & 1;
        if (g_ending_unlock_flags & 0x10) {
            g->inv[idx].id = 0xF;
            g->inv[idx].qty = 0xFF;
            g->inv[idx].f02 = 1;
            idx++;
        }
        if (g_ending_unlock_flags & 0x20) {
            g->inv[idx].id = 0x11;
            g->inv[idx].qty = 0xFF;
            g->inv[idx].f02 = 1;
            idx++;
        }
        if (g_ending_unlock_flags & 0x40) {
            bitflag_set(&g->f214A8, 0x12);
            g->inv[idx].id = 0x12;
            g->inv[idx].qty = 1;
            g->inv[idx].f02 = 1;
        }
    }
}

void ending_load_scenario_template(void) {
    extern GState g_game_state;

    extern void rom_archive_load_entry(s32, void *, s32, void *);

    u8 saved_arr[9];
    u8 saved_62;
    s32 i;
    Copy6EC *buf;
    GState *g = &g_game_state;

    buf = (Copy6EC *)((g_arena_room_scratch_buf + 7) & ~7);
    g->f18284 = g_arena_room_scratch_buf;
    rom_archive_load_entry(0x1F94, buf, 0, &g_ending_scenario_tpl_load_ctx);

    buf = &buf[g->f19A4A];
    saved_62 = g->u.s.f21962;
    for (i = 0; i < 8; i++) {
        saved_arr[i] = g_game_state.u.s.f21963[i];
    }
    saved_arr[8] = g_game_state.u.s.f2196B;

    g->u.block = *buf;

    g_game_state.u.s.f21962 = saved_62;
    if (g_game_state.f19A5C & 0x40000000) {
        for (i = 0; i < 8; i++) {
            g_game_state.u.s.f21963[i] = saved_arr[i];
        }
        g_game_state.u.s.f2196B = saved_arr[8];
    } else {
        g_game_state.u.s.f2196B = 0xFF;
    }
}

void ending_load_backdrop(u8 arg0) {
    s32 s0;
    main_queue_bg_image(k_ending_backdrop_img_ids[arg0]);
    if (s0 == -1) {
        g_ending_backdrop_loaded_flag |= 1;
    }
}

s32 ending_set_fade_level(s32 arg0, s32 arg1) {
    s16 *temp_v0;

    temp_v0 = (s16 *)((unsigned char *)&g_fade_channels + (arg0 * 0x2C));
    *temp_v0 = (s16) arg1;
    return (s32) temp_v0;
}

void ending_credits_unpack_1bpp_line(u16 **arg0, u8 **arg1) {
    u16 *dst = *arg0;
    u8 *src = *arg1;
    u32 i;
    u32 j;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = ((src[i] >> j) & 1) ? 0xFFFF : 1;
        }
    }
    src += 40;
    *arg1 = src;
    *arg0 = dst;
}

void ending_credits_unpack_rgb_line(s16 **arg0, u8 **arg1) {
    s16 *var_t0;
    u32 var_t1;
    u8 *var_a3;
    u8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;
    void *var_a2;

    var_t1 = 0;
    var_a3 = *arg1;
    var_t0 = *arg0;
    var_a2 = var_a3 + 1;
    do {
        u32 b = (*(u8 *)((s8 *)(var_a2) + (1))) >> 3;
        u32 g = (*(u8 *)(var_a2)) >> 3;
        u32 r = (*var_a3) >> 3;
        var_a2 += 3;
        var_a3 += 3;
        var_t1 += 1;
        *var_t0 = ((b << 1) + (g << 6) + (r << 0xB)) | 1;
        var_t0 += 1;
    } while (var_t1 < 0x140U);
    *arg0 = var_t0;
    *arg1 = var_a3;
}

void ending_credits_clear_line(s16 **arg0) {
    s16 *var_v1;
    u32 var_a1;

    var_v1 = *arg0;
    var_a1 = 0;
    do {
        *var_v1 = 0;
        var_a1 += 1;
        var_v1 += 1;
    } while (var_a1 < 0x140U);
    *arg0 = var_v1;
}

u32 ending_credits_get_line_type(u32 arg0) {
    extern Entry k_ending_credits_chunks[];
    extern u32 g_ending_credits_loaded_chunk;
    extern s32 g_ending_credits_chunk_buf;

    extern void rom_archive_load_entry(s32, s32, s32, s32);

    u32 i;
    u32 acc;

    acc = 0;
    for (i = 0; i < 9; i++) {
        if (arg0 >= acc && arg0 < acc + k_ending_credits_chunks[i].f4) {
            if (g_ending_credits_loaded_chunk != i) {
                s32 type = k_ending_credits_chunks[i].f8;
                s32 c2;
                do { c2 = 2; } while (0);
                if (type != c2) {
                    s32 dst = g_gfx_zbuf_addr;
                    s32 *p;
                    if (type != 0) {
                        dst += 0x17700;
                    }
                    do { p = &g_ending_credits_chunk_buf; } while (0);
                    *p = dst;
                    rom_archive_load_entry(k_ending_credits_chunks[i].f0, g_ending_credits_chunk_buf, 0, 0);
                    g_ending_credits_loaded_chunk = i;
                }
            }
            return k_ending_credits_chunks[i].f8;
        }
        acc += k_ending_credits_chunks[i].f4;
    }
    return -1;
}

void ending_credits_hold_frames(s32 arg0) {
    extern s32 task_sleep();

    s32 var_s0;
    s32 temp_s1;
    var_s0 = arg0 - 1;
    temp_s1 = (g_gfx_cur_fb_idx == 0);
    while (var_s0 != 0) {
        g_gfx_cur_fb_idx = temp_s1;
        task_sleep(1);
        var_s0 -= 1;
    }
}

void ending_credits_check_pause(s32 arg0) {
    u32 var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = (void *)((s32)&k_ending_credits_pause_lines);
    do {
        var_s1 += 1;
        if (arg0 == (*(s32 *)(var_s0))) {
            ending_credits_hold_frames((*(s32 *)((s8 *)(var_s0) + (4))));
        }
        var_s0 += 8;
    } while (var_s1 < 3U);
}

void ending_run_credits_scroll(void) {
    extern void task_sleep(s32);
    extern GameState_u1 g_game_state;
    extern Entry07 k_ending_credits_chunks[];
    extern s32 g_ending_credits_loaded_chunk;
    extern u8 g_ending_credits_chunk_buf[];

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
    for (i = 0; i < 9; i++) {
        total += k_ending_credits_chunks[i].f4;
    }
    i = 0;
    while (1) {
        if (i < total) {
        if (g_gfx_cur_fb_idx == 0) {
            src = g_gfx_fb_addr_0;
        } else {
            src = g_gfx_fb_addr_1;
        }
        if (g_gfx_cur_fb_idx == 0) {
            dst = g_gfx_fb_addr_1;
        } else {
            dst = g_gfx_fb_addr_0;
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
        case 0:
            ending_credits_unpack_1bpp_line(&line_ptr, g_ending_credits_chunk_buf);
            break;
        case 1:
            ending_credits_unpack_rgb_line(&line_ptr, g_ending_credits_chunk_buf);
            break;
        case 2:
            ending_credits_clear_line(&line_ptr);
            break;
        }
        task_sleep(1);
        ending_credits_check_pause(i);
        i++;
        } else {
            break;
        }
    }
    g_game_state.s18000.f200 = gfx_clear_framebuffers(g_game_state.s18000.f200);
    task_sleep(1);
}
