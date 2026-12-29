/* Merged Pure-C TU: ovl01/game/ovl01_mod_206 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 vol_word;
    s32 seq_handles[4];
    s32 track_data[4];
    s32 track_vol_word;
    s8 state;
    u8 pad29[0x13];
} BgmSeqSlot;
typedef struct {
    s32 vol_word;
    s32 seq_handles[4];
    s32 track_data[4];
    s8 track_vols[4];
    s8 state;
    u8 pad29;
    u16 group_id;
    u16 song_ids[4];
    u8 pad34[8];
} BgmSeqSlotStart;
typedef struct {
    u8 pad0[2];
    u16 vol_right;
    s32 seq_handles[4];
    s32 track_data[4];
    u8 track_vols[4];
    s8 state;
    u8 pad1[0x3C - 0x29];
} BgmSeqSlotVol;
typedef struct {
    s16 vol_left;
    s16 vol_right;
    u8 pad0[0x28 - 4];
    s8 state;
    u8 pad1[0x3C - 0x29];
} BgmSeqSlotStereoVol;
typedef struct {
    u8 pad0[4];
    s32 seq_handle0;
    u8 pad8[0x20];
    s8 state;
    u8 pad29[0x13];
} BgmSeqSlotStatus;

extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;

extern s32 sndSilence();
extern void sndSeqStop(s32);
extern void sndSeqPause(s32);
extern void sndSeqContinue(s32);
extern s32 sndSeqPlay(u16, u16, s32, s32);
extern s32 sndMasterVolume();
void bgmseq_apply_track_volumes(s16 arg0);

void bgmseq_stop_all_musyx(void) {
    sndSilence();
}

void bgmseq_release_slot(s16 arg0) {
    extern u8 sndSeqGetValid(s32);
    extern BgmSeqSlot g_bgmseq_slots[];

    s32 i;

    if (g_bgmseq_slots[arg0].state != 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i])) {
                sndSeqStop(g_bgmseq_slots[arg0].seq_handles[i]);
            }
            g_bgmseq_slots[arg0].seq_handles[i] = -1;
        }
        g_bgmseq_slots[arg0].state = 0;
    }
}

void bgmseq_start_or_toggle(s16 arg0, u8 arg1, s32 arg2, s16 arg3) {
    extern u8 sndSeqGetValid(s32);
    extern BgmSeqSlotStart g_bgmseq_slots[];

    s32 i;

    if (g_bgmseq_slots[arg0].state == 0) {
        return;
    }

    if (g_bgmseq_slots[arg0].state > 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[arg0].seq_handles[i] != -1) {
                if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i])) {
                    sndSeqStop(g_bgmseq_slots[arg0].seq_handles[i]);
                }
            }
            g_bgmseq_slots[arg0].seq_handles[i] = sndSeqPlay(g_bgmseq_slots[arg0].group_id, g_bgmseq_slots[arg0].song_ids[i], g_bgmseq_slots[arg0].track_data[i], 0);
            g_bgmseq_slots[arg0].state = -2;
            if (arg3 != 0) {
                g_bgmseq_slots[arg0].track_vols[i] = 0;
            } else {
                g_bgmseq_slots[arg0].track_vols[i] = 0x7F;
            }
        }
        bgmseq_apply_track_volumes(arg0);
    }

    i = 0;
    if (arg1 == 0) {
        for (; i < 4; i++) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[arg0].state == -2 && sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i])) {
                sndSeqPause(g_bgmseq_slots[arg0].seq_handles[i]);
            }
        }
        g_bgmseq_slots[arg0].state = -1;
    } else if (arg1 == 1) {
        for (; i < 4; i++) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (g_bgmseq_slots[arg0].state == -1 && sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i])) {
                sndSeqContinue(g_bgmseq_slots[arg0].seq_handles[i]);
            }
        }
        g_bgmseq_slots[arg0].state = -2;
    }
}

void bgmseq_fade_slot(s16 arg0, s32 arg1, s32 arg2) {
    extern u8 sndSeqGetValid(s32);
    extern void sndSeqVolume(s32, u16, s32, s32);
    extern BgmSeqSlot g_bgmseq_slots[];

    s32 i;

    if (g_bgmseq_slots[arg0].state != 0) {
        i = 0;
        arg2 <<= 4;
        while (i < 4) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i]) != 0) {
                sndSeqVolume(0, (u16)arg2, g_bgmseq_slots[arg0].seq_handles[i], 1);
                g_bgmseq_slots[arg0].state = 1;
            }
            i++;
        }
    }
}

void bgmseq_resume_slot(s16 arg0) {
    extern u8 sndSeqGetValid(s32);
    extern BgmSeqSlot g_bgmseq_slots[];

    s32 i;

    if (g_bgmseq_slots[arg0].state != 0) {
        i = 0;
        if (g_bgmseq_slots[arg0].state == -1) {
            for (; i < 4; i++) {
                if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                    break;
                }
                if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i]) != 0) {
                    sndSeqContinue(g_bgmseq_slots[arg0].seq_handles[i]);
                }
            }
        }
        g_bgmseq_slots[arg0].state = -2;
    }
}

void bgmseq_stop_slot(s16 arg0) {
    extern u8 sndSeqGetValid(s32);
    extern BgmSeqSlot g_bgmseq_slots[];

    s32 i;

    if (g_bgmseq_slots[arg0].state != 0) {
        for (i = 0; i < 4; i++) {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i])) {
                sndSeqStop(g_bgmseq_slots[arg0].seq_handles[i]);
            }
            g_bgmseq_slots[arg0].seq_handles[i] = -1;
        }
        g_bgmseq_slots[arg0].state = 1;
    }
}

void bgmseq_pause_slot(s16 arg0) {
    extern u8 sndSeqGetValid(s32);
    extern BgmSeqSlotVol g_bgmseq_slots[];

    s32 i = 0;

    if (g_bgmseq_slots[arg0].state != 0) {
        do {
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                return;
            }
            if (g_bgmseq_slots[arg0].state == -2) {
                if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i]) != 0) {
                    sndSeqPause(g_bgmseq_slots[arg0].seq_handles[i]);
                }
            }
            g_bgmseq_slots[arg0].state = -1;
            i++;
        } while (i < 4);
    }
}

void bgmseq_apply_track_volumes(s16 arg0) {
    extern u8 sndSeqGetValid(s32);
    extern void sndSeqVolume(u8, s32, s32, s32);
    extern BgmSeqSlotVol g_bgmseq_slots[];

    s32 i = 0;

    if (g_bgmseq_slots[arg0].state != 0) {
        do {
            u32 vol;
            if (g_bgmseq_slots[arg0].track_data[i] == 0) {
                break;
            }
            vol = (u32)(g_bgmseq_slots[arg0].vol_right * g_bgmseq_slots[arg0].track_vols[i]) >> 7;
            if (sndSeqGetValid(g_bgmseq_slots[arg0].seq_handles[i]) != 0) {
                sndSeqVolume(vol, 0, g_bgmseq_slots[arg0].seq_handles[i], 0);
            }
            i++;
        } while (i < 4);
    }
}

void bgmseq_set_slot_volume(s16 arg0, s16 arg1, s16 arg2) {
    extern BgmSeqSlotStereoVol g_bgmseq_slots[];

    BgmSeqSlotStereoVol *base = g_bgmseq_slots;
    BgmSeqSlotStereoVol *p = &base[arg0];

    if (p->state != 0) {
        s16 avg = (arg1 + arg2) >> 1;
        p->vol_right = avg;
        p->vol_left = avg;
        bgmseq_apply_track_volumes(arg0);
    }
}

void bgmseq_set_master_volume(s16 arg0) {
    sndMasterVolume(((s32) (g_snd_se_master_vol * arg0) >> 7) & 0xFF, 0, 0, 1);
    sndMasterVolume(((s32) (g_snd_bgm_master_vol * arg0) >> 7) & 0xFF, 0, 1, 0);
}

u8 bgmseq_is_slot_playing(s16 arg0) {
    extern s32 sndSeqGetValid(s32);
    extern BgmSeqSlotStatus g_bgmseq_slots[];

    if (g_bgmseq_slots[arg0].state == 0) {
        return 0;
    }
    return sndSeqGetValid(g_bgmseq_slots[arg0].seq_handle0);
}
