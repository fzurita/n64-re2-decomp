/* Merged Pure-C TU: main/musyx/runtime/synth (22 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"
#include "re2_constants.h"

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


extern u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet);
extern u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, s16 prioOffset);
extern void HandleVoices(void);


#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct SynthVoiceFaderView {
  u32 addr;
  u32 curAddr;
  u32 callStackDummy;
  u32 pad_0c;
  u32 trapEventAddr;
  u32 trapEventCurAddr;
  u32 cFlags;
  u32 child;
  u32 parent;
  u32 id;
  u32 vidList;
  u8 block;
  u8 vGroup;
  u8 studio;
  u8 midi;
  u8 midiSet;
  u8 fxFlag;
  u8 section;
  u8 prio;
  s32 age;
  u32 sAddr;
  u32 sInfo;
  u16 ageSpeed;
  u16 allocId;
  u16 macroId;
  u16 pad_46;
  u16 curNote;
  u16 orgNote;
  s8 curDetune;
  u8 lastNote;
  u16 pad_4e;
  s32 volume;
  s32 orgVolume;
  s32 envDelta;
  s32 envTarget;
  s32 envTime;
  s32 panning[2];
  s32 panDelta[2];
  u32 panTime[2];
  s32 panTarget[2];
  s32 sweepOff[2];
  s32 sweepAdd[2];
  u8 sweepNum[2];
  u8 sweepCnt[2];
  SYNTH_LFO lfo[2];
  u8 vibKeyRange;
  u8 vibCentRange;
  u8 lfoUsedByInput[2];
  u32 vibCurTime;
  u32 vibPeriod;
  s32 vibMod;
  s32 portTime;
  s32 portDuration;
  u32 portCurPitch;
  u8 portType;
  u8 pbLowerKeyRange;
  u8 pbUpperKeyRange;
  u8 pad_cf;
  u16 pbLast;
  u8 revVolScale;
  u8 revVolOffset;
  u16 loop;
  u8 timeUsedByInput;
  u8 track;
  u32 wait;
  u32 waitTime;
  u32 curTime;
  struct {
    u8 vol;
    u8 pan;
    u8 midi;
    u8 midiSet;
    u8 section;
    u8 vGroup;
    u8 studio;
    u8 itdMode;
  } setup;
  CTRL_DEST inpVolume;
  CTRL_DEST inpPanning;
  CTRL_DEST inpSurroundPanning;
  CTRL_DEST inpPitchBend;
  CTRL_DEST inpDoppler;
  CTRL_DEST inpModulation;
  CTRL_DEST inpPedal;
  CTRL_DEST inpPortamento;
  CTRL_DEST inpReverb;
  s16 local_vars[16];
  s16 curOutputVolume;
} SynthVoiceFaderView;

s32 synthFXPanning(u32 vid, u8 pan) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].setup.midiSet, pan);
      } else {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].midiSet, pan);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthFXSurroundPanning(u32 vid, u8 span) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x83, i, synthVoice[i].setup.midiSet, span);
      } else {
        inpSetMidiCtrl(0x83, i, synthVoice[i].midiSet, span);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

s32 synthFXDoppler(u32 vid, u16 doppler) {
    u32 i;
    s32 ret;
    ret = -1;
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
        i = vid & 0xFF;
        if (synthVoice[i].id == vid) {
            if ((synthVoice[i].cFlags & 0x2) != 0) {
                inpSetMidiCtrl(0x84, i, synthVoice[i].setup.midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].setup.midiSet, (u8)(doppler & 0x7F));
            } else {
                inpSetMidiCtrl(0x84, i, synthVoice[i].midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].midiSet, (u8)(doppler & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        } else {
            return ret;
        }
    }
    return ret;
}

s32 synthFXPitchbend(u32 vid, u16 pb) {
    u32 i;
    s32 ret;
    ret = -1;
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
        i = vid & 0xFF;
        if (synthVoice[i].id == vid) {
            if ((synthVoice[i].cFlags & 0x2) != 0) {
                inpSetMidiCtrl(0x80, i, synthVoice[i].setup.midiSet, (u8)(pb >> 7));
                inpSetMidiCtrl(0x81, i, synthVoice[i].setup.midiSet, (u8)(pb & 0x7F));
            } else {
                inpSetMidiCtrl(0x80, i, synthVoice[i].midiSet, (u8)(pb >> 7));
                inpSetMidiCtrl(0x81, i, synthVoice[i].midiSet, (u8)(pb & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        } else {
            return ret;
        }
    }
    return ret;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthFXVolume(u32 vid, u8 vol) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x07, i, synthVoice[i].setup.midiSet, vol);
      } else {
        inpSetMidiCtrl(0x07, i, synthVoice[i].midiSet, vol);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId) {

    u32 i;
    u32 ltime;
    u8 type;
    if (time == 0) {
        ++time;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case SND_VOLGROUP_ALL_DEFAULT:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_USER_MUSIC:
        type = 2;
        goto setup_type;
    case SND_VOLGROUP_USER_FX:
        type = 3;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_MUSIC:
        type = 0;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_FX:
        type = 1;
        goto setup_type;
    setup_type:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == type) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].target = (u32)volume << 16;
        msx_synthMasterFader[vGroup].time = ltime;
        msx_synthMasterFader[vGroup].delta = (s32)(msx_synthMasterFader[vGroup].target - msx_synthMasterFader[vGroup].volume) / (s32)time;
        msx_synthMasterFader[vGroup].seqMode = seqMode;
        msx_synthMasterFader[vGroup].seqId = seqId;
        return;
    }
}

void synthPauseVolume(u8 volume, u16 time, u8 vGroup) {

    u32 i;
    u32 ltime;
    u8 type;
    if (time == 0) {
        ++time;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case SND_VOLGROUP_ALL_DEFAULT:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    case SND_VOLGROUP_USER_MUSIC:
        type = 2;
        goto setup_type;
    case SND_VOLGROUP_USER_FX:
        type = 3;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_MUSIC:
        type = 0;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_FX:
        type = 1;
        goto setup_type;
    setup_type:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == type) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[vGroup].pauseTime = ltime;
        msx_synthMasterFader[vGroup].pauseDelta = (s32)(msx_synthMasterFader[vGroup].pauseTarget - msx_synthMasterFader[vGroup].pauseVol) / (s32)time;
        return;
    }
}

void synthInit(u32 mixFrq) {
    s32 i;
    mix_tscale_den_w = mixFrq;
    msx_synth_default_rate = 0x2800;
    msx_synthTrackTime[8] = 0x1800;
    g_sndMonoOutput = 0;
    for (i = 0; i < 32; ++i) {
        synthVoice[i].id = INVALID_HANDLE_U32;
        synthVoice[i].addr = 0;
        synthVoice[i].cFlags = 0;
        synthVoice[i].age = 0;
        synthVoice[i].prio = 0;
        synthVoice[i].loop = 0;
        synthVoice[i].midi = INVALID_IDX_U8;
        synthVoice[i].volume = 0;
        synthVoice[i].revVolScale = 0x80;
        synthVoice[i].revVolOffset = 0;
        synthVoice[i].panning = 0x3f0000;
        synthVoice[i].sweepOff[0] = 0;
        synthVoice[i].sweepOff[1] = 0;
        synthVoice[i].sweepNum[0] = 0;
        synthVoice[i].sweepNum[1] = 0;
        synthVoice[i].block = 0;
        synthVoice[i].vGroup = 23;
        synthVoice[i].lfo[0].period = 0;
        synthVoice[i].lfo[0].value = 0;
        synthVoice[i].lfo[1].period = 0;
        synthVoice[i].lfo[1].value = 0;
        synthVoice[i].portTime = 500;
        synthVoice[i].portType = 0;
    }
    for (i = 0; i < 32; ++i) {
        msx_synthMasterFader[i].volume = 0;
        msx_synthMasterFader[i].target = 0;
        msx_synthMasterFader[i].time = 0;
        msx_synthMasterFader[i].type = 4;
        msx_synthMasterFader[i].pauseVol = 0x7f0000;
    }
    msx_synthMasterFader[31].type = 1;
    for (i = 0; i < 8; ++i) {
        msx_synthMasterFader[23 + i].type = 0;
    }
    msx_synthMasterFader[21].volume = 0x7f0000;
    msx_synthMasterFader[22].volume = 0x7f0000;
    vidInit();
    synthInitAllocationAids();
    for (i = 15; i >= 0; --i) {
        synthGlobalVariable[i] = 0;
    }
    voiceInitLastStarted();
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthSendKeyOff(u32 voiceid) {
  u32 i;
  s32 ret = -1;
  if (cast_walk_enable_latch != 0) {
    voiceid = vidGetInternalId(voiceid);
    while (voiceid != INVALID_HANDLE_U32) {
      i = voiceid & 0xff;
      if (synthVoice[i].id == voiceid) {
        synthVoice[i].cFlags |= 8;
        ret = 0;
      }
      voiceid = synthVoice[i].child;
    }
  }
  return ret;
}

void synthSetBpm(u32 bpm, u8 set) {
    if (set == 0xFF) {
        set = 8;
    }
    synthMidiTime[set] = ((bpm << 3) * 1536) / 240;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
void synthSetMusicVolumeType(u8 vGroup, u8 type) {
  if (sndActive) {
    msx_synthMasterFader[vGroup].type = type;
  }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
u32 synthIsFadeOutActive(u8 vGroup) {
  if (msx_synthMasterFader[vGroup].type != 4 && msx_synthMasterFader[vGroup].time != 0 && msx_synthMasterFader[vGroup].delta < 0) {
    return 1;
  }
  return 0;
}

s32 synthFXStart(u16 fid, u8 vol, u8 pan) {
    s32 voiceId;
    FX_TAB *fx;

    voiceId = -1;
    fx = dataGetFX(fid);
    if (fx != NULL) {
        if (vol == 0xFF) {
            vol = fx->volume;
        }
        if (pan == 0xFF) {
            pan = fx->panning;
        }
        voiceId = synthStartSound(((u32)fx->macro << 16) | ((u32)fx->priority << 8) | fx->maxVoices, fx->key | 0x80, vol, pan, 0xFF, 0xFF, 0, 0xFF, (s32)fx->vGroup, 0);
    }
    return voiceId;
}

void synthHandle(void) {
    if (mix_tscale_num_w != 0) {
        cached_block_stride = (mix_tscale_num_w * 32000) / mix_tscale_den_w << 3;
        HandleVoices();
    }
}

u32 synthGetTicksPerSec(SYNTH_VOICE *svoice) {
    return synthMidiTime[svoice->midiSet == 0xFF ? 8 : svoice->midiSet];
}

void synthInitPortamento(SYNTH_VOICE_RS *svoice) {

    if (!(svoice->cFlags & 0x80000)) {
        if (svoice->portType == 1 && (svoice->cFlags & 0x2000) == 0) {
            svoice->portTime = 0;
        } else {
            svoice->portTime = svoice->portDuration;
        }
        svoice->portCurPitch = (u32)svoice->lastNote << 16;
    }
    if (svoice->midi != INVALID_IDX_U8) {
        inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
    }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
u16 synthGetVolume(u32 vid) {
  u32 i;
  vid = vidGetInternalId(vid);
  if (INVALID_HANDLE_U32 != vid) {
    i = vid & 0xff;
    if (synthVoice[i].id == vid && (synthVoice[i].cFlags & 0x2) == 0) {
      return synthVoice[i].curOutputVolume;
    }
  }
  return 0;
}

void synthSetPatGuard(void) {
  msx_seq_pat_guard = 42;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthCheckPortamento(u8 key, u8 midi, u8 midiSet) {
  s32 v;
  if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((v = do_voice_portamento(key & 0x7f, midi, midiSet)) != -1) {
      return v;
    }
  }
  return -1;
}
