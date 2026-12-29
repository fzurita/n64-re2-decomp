/* Merged Pure-C TU: ovl01/game/ovl01_mod_090 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s8 active;
    u8 pad29[0x13];
} BgmSeqSlotInit;
typedef struct {
    u16 mix_vol;
    s16 dry_vol;
    s16 wet_vol;
    u8 pad6[0xC];
    s8 delay_l;
    s8 delay_r;
    u8 pad14[6];
    s8 mode;
    s8 feedback;
    s8 damping;
    u8 pad1D;
    s16 coeff0;
    s16 coeff1;
    s16 coeff2;
    s16 coeff3;
} StudioReverbCfg;
typedef struct {
    u8 play_state;
    u8 pending_mode;
    s8 seq_slot;
    u8 pad[5];
} BgmSlotStopState;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s32 w4;
    s32 w5;
    s32 w6;
    s32 w7;
    s32 w8;
} SfxChanRawEntry;
typedef struct {
    s32 core_ptr;
    s32 weapon_ptr;
    s32 room_ptr;
    s32 enemy_ptr;
    s32 player_ptr;
    s32 room_dup_ptr;
} SndEdhBankPtrs;
typedef struct {
    u8 state;
    u8 priority;
    s16 sfx_id;
    s16 channel_mode;
    u8 pad06[0xC];
    s16 timer;
    u8 pad14[0x10];
} SfxChanQueueEntry;
typedef struct {
    s16 bank_id;
    s16 flags;
    s32 voice_ids[4];
    s32 voice_vols[4];
    u8 voice_states[4];
    u8 active;
    u8 pad[0x13];
} BgmSeqSlot;
typedef struct {
    u8 pad0[0x10];
    s32 player_sfx_table;
} SndSfxIdTablePtrs;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
    u8 pad1[0x215F8 - 0x19A60];
    s16 stage_id;
} GameStateStageBgm;
typedef struct {
    u8 pad0[6];
    u8 reverb_level;
    u8 pad7;
    s32 room_edh_ptr;
} RdtBgmHeader;
typedef struct {
    u8 pad0[0x1827C];
    RdtBgmHeader *rdt_hdr;
    u8 pad1[0x17BC];
    u32 sys_flags;
    u8 pad2[0x7BB8];
    s16 stage_id;
    s16 room_id;
} GameStateRoomSe;
typedef struct {
    u8 pad[0x20F6F];
    u8 enemy_se_idx;
} GameStateEnemySe;
typedef struct {
    u8 pad[0x214AC];
    u16 arr[0x8E];
} GameStateRoomBgmTable;
typedef struct {
    u8 main_track;
    u8 sub_track;
} BgmPair;
typedef struct {
    u8 play_state;
    u8 pending_mode;
    s8 seq_slot;
    u8 flags;
    s16 target_vol;
    u16 cur_vol;
} SoundSlot;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad19A40[0x7BB8];
    s16 stage_id;
    s16 room_id;
} GameStateRoomBgmPrep;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad19A40[0x7BB8];
    s16 stage_id;
    s16 room_id;
} GameStateRoomBgmFade;
typedef struct {
    u8 play_state;
    u8 pending_mode;
    s8 seq_slot;
    u8 flags;
    s16 target_vol;
    s16 cur_vol;
} BgmFadeSlotState;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} GameStateRoomBgmStart;
typedef struct {
    u8 play_state;
    u8 pending_mode;
    s8 seq_slot;
    u8 pad3[5];
} BgmStartSlotState;

extern s32 k_tag_snd_proj;
extern s32 k_tag_snd_pool;
extern s32 k_tag_snd_smpdir;
extern f32 g_snd_listener_pos;
extern f32 g_snd_listener_dir;
extern f32 g_snd_listener_heading;
extern s32 k_snd_listener_up_vec;
extern StudioReverbCfg g_bgm_studio_reverb_cfg;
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
extern void sndAddStudioInput(StudioReverbCfg *);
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

    extern BgmSeqSlotInit g_bgmseq_slots[15];

    s32 i;

    g_bgm_init_flag_0 = 0;
    g_bgm_init_flag_1 = 0;
    g_sebank_group_stack_top = 0;
    for (i = 0xE; i >= 0; i--) {
        g_bgmseq_slots[i].active = 0;
    }
    if (sndInit(0x5622, 0x20, 0x18, 0xE, 0x3E8, 0x180000) != 0) {
        while (1) {
        }
    }
    speech_player_init(1);
    g_bgm_studio_reverb_cfg.mix_vol = 0xA0;
    g_bgm_studio_reverb_cfg.mode = 2;
    g_bgm_studio_reverb_cfg.feedback = 0x64;
    g_bgm_studio_reverb_cfg.damping = 1;
    g_bgm_studio_reverb_cfg.coeff0 = 0xF5C;
    g_bgm_studio_reverb_cfg.coeff1 = 0x1999;
    g_bgm_studio_reverb_cfg.coeff2 = 0x800;
    g_bgm_studio_reverb_cfg.coeff3 = 0x68;
    g_bgm_studio_reverb_cfg.dry_vol = 0x65;
    g_bgm_studio_reverb_cfg.wet_vol = 0x9D;
    g_bgm_studio_reverb_cfg.delay_l = 0x64;
    g_bgm_studio_reverb_cfg.delay_r = 0x64;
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
    extern BgmSlotStopState g_snd_bgm_slot_states[];

    u32 i;

    sndVolume(0x7F, 0, 0xFF);
    g_bgm_active_sub_flags = 0;
    g_bgm_main_active_flag = 0;
    g_snd_room_reverb_amount = 0;
    for (i = 0; i < 3; i++) {
        if (g_snd_bgm_slot_states[i].play_state != 0) {
            if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[i].seq_slot, 0) != 0) {
                bgmseq_stop_slot(g_snd_bgm_slot_states[i].seq_slot);
            }
            g_snd_bgm_slot_states[i].play_state = 0;
        }
        if (g_snd_bgm_slot_states[i].seq_slot >= 0) {
            bgmseq_release_slot(g_snd_bgm_slot_states[i].seq_slot);
            g_snd_bgm_slot_states[i].seq_slot = -1;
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
    extern SndEdhBankPtrs g_snd_edh_bank_ptrs;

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
    g_snd_edh_bank_ptrs.room_dup_ptr = 0;
    g_snd_edh_bank_ptrs.enemy_ptr = 0;
    g_snd_edh_bank_ptrs.room_ptr = 0;
    g_snd_edh_bank_ptrs.core_ptr = g_arena_asset_work_buf + 0x3000;
    g_snd_edh_bank_ptrs.weapon_ptr = g_arena_asset_work_buf + 0x3100;
}

void bgm_ctrl_clear_non_looping_se(void) {
    extern SfxChanQueueEntry g_snd_sfx_chan_queue[24];

    s32 i;

    for (i = 24; i != 0; ) {
        i--;
    }
    for (i = 24; i != 0; ) {
        i--;
        if (g_snd_sfx_chan_queue[i].channel_mode != 4 || g_snd_sfx_chan_queue[i].priority != 3) {
            g_snd_sfx_chan_queue[i].state = 0;
            g_snd_sfx_chan_queue[i].timer = 0;
        }
    }
}

void bgm_ctrl_clear_bank_slots(void) {
    extern BgmSeqSlot g_bgmseq_slots[15];

    u32 i;
    u32 j;

    for (i = 0; i < 15; i++) {
        g_bgmseq_slots[i].active = 0;
        g_bgmseq_slots[i].flags = 0;
        g_bgmseq_slots[i].bank_id = 0;
        for (j = 0; j < 4; j++) {
            g_bgmseq_slots[i].voice_ids[j] = -1;
            g_bgmseq_slots[i].voice_vols[j] = 0;
            g_bgmseq_slots[i].voice_states[j] = 0;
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
    extern SndSfxIdTablePtrs g_snd_sfx_id_table_ptrs;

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
        g_snd_sfx_id_table_ptrs.player_sfx_table = k_bgm_pl_se_sfx_table_ptrs[arg0];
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
    extern GameStateStageBgm g_game_state;

    g_bgm_stage_voice_ready_flag = 0;
    g_bgm_stage_voice_ready_flag = 1;
    g_bgm_stage_voice_table_ptr = k_bgm_stage_voice_table_ptrs[(g_game_state.game_flags & 0x80000000) != 0][g_game_state.stage_id + 1];
}

void bgm_ctrl_load_room_se_bank(void) {
    extern s8 g_snd_se_group_handles[];
    extern s32 g_snd_edh_bank_ptrs[];

    extern s8 se_bank_push_group(s32, s32, s32);
    extern GameStateRoomSe g_game_state;

    bgm_ctrl_select_stage_bgm_table();
    g_snd_edh_bank_ptrs[2] = g_snd_edh_bank_ptrs[5] = g_game_state.rdt_hdr->room_edh_ptr;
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
    if (g_game_state.sys_flags & 0x200000) {
        g_snd_sfx_id_table_room_ptr[0] = *k_bgm_room_se_sfx_table_extra_ptr;
        g_snd_se_group_handles[2] = se_bank_push_group(*k_bgm_room_se_group_id_extra_ptr, 6, 1);
    } else {
        g_snd_sfx_id_table_room_ptr[0] = k_bgm_room_se_sfx_table_ptrs[g_game_state.stage_id][g_game_state.room_id];
        g_snd_se_group_handles[2] = se_bank_push_group(k_bgm_room_se_group_id_ptrs[g_game_state.stage_id][g_game_state.room_id], 6, 1);
    }
    g_snd_room_reverb_amount = g_game_state.rdt_hdr->reverb_level << 2;
}

void bgm_ctrl_load_enemy_se_bank(void) {
    extern s8 g_snd_se_group_handles[];

    extern void rom_archive_load_entry(u32, s32, s32, void *);
    extern s8 se_bank_push_group(u32, s32, s32);
    extern s32 g_arena_asset_work_buf;
    extern GameStateEnemySe g_game_state;
    extern s32 g_snd_sfx_id_table_ptrs[];

    u8 idx = g_game_state.enemy_se_idx;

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
    extern GameStateRoomBgmTable g_game_state;

    s32 i = 0x8E;

    do {
        i--;
        g_game_state.arr[i] = arg0[i];
    } while (i != 0);
}

void bgm_ctrl_room_prepare_bgm(void) {
    extern void bgmseq_fade_slot(s32, s32, s32);
    extern GameStateRoomBgmPrep g_game_state;
    extern BgmPair g_room_bgm_table[];
    extern BgmPair g_bgm_cur_room_track_pair;
    extern BgmPair *g_bgm_room_track_pair_ptr;
    extern SoundSlot g_snd_bgm_slot_states[3];

    u32 b0, b1;
    s32 changed;

    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    if ((g_game_state.sys_flags & 0x2000) != 0) {
        return;
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    g_bgm_room_track_pair_ptr = &g_room_bgm_table[k_bgm_stage_room_base_offsets[g_game_state.stage_id]];
    g_bgm_room_track_pair_ptr += g_game_state.room_id;
    b0 = g_bgm_room_track_pair_ptr->main_track;
    b1 = g_bgm_room_track_pair_ptr->sub_track;
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    while (g_snd_bgm_fade_state != 0) {
        task_sleep(1);
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    g_rdt_load_step_depth++;
    if ((b0 & 0x3F) != (g_bgm_cur_room_track_pair.main_track & 0x3F)) {
        changed = 1;
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 0;
        if ((s8)sndmgr_load_main_bgm() != 0) {
            g_snd_bgm_slot_states[0].pending_mode = 0xFF;
        } else {
            g_snd_bgm_slot_states[0].pending_mode = b0 >> 6;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 1;
    } else {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 2;
        changed = 0;
        if ((b0 >> 6) != 0) {
            if (g_snd_bgm_slot_states[0].play_state != 0 && g_snd_bgm_slot_states[0].play_state != 0xFF) {
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 3;
                bgmseq_fade_slot(g_snd_bgm_slot_states[0].seq_slot, 0x7F, 0x5A);
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 4;
                g_snd_bgm_slot_states[0].play_state = 0xF;
            }
        } else if (g_snd_bgm_slot_states[0].play_state == 2) {
            if (g_snd_bgm_slot_states[0].seq_slot >= 0) {
                if (k_bgm_playback_enabled != 0) {
                    g_rdt_load_step_counters[g_rdt_load_step_depth] = 5;
                    bgmseq_start_or_toggle(g_snd_bgm_slot_states[0].seq_slot, 0, 1, 0);
                    g_rdt_load_step_counters[g_rdt_load_step_depth] = 6;
                }
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 7;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].seq_slot, g_snd_bgm_slot_states[0].target_vol, g_snd_bgm_slot_states[0].target_vol);
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 8;
            }
            g_snd_bgm_slot_states[0].pending_mode = 0;
        }
    }
    if ((b1 & 0x3F) != (g_bgm_cur_room_track_pair.sub_track & 0x3F) || changed == 1) {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 9;
        if ((s8)sndmgr_load_sub_bgm() != 0) {
            g_snd_bgm_slot_states[1].pending_mode = 0xFF;
            g_snd_bgm_slot_states[2].pending_mode = 0xFF;
        } else {
            g_snd_bgm_slot_states[1].pending_mode = ((b1 & 0xFFFF) >> 6) & 1;
            g_snd_bgm_slot_states[2].pending_mode = (b1 & 0xFFFF) >> 7;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xA;
    } else {
        if (((b1 >> 6) & 1) && g_snd_bgm_slot_states[1].play_state != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xB;
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].seq_slot, 0x7F, 0x5A);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xC;
        }
        if ((b1 >> 7) != 0 && g_snd_bgm_slot_states[2].play_state != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xD;
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].seq_slot, 0x7F, 0x5A);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = 0xE;
        }
    }
    g_rdt_load_step_depth--;
    g_bgm_cur_room_track_pair = *g_bgm_room_track_pair_ptr;
}

void bgm_ctrl_room_fadeout_bgm(void) {
    extern s16 bgmseq_is_slot_playing(s8, s32);

    extern void bgmseq_fade_slot(s8, s32, s32);
    extern GameStateRoomBgmFade g_game_state;
    extern u8 g_room_bgm_table[];
    extern u8 g_bgm_cur_room_track_pair[2];
    extern u8 *g_bgm_room_track_pair_ptr;
    extern BgmFadeSlotState g_snd_bgm_slot_states[3];

    s32 i;
    u8 *p;

    if (g_game_state.sys_flags & 0x2000) {
        return;
    }
    g_bgm_room_track_pair_ptr = &g_room_bgm_table[k_bgm_stage_room_base_offsets[g_game_state.stage_id] * 2];
    p = g_bgm_room_track_pair_ptr + g_game_state.room_id * 2;
    g_bgm_room_track_pair_ptr = p;
    if ((p[0] & 0x3F) != (g_bgm_cur_room_track_pair[0] & 0x3F)) {
        sndmgr_fade_out_bgm(90, 22);
        return;
    }
    if ((p[1] & 0x3F) != (g_bgm_cur_room_track_pair[1] & 0x3F)) {
        if (g_snd_bgm_slot_states[1].play_state == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[1].seq_slot, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].seq_slot, 127, 90);
            g_snd_bgm_slot_states[1].play_state = 50;
        }
        if (g_snd_bgm_slot_states[2].play_state == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[2].seq_slot, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].seq_slot, 127, 90);
            g_snd_bgm_slot_states[2].play_state = 50;
        }
    }
    i = 90;
    do {
        i--;
        task_sleep(1);
    } while (i != 0);
}

void bgm_ctrl_room_start_bgm(void) {
    extern GameStateRoomBgmStart g_game_state;
    extern BgmStartSlotState g_snd_bgm_slot_states[3];

    if (!(g_game_state.sys_flags & 0x2000)) {
        if (g_snd_bgm_slot_states[0].pending_mode != 0xFF) {
            if (g_snd_bgm_slot_states[0].pending_mode == 0) {
                if (g_snd_bgm_slot_states[0].seq_slot >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[0].seq_slot);
                    }
                    g_snd_bgm_slot_states[0].play_state = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[1].pending_mode != 0xFF) {
            if (g_snd_bgm_slot_states[1].pending_mode == 0) {
                if (g_snd_bgm_slot_states[1].seq_slot >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[1].seq_slot);
                    }
                    g_snd_bgm_slot_states[1].play_state = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[2].pending_mode != 0xFF) {
            if (g_snd_bgm_slot_states[2].pending_mode == 0) {
                if (g_snd_bgm_slot_states[2].seq_slot >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[2].seq_slot);
                    }
                    g_snd_bgm_slot_states[2].play_state = 1;
                }
            }
        }
    }
}
