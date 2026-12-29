/* game/sys/sound_manager.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define SND_SYS_FLAG_AUDIO_DISABLED  0x2000
#define SND_SYS_FLAG_KEEP_MUSYX      0x02000000
#define SND_MAIN_BGM_WORK_OFS        0x3400
#define SND_SUB_BGM1_WORK_OFS        0x9400
#define SND_SUB_BGM2_WORK_OFS        0xC400
#define SND_BGM_MAX_VOL              0x7F
#define SND_BGM_FADE_MODE_MASTER_VOL 0x18
#define SND_MASTER_VOL_DECAY_NUM     98
#define SND_VOL_PERCENT_DENOM        100
#define SND_VOL_PERCENT_DENOM_U      100U
#define SND_MASTER_VOL_LR_FULL       0x007F007F
#define SND_BGM_CMD_FADE_FRAMES      90
#define SND_BGM_PLAY_STATE_FADING    50
#define SND_ACTOR_FLAG_ALT_SFX_BANK  0x2000
#define SND_ACTOR_ALT_SFX_OFFSET     16
#define SND_SFX_QUEUE_ITEM_SIZE      36
#define SND_ACTOR_ID_SHERRY_STEP     13
#define SND_ACTOR_ID_SMALL_STEP      15
#define SND_FOOTSTEP_TYPE_PLAYER_ALT 11
#define SND_FOOTSTEP_TYPE_WATER      0x1A
#define SND_SPLASH_FOOT_OFFSET_Z     160
#define SND_SPLASH_DEPTH_SMALL_MAX   500
#define SND_SPLASH_DEPTH_STD_MAX     1200
#define SND_RUMBLE_SPLASH_WALK_A     0x82
#define SND_RUMBLE_SPLASH_RUN_A      0x32
#define SND_RUMBLE_SPLASH_DUR        0x64
#define SND_RUMBLE_SPLASH_TAIL       0x55
#define SND_RUMBLE_SPLASH_STEP       10
#define SND_SPLASH_OFS_SMALL_WALK    100
#define SND_SPLASH_OFS_SMALL_RUN     300
#define SND_SPLASH_OFS_STD_WALK      200
#define SND_SPLASH_OFS_STD_RUN       600
#define SND_ESP_SPLASH_WALK_FWD      0x1A000E00
#define SND_ESP_SPLASH_WALK_SIDE     0x1A000C00
#define SND_ESP_SPLASH_SMALL_RUN_FWD 0x1A001200
#define SND_ESP_SPLASH_STD_RUN_FWD   0x1A001600
#define SND_ESP_SPLASH_STD_RUN_SIDE  0x1A001100
#define SND_SFX_FALLBACK_CHAN        23
#define SND_SFX_CHAN_COUNT           24
#define SND_SFX_STD_CHAN_COUNT       16
#define SND_SFX_PRIO_CLEAR_LIMIT     22
#define SND_FADE_CHAN_STEPS          16
#define SND_EMITTER_MAX_DIST_F       40000.0f
#define SND_EMITTER_DEFAULT_VOL      0x7F
#define SND_EMITTER_GAIN_SCALE       0x1F
#define SND_FX_DEFAULT_VOL           0xFF
#define SND_FX_DEFAULT_PAN           0x3F
#define SND_FADE_CHAN_VOL_STEP       0x2FA
#define SND_DOOR_EDH_BUF_ALIGN_OFS   0x300F

typedef enum SndBgmFadeState {
    SND_BGM_FADE_IDLE   = 0,
    SND_BGM_FADE_ACTIVE = 1,
    SND_BGM_FADE_FINISH = 2
} SndBgmFadeState;

typedef enum SndBgmCmd {
    SND_BGM_CMD_NONE     = 0,
    SND_BGM_CMD_PLAY     = 1,
    SND_BGM_CMD_STOP     = 2,
    SND_BGM_CMD_RESUME   = 3,
    SND_BGM_CMD_PAUSE    = 4,
    SND_BGM_CMD_FADE_OUT = 5
} SndBgmCmd;

typedef struct {
    u8 pad0[0x19A3C];
    s32 sys_flags;
} SndGameStateFlags;
typedef struct {
    u8 play_state;
    u8 track_id;
    s8 seq_slot;
    u8 flags;
    s16 volume;
    s16 target_vol;
} BgmSlotState;
typedef struct {
    u16 group_id;
    u16 sample_ids[4];
    u16 seq_ids[4];
} BgmSampleSlotReq;
typedef struct {
    u8 pad_0[0x19A3C];
    s32 sys_flags;
} SndSubBgmGameState;
typedef struct {
    u8 pad_0[6];
    s8 sub_bgm1_group;
    s8 sub_bgm2_group;
} SndSeGroupSlotPair;
typedef struct {
    u8 pad_0[8];
    u8 slot1_active;     /* 80119eec */
    u8 pad_9;
    s8 slot1_seq;     /* 80119eee */
    u8 pad_B;
    s16 slot1_vol;    /* 80119ef0 */
    u8 pad_E[2];
    u8 slot2_active;    /* 80119ef4 */
    u8 pad_11;
    s8 slot2_seq;    /* 80119ef6 */
    u8 pad_13;
    s16 slot2_vol;   /* 80119ef8 */
} SndSubBgmSlotPair;
typedef struct {
    u8 pad[0x19A3C];
    s32 sys_flags;
} SndFadeGameState;
typedef struct {
    u8 play_state;
    u8 pad0;
    s8 seq_slot;
    u8 pad1[5];
} BgmFadeSlotState;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} SndFadeUpdGameState;
typedef struct {
    u8 play_state;
    u8 track_id;
    s8 seq_slot;
    s16 volume;
    u8 pad6[2];
} BgmCmdSlotState;
typedef union {
    s32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
} SndMasterVolLR;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} SndCmdGameState;
typedef struct {
    u8 pad0[0x14];
    s32 track_ptrs[4];
    s8 track_vols[3];
    u8 pad27[0x15];
} BgmSeqSlotWork;
typedef union {
    s32 w;
    u8 b[4];
} SndEntry;
typedef struct {
    s8 prio;
    s8 chan_idx;
} SndChanPrioSigned;
typedef struct {
    s8 active;
    s8 sfx_idx;
    u8 pad_2[2];
    s16 bank_id;
    s16 attr_flags;
    s16 extra_param;
    u8 pad_A[8];
    s16 vol_flag;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    s16 reverb_on;
} SndSfxQueueItemSigned;
typedef struct {
    s32 be_flg;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} SndActorWork;
typedef struct {
    u8 prio;
    u8 chan_idx;
} SndChanPrio;
typedef struct {
    u8 active;
    u8 sfx_idx;
    u8 pad02[2];
    s16 bank_id;
    s16 attr_flags;
    s16 pan_param;
    u8 pad0A[8];
    s16 is_3d;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    s16 reverb_on;
} SndSfxQueueItem;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x38];
    u8 world_mat[0x1A];
    s16 pos_y;
    u8 pad54[0x124];
} SndActorPart;
typedef struct {
    u8 pad00[8];
    u8 actor_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    u8 floor_no;
    u8 pad1A3[5];
    s16 water_y;
    u8 pad1AA[0x8A];
    F5_PTR_CELL(SndActorPart) parts;
    u8 pad238[0x48];
    u32 footstep_override;
} SndFootstepActor;
typedef union {
    s32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} SndEdhBankEntry;
typedef struct {
    u8 prio;
    u8 chan_idx;
} SndFootstepChanPrio;
typedef struct {
    u8 active;
    u8 sfx_idx;
    u8 pad02[2];
    s16 bank_id;
    s16 attr_flags;
    s16 pan_param;
    u8 pad0A[8];
    s16 is_3d;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    s16 reverb_on;
} SndFootstepQueueItem;
typedef struct {
    u8 pad00[0x19AE6];
    s16 cam_yaw;
} SndFootstepGameState;
typedef struct {
    u8 prio;
    u8 chan_idx;
} SndFlushChanPrio;
typedef struct {
    u8 active;             /* 0x00: wait *var_s3 is s32? No, var_s3 is s32* -> 0x00..0x03? Wait: var_s2 is +0x20, var_s2 - 0x1F = +0x01! So 0x00 is u8, 0x01 is u8, 0x04 is s16! */
    u8 sfx_idx;
    u8 pad02[2];
    s16 bank_id;
    u8 pad06[0xC];
    s16 is_3d;
    u8 pos_xyz[0xC];
    u16 reverb_on;
    u16 pad22;
} SndFlushQueueItem;
typedef struct { u8 prio; u8 chan_idx; } SndPrioSlot;
typedef struct {
    u8 play_state;
    u8 track_id;
    s8 seq_slot;
    u8 flags;
    s16 volume;
    s16 target_vol;
} BgmPauseSlotState;
typedef struct {
    u8 pad0[0xC];
    u8 door_se_bank_idx;
} SndRoomDoorInfo;
typedef struct {
    u8 pad0[0x184A8];
    F5_PTR_CELL(SndRoomDoorInfo) room_door_info;
} SndDoorBankGameState;

extern u16 k_snd_main_bgm_track_table[][7];
extern s32 k_bgm_playback_enabled;
extern s32 g_bgm_main_active_flag;
extern F5_PTR_CELL(u8) g_bgm_room_track_pair_ptr;
extern u16 k_snd_sub_bgm_track_table[][5];
extern u8 k_snd_sub_bgm_pair_map[];
extern u8 g_snd_se_group_handle_sub_bgm2;
extern u8 g_snd_bgm_slot1_active_flag;
extern u8 g_snd_bgm_slot2_active_flag;
extern u8 g_snd_bgm_fade_state;
extern u8 g_snd_bgm_fade_timer;
extern u8 g_snd_bgm_fade_mode;
extern SndMasterVolLR g_snd_master_vol_lr;
extern BgmSeqSlotWork g_bgmseq_slots[];
extern s16 g_room_bgm_table[];
extern u8 k_bgm_stage_room_base_offsets[];
extern u8 g_snd_room_reverb_amount;
extern s8 g_snd_se_group_handle_enemy;
extern F5_PTR_CELL(SndEntry) g_snd_edh_bank_enemy_ptr;
extern F5_PTR_CELL(SndEdhBankEntry) g_snd_edh_bank_room_ptr;
extern F5_PTR_CELL(SndEdhBankEntry) g_snd_edh_bank_player_ptr;
extern u8 k_snd_reverb_depth_presets[4];
extern u8 g_snd_se_master_vol;
extern s32 g_snd_sfx_voice_handles[];
extern s32 k_tag_door_edh;
extern u16 k_snd_door_edh_rom_ids[];
extern s32 k_snd_door_sfx_id_table[];
extern u16 k_snd_door_se_group_ids[];
extern u16 g_snd_door_edh_loaded_flag;
extern u8 k_snd_main_bgm_muted_init_ids[];
extern u8 k_snd_sub_bgm_muted_init_ids[];

extern u16 se_bank_remove_group(u16, u16);
extern void task_sleep(s32);
extern void bgmseq_stop_all_musyx(void);
extern void bgmseq_set_master_volume(s16, s16);
extern void bgmseq_resume_slot(s8);
extern void bgmseq_pause_slot(s8);
extern void bgmseq_apply_track_volumes(s8);
extern s32 camutil_bswap16(s16);
u8 flr_get_footstep_type_at(s32, s32, u32);
void pad_rumble_add_ramp(u32, u32, u32, u32);
void esp_spawn_basic(u32, s16, void *, SVECTOR *);
extern s32 sndAddEmitter(s32, void *, void *, f32, s32, s32, u16, s32, u8);
extern s32 sndFXReverb(u32, u8);
extern s32 sndFXStart(u16, s32, s32);
extern s32 sndFXCheck(s32);
extern s32 sndFXKeyOff(s32);
extern void sndFXVolume(s32, u8);
extern s32 gte_ratan(s32);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
typedef void (*SndCheckChPriorityRawFn)(u32, u32, u32);

extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_game_state[];
extern BgmSlotState g_snd_bgm_slot_states[3];
extern F5_PTR_CELL(SndEntry) g_snd_edh_bank_ptrs[];
extern s8 g_snd_se_group_handles[];
extern u8 g_snd_sfx_chan_prios[];
extern u8 g_snd_sfx_chan_queue[];
extern F5_PTR_CELL(u16) g_snd_sfx_id_table_ptrs[];

extern void bgmseq_fade_slot(s8, s32, s32);
extern s16 bgmseq_is_slot_playing(s8, s32);
extern void bgmseq_release_slot(s8);
extern void bgmseq_set_slot_volume(s8, s16, s16);
extern void bgmseq_start_or_toggle(s8, s32, s32, s16);
extern void bgmseq_stop_slot(s8);
extern s8 se_bank_load_sample_slot(BgmSampleSlotReq, void *);
extern s8 se_bank_push_group(u16, s32, s32);
u8 sndmgr_check_ch_priority(u8 ch, s32 prio_bits);
s32 sndmgr_is_main_bgm_muted_init(s32 track_id);
s32 sndmgr_is_sub_bgm_muted_init(s32 track_id);

s32 sndmgr_load_main_bgm(void) {

    BgmSampleSlotReq arg;
    u32 idx;
    u16 *src;
    s8 ch;

    if (!(((SndGameStateFlags *)g_game_state)->sys_flags & SND_SYS_FLAG_AUDIO_DISABLED)) {
        g_bgm_main_active_flag = 0;
        if (g_snd_bgm_slot_states[0].seq_slot >= 0) {
            if (g_snd_bgm_slot_states[0].play_state != 0) {
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[0].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[0].seq_slot);
                }
                g_snd_bgm_slot_states[0].play_state = 0;
            }
            bgmseq_release_slot(g_snd_bgm_slot_states[0].seq_slot);
            g_snd_bgm_slot_states[0].seq_slot = -1;
        }
        if (g_snd_se_group_handles[5] >= 0) {
            se_bank_remove_group(1, 1);
            g_snd_se_group_handles[5] = -1;
        }
        if (*F5_PTR_GET(g_bgm_room_track_pair_ptr, u8) == INVALID_IDX_U8) {
            return -1;
        }
        if (g_snd_bgm_slot_states[1].seq_slot >= 0) {
            if (g_snd_bgm_slot_states[1].play_state != 0) {
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[1].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[1].seq_slot);
                }
                g_snd_bgm_slot_states[1].play_state = 0;
            }
            bgmseq_release_slot(g_snd_bgm_slot_states[1].seq_slot);
            g_snd_bgm_slot_states[1].seq_slot = -1;
        }
        if (g_snd_bgm_slot_states[2].seq_slot >= 0) {
            if (g_snd_bgm_slot_states[2].play_state != 0) {
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[2].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[2].seq_slot);
                }
                g_snd_bgm_slot_states[2].play_state = 0;
            }
            bgmseq_release_slot(g_snd_bgm_slot_states[2].seq_slot);
            g_snd_bgm_slot_states[2].seq_slot = -1;
        }
        if (g_snd_se_group_handles[6] >= 0) {
            se_bank_remove_group(2, 1);
            g_snd_se_group_handles[6] = -1;
        }
        if (g_snd_se_group_handles[7] >= 0) {
            se_bank_remove_group(3, 1);
            g_snd_se_group_handles[7] = -1;
        }
        idx = *F5_PTR_GET(g_bgm_room_track_pair_ptr, u8) & BIT_MASK_6;
        src = k_snd_main_bgm_track_table[idx];
        arg.group_id = *src++;
        arg.sample_ids[0] = *src++;
        arg.sample_ids[1] = *src++;
        arg.sample_ids[2] = *src++;
        arg.sample_ids[3] = INVALID_IDX_U16;
        arg.seq_ids[0] = *src++;
        arg.seq_ids[1] = *src++;
        arg.seq_ids[2] = *src++;
        arg.seq_ids[3] = INVALID_IDX_U16;
        g_snd_se_group_handles[5] = se_bank_push_group(arg.group_id, 1, 1);
        ch = se_bank_load_sample_slot(arg, F5_PTR_GET(g_arena_asset_work_buf, u8) + SND_MAIN_BGM_WORK_OFS);
        g_snd_bgm_slot_states[0].seq_slot = ch;
        if (ch >= 0) {
            if (k_bgm_playback_enabled != 0) {
                bgmseq_start_or_toggle(g_snd_bgm_slot_states[0].seq_slot, 0, 1, sndmgr_is_main_bgm_muted_init(idx));
            }
            bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].seq_slot, g_snd_bgm_slot_states[0].volume, g_snd_bgm_slot_states[0].volume);
        }
        g_snd_bgm_slot_states[0].play_state = 0;
        return 0;
    }
    return 0;
}

s32 sndmgr_load_sub_bgm(void) {

    BgmSampleSlotReq arg;
    u32 idx;
    u8 id1, id2;
    u16 *p;

    if (((SndSubBgmGameState *)g_game_state)->sys_flags & SND_SYS_FLAG_AUDIO_DISABLED) {
        return 0;
    }

    if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq >= 0) {
        if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_active != 0) {
            if (bgmseq_is_slot_playing(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq, 0) != 0) {
                bgmseq_stop_slot(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq);
                while (bgmseq_is_slot_playing(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq, 0) != 0) {
                    task_sleep(1);
                }
            }
            g_snd_bgm_slot1_active_flag = 0;
        }
        bgmseq_release_slot(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq);
        ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq = -1;
    }

    if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq >= 0) {
        if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_active != 0) {
            if (bgmseq_is_slot_playing(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq, 0) != 0) {
                bgmseq_stop_slot(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq);
                while (bgmseq_is_slot_playing(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq, 0) != 0) {
                    task_sleep(1);
                }
            }
            g_snd_bgm_slot2_active_flag = 0;
        }
        bgmseq_release_slot(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq);
        ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq = -1;
    }

    if (((SndSeGroupSlotPair *)g_snd_se_group_handles)->sub_bgm1_group >= 0) {
        se_bank_remove_group(2, 1);
        ((SndSeGroupSlotPair *)g_snd_se_group_handles)->sub_bgm1_group = -1;
    }
    if (((SndSeGroupSlotPair *)g_snd_se_group_handles)->sub_bgm2_group >= 0) {
        se_bank_remove_group(3, 1);
        ((SndSeGroupSlotPair *)g_snd_se_group_handles)->sub_bgm2_group = -1;
    }

    idx = F5_PTR_GET(g_bgm_room_track_pair_ptr, u8)[1];
    if (idx == INVALID_IDX_U8) {
        return -1;
    }

    id1 = k_snd_sub_bgm_pair_map[(idx & BIT_MASK_6) * 2];
    id2 = k_snd_sub_bgm_pair_map[(idx & BIT_MASK_6) * 2 + 1];

    if (id1 != INVALID_IDX_U8) {
        p = k_snd_sub_bgm_track_table[id1];
        arg.group_id = *p++;
        arg.sample_ids[0] = *p++;
        arg.sample_ids[1] = *p++;
        arg.sample_ids[3] = INVALID_IDX_U16;
        arg.sample_ids[2] = INVALID_IDX_U16;
        arg.seq_ids[0] = *p;
        arg.seq_ids[1] = p[1];
        arg.seq_ids[3] = INVALID_IDX_U16;
        arg.seq_ids[2] = INVALID_IDX_U16;
        ((SndSeGroupSlotPair *)g_snd_se_group_handles)->sub_bgm1_group = se_bank_push_group(arg.group_id, 2, 1);
        ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq = se_bank_load_sample_slot(arg, F5_PTR_GET(g_arena_asset_work_buf, u8) + SND_SUB_BGM1_WORK_OFS);
        if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq >= 0) {
            if (k_bgm_playback_enabled != 0) {
                s16 v = sndmgr_is_sub_bgm_muted_init(id1);
                bgmseq_start_or_toggle(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq, 0, 1, v);
            }
            bgmseq_set_slot_volume(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_seq, ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_vol, ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot1_vol);
        }
        g_snd_bgm_slot1_active_flag = 0;
    }

    id1 = (u8)id2;
    if (id1 != INVALID_IDX_U8) {
        p = k_snd_sub_bgm_track_table[id1];
        arg.group_id = *p++;
        arg.sample_ids[0] = *p++;
        arg.sample_ids[1] = *p++;
        arg.seq_ids[0] = *p;
        arg.seq_ids[1] = p[1];
        g_snd_se_group_handle_sub_bgm2 = se_bank_push_group(arg.group_id, 3, 1);
        ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq = se_bank_load_sample_slot(arg, F5_PTR_GET(g_arena_asset_work_buf, u8) + SND_SUB_BGM2_WORK_OFS);
        if (((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq >= 0) {
            if (k_bgm_playback_enabled != 0) {
                s16 v = sndmgr_is_sub_bgm_muted_init(id1);
                bgmseq_start_or_toggle(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq, 0, 1, v);
            }
            bgmseq_set_slot_volume(((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_seq, ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_vol, ((SndSubBgmSlotPair *)g_snd_bgm_slot_states)->slot2_vol);
        }
        g_snd_bgm_slot2_active_flag = 0;
    }

    return 0;
}

void sndmgr_fade_out_bgm(s32 fade_frames, s32 fade_mode) {

    if (!(((SndFadeGameState *)g_game_state)->sys_flags & SND_SYS_FLAG_AUDIO_DISABLED)) {
        g_snd_bgm_fade_mode = fade_mode;
        g_snd_bgm_fade_state = SND_BGM_FADE_ACTIVE;
        g_snd_bgm_fade_timer = fade_frames;
        if (g_snd_bgm_slot_states[0].play_state == 1) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[0].seq_slot, SND_BGM_MAX_VOL, g_snd_bgm_fade_timer);
        }
        if (g_snd_bgm_slot_states[1].play_state == 1) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[1].seq_slot, SND_BGM_MAX_VOL, g_snd_bgm_fade_timer);
        }
        if (g_snd_bgm_slot_states[2].play_state == 1) {
            bgmseq_fade_slot(g_snd_bgm_slot_states[2].seq_slot, SND_BGM_MAX_VOL, g_snd_bgm_fade_timer);
        }
    }
}

void sndmgr_update_bgm_fade(void) {

    s32 i;

    if (((SndFadeUpdGameState *)g_game_state)->sys_flags & SND_SYS_FLAG_AUDIO_DISABLED) {
        return;
    }
    switch (g_snd_bgm_fade_state) {
    case SND_BGM_FADE_IDLE:
        if (g_snd_bgm_slot_states[0].play_state >= 6) {
            if (--g_snd_bgm_slot_states[0].play_state == 5) {
                g_snd_bgm_slot_states[0].play_state = 0;
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[0].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[0].seq_slot);
                }
            }
        }
        if (g_snd_bgm_slot_states[1].play_state >= 6) {
            if (--g_snd_bgm_slot_states[1].play_state == 5) {
                g_snd_bgm_slot_states[1].play_state = 0;
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[1].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[1].seq_slot);
                }
            }
        }
        if (g_snd_bgm_slot_states[2].play_state >= 6) {
            if (--g_snd_bgm_slot_states[2].play_state == 5) {
                g_snd_bgm_slot_states[2].play_state = 0;
                if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[2].seq_slot, 0) != 0) {
                    bgmseq_stop_slot(g_snd_bgm_slot_states[2].seq_slot);
                }
            }
        }
        break;
    case SND_BGM_FADE_ACTIVE:
        g_snd_bgm_fade_timer--;
        if (g_snd_bgm_fade_mode == SND_BGM_FADE_MODE_MASTER_VOL) {
            g_snd_master_vol_lr.h.hi = (g_snd_master_vol_lr.h.hi * SND_MASTER_VOL_DECAY_NUM) / SND_VOL_PERCENT_DENOM;
            g_snd_master_vol_lr.h.lo = (g_snd_master_vol_lr.h.lo * SND_MASTER_VOL_DECAY_NUM) / SND_VOL_PERCENT_DENOM;
            bgmseq_set_master_volume(g_snd_master_vol_lr.h.hi, g_snd_master_vol_lr.h.lo);
        }
        if (g_snd_bgm_fade_timer == 1) {
            i = 3;
            do {
                i--;
                if (g_snd_bgm_slot_states[i].play_state != 0) {
                    g_snd_bgm_slot_states[i].play_state = 0;
                    if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[i].seq_slot, 0) != 0) {
                        bgmseq_stop_slot(g_snd_bgm_slot_states[i].seq_slot);
                    }
                }
            } while (i != 0);
            if (g_snd_bgm_fade_mode == SND_BGM_FADE_MODE_MASTER_VOL) {
                g_snd_master_vol_lr.w = SND_MASTER_VOL_LR_FULL;
                bgmseq_set_master_volume(g_snd_master_vol_lr.h.hi, g_snd_master_vol_lr.h.lo);
            }
            g_snd_bgm_fade_state = SND_BGM_FADE_FINISH;
        }
        break;
    case SND_BGM_FADE_FINISH:
        if (!(((SndFadeUpdGameState *)g_game_state)->sys_flags & SND_SYS_FLAG_KEEP_MUSYX)) {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            ((void (*)(s32))bgmseq_stop_all_musyx)(0);
#else
            bgmseq_stop_all_musyx();
#endif
        }
        g_snd_bgm_fade_timer = 0;
        g_snd_bgm_fade_state = SND_BGM_FADE_IDLE;
        break;
    }
}

void sndmgr_exec_bgm_cmd(u32 cmd_word) {

    u32 idx;
    u32 cmd;
    u32 sub;
    u32 val;

    if (((SndCmdGameState *)g_game_state)->sys_flags & SND_SYS_FLAG_AUDIO_DISABLED) {
        return;
    }
    idx = cmd_word >> 28;
    cmd = (cmd_word >> 24) & BIT_MASK_4;
    sub = cmd_word >> 16;
    val = cmd_word >> 8;
    if (g_snd_bgm_slot_states[idx].track_id == INVALID_IDX_U8 || g_snd_bgm_slot_states[idx].seq_slot == -1) {
        return;
    }
    switch ((u8)cmd) {
    case SND_BGM_CMD_NONE:
        break;
    case SND_BGM_CMD_PLAY:
        bgmseq_set_slot_volume(g_snd_bgm_slot_states[idx].seq_slot, g_snd_bgm_slot_states[idx].volume, g_snd_bgm_slot_states[idx].volume);
        if (k_bgm_playback_enabled != 0) {
            bgmseq_start_or_toggle(g_snd_bgm_slot_states[idx].seq_slot, 1, 1, 0);
        }
        g_snd_bgm_slot_states[idx].play_state = 1;
        break;
    case SND_BGM_CMD_STOP:
        if (g_snd_bgm_slot_states[idx].play_state != 0) {
            if (bgmseq_is_slot_playing(g_snd_bgm_slot_states[idx].seq_slot, 0) != 0) {
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[idx].seq_slot, 0, 0);
                bgmseq_stop_slot(g_snd_bgm_slot_states[idx].seq_slot);
            }
            g_snd_bgm_slot_states[idx].play_state = 2;
        }
        break;
    case SND_BGM_CMD_RESUME:
        bgmseq_set_slot_volume(g_snd_bgm_slot_states[idx].seq_slot, g_snd_bgm_slot_states[idx].volume, g_snd_bgm_slot_states[idx].volume);
        if (k_bgm_playback_enabled != 0) {
            bgmseq_resume_slot(g_snd_bgm_slot_states[idx].seq_slot);
        }
        g_snd_bgm_slot_states[idx].play_state = 1;
        break;
    case SND_BGM_CMD_PAUSE:
        bgmseq_set_slot_volume(g_snd_bgm_slot_states[idx].seq_slot, 0, 0);
        bgmseq_pause_slot(g_snd_bgm_slot_states[idx].seq_slot);
        g_snd_bgm_slot_states[idx].play_state = 4;
        break;
    case SND_BGM_CMD_FADE_OUT:
        bgmseq_fade_slot(g_snd_bgm_slot_states[idx].seq_slot, SND_BGM_MAX_VOL, SND_BGM_CMD_FADE_FRAMES);
        g_snd_bgm_slot_states[idx].play_state = SND_BGM_PLAY_STATE_FADING;
        break;
    }
    if ((u8)val != 0) {
        s8 v = (u8)val - 1;
        if ((u8)sub != 0) {
            if (g_bgmseq_slots[(u8)idx].track_ptrs[(u8)sub - 1] != 0) {
                g_bgmseq_slots[(u8)idx].track_vols[(u8)sub - 1] = v;
                bgmseq_apply_track_volumes(g_snd_bgm_slot_states[(u8)idx].seq_slot);
            }
        } else {
            g_bgmseq_slots[(u8)idx].track_vols[2] = v;
            g_bgmseq_slots[(u8)idx].track_vols[1] = v;
            g_bgmseq_slots[(u8)idx].track_vols[0] = v;
            bgmseq_apply_track_volumes(g_snd_bgm_slot_states[(u8)idx].seq_slot);
        }
    }
}

void sndmgr_set_bank_param_be(u32 packed_param) {
    s16 *p;
    u32 idx = k_bgm_stage_room_base_offsets[(packed_param >> 24) - 1];
    p = &g_room_bgm_table[idx];
    p += (packed_param >> 16) & BYTE_MASK;
    *p = camutil_bswap16((s16)packed_param);
}

void sndmgr_queue_sfx_3d(u32 packed_sfx, s32 *pos_xyz) {


    u32 bank;
    u32 idx;
    u32 vol;
    SndEntry *ent;
    u32 ch;
    u32 cnt;
    u32 pri;
    u32 flag;
    u32 extra;
    u32 b0 = packed_sfx >> 24;

    if (g_snd_se_group_handles[b0] != -1) {
        bank = b0;
        ent = F5_PTR_GET(g_snd_edh_bank_ptrs[bank], SndEntry);
        idx = (packed_sfx >> 16) & BYTE_MASK;
        ent += idx;
        vol = packed_sfx & BYTE_MASK;
        if (ent->w != -1) {
            if (ent->b[0] & S8_SIGN_BIT) {
                bank = ent->b[0] & BIT_MASK_7;
            }
            ch = ent->b[3] & BIT_MASK_5;
            extra = ent->b[2] >> 4;
            cnt = ent->b[3] >> 5;
            flag = ent->b[1] & BIT_MASK_7;
            pri = ent->b[2] & BIT_MASK_4;
            if (!sndmgr_check_ch_priority(ch, pri)) {
                SndSfxQueueItemSigned *sc;
                ((SndChanPrioSigned *)g_snd_sfx_chan_prios)[ch].prio = pri & 7;
                ((SndChanPrioSigned *)g_snd_sfx_chan_prios)[ch].chan_idx = ch;
                sc = F5_PTR(SndSfxQueueItemSigned, (u32)(ch * sizeof(SndSfxQueueItemSigned)) + F5_PTR_ADDR(g_snd_sfx_chan_queue));
                sc->sfx_idx = idx;
                sc->active = 1;
                sc->bank_id = bank;
                sc->attr_flags = flag;
                sc->extra_param = extra;
                if (pos_xyz != 0) {
                    sc->pos_x = (f32)pos_xyz[0];
                    sc->pos_y = (f32)pos_xyz[1];
                    sc->pos_z = (f32)pos_xyz[2];
                }
                sc->vol_flag = vol;
                if (g_snd_room_reverb_amount != 0) {
                    sc->reverb_on = 1;
                } else {
                    sc->reverb_on = 0;
                }
                while (cnt != 0) {
                    cnt--;
                    ch++;
                    ((SndChanPrioSigned *)g_snd_sfx_chan_prios)[ch].prio = pri & 7;
                    ((SndChanPrioSigned *)g_snd_sfx_chan_prios)[ch].chan_idx = ch;
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].sfx_idx = idx;
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].active = 1;
                    extra++;
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].bank_id = bank;
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].attr_flags = flag;
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].extra_param = extra;
                    if (g_snd_room_reverb_amount != 0) {
                        ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].reverb_on = 1;
                    } else {
                        ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].reverb_on = 0;
                    }
                    if (pos_xyz != 0) {
                        ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].pos_x = (f32)pos_xyz[0];
                        ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].pos_y = (f32)pos_xyz[1];
                        ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].pos_z = (f32)pos_xyz[2];
                    }
                    ((SndSfxQueueItemSigned *)g_snd_sfx_chan_queue)[ch].vol_flag = vol;
                }
            }
        }
    }
}

void sndmgr_queue_actor_sfx(u8 sfx_idx, SndActorWork *actor) {

    SndEntry *p;
    s32 ch;
    s32 pri;
    s32 vol;
    u32 pan;
    u32 cnt;
    u32 attr;

    if (actor->be_flg & SND_ACTOR_FLAG_ALT_SFX_BANK) {
        sfx_idx += SND_ACTOR_ALT_SFX_OFFSET;
    }
    vol = 3;
    if (F5_PTR_GET(g_snd_edh_bank_enemy_ptr, SndEntry) == 0) {
        return;
    }
    p = &F5_PTR_GET(g_snd_edh_bank_enemy_ptr, SndEntry)[sfx_idx];
    if (p->w == -1) {
        return;
    }
    if (g_snd_se_group_handle_enemy == -1) {
        return;
    }
    if (p->b[0] & S8_SIGN_BIT) {
        vol = p->b[0] & BIT_MASK_7;
    }
    ch = p->b[3] & BIT_MASK_5;
    pri = p->b[2] & BIT_MASK_4;
    if (sndmgr_check_ch_priority(ch, pri) != 0) {
        return;
    }
    attr = p->b[1];
    pan = p->b[2];
    cnt = p->b[3];
    ((SndChanPrio *)g_snd_sfx_chan_prios)[ch].prio = pri & 7;
    ((SndChanPrio *)g_snd_sfx_chan_prios)[ch].chan_idx = ch;
    {
        SndSfxQueueItem *c = F5_PTR(SndSfxQueueItem, (u32)(ch * SND_SFX_QUEUE_ITEM_SIZE) + F5_PTR_ADDR(g_snd_sfx_chan_queue));
        c->active = 1;
        c->sfx_idx = sfx_idx;
        c->bank_id = vol;
        pan >>= 4;
        cnt >>= 5;
        attr &= BIT_MASK_7;
        c->attr_flags = attr;
        c->pan_param = pan;
        c->pos_x = (f32)actor->pos_x;
        c->pos_y = (f32)actor->pos_y;
        c->pos_z = (f32)actor->pos_z;
        c->is_3d = 1;
        if (g_snd_room_reverb_amount != 0) {
            c->reverb_on = 1;
        } else {
            c->reverb_on = 0;
        }
    }
    while (cnt != 0) {
        cnt--;
        ch++;
        ((SndChanPrio *)g_snd_sfx_chan_prios)[ch].prio = pri & 7;
        ((SndChanPrio *)g_snd_sfx_chan_prios)[ch].chan_idx = ch;
        pan++;
        if (g_snd_room_reverb_amount != 0) {
            ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].reverb_on = 1;
        } else {
            ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].reverb_on = 0;
        }
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].sfx_idx = sfx_idx;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].active = 1;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].bank_id = vol;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].attr_flags = attr;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].pan_param = pan;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].pos_x = (f32)actor->pos_x;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].pos_y = (f32)actor->pos_y;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].pos_z = (f32)actor->pos_z;
        ((SndSfxQueueItem *)g_snd_sfx_chan_queue)[ch].is_3d = 1;
    }
    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        SndCheckChPriorityRawFn fn = (SndCheckChPriorityRawFn)(void *)sndmgr_check_ch_priority;
        fn(pan, cnt, attr);
        pri = actor->be_flg;
        actor->pos_x = pri;
    }
}

void sndmgr_play_footstep_sfx(u16 step_type, u16 foot_side, SndFootstepActor *actor) {

    SVECTOR splash_ofs;
    s16 floor_type;
    SndActorPart *p;
    s32 ch;
    SndEdhBankEntry *tbl;
    s32 fp;
    s32 prio;
    SndFootstepQueueItem *slot;

    if (actor->actor_id == SND_ACTOR_ID_SHERRY_STEP) {
        tbl = F5_PTR_GET(g_snd_edh_bank_player_ptr, SndEdhBankEntry);
        fp = 4;
        ch = (foot_side != 4);
        floor_type = SND_FOOTSTEP_TYPE_PLAYER_ALT;
    } else {
        fp = 2;
        floor_type = flr_get_footstep_type_at(actor->pos_x, actor->pos_z, actor->floor_no);
        tbl = F5_PTR_GET(g_snd_edh_bank_room_ptr, SndEdhBankEntry);
        if (actor->actor_id >= EM_ID_ZOMBIE_COP) {
            ch = (foot_side == 4) ? 2 : 3;
        } else {
            ch = (foot_side != 4);
        }
    }

    if (actor->water_y != 0) {
        tbl = F5_PTR_GET(g_snd_edh_bank_room_ptr, SndEdhBankEntry);
        p = F5_PTR_GET(actor->parts, SndActorPart);
        p++;
        splash_ofs.vy = actor->water_y - p->pos_y;
        fp = 2;
        floor_type = SND_FOOTSTEP_TYPE_WATER;
        if (foot_side == 4) {
            splash_ofs.vz = -SND_SPLASH_FOOT_OFFSET_Z;
        } else {
            splash_ofs.vz = SND_SPLASH_FOOT_OFFSET_Z;
        }
        if (actor->actor_id == SND_ACTOR_ID_SMALL_STEP) {
            if (splash_ofs.vy < SND_SPLASH_DEPTH_SMALL_MAX) {
                s32 one = 1;
                if (step_type == 0) {
                    pad_rumble_add_ramp(one, SND_RUMBLE_SPLASH_WALK_A, SND_RUMBLE_SPLASH_DUR, 0);
                    pad_rumble_add_ramp(9, SND_RUMBLE_SPLASH_TAIL, SND_RUMBLE_SPLASH_STEP, one);
                }
                if (step_type == one) {
                    pad_rumble_add_ramp(3, SND_RUMBLE_SPLASH_RUN_A, SND_RUMBLE_SPLASH_DUR, 0);
                    pad_rumble_add_ramp(5, SND_RUMBLE_SPLASH_TAIL, 0, 3);
                }
            }
            splash_ofs.vy += SND_SPLASH_OFS_SMALL_WALK;
            if (step_type == 0) {
                splash_ofs.vx = SND_SPLASH_OFS_SMALL_WALK;
                esp_spawn_basic(SND_ESP_SPLASH_WALK_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw, p->world_mat, &splash_ofs);
                splash_ofs.vx = 0;
                esp_spawn_basic(SND_ESP_SPLASH_WALK_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_90, p->world_mat, &splash_ofs);
                esp_spawn_basic(SND_ESP_SPLASH_WALK_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_270, p->world_mat, &splash_ofs);
            }
            if (step_type == 1) {
                splash_ofs.vx = SND_SPLASH_OFS_SMALL_RUN;
                esp_spawn_basic(SND_ESP_SPLASH_SMALL_RUN_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw, p->world_mat, &splash_ofs);
                splash_ofs.vx = 0;
                esp_spawn_basic(SND_ESP_SPLASH_WALK_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_90, p->world_mat, &splash_ofs);
                esp_spawn_basic(SND_ESP_SPLASH_WALK_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_270, p->world_mat, &splash_ofs);
            }
        } else {
            if (splash_ofs.vy < SND_SPLASH_DEPTH_STD_MAX && actor->actor_id < EM_ID_ZOMBIE_COP) {
                if (step_type == 0) {
                    pad_rumble_add_ramp(1, SND_RUMBLE_SPLASH_WALK_A, SND_RUMBLE_SPLASH_DUR, 0);
                    pad_rumble_add_ramp(9, SND_RUMBLE_SPLASH_TAIL, SND_RUMBLE_SPLASH_STEP, 1);
                }
                if (step_type == 1) {
                    pad_rumble_add_ramp(3, SND_RUMBLE_SPLASH_RUN_A, SND_RUMBLE_SPLASH_DUR, 0);
                    pad_rumble_add_ramp(5, SND_RUMBLE_SPLASH_TAIL, SND_RUMBLE_SPLASH_STEP, 3);
                }
            }
            if (step_type == 0) {
                splash_ofs.vx = SND_SPLASH_OFS_STD_WALK;
                esp_spawn_basic(SND_ESP_SPLASH_WALK_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw, p->world_mat, &splash_ofs);
                splash_ofs.vx = 0;
                esp_spawn_basic(SND_ESP_SPLASH_WALK_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_90, p->world_mat, &splash_ofs);
                esp_spawn_basic(SND_ESP_SPLASH_WALK_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_270, p->world_mat, &splash_ofs);
            }
            if (step_type == 1) {
                splash_ofs.vx = SND_SPLASH_OFS_STD_RUN;
                esp_spawn_basic(SND_ESP_SPLASH_STD_RUN_FWD, ((SndFootstepGameState *)g_game_state)->cam_yaw, p->world_mat, &splash_ofs);
                splash_ofs.vx = 0;
                esp_spawn_basic(SND_ESP_SPLASH_STD_RUN_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_90, p->world_mat, &splash_ofs);
                esp_spawn_basic(SND_ESP_SPLASH_STD_RUN_SIDE, ((SndFootstepGameState *)g_game_state)->cam_yaw + ANGLE_270, p->world_mat, &splash_ofs);
            }
        }
    }

    {
        s32 idx = floor_type & BIT_MASK_7;
        if (actor->footstep_override != 0) {
            step_type = 6;
        } else {
            step_type += idx;
        }
    }

    tbl += step_type;
    if (tbl->w == -1) {
        return;
    }
    if (g_snd_se_group_handles[fp] == -1) {
        return;
    }

    prio = tbl->b.b2 & BIT_MASK_4;
    prio--;
    if (sndmgr_check_ch_priority(ch, (u8)prio) != 0) {
        ch = SND_SFX_FALLBACK_CHAN;
    }

    {
        u32 v6 = tbl->b.b1 & BIT_MASK_7;
        u32 v8 = tbl->b.b2 >> 4;
        ((SndFootstepChanPrio *)g_snd_sfx_chan_prios)[ch].prio = prio & 7;
        ((SndFootstepChanPrio *)g_snd_sfx_chan_prios)[ch].chan_idx = ch;

        slot = &((SndFootstepQueueItem *)g_snd_sfx_chan_queue)[ch];
        if (g_snd_room_reverb_amount != 0) {
            slot->reverb_on = 1;
        } else {
            slot->reverb_on = 0;
        }
        slot->sfx_idx = step_type;
        slot->active = 1;
        slot->bank_id = fp;
        slot->attr_flags = v6;
        slot->pan_param = v8;
    }
    slot->pos_x = (f32)actor->pos_x;
    slot->pos_y = (f32)actor->pos_y;
    slot->pos_z = (f32)actor->pos_z;
    slot->is_3d = 1;
}

static inline SndFlushQueueItem *slot_end(SndFlushQueueItem *base) { return base + SND_SFX_CHAN_COUNT; }

static inline SndFlushChanPrio *pair_end(SndFlushChanPrio *base) { return base + SND_SFX_CHAN_COUNT; }

void sndmgr_flush_sfx_queue(void) {


    SndFlushQueueItem *q = slot_end((SndFlushQueueItem *)g_snd_sfx_chan_queue);
    s32 i = SND_SFX_CHAN_COUNT;

    do {
        u8 ch;
        q--;
        i--;
        ch = ((SndFlushChanPrio *)g_snd_sfx_chan_prios)[i].chan_idx;
        if (q->active != 0) {
            if (g_snd_se_master_vol != 0) {
                s16 bank = q->bank_id;
                u16 *tbl = F5_PTR_GET(g_snd_sfx_id_table_ptrs[bank], u16);
                if (tbl != 0) {
                    u8 idx = q->sfx_idx;
                    u16 snd = tbl[idx];
                    if (ch < SND_SFX_STD_CHAN_COUNT) {
                        if (q->is_3d != 0) {
                            g_snd_sfx_voice_handles[ch] = sndAddEmitter(0, q->pos_xyz, q->pos_xyz, SND_EMITTER_MAX_DIST_F, 0, 0, snd, SND_EMITTER_DEFAULT_VOL, (g_snd_se_master_vol * SND_EMITTER_GAIN_SCALE) / SND_VOL_PERCENT_DENOM);
                        } else {
                            g_snd_sfx_voice_handles[ch] = sndFXStart(snd, SND_FX_DEFAULT_VOL, SND_FX_DEFAULT_PAN);
                        }
                        if (q->bank_id != 0 && q->bank_id != 4) {
                            if (g_snd_sfx_voice_handles[ch] != -1 && q->reverb_on != 0) {
                                sndFXReverb(g_snd_sfx_voice_handles[ch], k_snd_reverb_depth_presets[3]);
                            }
                        }
                        q->active = 0;
                    } else if (bank == 2 && idx == 0) {
                        sndFXVolume(g_snd_sfx_voice_handles[ch], ((u32)((SND_FADE_CHAN_STEPS - q->active) * SND_FADE_CHAN_VOL_STEP)) / SND_VOL_PERCENT_DENOM_U);
                        q->active++;
                        if (q->active == SND_FADE_CHAN_STEPS) {
                            q->active = 0;
                        }
                        ((SndFlushChanPrio *)g_snd_sfx_chan_prios)[i].prio = 0;
                    } else {
                        if (sndFXCheck(g_snd_sfx_voice_handles[ch]) != -1) {
                            sndFXKeyOff(g_snd_sfx_voice_handles[ch]);
                        }
                        if (q->is_3d != 0) {
                            g_snd_sfx_voice_handles[ch] = sndAddEmitter(0, q->pos_xyz, q->pos_xyz, SND_EMITTER_MAX_DIST_F, 0, 0, snd, SND_EMITTER_DEFAULT_VOL, (g_snd_se_master_vol * SND_EMITTER_GAIN_SCALE) / SND_VOL_PERCENT_DENOM);
                        } else {
                            g_snd_sfx_voice_handles[ch] = sndFXStart(snd, SND_FX_DEFAULT_VOL, SND_FX_DEFAULT_PAN);
                        }
                        if (q->bank_id != 0 && q->bank_id != 4) {
                            if (g_snd_sfx_voice_handles[ch] != -1 && q->reverb_on != 0) {
                                sndFXReverb(g_snd_sfx_voice_handles[ch], k_snd_reverb_depth_presets[3]);
                            }
                        }
                        q->active = 0;
                    }
                }
            } else {
                q->active = 0;
            }
        }
        if (&((SndFlushChanPrio *)g_snd_sfx_chan_prios)[i] < (F5_PTR(SndFlushChanPrio, F5_PTR_ADDR(g_snd_sfx_chan_prios) | ((F5_PTR_ADDR(g_snd_sfx_chan_prios) << 1) & 1U)) + SND_SFX_PRIO_CLEAR_LIMIT) || sndFXCheck(g_snd_sfx_voice_handles[ch]) == -1) {
            ((SndFlushChanPrio *)g_snd_sfx_chan_prios)[i].prio = 0;
        }
    } while (i != 0);
    sndmgr_update_bgm_fade();
}

u8 sndmgr_check_ch_priority(u8 ch, s32 prio_bits) {
    SndPrioSlot *prios = (SndPrioSlot *)g_snd_sfx_chan_prios;
    u8 val = prios[ch].prio;
    u32 bits = prio_bits & 7;
    if (bits < val) {
        return 1;
    }
    if (val == bits && (prio_bits & 8)) {
        return 1;
    }
    return 0;
}

s32 sndmgr_atan2_angle(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    s32 ang;

    if (dx != 0) {
        ang = gte_ratan((dy << FX_SHIFT) / dx);
        if (dx < 0) {
            return (ANGLE_180 - ang) & ANGLE_MASK;
        }
        return (ANGLE_360 - ang) & ANGLE_MASK;
    }
    if (dy <= 0) {
        return ANGLE_90;
    }
    return ANGLE_270;
}

void sndmgr_set_bgm_paused(s32 resume_flag) {

    s32 i = 3;

    do {
        i--;
        if (resume_flag != 0) {
            if (g_snd_bgm_slot_states[i].play_state == 5) {
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[i].seq_slot, g_snd_bgm_slot_states[i].volume, g_snd_bgm_slot_states[i].volume);
                if (k_bgm_playback_enabled != 0) {
                    bgmseq_resume_slot(g_snd_bgm_slot_states[i].seq_slot);
                }
                g_snd_bgm_slot_states[i].play_state = 1;
            }
        } else {
            if (g_snd_bgm_slot_states[i].play_state == 1 && bgmseq_is_slot_playing(g_snd_bgm_slot_states[i].seq_slot, 0) != 0) {
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[i].seq_slot, 0, 0);
                bgmseq_pause_slot(g_snd_bgm_slot_states[i].seq_slot);
                g_snd_bgm_slot_states[i].play_state = 5;
            }
        }
    } while (i != 0);
}

void sndmgr_load_door_edh_bank(void) {

    s32 buf;
    s32 idx;

    buf = ((s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + SND_DOOR_EDH_BUF_ALIGN_OFS) & ~BIT_MASK_4;
    idx = F5_PTR_GET(((SndDoorBankGameState *)g_game_state)->room_door_info, SndRoomDoorInfo)->door_se_bank_idx;
    if (g_snd_se_group_handles[0] >= 0) {
        se_bank_remove_group(0, 1);
        g_snd_se_group_handles[0] = -1;
        F5_PTR_SET(g_snd_edh_bank_ptrs[0], SndEntry, F5_PTR(SndEntry, buf));
    }
    do {
        rom_archive_load_entry(k_snd_door_edh_rom_ids[idx], F5_PTR(void, buf), 1, &k_tag_door_edh);
        g_snd_se_group_handles[0] = se_bank_push_group(k_snd_door_se_group_ids[idx], 0, 1);
        F5_PTR_SET(g_snd_sfx_id_table_ptrs[0], u16, (u16 *)(&k_snd_door_sfx_id_table[idx]));
    } while (g_snd_se_group_handles[0] == -1);
    g_snd_door_edh_loaded_flag = 1;
}

s32 sndmgr_is_main_bgm_muted_init(s32 track_id) {
    s32 i;
    for (i = 0; k_snd_main_bgm_muted_init_ids[i] != INVALID_IDX_U8; i++) {
        if (k_snd_main_bgm_muted_init_ids[i] == track_id) {
            return 1;
        }
    }
    return 0;
}

s32 sndmgr_is_sub_bgm_muted_init(s32 track_id) {
    s32 i;

    for (i = 0; k_snd_sub_bgm_muted_init_ids[i] != INVALID_IDX_U8; i++) {
        if (k_snd_sub_bgm_muted_init_ids[i] == track_id) {
            return 1;
        }
    }
    return 0;
}
