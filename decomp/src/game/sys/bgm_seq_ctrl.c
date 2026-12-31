/* game/sys/bgm_seq_ctrl.c (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define BGMSEQ_MAX_TRACKS     4
#define BGMSEQ_TRACK_VOL_MAX  0x7F
#define BGMSEQ_VOL_SHIFT      7
#define BGMSEQ_FADE_SHIFT     4

typedef struct {
    s16 vol_left;
    u16 vol_right;
    s32 seq_handles[4];
    s32 track_data[4];
    u8 track_vols[4];
    s8 state;
    u16 group_id;
    u16 song_ids[4];
    u8 pad34[8];
} BgmSeqSlot;

extern BgmSeqSlot g_bgmseq_slots[];
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;

extern void sndSilence(void);
extern u8 sndSeqGetValid(s32);
extern void sndSeqVolume(u8, u16, s32, s32);
extern void sndSeqStop(s32);
extern void sndSeqPause(s32);
extern void sndSeqContinue(s32);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern void sndMasterVolume(s32, s32, s32, s32);
void bgmseq_apply_track_volumes(s16 slot_idx);

void bgmseq_stop_all_musyx(void) {
    sndSilence();
}

void bgmseq_release_slot(s16 slot_idx) {
    s32 i;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i])) {
                sndSeqStop(g_bgmseq_slots[slot_idx].seq_handles[i]);
            }
            g_bgmseq_slots[slot_idx].seq_handles[i] = -1;
        }
        g_bgmseq_slots[slot_idx].state = 0;
    }
}

void bgmseq_start_or_toggle(s16 slot_idx, u8 play_mode, s32 reserved, s16 start_muted) {
    s32 i;

    if (g_bgmseq_slots[slot_idx].state == 0) {
        return;
    }

    if (g_bgmseq_slots[slot_idx].state > 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[slot_idx].seq_handles[i] != -1) {
                if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i])) {
                    sndSeqStop(g_bgmseq_slots[slot_idx].seq_handles[i]);
                }
            }
            g_bgmseq_slots[slot_idx].seq_handles[i] = sndSeqPlay(g_bgmseq_slots[slot_idx].group_id, g_bgmseq_slots[slot_idx].song_ids[i], RE2_PTR(void, g_bgmseq_slots[slot_idx].track_data[i]), NULL);
            g_bgmseq_slots[slot_idx].state = -2;
            if (start_muted != 0) {
                g_bgmseq_slots[slot_idx].track_vols[i] = 0;
            } else {
                g_bgmseq_slots[slot_idx].track_vols[i] = BGMSEQ_TRACK_VOL_MAX;
            }
        }
        bgmseq_apply_track_volumes(slot_idx);
    }

    i = 0;
    if (play_mode == 0) {
        for (; i < 4; i++) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[slot_idx].state == -2 && sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i])) {
                sndSeqPause(g_bgmseq_slots[slot_idx].seq_handles[i]);
            }
        }
        g_bgmseq_slots[slot_idx].state = -1;
    } else if (play_mode == 1) {
        for (; i < 4; i++) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[slot_idx].state == -1 && sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i])) {
                sndSeqContinue(g_bgmseq_slots[slot_idx].seq_handles[i]);
            }
        }
        g_bgmseq_slots[slot_idx].state = -2;
    }
}

void bgmseq_fade_slot(s16 slot_idx, s32 target_vol, s32 fade_ticks) {
    s32 i;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        i = 0;
        fade_ticks <<= 4;
        while (i < 4) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i]) != 0) {
                sndSeqVolume(0, (u16)fade_ticks, g_bgmseq_slots[slot_idx].seq_handles[i], 1);
                g_bgmseq_slots[slot_idx].state = 1;
            }
            i++;
        }
    }
}

void bgmseq_resume_slot(s16 slot_idx) {
    s32 i;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        i = 0;
        if (g_bgmseq_slots[slot_idx].state == -1) {
            for (; i < 4; i++) {
                if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                    break;
                }
                if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i]) != 0) {
                    sndSeqContinue(g_bgmseq_slots[slot_idx].seq_handles[i]);
                }
            }
        }
        g_bgmseq_slots[slot_idx].state = -2;
    }
}

void bgmseq_stop_slot(s16 slot_idx) {
    s32 i;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i])) {
                sndSeqStop(g_bgmseq_slots[slot_idx].seq_handles[i]);
            }
            g_bgmseq_slots[slot_idx].seq_handles[i] = -1;
        }
        g_bgmseq_slots[slot_idx].state = 1;
    }
}

void bgmseq_pause_slot(s16 slot_idx) {
    s32 i = 0;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        do {
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                return;
            }
            if (g_bgmseq_slots[slot_idx].state == -2) {
                if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i]) != 0) {
                    sndSeqPause(g_bgmseq_slots[slot_idx].seq_handles[i]);
                }
            }
            g_bgmseq_slots[slot_idx].state = -1;
            i++;
        } while (i < 4);
    }
}

void bgmseq_apply_track_volumes(s16 slot_idx) {
    s32 i = 0;

    if (g_bgmseq_slots[slot_idx].state != 0) {
        do {
            u32 vol;
            if (g_bgmseq_slots[slot_idx].track_data[i] == 0) {
                break;
            }
            vol = (u32)(g_bgmseq_slots[slot_idx].vol_right * g_bgmseq_slots[slot_idx].track_vols[i]) >> 7;
            if (sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[i]) != 0) {
                sndSeqVolume(vol, 0, g_bgmseq_slots[slot_idx].seq_handles[i], 0);
            }
            i++;
        } while (i < 4);
    }
}

void bgmseq_set_slot_volume(s16 slot_idx, s16 vol_left, s16 vol_right) {
    BgmSeqSlot *base = g_bgmseq_slots;
    BgmSeqSlot *p = &base[slot_idx];

    if (p->state != 0) {
        s16 avg = (vol_left + vol_right) >> 1;
        p->vol_right = avg;
        p->vol_left = avg;
        bgmseq_apply_track_volumes(slot_idx);
    }
}

void bgmseq_set_master_volume(s16 vol_left, s16 vol_right) {
    sndMasterVolume(((s32) (g_snd_se_master_vol * vol_left) >> BGMSEQ_VOL_SHIFT) & BYTE_MASK, 0, 0, 1);
    sndMasterVolume(((s32) (g_snd_bgm_master_vol * vol_left) >> BGMSEQ_VOL_SHIFT) & BYTE_MASK, 0, 1, 0);
}

RE2_RET_ABI(u32, u8) bgmseq_is_slot_playing(s16 slot_idx, s32 reserved) {
    if (g_bgmseq_slots[slot_idx].state == 0) {
        return 0;
    }
    return sndSeqGetValid(g_bgmseq_slots[slot_idx].seq_handles[0]);
}
