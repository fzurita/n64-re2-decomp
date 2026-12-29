/* Merged Pure-C TU: ovl01/game/ovl01_mod_090 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s8 f28;
    u8 pad29[0x13];
} S_ch;
typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[0xC];
    s8 f12;
    s8 f13;
    u8 pad14[6];
    s8 f1A;
    s8 f1B;
    s8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
} S_80119db8;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad[5];
} Ent75c9c;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
    s32 f7;
    s32 f8;
} Entry36;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} S_80119ecc;
typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    s16 f04;
    u8 pad06[0xC];
    s16 f12;
    u8 pad14[0x10];
} S75ef8;
typedef struct {
    s16 f00;
    s16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    u8 f28;
    u8 pad[0x13];
} S75f54;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} S_8011a294;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x215F8 - 0x19A60];
    s16 unk215F8;
} S_800c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    s32 f8;
} S_1827c;
typedef struct {
    u8 pad0[0x1827C];
    S_1827c *f_1827c;
    u8 pad1[0x17BC];
    u32 f_19a3c;
    u8 pad2[0x7BB8];
    s16 f_215f8;
    s16 f_215fa;
} S_800c76b0_u5;
typedef struct {
    u8 pad[0x20F6F];
    u8 f20f6f;
} S76480C76b0;
typedef struct {
    u8 pad[0x214AC];
    u16 arr[0x8E];
} S_800c76b0_u8;
typedef struct {
    u8 f0;
    u8 f1;
} BgmPair;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    u16 f6;
} SoundSlot;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0_u10;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
} S_800c76b0_u11;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3[5];
} S_119ee4;

extern s32 k_tag_snd_proj;
extern s32 k_tag_snd_pool;
extern s32 k_tag_snd_smpdir;
extern f32 g_snd_listener_pos;
extern f32 g_snd_listener_dir;
extern f32 g_snd_listener_heading;
extern s32 k_snd_listener_up_vec;
extern S_80119db8 g_bgm_studio_reverb_cfg;
extern s32 g_bgm_init_flag_0;
extern s32 g_bgm_init_flag_1;
extern u32 g_snd_musyx_proj_ptr;
extern s32 g_snd_musyx_samp_rom_addr;
extern u32 g_snd_musyx_sdir_ptr;
extern u32 g_snd_musyx_pool_ptr;
extern u32 g_bgm_musyx_arena_cursor;
extern u16 g_sebank_group_stack_top;
extern s32 g_sebank_3d_listener;
extern s32 g_bgm_main_active_flag;
extern u8 g_snd_room_reverb_amount;
extern s32 g_bgm_active_sub_flags;
extern u8 g_snd_bgm_fade_state;
extern u8 g_snd_bgm_fade_timer;
extern s32 g_snd_master_vol_lr;
extern s32 g_bgm_default_reverb_lr;
extern s32 g_bgm_default_pan_lr;
extern s32 g_bgm_default_voice_vol_lr;
extern Pair2 g_snd_sfx_chan_prios[24];
extern s32 g_snd_sfx_voice_handles[24];
extern u16 g_snd_door_edh_loaded_flag;
extern s32 k_tag_core_edh;
extern u16 k_bgm_pl_se_group_ids[];
extern s32 k_bgm_pl_se_sfx_table_ptrs[];
extern u16 k_bgm_pl_se_edh_rom_ids[];
extern s32 g_snd_edh_bank_player_ptr;
extern u8 k_tag_arms_edt[];
extern u16 k_bgm_wpn_se_group_ids[];
extern s32 k_bgm_wpn_se_sfx_table_ptrs[];
extern u16 k_bgm_wpn_se_edh_rom_ids[];
extern s32 *k_bgm_stage_voice_table_ptrs[];
extern volatile s32 g_bgm_stage_voice_ready_flag;
extern s32 g_bgm_stage_voice_table_ptr;
extern s32 *k_bgm_room_se_sfx_table_ptrs[];
extern s32 *k_bgm_room_se_sfx_table_extra_ptr;
extern u16 *k_bgm_room_se_group_id_ptrs[];
extern u16 *k_bgm_room_se_group_id_extra_ptr;
extern s32 g_snd_sfx_id_table_room_ptr[1];
extern s32 k_tag_enem_edt;
extern u16 k_bgm_em_se_group_ids[];
extern u16 k_bgm_em_se_edh_rom_ids[];
extern s32 k_bgm_em_se_sfx_table_ptrs[];
extern s32 g_snd_edh_bank_enemy_ptr[1];
extern u8 g_rdt_load_step_counters[];
extern u8 g_rdt_load_step_depth;
extern u8 k_bgm_stage_room_base_offsets[];
extern s32 k_bgm_playback_enabled;

extern s32 rom_archive_get_entry_addr(s32);
extern s32 rom_archive_get_unpacked_size(s32);
extern void *arena_alloc_top_down(s32);
extern void sndAddListener(void *, void *, void *, void *, void *, f32, f32, f32, s32, s32);
extern s32 sndInit(s32, s32, s32, s32, s32, s32);
extern void sndAddStudioInput(S_80119db8 *);
extern void speech_player_set_bank(s32, s32);
extern void speech_player_init(s32);
extern void se_bank_pop_all_groups(void);
extern void bgmseq_release_slot(s32);
extern void bgmseq_stop_slot(s32);
extern void sndVolume(s32, s32, s32);
extern s32 rom_cd_stub_set_mode();
extern s32 sndOutputMode();
extern void task_sleep(s32);
extern void se_bank_remove_group(s32, s32);
extern s32 sndmgr_load_main_bgm(void);
extern s32 sndmgr_load_sub_bgm(void);
extern void bgmseq_start_or_toggle(s32, s32, s32, s32);
extern void bgmseq_set_slot_volume(s32, s32, s32);
extern void sndmgr_fade_out_bgm(s32, s32);
extern void bgmseq_resume_slot(s32);
void bgm_ctrl_reset_channels_and_mode(void);
void bgm_ctrl_reset_se_channels(void);
void bgm_ctrl_set_output_mode_noop(s32 arg0);

void bgm_ctrl_init_sound_engine(void) {
    extern s32 rom_archive_load_entry(s32, u32, s32, void *);

    extern S_ch g_bgmseq_slots[15];

    s32 i;

    g_bgm_init_flag_0 = 0;
    g_bgm_init_flag_1 = 0;
    g_sebank_group_stack_top = 0;
    for (i = 0xE; i >= 0; i--) {
        g_bgmseq_slots[i].f28 = 0;
    }
    if (sndInit(0x5622, 0x20, 0x18, 0xE, 0x3E8, 0x180000) != 0) {
        while (1) {
        }
    }
    speech_player_init(1);
    g_bgm_studio_reverb_cfg.f0 = 0xA0;
    g_bgm_studio_reverb_cfg.f1A = 2;
    g_bgm_studio_reverb_cfg.f1B = 0x64;
    g_bgm_studio_reverb_cfg.f1C = 1;
    g_bgm_studio_reverb_cfg.f1E = 0xF5C;
    g_bgm_studio_reverb_cfg.f20 = 0x1999;
    g_bgm_studio_reverb_cfg.f22 = 0x800;
    g_bgm_studio_reverb_cfg.f24 = 0x68;
    g_bgm_studio_reverb_cfg.f2 = 0x65;
    g_bgm_studio_reverb_cfg.f4 = 0x9D;
    g_bgm_studio_reverb_cfg.f12 = 0x64;
    g_bgm_studio_reverb_cfg.f13 = 0x64;
    sndAddStudioInput(&g_bgm_studio_reverb_cfg);
    g_bgm_musyx_arena_cursor = (u32)arena_alloc_top_down(rom_archive_get_unpacked_size(0x7BC) + rom_archive_get_unpacked_size(0x7BD) + rom_archive_get_unpacked_size(0x7BE) + 0x30);
    if (g_bgm_musyx_arena_cursor & 0xF) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + 0xF) & ~0xF;
    }
    g_snd_musyx_proj_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(0x7BC, g_bgm_musyx_arena_cursor, 0, &k_tag_snd_proj);
    if (g_bgm_musyx_arena_cursor & 0xF) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + 0xF) & ~0xF;
    }
    g_snd_musyx_pool_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(0x7BD, g_bgm_musyx_arena_cursor, 0, &k_tag_snd_pool);
    if (g_bgm_musyx_arena_cursor & 0xF) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + 0xF) & ~0xF;
    }
    g_snd_musyx_sdir_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(0x7BE, g_bgm_musyx_arena_cursor, 0, &k_tag_snd_smpdir);
    if (g_bgm_musyx_arena_cursor & 0xF) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + 0xF) & ~0xF;
    }
    g_snd_musyx_samp_rom_addr = rom_archive_get_entry_addr(0x7BF);
    speech_player_set_bank(rom_archive_get_entry_addr(0x7BB), 0);
    sndAddListener(&g_sebank_3d_listener, &g_snd_listener_pos, &g_snd_listener_dir, &g_snd_listener_heading, &k_snd_listener_up_vec, 5000.0f, 20000.0f, 20000.0f, 0, 0x7F);
    bgm_ctrl_reset_channels_and_mode();
}

void bgm_ctrl_reset_channels_and_mode(void) {
    bgm_ctrl_reset_se_channels();
    bgm_ctrl_set_output_mode_noop(1);
}

void bgm_ctrl_stop_all_and_unload(void) {
    extern s16 bgmseq_is_slot_playing(s32, s32);

    extern void bgmseq_stop_all_musyx(s32);
    extern s8 g_snd_se_group_handles[];
    extern Ent75c9c g_snd_bgm_slot_states[];

    u32 i;

    sndVolume(0x7F, 0, 0xFF);
    g_bgm_active_sub_flags = 0;
    g_bgm_main_active_flag = 0;
    g_snd_room_reverb_amount = 0;
    for (i = 0; i < 3; i++) {
        if (g_snd_bgm_slot_states[i].f0 != 0) {
            if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[i].f2, 0) != 0) {
                bgmseq_stop_slot(g_snd_bgm_slot_states[i].f2);
            }
            g_snd_bgm_slot_states[i].f0 = 0;
        }
        if (g_snd_bgm_slot_states[i].f2 >= 0) {
            bgmseq_release_slot(g_snd_bgm_slot_states[i].f2);
            g_snd_bgm_slot_states[i].f2 = -1;
        }
    }
    bgmseq_stop_all_musyx(0);
    for (i = 0; i < 8; i++) {
        if (g_snd_se_group_handles[i] >= 0) {
            g_snd_se_group_handles[i] = -1;
        }
    }
    se_bank_pop_all_groups();
}

void bgm_ctrl_stop_all_se(void) {
    extern void bgmseq_stop_all_musyx();

    bgmseq_stop_all_musyx(0);
}

void bgm_ctrl_reset_se_channels(void) {
    extern s32 g_arena_asset_work_buf;
    extern S_80119ecc g_snd_edh_bank_ptrs;

    extern s8 g_snd_se_group_handles[8];
    extern u8 g_snd_sfx_chan_queue[];

    s32 i;

    g_snd_bgm_fade_state = 0;
    g_snd_bgm_fade_timer = 0;
    g_snd_master_vol_lr = 0x7F007F;
    g_bgm_default_reverb_lr = 0x400040;
    g_bgm_default_pan_lr = 0x400040;
    g_bgm_default_voice_vol_lr = 0x7F007F;
    g_snd_se_group_handles[7] = -1;
    g_snd_se_group_handles[6] = -1;
    g_snd_se_group_handles[5] = -1;
    g_snd_se_group_handles[4] = -1;
    g_snd_se_group_handles[3] = -1;
    g_snd_se_group_handles[2] = -1;
    g_snd_se_group_handles[1] = -1;
    g_snd_se_group_handles[0] = -1;
    for (i = 24; i != 0; ) {
        i--;
        g_snd_sfx_chan_prios[i].a = 0;
        g_snd_sfx_chan_prios[i].b = 0;
        g_snd_sfx_voice_handles[i] = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 0) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 4) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 8) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 12) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 16) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 20) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 24) = 0;
        *(s32 *)(g_snd_sfx_chan_queue + i * 36 + 28) = 0;
    }
    g_snd_edh_bank_ptrs.f14 = 0;
    g_snd_edh_bank_ptrs.fC = 0;
    g_snd_edh_bank_ptrs.f8 = 0;
    g_snd_edh_bank_ptrs.f0 = g_arena_asset_work_buf + 0x3000;
    g_snd_edh_bank_ptrs.f4 = g_arena_asset_work_buf + 0x3100;
}

void bgm_ctrl_clear_non_looping_se(void) {
    extern S75ef8 g_snd_sfx_chan_queue[24];

    s32 i;

    for (i = 24; i != 0; ) {
        i--;
    }
    for (i = 24; i != 0; ) {
        i--;
        if (g_snd_sfx_chan_queue[i].f04 != 4 || g_snd_sfx_chan_queue[i].f01 != 3) {
            g_snd_sfx_chan_queue[i].f00 = 0;
            g_snd_sfx_chan_queue[i].f12 = 0;
        }
    }
}

void bgm_ctrl_clear_bank_slots(void) {
    extern S75f54 g_bgmseq_slots[15];

    u32 i;
    u32 j;

    for (i = 0; i < 15; i++) {
        g_bgmseq_slots[i].f28 = 0;
        g_bgmseq_slots[i].f02 = 0;
        g_bgmseq_slots[i].f00 = 0;
        for (j = 0; j < 4; j++) {
            g_bgmseq_slots[i].f04[j] = -1;
            g_bgmseq_slots[i].f14[j] = 0;
            g_bgmseq_slots[i].f24[j] = 0;
        }
    }
}

void bgm_ctrl_reset_bgm_slots(void) {
    extern u8 g_bgm_cur_room_track_pair[];

    extern u32 g_snd_bgm_slot_states[];

    s32 i;

    bgm_ctrl_clear_bank_slots();
    g_bgm_active_sub_flags = 0;
    g_bgm_main_active_flag = 0;
    g_bgm_cur_room_track_pair[1] = 0xFF;
    g_bgm_cur_room_track_pair[0] = 0xFF;
    i = 3;
    do {
        i--;
        g_snd_bgm_slot_states[i * 2] = 0xFFFFFF;
        (g_snd_bgm_slot_states + 1)[i * 2] = 0x6E006E;
    } while (i != 0);
    g_snd_door_edh_loaded_flag = 0;
}

void bgm_ctrl_set_output_mode_noop(s32 arg0) {

}

void bgm_ctrl_set_stereo_mode(u8 arg0) {
    s32 var_a0;

    if (arg0) {
        sndOutputMode(1);
        var_a0 = 0;
    } else {
        sndOutputMode(0);
        var_a0 = 1;
    }
    rom_cd_stub_set_mode(var_a0);
}

void bgm_ctrl_load_player_se_bank(u8 arg0) {
    extern s8 g_snd_se_group_handles[];

    extern void rom_archive_load_entry(u16, s32, s32, void *);
    extern s8 se_bank_push_group(u16, s32, s32);
    extern s32 g_arena_asset_work_buf;
    extern S_8011a294 g_snd_sfx_id_table_ptrs;

    s32 buf;

    task_sleep(1);
    if (g_snd_se_group_handles[4] >= 0) {
        se_bank_remove_group(4, 1);
        g_snd_se_group_handles[4] = -1;
    }
    buf = (g_arena_asset_work_buf + 0x3210) & ~0xF;
    g_snd_edh_bank_player_ptr = buf;
    do {
        rom_archive_load_entry(k_bgm_pl_se_edh_rom_ids[arg0], buf, 1, &k_tag_core_edh);
        g_snd_se_group_handles[4] = se_bank_push_group(k_bgm_pl_se_group_ids[arg0], 4, 1);
        g_snd_sfx_id_table_ptrs.f10 = k_bgm_pl_se_sfx_table_ptrs[arg0];
        task_sleep(1);
    } while (g_snd_se_group_handles[4] == -1);
}

void bgm_ctrl_load_weapon_se_bank(u8 arg0) {
    extern s8 g_snd_se_group_handles[];

    extern void rom_archive_load_entry(u16, void *, s32, void *);
    extern s8 se_bank_push_group(u16, s32, s32);
    extern u8 *g_arena_asset_work_buf;
    extern s32 g_snd_sfx_id_table_ptrs[];

    u8 *buf = g_arena_asset_work_buf + 0x3100;
    if (g_snd_se_group_handles[1] >= 0) {
        se_bank_remove_group(5, 1);
        g_snd_se_group_handles[1] = -1;
    }
    do {
        rom_archive_load_entry(k_bgm_wpn_se_edh_rom_ids[arg0], buf, 1, k_tag_arms_edt);
        g_snd_se_group_handles[1] = se_bank_push_group(k_bgm_wpn_se_group_ids[arg0], 5, 1);
        g_snd_sfx_id_table_ptrs[1] = k_bgm_wpn_se_sfx_table_ptrs[arg0];
    } while (g_snd_se_group_handles[1] == -1);
}

void bgm_ctrl_select_stage_bgm_table(void) {
    extern S_800c76b0 g_game_state;

    g_bgm_stage_voice_ready_flag = 0;
    g_bgm_stage_voice_ready_flag = 1;
    g_bgm_stage_voice_table_ptr = k_bgm_stage_voice_table_ptrs[(g_game_state.unk19A5C & 0x80000000) != 0][g_game_state.unk215F8 + 1];
}

void bgm_ctrl_load_room_se_bank(void) {
    extern s8 g_snd_se_group_handles[];
    extern s32 g_snd_edh_bank_ptrs[];

    extern s8 se_bank_push_group(s32, s32, s32);
    extern S_800c76b0_u5 g_game_state;

    bgm_ctrl_select_stage_bgm_table();
    g_snd_edh_bank_ptrs[2] = g_snd_edh_bank_ptrs[5] = g_game_state.f_1827c->f8;
    bgm_ctrl_clear_non_looping_se();
    task_sleep(1);
    if (g_snd_se_group_handles[2] >= 0) {
        se_bank_remove_group(6, 1);
        g_snd_se_group_handles[2] = -1;
    }
    if (g_snd_se_group_handles[3] >= 0) {
        se_bank_remove_group(7, 1);
        g_snd_se_group_handles[3] = -1;
    }
    if (g_game_state.f_19a3c & 0x200000) {
        g_snd_sfx_id_table_room_ptr[0] = *k_bgm_room_se_sfx_table_extra_ptr;
        g_snd_se_group_handles[2] = se_bank_push_group(*k_bgm_room_se_group_id_extra_ptr, 6, 1);
    } else {
        g_snd_sfx_id_table_room_ptr[0] = k_bgm_room_se_sfx_table_ptrs[g_game_state.f_215f8][g_game_state.f_215fa];
        g_snd_se_group_handles[2] = se_bank_push_group(k_bgm_room_se_group_id_ptrs[g_game_state.f_215f8][g_game_state.f_215fa], 6, 1);
    }
    g_snd_room_reverb_amount = g_game_state.f_1827c->f6 << 2;
}

void bgm_ctrl_load_enemy_se_bank(void) {
    extern s8 g_snd_se_group_handles[];

    extern void rom_archive_load_entry(u32, s32, s32, void *);
    extern s8 se_bank_push_group(u32, s32, s32);
    extern s32 g_arena_asset_work_buf;
    extern S76480C76b0 g_game_state;
    extern s32 g_snd_sfx_id_table_ptrs[];

    u8 idx = g_game_state.f20f6f;

    if (idx != 0xFF) {
        g_snd_edh_bank_enemy_ptr[0] = (g_arena_asset_work_buf + 0x3310) & ~0xF;
        rom_archive_load_entry(k_bgm_em_se_edh_rom_ids[idx], g_snd_edh_bank_enemy_ptr[0], 1, &k_tag_enem_edt);
        task_sleep(1);
        if (g_snd_se_group_handles[3] >= 0) {
            se_bank_remove_group(7, 1);
            g_snd_se_group_handles[3] = -1;
        }
        do {
            g_snd_se_group_handles[3] = se_bank_push_group(k_bgm_em_se_group_ids[idx], 7, 1);
            g_snd_sfx_id_table_ptrs[3] = k_bgm_em_se_sfx_table_ptrs[idx];
        } while (g_snd_se_group_handles[3] == -1);
    }
}

void bgm_ctrl_on_room_compact_noop(void) {

}

void bgm_ctrl_copy_room_bgm_table(u16 *arg0) {
    extern S_800c76b0_u8 g_game_state;

    s32 i = 0x8E;

    do {
        i--;
        g_game_state.arr[i] = arg0[i];
    } while (i != 0);
}

void bgm_ctrl_room_prepare_bgm(void) {
    extern void bgmseq_fade_slot(s32, s32, s32);
    extern GlobalC76B0 g_game_state;
    extern BgmPair g_room_bgm_table[];
    extern BgmPair g_bgm_cur_room_track_pair;
    extern BgmPair *g_bgm_room_track_pair_ptr;
    extern SoundSlot g_snd_bgm_slot_states[3];

    u32 b0, b1;
    s32 changed;

    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    if ((g_game_state.f19A3C & 0x2000) != 0) {
        return;
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    g_bgm_room_track_pair_ptr = &g_room_bgm_table[k_bgm_stage_room_base_offsets[g_game_state.f215F8]];
    g_bgm_room_track_pair_ptr += g_game_state.f215FA;
    b0 = g_bgm_room_track_pair_ptr->f0;
    b1 = g_bgm_room_track_pair_ptr->f1;
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    while (g_snd_bgm_fade_state != 0) {
        task_sleep(1);
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    g_rdt_load_step_depth++;
    if ((b0 & 0x3F) != (g_bgm_cur_room_track_pair.f0 & 0x3F)) {
        changed = 1;
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 0;
        if ((s8)sndmgr_load_main_bgm() != 0) {
            g_snd_bgm_slot_states[0].f1 = 0xFF;
        } else {
            g_snd_bgm_slot_states[0].f1 = b0 >> 6;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 1;
    } else {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 2;
        changed = 0;
        if ((b0 >> 6) != 0) {
            if (g_snd_bgm_slot_states[0].f0 != 0 && g_snd_bgm_slot_states[0].f0 != 0xFF) {
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 3;
                bgmseq_fade_slot(g_snd_bgm_slot_states[0].f2, 0x7F, 0x5A);
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 4;
                g_snd_bgm_slot_states[0].f0 = 0xF;
            }
        } else if (g_snd_bgm_slot_states[0].f0 == 2) {
            if (g_snd_bgm_slot_states[0].f2 >= 0) {
                if (k_bgm_playback_enabled != 0) {
                    g_rdt_load_step_counters[g_rdt_load_step_depth] = 5;
                    bgmseq_start_or_toggle(g_snd_bgm_slot_states[0].f2, 0, 1, 0);
                    g_rdt_load_step_counters[g_rdt_load_step_depth] = 6;
                }
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 7;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].f2, g_snd_bgm_slot_states[0].f4, g_snd_bgm_slot_states[0].f4);
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 8;
            }
            g_snd_bgm_slot_states[0].f1 = 0;
        }
    }
    if ((b1 & 0x3F) != (g_bgm_cur_room_track_pair.f1 & 0x3F) || changed == 1) {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 9;
        if ((s8)sndmgr_load_sub_bgm() != 0) {
            g_snd_bgm_slot_states[1].f1 = 0xFF;
            g_snd_bgm_slot_states[2].f1 = 0xFF;
        } else {
            g_snd_bgm_slot_states[1].f1 = ((b1 & 0xFFFF) >> 6) & 1;
            g_snd_bgm_slot_states[2].f1 = (b1 & 0xFFFF) >> 7;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xA;
    } else {
        if (((b1 >> 6) & 1) && g_snd_bgm_slot_states[1].f0 != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xB;
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].f2, 0x7F, 0x5A);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xC;
        }
        if ((b1 >> 7) != 0 && g_snd_bgm_slot_states[2].f0 != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xD;
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].f2, 0x7F, 0x5A);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xE;
        }
    }
    g_rdt_load_step_depth--;
    g_bgm_cur_room_track_pair = *g_bgm_room_track_pair_ptr;
}

void bgm_ctrl_room_fadeout_bgm(void) {
    extern s16 bgmseq_is_slot_playing(s8, s32);

    extern void bgmseq_fade_slot(s8, s32, s32);
    extern S_800c76b0_u10 g_game_state;
    extern u8 g_room_bgm_table[];
    extern u8 g_bgm_cur_room_track_pair[2];
    extern u8 *g_bgm_room_track_pair_ptr;
    extern Entry8 g_snd_bgm_slot_states[3];

    s32 i;
    u8 *p;

    if (g_game_state.f19A3C & 0x2000) {
        return;
    }
    g_bgm_room_track_pair_ptr = &g_room_bgm_table[k_bgm_stage_room_base_offsets[g_game_state.f215F8] * 2];
    p = g_bgm_room_track_pair_ptr + g_game_state.f215FA * 2;
    g_bgm_room_track_pair_ptr = p;
    if ((p[0] & 0x3F) != (g_bgm_cur_room_track_pair[0] & 0x3F)) {
        sndmgr_fade_out_bgm(90, 22);
        return;
    }
    if ((p[1] & 0x3F) != (g_bgm_cur_room_track_pair[1] & 0x3F)) {
        if (g_snd_bgm_slot_states[1].f0 == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[1].f2, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].f2, 127, 90);
            g_snd_bgm_slot_states[1].f0 = 50;
        }
        if (g_snd_bgm_slot_states[2].f0 == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[2].f2, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].f2, 127, 90);
            g_snd_bgm_slot_states[2].f0 = 50;
        }
    }
    i = 90;
    do {
        i--;
        task_sleep(1);
    } while (i != 0);
}

void bgm_ctrl_room_start_bgm(void) {
    extern S_800c76b0_u11 g_game_state;
    extern S_119ee4 g_snd_bgm_slot_states[3];

    if (!(g_game_state.f_19a3c & 0x2000)) {
        if (g_snd_bgm_slot_states[0].f1 != 0xFF) {
            if (g_snd_bgm_slot_states[0].f1 == 0) {
                if (g_snd_bgm_slot_states[0].f2 >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[0].f2);
                    }
                    g_snd_bgm_slot_states[0].f0 = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[1].f1 != 0xFF) {
            if (g_snd_bgm_slot_states[1].f1 == 0) {
                if (g_snd_bgm_slot_states[1].f2 >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[1].f2);
                    }
                    g_snd_bgm_slot_states[1].f0 = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[2].f1 != 0xFF) {
            if (g_snd_bgm_slot_states[2].f1 == 0) {
                if (g_snd_bgm_slot_states[2].f2 >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[2].f2);
                    }
                    g_snd_bgm_slot_states[2].f0 = 1;
                }
            }
        }
    }
}
