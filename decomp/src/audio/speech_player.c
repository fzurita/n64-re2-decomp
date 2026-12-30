#include "types.h"
#include "re2_constants.h"
#include "n64_hw.h"

#define SPEECH_SLOT_COUNT           2
#define SPEECH_FLAG_PREALLOC        1
#define SPEECH_RATE_8KHZ            8000
#define SPEECH_RATE_16KHZ           16000
#define SPEECH_FRAME_SAMPLES        160
#define SPEECH_FRAME_SAMPLES_F      160.0f
#define SPEECH_PREALLOC_SAMPLES     4320
#define SPEECH_STOP_COUNTDOWN_TICKS 4
#define SPEECH_BANK_OFFSET_MASK     0x00FFFFFFU
#define MIPS_SEG_HI_NIBBLE_MASK     0xF0000000U

enum SpeechSlotState {
    SPEECH_STATE_IDLE     = 0,
    SPEECH_STATE_STARTING = 1,
    SPEECH_STATE_PLAYING  = 2,
    SPEECH_STATE_STOPPING = 3
};

typedef struct VoiceBankHeader {
    u32 count;
    u32 entries[1];
} VoiceBankHeader;

typedef struct VoiceMesgQueue {
    RE2_PTR_CELL(void) mtqueue;
    RE2_PTR_CELL(void) fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    RE2_PTR_CELL(void) msg;
} VoiceMesgQueue;

typedef struct VoiceStreamSlot {
    s16 dp0[160];
    s32 v[9];
    s16 msr;
    s16 nrp;
    s16 LARpp[2][8];
    s16 j;
    s16 runActive;
    s16 runSilence;
    RE2_PTR_CELL(void) decodeSubmitFn;
    s32 srcBufPtr;
    u32 frameBufPtr;
    u32 bufSize;
    u32 gsmRingBuf[1024];
    u16 framesLeft;
    u16 headerRate;
    u32 bytesLeft;
    u32 reloadSize;
    VoiceMesgQueue decodeMq;
    RE2_PTR_CELL(void) decodeMsgSlot;
    u32 bitsTotal;
    u32 decodedBytes;
    u32 recvPos;
    u32 decodeBasePos;
    u32 writePos;
    u8 msgPending;
    u8 decState;
    u8 pumpFrameCount;
    VoiceMesgQueue dmaQueue;
    RE2_PTR_CELL(void) dmaMesgBuf[2];
    volatile u8 state;
    u8 vol;
    u8 pan;
    u8 span;
    u8 prio;
    u32 rate;
    s32 streamId;
    RE2_PTR_CELL(s16) buffer;
    u32 bufferSamples;
    u8 stopCountdown;
    u8 auxVol;
    u32 samplesPlayed;
    f32 durationSec;
    u32 id;
} VoiceStreamSlot;

typedef u32 (*VoiceSalMapRomFn)(void *);
typedef void *(*VoiceSalAllocFn)(u32, u32);
typedef void (*VoiceSalFreeFn)(void *);

typedef struct VoiceSalHooks {
    RE2_PTR_CELL(void) startTask;
    RE2_PTR_CELL(void) waitTask;
    RE2_PTR_CELL(void) registerMixer;
    RE2_PTR_CELL(void) frameCb;
    RE2_PTR_CELL(void) dmaCb;
    RE2_FPTR_CELL(VoiceSalMapRomFn) mapRom;
    RE2_FPTR_CELL(VoiceSalAllocFn) alloc;
    RE2_FPTR_CELL(VoiceSalFreeFn) free;
} VoiceSalHooks;

extern VoiceStreamSlot g_speechSlots[2];
extern u8 g_speechOwnsBank;
extern volatile u8 g_speechActive;
extern u32 g_speechNextId;
extern VoiceMesgQueue g_speechSem;
extern RE2_PTR_CELL(void) g_speechSemBuf[1];
extern u32 g_speechBankCount;
extern RE2_PTR_CELL(s16) g_speechBuffers[2];
extern RE2_PTR_CELL(u32) g_speechBankEntries;
extern u32 g_speechBankRomBase;
extern u32 g_speechBankRawBase;
extern u32 g_speechFlags;
extern VoiceSalHooks g_speechSalHooks;
typedef void (*g_speechTimerHook_PcFn)(void);
extern RE2_FPTR_CELL(g_speechTimerHook_PcFn) g_speechTimerHook;
extern u8 g_speechPalMode;

extern void osInvalDCache(void *, u32);
extern void speech_dma_read(void *, u32, u32);
extern void speech_dma_read_cb(void *, u32, u32);
extern void speech_dma_wait_idle(void);
extern void sal_lock_dsp(void);
extern void sal_unlock_dsp(void);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
typedef void *OSMesg;
typedef u8 (*HW_STRM_CB_RS)(s16 *, u32, s16 *, u32, u32);

extern s32 osSendMesg(void *, OSMesg, s32);
extern s32 sndStreamAlloc(u8, void *, u32, u32, u8, u8, u8, u8, HW_STRM_CB_RS, u32);
extern u32 sndStreamAllocLength(u32);
extern void sndStreamFree(s32);
extern void sndStreamMixParameter(s32, u8, u8, u8, u8);
extern void audio_stream_decode_pump(VoiceStreamSlot *);
extern void audio_stream_slot_init(VoiceStreamSlot *, u32, s16 *, u32, void *);
extern void audio_stream_slot_activate_decode(VoiceStreamSlot *);
extern void audio_stream_slot_stop_decode(VoiceStreamSlot *);
extern s32 consume_stream_counter_clamped_by_remaining(void *, u32);
extern u32 speech_player_assign_id(u32 slot);

u8 speech_player_stream_callback(s16 *buf1, u32 len1, s16 *buf2, u32 len2, u32 slot);
void speech_player_dma_callback(u32 romAddr, void *destAddr, u32 len, void *mq);

static __inline__ s32 speech_player_find_slot(s32 id) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (g_speechSlots[i].state != 0 && g_speechSlots[i].id == (u32)id) {
            return (s32)i;
        }
    }
    return -1;
}

s32 speech_player_play(u32 index, u32 rate, u8 prio, u8 vol, u8 pan, u8 span, u8 auxVol) {
    if (g_speechActive != 0) {
        if (index < g_speechBankCount) {
            s32 i;
            for (i = 0; i < 2; i++) {
                if (g_speechSlots[i].state == 0) {
                    break;
                }
            }
            if (i != 2) {
                VoiceStreamSlot *s = &g_speechSlots[i];
                osCreateMesgQueue(&s->dmaQueue, s->dmaMesgBuf, 2);
                if (rate == 0) {
                    if ((RE2_PTR_GET(g_speechBankEntries, u32)[index] >> 24) == 0) {
                        rate = SPEECH_RATE_8KHZ;
                    } else {
                        rate = SPEECH_RATE_16KHZ;
                    }
                }
                s->prio = prio;
                s->rate = rate;
                s->vol = vol;
                s->pan = pan;
                s->span = span;
                s->auxVol = auxVol;
                s->bufferSamples = (((rate * 8) / RE2_FPS + (SPEECH_FRAME_SAMPLES - 1)) / SPEECH_FRAME_SAMPLES) * SPEECH_FRAME_SAMPLES;
                if (g_speechFlags & SPEECH_FLAG_PREALLOC) {
                    RE2_PTR_SET(s->buffer, s16, RE2_PTR_GET(g_speechBuffers[i], s16));
                } else {
                    u32 len = sndStreamAllocLength(s->bufferSamples);
                    s16 *buf = (s16 *)RE2_FPTR_GET(g_speechSalHooks.alloc, VoiceSalAllocFn)(len, 0);
                    RE2_PTR_SET(s->buffer, s16, buf);
                    osInvalDCache(buf, len);
                }
                if (RE2_PTR_GET(s->buffer, s16) != NULL) {
                    osRecvMesg(&g_speechSem, NULL, 1);
                    audio_stream_slot_init(
                        s,
                        (RE2_PTR_GET(g_speechBankEntries, u32)[index] & SPEECH_BANK_OFFSET_MASK) + g_speechBankRomBase,
                        RE2_PTR_GET(s->buffer, s16),
                        s->bufferSamples,
                        (void *)speech_player_dma_callback
                    );
                    if (g_speechPalMode != 0) {
                        s->pumpFrameCount *= 2;
                    }
                    s->streamId = -1;
                    s->state = 1;
                    osSendMesg(&g_speechSem, NULL, 0);
                    return (s32)speech_player_assign_id((u32)i);
                }
            }
        }
    }
    return -1;
}

void speech_player_stop_slot(u32 slot) {
    switch (g_speechSlots[slot].state) {
    case SPEECH_STATE_STARTING:
        g_speechSlots[slot].state = SPEECH_STATE_IDLE;
        if ((g_speechFlags & 1) == 0) {
            RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechSlots[slot].buffer, s16));
        }
        break;
    case SPEECH_STATE_PLAYING:
        osRecvMesg(&g_speechSem, NULL, 1);
        audio_stream_slot_stop_decode(&g_speechSlots[slot]);
        g_speechSlots[slot].state = SPEECH_STATE_STOPPING;
        g_speechSlots[slot].stopCountdown = 4;
        osSendMesg(&g_speechSem, NULL, 0);
        break;
    }
}

u8 speech_player_set_mix(s32 id, u8 vol, u8 pan, u8 span, u8 auxVol) {
    if (g_speechActive != 0) {
        s32 slot = speech_player_find_slot(id);
        if (slot != -1) {
            osRecvMesg(&g_speechSem, NULL, 1);
            if (g_speechSlots[slot].streamId != -1) {
                sndStreamMixParameter(g_speechSlots[slot].streamId, vol, pan, span, auxVol);
            }
            g_speechSlots[slot].pan = pan;
            g_speechSlots[slot].span = span;
            g_speechSlots[slot].vol = vol;
            osSendMesg(&g_speechSem, NULL, 0);
            return 1;
        }
    }
    return 0;
}

void speech_player_timer_tick(void) {
    s32 i;
    if (g_speechActive == 0) {
        return;
    }
    osRecvMesg(&g_speechSem, NULL, 1);
    for (i = 0; i < 2; i++) {
        if (g_speechSlots[i].state != 0) {
            audio_stream_decode_pump(&g_speechSlots[i]);
            switch (g_speechSlots[i].state) {
            case SPEECH_STATE_STARTING:
                if (g_speechSlots[i].decState == 2) {
                    g_speechSlots[i].durationSec = ((f32)g_speechSlots[i].framesLeft * SPEECH_FRAME_SAMPLES_F) / (f32)g_speechSlots[i].rate;
                    g_speechSlots[i].samplesPlayed = 0;
                    g_speechSlots[i].state = SPEECH_STATE_PLAYING;
                    audio_stream_slot_activate_decode(&g_speechSlots[i]);
                    if ((g_speechSlots[i].streamId = sndStreamAlloc(
                        g_speechSlots[i].prio,
                        RE2_PTR_GET(g_speechSlots[i].buffer, s16),
                        g_speechSlots[i].bufferSamples,
                        g_speechSlots[i].rate,
                        g_speechSlots[i].vol,
                        g_speechSlots[i].pan,
                        g_speechSlots[i].span,
                        g_speechSlots[i].auxVol,
                        speech_player_stream_callback,
                        (u32)i
                    )) == -1) {
                        audio_stream_slot_stop_decode(&g_speechSlots[i]);
                        if ((g_speechFlags & 1) == 0) {
                            RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechSlots[i].buffer, s16));
                        }
                        g_speechSlots[i].state = SPEECH_STATE_IDLE;
                    }
                }
                break;
            case SPEECH_STATE_PLAYING:
                if (g_speechSlots[i].decState == 4) {
                    g_speechSlots[i].state = SPEECH_STATE_STOPPING;
                    g_speechSlots[i].stopCountdown = 4;
                }
                break;
            case SPEECH_STATE_STOPPING:
                if (g_speechSlots[i].stopCountdown == 0) {
                    if ((g_speechFlags & 1) == 0) {
                        RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechSlots[i].buffer, s16));
                    }
                    g_speechSlots[i].state = SPEECH_STATE_IDLE;
                } else {
                    if (g_speechSlots[i].stopCountdown == 2) {
                        sndStreamFree(g_speechSlots[i].streamId);
                        g_speechSlots[i].streamId = -1;
                    }
                    g_speechSlots[i].stopCountdown--;
                }
                break;
            }
        }
    }
    osSendMesg(&g_speechSem, NULL, 0);
}

f32 speech_player_get_progress(s32 id, f32 *durationSec) {
    if (id != -1 && g_speechActive != 0) {
        if ((id = speech_player_find_slot(id)) != -1) {
            f32 t;
            osRecvMesg(&g_speechSem, NULL, 1);
            if (g_speechSlots[id].state == 2) {
                t = (f32)g_speechSlots[id].samplesPlayed / (f32)g_speechSlots[id].rate;
            } else {
                t = 0.0f;
            }
            *durationSec = g_speechSlots[id].durationSec;
            osSendMesg(&g_speechSem, NULL, 0);
            return t;
        }
    }
    return 0.0f;
}

u8 speech_player_set_bank(void *bank, void *romHandle) {
    if (g_speechActive != 0) {
        if (RE2_PTR_GET(g_speechBankEntries, u32) != NULL && g_speechOwnsBank != 0) {
            RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechBankEntries, u32));
        }
        if ((RE2_PTR_ADDR(bank) & MIPS_SEG_HI_NIBBLE_MASK) != KSEG0_U) {
            u32 *countBuf;
            g_speechBankRomBase = g_speechBankRawBase = RE2_FPTR_GET(g_speechSalHooks.mapRom, VoiceSalMapRomFn)(bank);
            countBuf = (u32 *)RE2_FPTR_GET(g_speechSalHooks.alloc, VoiceSalAllocFn)(4, 0);
            if (countBuf == NULL) {
                return 0;
            }
            speech_dma_read(countBuf, g_speechBankRawBase, 4);
            g_speechBankCount = *countBuf;
            RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(countBuf);
            RE2_PTR_SET(g_speechBankEntries, u32, (u32 *)RE2_FPTR_GET(g_speechSalHooks.alloc, VoiceSalAllocFn)(g_speechBankCount * 4, 0));
            if (RE2_PTR_GET(g_speechBankEntries, u32) == NULL) {
                return 0;
            }
            speech_dma_read(RE2_PTR_GET(g_speechBankEntries, u32), g_speechBankRawBase + 4, g_speechBankCount * 4);
            g_speechOwnsBank = 1;
        } else {
            VoiceBankHeader *hdr = (VoiceBankHeader *)bank;
            g_speechBankRawBase = RE2_PTR_ADDR(bank);
            g_speechBankRomBase = RE2_FPTR_GET(g_speechSalHooks.mapRom, VoiceSalMapRomFn)(romHandle);
            RE2_PTR_SET(g_speechBankEntries, u32, hdr->entries);
            g_speechBankCount = hdr->count;
            g_speechOwnsBank = 0;
        }
        return 1;
    }
    return 0;
}

void speech_player_init(u32 flags) {
    s32 i;
    g_speechFlags = flags;
    RE2_PTR_SET(g_speechBankEntries, u32, NULL);
    for (i = 0; i < 2; i++) {
        audio_stream_slot_init(&g_speechSlots[i], 0, NULL, 0, NULL);
        if (g_speechPalMode != 0) {
            g_speechSlots[i].pumpFrameCount *= 2;
        }
        g_speechSlots[i].state = 0;
    }
    osCreateMesgQueue(&g_speechSem, g_speechSemBuf, 1);
    osSendMesg(&g_speechSem, NULL, 0);
    if (g_speechFlags & SPEECH_FLAG_PREALLOC) {
        u32 len = sndStreamAllocLength(SPEECH_PREALLOC_SAMPLES);
        for (i = 0; i < 2; i++) {
            s16 *buf = (s16 *)RE2_FPTR_GET(g_speechSalHooks.alloc, VoiceSalAllocFn)(len, 0);
            RE2_PTR_SET(g_speechBuffers[i], s16, buf);
            osInvalDCache(buf, len);
        }
    }
    RE2_FPTR_SET(g_speechTimerHook, g_speechTimerHook_PcFn, speech_player_timer_tick);
    g_speechActive = 1;
    g_speechNextId = 0;
}

void speech_player_exit(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        speech_player_stop_slot((u32)i);
    }
    {
        s32 j;
        do {
            for (j = 0; j < 2; j++) {
                if (g_speechSlots[j].state != 0) {
                    break;
                }
            }
        } while (j != 2);
    }
    g_speechActive = 0;
    sal_lock_dsp();
    RE2_FPTR_SET(g_speechTimerHook, g_speechTimerHook_PcFn, NULL);
    speech_dma_wait_idle();
    sal_unlock_dsp();
    if (RE2_PTR_GET(g_speechBankEntries, u32) != NULL && g_speechOwnsBank != 0) {
        RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechBankEntries, u32));
    }
    if (g_speechFlags & 1) {
        for (i = 0; i < 2; i++) {
            RE2_FPTR_GET(g_speechSalHooks.free, VoiceSalFreeFn)(RE2_PTR_GET(g_speechBuffers[i], s16));
        }
    }
}

u8 speech_player_stop(s32 id) {
    if (id != -1 && g_speechActive != 0) {
        s32 slot = speech_player_find_slot(id);
        if (slot != -1) {
            speech_player_stop_slot((u32)slot);
            return 1;
        }
    }
    return 0;
}

u8 speech_player_is_playing(s32 id) {
    if (g_speechActive != 0) {
        if ((id = speech_player_find_slot(id)) == -1) {
            return 0;
        }
        return g_speechSlots[id].state != 0;
    }
    return 0;
}

void speech_player_wait_all_idle(void) {
    s32 i;
    do {
        for (i = 0; i < 2; i++) {
            if (g_speechSlots[i].state != 0) {
                break;
            }
        }
    } while (i != 2);
}

u8 speech_player_stream_callback(s16 *buf1, u32 len1, s16 *buf2, u32 len2, u32 slot) {
    (void)buf1;
    (void)buf2;
    if (g_speechActive != 0) {
        consume_stream_counter_clamped_by_remaining(&g_speechSlots[slot], len1 + len2);
        g_speechSlots[slot].samplesPlayed += len1 + len2;
    }
    return 0;
}

void speech_player_dma_callback(u32 romAddr, void *destAddr, u32 len, void *mq) {
    speech_dma_read_cb(destAddr, romAddr, len);
    osSendMesg(mq, NULL, 1);
}
