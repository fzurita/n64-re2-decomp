/* game/sys/bgm_room_ctrl.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define BGM_SEQ_SLOT_COUNT            15
#define BGM_SEQ_SLOT_MAX_IDX          (BGM_SEQ_SLOT_COUNT - 1)
#define BGM_SFX_CHAN_COUNT            24

#define BGM_SND_SAMPLE_RATE           0x5622
#define BGM_SND_NUM_VOICES            0x20
#define BGM_SND_NUM_SFX               0x18
#define BGM_SND_NUM_SEQ               0x0E
#define BGM_SND_ARAM_SIZE             0x3E8
#define BGM_SND_POOL_BYTES            0x180000

#define BGM_REVERB_MIX_VOL            0xA0
#define BGM_REVERB_MODE_DEFAULT       2
#define BGM_REVERB_FEEDBACK           0x64
#define BGM_REVERB_COEFF0             0xF5C
#define BGM_REVERB_COEFF1             0x1999
#define BGM_REVERB_COEFF2             0x800
#define BGM_REVERB_COEFF3             0x68
#define BGM_REVERB_DRY_VOL            0x65
#define BGM_REVERB_WET_VOL            0x9D
#define BGM_REVERB_DELAY_DEFAULT      0x64

#define BGM_ROM_ID_SPEECH_BANK        0x7BB
#define BGM_ROM_ID_MUSYX_PROJ         0x7BC
#define BGM_ROM_ID_MUSYX_POOL         0x7BD
#define BGM_ROM_ID_MUSYX_SDIR         0x7BE
#define BGM_ROM_ID_MUSYX_SAMP         0x7BF
#define BGM_ARENA_ALIGN_PAD           0x30
#define BGM_ALIGN_16_MASK             0x0F

#define BGM_LISTENER_MIN_DIST_F       5000.0f
#define BGM_LISTENER_MAX_DIST_F       20000.0f
#define BGM_VOL_MAX                   0x7F
#define BGM_VOL_LR_MAX                0x7F007F
#define BGM_PAN_REVERB_LR_DEFAULT     0x400040
#define BGM_ARENA_CORE_EDH_OFS        0x3000
#define BGM_ARENA_WPN_EDH_OFS         0x3100
#define BGM_ARENA_PL_EDH_OFS          0x3210
#define BGM_ARENA_EM_EDH_OFS          0x3310
#define BGM_SLOT_STATE_EMPTY_PACKED   0xFFFFFF
#define BGM_SLOT_VOL_DEFAULT_PACKED   0x6E006E
#define BGM_SYS_FLAG_MUTE_ROOM_BGM    0x2000
#define BGM_SYS_FLAG_EXTRA_ROOM_SE    0x200000
#define BGM_ROOM_TABLE_ENTRIES        0x8E
#define BGM_FADE_DURATION_FRAMES      90
#define BGM_FADE_MAIN_RATE            22
#define BGM_PLAY_STATE_FADING_OUT     15
#define BGM_PLAY_STATE_SUB_FADING     50

typedef enum BgmRoomLoadStep {
    BGM_LOAD_STEP_SUB_LOADED      = 10,
    BGM_LOAD_STEP_SUB1_FADE_BEGIN = 11,
    BGM_LOAD_STEP_SUB1_FADE_DONE  = 12,
    BGM_LOAD_STEP_SUB2_FADE_BEGIN = 13,
    BGM_LOAD_STEP_SUB2_FADE_DONE  = 14
} BgmRoomLoadStep;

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
    s32 room_edh_ptr;
} RdtBgmHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RdtBgmHeader) rdt_hdr;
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

extern u8 g_game_state[];
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_bgm_cur_room_track_pair[];
extern F5_PTR_CELL(BgmPair) g_bgm_room_track_pair_ptr;
extern BgmSeqSlot g_bgmseq_slots[15];
extern BgmPair g_room_bgm_table[];
extern SoundSlot g_snd_bgm_slot_states[3];
extern SndEdhBankPtrs g_snd_edh_bank_ptrs;
extern s8 g_snd_se_group_handles[8];
extern u8 g_snd_sfx_chan_queue[];
extern s32 g_snd_sfx_id_table_ptrs[];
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
extern F5_PTR_CELL(s32) k_bgm_stage_voice_table_ptrs[];
extern volatile s32 g_bgm_stage_voice_ready_flag;
extern s32 g_bgm_stage_voice_table_ptr;
extern F5_PTR_CELL(s32) k_bgm_room_se_sfx_table_ptrs[];
extern F5_PTR_CELL(s32) k_bgm_room_se_sfx_table_extra_ptr;
extern F5_PTR_CELL(u16) k_bgm_room_se_group_id_ptrs[];
extern F5_PTR_CELL(u16) k_bgm_room_se_group_id_extra_ptr;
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
extern u8 speech_player_set_bank(void *, void *);
extern void speech_player_init(s32);
extern void se_bank_pop_all_groups(void);
extern void bgmseq_release_slot(s32);
extern void bgmseq_stop_slot(s32);
extern void sndVolume(s32, s32, s32);
extern void rom_cd_stub_set_mode(s32);
extern void sndOutputMode(u8);
extern void task_sleep(s32);
extern u16 se_bank_remove_group(u16, u16);
extern s32 sndmgr_load_main_bgm(void);
extern s32 sndmgr_load_sub_bgm(void);
extern void bgmseq_start_or_toggle(s32, s32, s32, s32);
extern void bgmseq_set_slot_volume(s32, s32, s32);
extern void sndmgr_fade_out_bgm(s32, s32);
extern void bgmseq_resume_slot(s32);
extern void bgmseq_fade_slot(s32, s32, s32);
extern s16 bgmseq_is_slot_playing(s32, s32);
extern void bgmseq_stop_all_musyx(void);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern s8 se_bank_push_group(s32, s32, s32);
void bgm_ctrl_reset_channels_and_mode(void);
void bgm_ctrl_reset_se_channels(void);
void bgm_ctrl_set_output_mode_noop(s32 mode);

void bgm_ctrl_init_sound_engine(void) {
    s32 i;

    g_bgm_init_flag_0 = 0;
    g_bgm_init_flag_1 = 0;
    g_sebank_group_stack_top = 0;
    for (i = BGM_SEQ_SLOT_MAX_IDX; i >= 0; i--) {
        ((BgmSeqSlotInit *)g_bgmseq_slots)[i].active = 0;
    }
    if (sndInit(BGM_SND_SAMPLE_RATE, BGM_SND_NUM_VOICES, BGM_SND_NUM_SFX, BGM_SND_NUM_SEQ, BGM_SND_ARAM_SIZE, BGM_SND_POOL_BYTES) != 0) {
        while (1) {
        }
    }
    speech_player_init(1);
    g_bgm_studio_reverb_cfg.mix_vol = BGM_REVERB_MIX_VOL;
    g_bgm_studio_reverb_cfg.mode = BGM_REVERB_MODE_DEFAULT;
    g_bgm_studio_reverb_cfg.feedback = BGM_REVERB_FEEDBACK;
    g_bgm_studio_reverb_cfg.damping = 1;
    g_bgm_studio_reverb_cfg.coeff0 = BGM_REVERB_COEFF0;
    g_bgm_studio_reverb_cfg.coeff1 = BGM_REVERB_COEFF1;
    g_bgm_studio_reverb_cfg.coeff2 = BGM_REVERB_COEFF2;
    g_bgm_studio_reverb_cfg.coeff3 = BGM_REVERB_COEFF3;
    g_bgm_studio_reverb_cfg.dry_vol = BGM_REVERB_DRY_VOL;
    g_bgm_studio_reverb_cfg.wet_vol = BGM_REVERB_WET_VOL;
    g_bgm_studio_reverb_cfg.delay_l = BGM_REVERB_DELAY_DEFAULT;
    g_bgm_studio_reverb_cfg.delay_r = BGM_REVERB_DELAY_DEFAULT;
    sndAddStudioInput(&g_bgm_studio_reverb_cfg);
    g_bgm_musyx_arena_cursor = F5_PTR_ADDR(arena_alloc_top_down(rom_archive_get_unpacked_size(BGM_ROM_ID_MUSYX_PROJ) + rom_archive_get_unpacked_size(BGM_ROM_ID_MUSYX_POOL) + rom_archive_get_unpacked_size(BGM_ROM_ID_MUSYX_SDIR) + BGM_ARENA_ALIGN_PAD));
    if (g_bgm_musyx_arena_cursor & BGM_ALIGN_16_MASK) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + BGM_ALIGN_16_MASK) & ~BGM_ALIGN_16_MASK;
    }
    g_snd_musyx_proj_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(BGM_ROM_ID_MUSYX_PROJ, F5_PTR(void, g_bgm_musyx_arena_cursor), 0, &k_tag_snd_proj);
    if (g_bgm_musyx_arena_cursor & BGM_ALIGN_16_MASK) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + BGM_ALIGN_16_MASK) & ~BGM_ALIGN_16_MASK;
    }
    g_snd_musyx_pool_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(BGM_ROM_ID_MUSYX_POOL, F5_PTR(void, g_bgm_musyx_arena_cursor), 0, &k_tag_snd_pool);
    if (g_bgm_musyx_arena_cursor & BGM_ALIGN_16_MASK) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + BGM_ALIGN_16_MASK) & ~BGM_ALIGN_16_MASK;
    }
    g_snd_musyx_sdir_ptr = g_bgm_musyx_arena_cursor;
    g_bgm_musyx_arena_cursor += rom_archive_load_entry(BGM_ROM_ID_MUSYX_SDIR, F5_PTR(void, g_bgm_musyx_arena_cursor), 0, &k_tag_snd_smpdir);
    if (g_bgm_musyx_arena_cursor & BGM_ALIGN_16_MASK) {
        g_bgm_musyx_arena_cursor = (g_bgm_musyx_arena_cursor + BGM_ALIGN_16_MASK) & ~BGM_ALIGN_16_MASK;
    }
    g_snd_musyx_samp_rom_addr = rom_archive_get_entry_addr(BGM_ROM_ID_MUSYX_SAMP);
    speech_player_set_bank(F5_PTR(void, rom_archive_get_entry_addr(BGM_ROM_ID_SPEECH_BANK)), NULL);
    sndAddListener(&g_sebank_3d_listener, &g_snd_listener_pos, &g_snd_listener_dir, &g_snd_listener_heading, &k_snd_listener_up_vec, BGM_LISTENER_MIN_DIST_F, BGM_LISTENER_MAX_DIST_F, BGM_LISTENER_MAX_DIST_F, 0, BGM_VOL_MAX);
    bgm_ctrl_reset_channels_and_mode();
}

void bgm_ctrl_reset_channels_and_mode(void) {
    bgm_ctrl_reset_se_channels();
    bgm_ctrl_set_output_mode_noop(1);
}

void bgm_ctrl_stop_all_and_unload(void) {
    u32 i;

    sndVolume(BGM_VOL_MAX, 0, INVALID_IDX_U8);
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
#if defined(__mips__) || defined(_MIPS_SZPTR)
    ((void (*)(s32))bgmseq_stop_all_musyx)(0);
#else
    bgmseq_stop_all_musyx();
#endif
    for (i = 0; i < 8; i++) {
        if (g_snd_se_group_handles[i] >= 0) {
            g_snd_se_group_handles[i] = -1;
        }
    }
    se_bank_pop_all_groups();
}

void bgm_ctrl_stop_all_se(void) {
#if defined(__mips__) || defined(_MIPS_SZPTR)
    ((void (*)(s32))bgmseq_stop_all_musyx)(0);
#else
    bgmseq_stop_all_musyx();
#endif
}

void bgm_ctrl_reset_se_channels(void) {
    s32 i;

    g_snd_bgm_fade_state = 0;
    g_snd_bgm_fade_timer = 0;
    g_snd_master_vol_lr = BGM_VOL_LR_MAX;
    g_bgm_default_reverb_lr = BGM_PAN_REVERB_LR_DEFAULT;
    g_bgm_default_pan_lr = BGM_PAN_REVERB_LR_DEFAULT;
    g_bgm_default_voice_vol_lr = BGM_VOL_LR_MAX;
    g_snd_se_group_handles[7] = -1;
    g_snd_se_group_handles[6] = -1;
    g_snd_se_group_handles[5] = -1;
    g_snd_se_group_handles[4] = -1;
    g_snd_se_group_handles[3] = -1;
    g_snd_se_group_handles[2] = -1;
    g_snd_se_group_handles[1] = -1;
    g_snd_se_group_handles[0] = -1;
    for (i = BGM_SFX_CHAN_COUNT; i != 0; ) {
        i--;
        g_snd_sfx_chan_prios[i].a = 0;
        g_snd_sfx_chan_prios[i].b = 0;
        g_snd_sfx_voice_handles[i] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 0] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 1] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 2] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 3] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 4] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 5] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 6] = 0;
        ((s32 *)g_snd_sfx_chan_queue)[i * 9 + 7] = 0;
    }
    g_snd_edh_bank_ptrs.room_dup_ptr = 0;
    g_snd_edh_bank_ptrs.enemy_ptr = 0;
    g_snd_edh_bank_ptrs.room_ptr = 0;
    g_snd_edh_bank_ptrs.core_ptr = (s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8) + BGM_ARENA_CORE_EDH_OFS);
    g_snd_edh_bank_ptrs.weapon_ptr = (s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8) + BGM_ARENA_WPN_EDH_OFS);
}

void bgm_ctrl_clear_non_looping_se(void) {
    s32 i;

    for (i = BGM_SFX_CHAN_COUNT; i != 0; ) {
        i--;
    }
    for (i = BGM_SFX_CHAN_COUNT; i != 0; ) {
        i--;
        if (((SfxChanQueueEntry *)g_snd_sfx_chan_queue)[i].channel_mode != 4 || ((SfxChanQueueEntry *)g_snd_sfx_chan_queue)[i].priority != 3) {
            ((SfxChanQueueEntry *)g_snd_sfx_chan_queue)[i].state = 0;
            ((SfxChanQueueEntry *)g_snd_sfx_chan_queue)[i].timer = 0;
        }
    }
}

void bgm_ctrl_clear_bank_slots(void) {
    u32 i;
    u32 j;

    for (i = 0; i < BGM_SEQ_SLOT_COUNT; i++) {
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
    s32 i;

    bgm_ctrl_clear_bank_slots();
    g_bgm_active_sub_flags = 0;
    g_bgm_main_active_flag = 0;
    g_bgm_cur_room_track_pair[1] = INVALID_IDX_U8;
    g_bgm_cur_room_track_pair[0] = INVALID_IDX_U8;
    i = 3;
    do {
        i--;
        ((u32 *)g_snd_bgm_slot_states)[i * 2] = BGM_SLOT_STATE_EMPTY_PACKED;
        (((u32 *)g_snd_bgm_slot_states) + 1)[i * 2] = BGM_SLOT_VOL_DEFAULT_PACKED;
    } while (i != 0);
    g_snd_door_edh_loaded_flag = 0;
}

void bgm_ctrl_set_output_mode_noop(s32 mode) {

}

void bgm_ctrl_set_stereo_mode(u8 stereo_mode) {
    s32 cd_mode;

    if (stereo_mode) {
        sndOutputMode(1);
        cd_mode = 0;
    } else {
        sndOutputMode(0);
        cd_mode = 1;
    }
    rom_cd_stub_set_mode(cd_mode);
}

void bgm_ctrl_load_player_se_bank(u8 player_id, s32 unused_mode) {
    s32 buf;

    task_sleep(1);
    if (g_snd_se_group_handles[4] >= 0) {
        se_bank_remove_group(4, 1);
        g_snd_se_group_handles[4] = -1;
    }
    buf = ((s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + BGM_ARENA_PL_EDH_OFS) & ~BGM_ALIGN_16_MASK;
    g_snd_edh_bank_player_ptr = buf;
    do {
        rom_archive_load_entry(k_bgm_pl_se_edh_rom_ids[player_id], F5_PTR(void, buf), 1, &k_tag_core_edh);
        g_snd_se_group_handles[4] = se_bank_push_group(k_bgm_pl_se_group_ids[player_id], 4, 1);
        ((SndSfxIdTablePtrs *)g_snd_sfx_id_table_ptrs)->player_sfx_table = k_bgm_pl_se_sfx_table_ptrs[player_id];
        task_sleep(1);
    } while (g_snd_se_group_handles[4] == -1);
}

void bgm_ctrl_load_weapon_se_bank(u8 weapon_id) {
    u8 *buf = F5_PTR_GET(g_arena_asset_work_buf, u8) + BGM_ARENA_WPN_EDH_OFS;
    if (g_snd_se_group_handles[1] >= 0) {
        se_bank_remove_group(5, 1);
        g_snd_se_group_handles[1] = -1;
    }
    do {
        rom_archive_load_entry(k_bgm_wpn_se_edh_rom_ids[weapon_id], buf, 1, k_tag_arms_edt);
        g_snd_se_group_handles[1] = se_bank_push_group(k_bgm_wpn_se_group_ids[weapon_id], 5, 1);
        g_snd_sfx_id_table_ptrs[1] = k_bgm_wpn_se_sfx_table_ptrs[weapon_id];
    } while (g_snd_se_group_handles[1] == -1);
}

void bgm_ctrl_select_stage_bgm_table(void) {
    g_bgm_stage_voice_ready_flag = 0;
    g_bgm_stage_voice_ready_flag = 1;
    g_bgm_stage_voice_table_ptr = F5_PTR_GET(k_bgm_stage_voice_table_ptrs[(((GameStateStageBgm *)g_game_state)->game_flags & S32_SIGN_BIT) != 0], s32)[((GameStateStageBgm *)g_game_state)->stage_id + 1];
}

void bgm_ctrl_load_room_se_bank(void) {
    bgm_ctrl_select_stage_bgm_table();
    g_snd_edh_bank_ptrs.room_ptr = g_snd_edh_bank_ptrs.room_dup_ptr = F5_PTR_GET(((GameStateRoomSe *)g_game_state)->rdt_hdr, RdtBgmHeader)->room_edh_ptr;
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
    if (((GameStateRoomSe *)g_game_state)->sys_flags & BGM_SYS_FLAG_EXTRA_ROOM_SE) {
        g_snd_sfx_id_table_room_ptr[0] = *F5_PTR_GET(k_bgm_room_se_sfx_table_extra_ptr, s32);
        g_snd_se_group_handles[2] = se_bank_push_group(*F5_PTR_GET(k_bgm_room_se_group_id_extra_ptr, u16), 6, 1);
    } else {
        g_snd_sfx_id_table_room_ptr[0] = F5_PTR_GET(k_bgm_room_se_sfx_table_ptrs[((GameStateRoomSe *)g_game_state)->stage_id], s32)[((GameStateRoomSe *)g_game_state)->room_id];
        g_snd_se_group_handles[2] = se_bank_push_group(F5_PTR_GET(k_bgm_room_se_group_id_ptrs[((GameStateRoomSe *)g_game_state)->stage_id], u16)[((GameStateRoomSe *)g_game_state)->room_id], 6, 1);
    }
    g_snd_room_reverb_amount = F5_PTR_GET(((GameStateRoomSe *)g_game_state)->rdt_hdr, RdtBgmHeader)->reverb_level << 2;
}

void bgm_ctrl_load_enemy_se_bank(void) {
    u8 idx = ((GameStateEnemySe *)g_game_state)->enemy_se_idx;

    if (idx != INVALID_IDX_U8) {
        g_snd_edh_bank_enemy_ptr[0] = ((s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + BGM_ARENA_EM_EDH_OFS) & ~BGM_ALIGN_16_MASK;
        rom_archive_load_entry(k_bgm_em_se_edh_rom_ids[idx], F5_PTR(void, g_snd_edh_bank_enemy_ptr[0]), 1, &k_tag_enem_edt);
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

void bgm_ctrl_copy_room_bgm_table(u16 *src_table) {
    s32 i = BGM_ROOM_TABLE_ENTRIES;

    do {
        i--;
        ((GameStateRoomBgmTable *)g_game_state)->arr[i] = src_table[i];
    } while (i != 0);
}

void bgm_ctrl_room_prepare_bgm(void) {
    u32 b0, b1;
    s32 changed;

    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    if ((((GameStateRoomBgmPrep *)g_game_state)->sys_flags & BGM_SYS_FLAG_MUTE_ROOM_BGM) != 0) {
        return;
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    F5_PTR_SET(g_bgm_room_track_pair_ptr, BgmPair, &g_room_bgm_table[k_bgm_stage_room_base_offsets[((GameStateRoomBgmPrep *)g_game_state)->stage_id]]);
    F5_PTR_ADD(g_bgm_room_track_pair_ptr, BgmPair, ((GameStateRoomBgmPrep *)g_game_state)->room_id);
    b0 = F5_PTR_GET(g_bgm_room_track_pair_ptr, BgmPair)->main_track;
    b1 = F5_PTR_GET(g_bgm_room_track_pair_ptr, BgmPair)->sub_track;
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    while (g_snd_bgm_fade_state != 0) {
        task_sleep(1);
    }
    g_rdt_load_step_counters[g_rdt_load_step_depth]++;
    g_rdt_load_step_depth++;
    if ((b0 & BIT_MASK_6) != (((BgmPair *)g_bgm_cur_room_track_pair)->main_track & BIT_MASK_6)) {
        changed = 1;
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 0;
        if ((s8)sndmgr_load_main_bgm() != 0) {
            g_snd_bgm_slot_states[0].pending_mode = INVALID_IDX_U8;
        } else {
            g_snd_bgm_slot_states[0].pending_mode = b0 >> 6;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 1;
    } else {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 2;
        changed = 0;
        if ((b0 >> 6) != 0) {
            if (g_snd_bgm_slot_states[0].play_state != 0 && g_snd_bgm_slot_states[0].play_state != INVALID_IDX_U8) {
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 3;
                bgmseq_fade_slot(g_snd_bgm_slot_states[0].seq_slot, BGM_VOL_MAX, BGM_FADE_DURATION_FRAMES);
                g_rdt_load_step_counters[g_rdt_load_step_depth] = 4;
                g_snd_bgm_slot_states[0].play_state = BGM_PLAY_STATE_FADING_OUT;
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
    if ((b1 & BIT_MASK_6) != (((BgmPair *)g_bgm_cur_room_track_pair)->sub_track & BIT_MASK_6) || changed == 1) {
        g_rdt_load_step_counters[g_rdt_load_step_depth] = 9;
        if ((s8)sndmgr_load_sub_bgm() != 0) {
            g_snd_bgm_slot_states[1].pending_mode = INVALID_IDX_U8;
            g_snd_bgm_slot_states[2].pending_mode = INVALID_IDX_U8;
        } else {
            g_snd_bgm_slot_states[1].pending_mode = ((b1 & HALFWORD_MASK) >> 6) & 1;
            g_snd_bgm_slot_states[2].pending_mode = (b1 & HALFWORD_MASK) >> 7;
        }
        g_rdt_load_step_counters[g_rdt_load_step_depth] = BGM_LOAD_STEP_SUB_LOADED;
    } else {
        if (((b1 >> 6) & 1) && g_snd_bgm_slot_states[1].play_state != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = BGM_LOAD_STEP_SUB1_FADE_BEGIN;
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].seq_slot, BGM_VOL_MAX, BGM_FADE_DURATION_FRAMES);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = BGM_LOAD_STEP_SUB1_FADE_DONE;
        }
        if ((b1 >> 7) != 0 && g_snd_bgm_slot_states[2].play_state != 0) {
            g_rdt_load_step_counters[g_rdt_load_step_depth] = BGM_LOAD_STEP_SUB2_FADE_BEGIN;
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].seq_slot, BGM_VOL_MAX, BGM_FADE_DURATION_FRAMES);
            g_rdt_load_step_counters[g_rdt_load_step_depth] = BGM_LOAD_STEP_SUB2_FADE_DONE;
        }
    }
    g_rdt_load_step_depth--;
    *(BgmPair *)g_bgm_cur_room_track_pair = *F5_PTR_GET(g_bgm_room_track_pair_ptr, BgmPair);
}

void bgm_ctrl_room_fadeout_bgm(void) {
    s32 i;
    u8 *p;

    if (((GameStateRoomBgmFade *)g_game_state)->sys_flags & BGM_SYS_FLAG_MUTE_ROOM_BGM) {
        return;
    }
    F5_PTR_SET(g_bgm_room_track_pair_ptr, BgmPair, &g_room_bgm_table[k_bgm_stage_room_base_offsets[((GameStateRoomBgmFade *)g_game_state)->stage_id]]);
    p = F5_PTR_GET(g_bgm_room_track_pair_ptr, u8) + ((GameStateRoomBgmFade *)g_game_state)->room_id * 2;
    F5_PTR_SET(g_bgm_room_track_pair_ptr, BgmPair, (BgmPair *)p);
    if ((p[0] & BIT_MASK_6) != (g_bgm_cur_room_track_pair[0] & BIT_MASK_6)) {
        sndmgr_fade_out_bgm(BGM_FADE_DURATION_FRAMES, BGM_FADE_MAIN_RATE);
        return;
    }
    if ((p[1] & BIT_MASK_6) != (g_bgm_cur_room_track_pair[1] & BIT_MASK_6)) {
        if (g_snd_bgm_slot_states[1].play_state == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[1].seq_slot, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].seq_slot, BGM_VOL_MAX, BGM_FADE_DURATION_FRAMES);
            g_snd_bgm_slot_states[1].play_state = BGM_PLAY_STATE_SUB_FADING;
        }
        if (g_snd_bgm_slot_states[2].play_state == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[2].seq_slot, 0) != 0) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].seq_slot, BGM_VOL_MAX, BGM_FADE_DURATION_FRAMES);
            g_snd_bgm_slot_states[2].play_state = BGM_PLAY_STATE_SUB_FADING;
        }
    }
    i = BGM_FADE_DURATION_FRAMES;
    do {
        i--;
        task_sleep(1);
    } while (i != 0);
}

void bgm_ctrl_room_start_bgm(void) {
    if (!(((GameStateRoomBgmStart *)g_game_state)->sys_flags & BGM_SYS_FLAG_MUTE_ROOM_BGM)) {
        if (g_snd_bgm_slot_states[0].pending_mode != INVALID_IDX_U8) {
            if (g_snd_bgm_slot_states[0].pending_mode == 0) {
                if (g_snd_bgm_slot_states[0].seq_slot >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[0].seq_slot);
                    }
                    g_snd_bgm_slot_states[0].play_state = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[1].pending_mode != INVALID_IDX_U8) {
            if (g_snd_bgm_slot_states[1].pending_mode == 0) {
                if (g_snd_bgm_slot_states[1].seq_slot >= 0) {
                    if (k_bgm_playback_enabled != 0) {
                        bgmseq_resume_slot(g_snd_bgm_slot_states[1].seq_slot);
                    }
                    g_snd_bgm_slot_states[1].play_state = 1;
                }
            }
        }
        if (g_snd_bgm_slot_states[2].pending_mode != INVALID_IDX_U8) {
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
