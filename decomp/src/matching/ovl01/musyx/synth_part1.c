/* Merged Pure-C TU: main/musyx/runtime/synth (22 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u32 addr;
    /* 0x004 */ u32 curAddr;
    /* 0x008 */ u32 retAddr;
    /* 0x00C */ u32 retCurAddr;
    /* 0x010 */ u32 child;
    /* 0x014 */ u32 parent;
    /* 0x018 */ u32 vidList;
    /* 0x01C */ u32 trapEventAddr;
    /* 0x020 */ u32 trapEventCurAddr;
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ s32 age;
    /* 0x02C */ u16 ageSpeed;
    /* 0x02E */ u8 prio;
    /* 0x02F */ u8 section;
    /* 0x030 */ s32 volume;
    /* 0x034 */ s32 orgVolume;
    /* 0x038 */ s32 panning;
    /* 0x03C */ s32 panDelta;
    /* 0x040 */ s32 sweepOff[2];
    /* 0x048 */ u8 sweepNum[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 pad_4d;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ struct {
        u8 vol;
        u8 pan;
        u8 midi;
        u8 midiSet;
        u8 section;
        u8 vGroup;
        u8 studio;
        u8 itdMode;
    } setup;
    /* 0x05A */ u16 pad_5a;
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u32 sAddr;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u8 pbLowerKeyRange;
    /* 0x06B */ u8 pbUpperKeyRange;
    /* 0x06C */ u32 vibCurTime;
    /* 0x070 */ u32 vibPeriod;
    /* 0x074 */ s32 vibMod;
    /* 0x078 */ u8 vibKeyRange;
    /* 0x079 */ u8 vibCentRange;
    /* 0x07A */ u8 lfoUsedByInput[2];
    /* 0x07C */ s32 sweepAdd[2];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ s32 envTarget;
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 revVolScale;
    /* 0x09A */ u8 revVolOffset;
    /* 0x09B */ u8 pad_9b;
    /* 0x09C */ u32 pad_9c[3];
    /* 0x0A8 */ u32 panTime;
    /* 0x0AC */ s32 panTarget;
    /* 0x0B0 */ u8 sweepCnt[2];
    /* 0x0B2 */ u16 pad_b2;
    /* 0x0B4 */ s32 envTime;
    /* 0x0B8 */ u16 pbLast;
    /* 0x0BA */ u16 allocId;
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 pad_bf;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u16 curOutputVolume;
    /* 0x0C4 */ CTRL_DEST ctrl[9];
    /* 0x166 */ u16 pad_166;
    /* 0x168 */ SYNTH_LFO lfo[2];
    /* 0x180 */ s16 local_vars[16];
} SYNTH_VOICE_RS;

extern u8 msx_synthInfo_voiceNum;
extern u32 cached_block_stride;
extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern u8 synth_voices_block_table[38];
extern u8 g_sndMonoOutput;
extern u8 msx_synthIdleWaitActive;
extern s16 synthGlobalVariable[16];
extern s32 mix_tscale_den_w;
extern u8 cast_walk_enable_latch;
extern u8 sndActive;
extern s32 mix_tscale_num_w;
extern u32 msx_synth_default_rate;
extern u32 synthMidiTime[9];
extern u32 msx_synthTrackTime[9];
extern SYNTH_VOICE_RS synthVoice[32];

extern u8 msx_seq_pat_guard;
extern u16 sndRand(void);
void synthSetPatGuard(void);
extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern s16 sndSin(u16 x);
extern u32 sndGetPitch(u8 note, u32 sInfo);
extern u16 inpGetReverb(SYNTH_VOICE_RS *s);
extern void seqStop(u32 seqId);
extern void seqPause(u32 seqId);
extern void seqMute(u32 seqId, u32 m0, u32 m1);
extern void hwFinishUpdate(void);
extern u32 inpGetPreAuxA(void *s);
extern u32 vidGetInternalId(SND_VOICEID id);
extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);
extern void voiceInitLastStarted(void);
extern void synthInitAllocationAids(void);
extern void vidInit(void);
extern FX_TAB* dataGetFX(u16 fid);
extern s32 inpFXCopyCtrl();
extern u8 hwIsActive(s32 i);
extern u32 vidMakeNew(SYNTH_VOICE_RS *svoice);
extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS *svoice);
extern void voiceSetLastStarted(SYNTH_VOICE_RS *svoice);
extern void *dataGetLayer(u16 cid, u16 *n);
extern void *dataGetKeymap(u16 cid);
extern u8 inpGetMidiPortState(u8 midi, u8 midiSet);
extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);
extern void macHandleActive(SYNTH_VOICE_RS *s);
extern u16 inpGetPedal(SYNTH_VOICE_RS *s);
extern u16 inpGetPortamento(SYNTH_VOICE_RS *s);
extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
extern void hwStart(s32 i);
extern void hwKeyOff(s32 i);
extern u16 inpGetPitchBend(SYNTH_VOICE_RS *s);
extern u16 inpGetModulation(SYNTH_VOICE_RS *s);
extern u16 hwScaleSemitone(u16 x);
extern u16 inpGetDoppler(SYNTH_VOICE_RS *s);
extern void hwSetPitch(s32 i, u16 pitch);
extern u16 inpGetVolume(SYNTH_VOICE_RS *s);
extern u16 inpGetPanning(SYNTH_VOICE_RS *s);
extern u16 inpGetSurPanning(SYNTH_VOICE_RS *s);
extern void hwSetVolume(s32 i, s32 vol, s32 pan, s32 span, s32 auxa);
extern void sndConvertMs(u32 *time);
s32 synthFXStart(u16 fid, u8 vol, u8 pan);
void synthFXCloneMidiSetup(u32 destVoicePtrWord,u32 srcVoicePtrWord);

u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet) {
    u32 i;
    u32 vid = INVALID_HANDLE_U32;
    u32 id;
    SYNTH_VOICE_RS *sv;
    SYNTH_VOICE_RS *last_sv;
    for (i = 0, sv = synthVoice; i < msx_synthInfo_voiceNum; ++i, sv++) {
        if (sv->id != INVALID_HANDLE_U32 && sv->midi == midi && sv->midiSet == midiSet) {
            if ((sv->cFlags & 0x10) != 0 && (sv->cFlags & 0x40000008) != 0x8 && hwIsActive(i)) {
                last_sv = sv;
                sv->portCurPitch = (sv->curNote << 16) + ((sv->curDetune << 16) / 100);
                sv->lastNote = sv->curNote;
                sv->curNote = key + ((sv->curNote & 0xff) - (u8)sv->orgNote);
                sv->orgNote = key;
                sv->curDetune = 0;
                sv->portTime = 0;
                sv->cFlags |= 0x80000;
                vidRemoveVoiceReferences(&synthVoice[i]);
                if (vid == INVALID_HANDLE_U32) {
                    sv->child = INVALID_HANDLE_U32;
                    sv->parent = INVALID_HANDLE_U32;
                    vid = vidMakeNew(&synthVoice[i]);
                    id = sv->id;
                } else {
                    synthVoice[id & 0xff].child = sv->id;
                    sv->parent = id;
                    id = sv->id;
                }
            }
        }
    }
    if (vid != INVALID_HANDLE_U32) {
        voiceSetLastStarted(last_sv);
        inpSetMidiLastNote(last_sv->midi, last_sv->midiSet, last_sv->curNote);
    }
    return vid;
}

static __inline__ u32 _check_port_n64_u1(u8 key, u8 midi, u8 midiSet) {
    u32 vid;
    if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
        if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
            return vid;
        }
    }
    return INVALID_HANDLE_U32;
}

u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
               u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup) {
    u16 n;
    u32 vid;
    u32 new_id;
    u32 tmp_vid;
    u32 id;
    LAYER *l;
    LAYER *l0;
    s32 p;
    s32 k;
    u8 v;
    s32 pr;
    s32 i;

    vid = INVALID_HANDLE_U32;
    if ((l0 = (LAYER *)dataGetLayer(id_prio_max >> 16, &n)) == NULL) {
        goto end;
    }

    for (i = 0; i < n; ++i) {
        l = &l0[i];
        if (l->id == INVALID_IDX_U16 || l->keyLow > (key & 0x7f) || l->keyHigh < (key & 0x7f)) {
            continue;
        }

        k = (key & 0x7f) + l->transpose;
        k = k > 127 ? 127 : k < 0 ? 0 : k;

        if ((tmp_vid = _check_port_n64_u1(k, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }

        if ((l->panning & 0x80) == 0) {
            p = l->panning - 0x40;
            p += panning;
            p = p < 0 ? 0 : (p > 0x7f ? 0x7f : p);
        } else {
            p = 0x80;
        }

        v = (vol * l->volume) / 0x7f;
        pr = ((id_prio_max >> 8) & 0xFF);
        pr += l->prioOffset;
        pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
        {
            u32 da = (u32)vol ^ (u32)l;
            u32 db = da ^ (u32)i;
            da ^= db;
        }
        {
            u32 mac_id_pm = (id_prio_max & 0xFF) | ((u32)pr << 8) | ((u32)l->id << 16);
            if ((l->id & 0xC000) == 0) {
                if (vid == INVALID_HANDLE_U32) {
                    id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                  midi, midiSet, step, trackid, 0, vGroup);
                    if (id != INVALID_HANDLE_U32) {
                        vid = vidMakeNew(&synthVoice[id & 0xff]);
                    }
                } else if ((new_id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                              midi, midiSet, step, trackid, 0, vGroup)) != INVALID_HANDLE_U32) {
                    synthVoice[id & 0xff].child = new_id;
                    synthVoice[new_id & 0xff].parent = id;
                    id = new_id;
                }
            }
        }
    }

end:
    return vid;
}

static __inline__ u32 _check_port_n64_u2(u8 key, u8 midi, u8 midiSet) {
    u32 vid;
    if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
        if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
            return vid;
        }
    }
    return INVALID_HANDLE_U32;
}

u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                    u16 step, u16 trackid, u8 vGroup, s16 prioOffset) {
    u16 id = id_prio_max >> 16;
    s32 pr;
    u32 tmp_vid;
    KEYMAP *km;
    s32 k;
    s32 p;
    u8 o;
    pr = ((id_prio_max >> 8) & 0xFF) + prioOffset;
    pr = pr < 0 ? 0 : pr > 0xFF ? 0xFF : pr;
    id_prio_max = (id_prio_max & 0xFFFF00FF) | ((u32)pr << 8);
    switch (id & 0xC000) {
    case SND_ID_MACRO:
        if ((tmp_vid = _check_port_n64_u2(key, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }
        return macStart(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                        step, trackid, 1, vGroup);
    case SND_ID_KEYMAP:
        if ((km = (KEYMAP *)dataGetKeymap(id)) != NULL) {
            o = key & 0x7f;
            if (km[o].id != INVALID_IDX_U16) {
                if ((km[o].panning & 0x80) == 0) {
                    p = km[key].panning - 0x40;
                    p += panning;
                    if (p < 0) {
                        panning = 0;
                    } else if (p > 0x7f) {
                        panning = 0x7f;
                    } else {
                        panning = p;
                    }
                } else {
                    panning = 0x80;
                }
                k = (key & 0x7f) + km[o].transpose;
                k = k > 127 ? 127 : k < 0 ? 0 : k;
                pr = pr + km[o].prioOffset;
                pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
                id_prio_max &= 0xFF;
                id_prio_max |= ((u32)pr << 8);
                id_prio_max |= ((u32)km[o].id << 16);
                if ((km[o].id & 0xC000) == 0) {
                    if ((tmp_vid = _check_port_n64_u2(k, midi, midiSet)) != INVALID_HANDLE_U32) {
                        return tmp_vid;
                    }
                    return macStart(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                    step, trackid, 1, vGroup);
                } else {
                    return StartLayer(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                      step, trackid, vGroup);
                }
            }
        }
        return INVALID_HANDLE_U32;
    case SND_ID_LAYER:
        return StartLayer(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                          step, trackid, vGroup);
    }
    return INVALID_HANDLE_U32;
}

