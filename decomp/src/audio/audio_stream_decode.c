#include "musyx_types.h"
#include "types.h"
#include "re2_constants.h"

typedef enum AudioStreamDecodeState {
    AUDIO_STREAM_STATE_IDLE     = 0,
    AUDIO_STREAM_STATE_PRIMING  = 1,
    AUDIO_STREAM_STATE_READY    = 2,
    AUDIO_STREAM_STATE_PLAYING  = 3,
    AUDIO_STREAM_STATE_DRAINING = 4
} AudioStreamDecodeState;

#define AUDIO_STREAM_SLOT_CLEAR_BYTES 400
#define AUDIO_STREAM_DEFAULT_MODE     2
#define GSM_FRAME_STRIDE_BYTES        0x28
#define GSM_HEADER_BITS               0x60
#define GSM_STREAM_LEN_MASK_U         0x00FFFFFFU
#define GSM_DMA_CHUNK_BYTES           0x400
#define GSM_DMA_CHUNK_WORDS           0x100
#define GSM_DMA_CHUNK_WORDS_U         0x100U
#define GSM_RING_LOW_WATER_BYTES_U    0xC00U
#define GSM_RING_OFFSET_MASK          0xFF8
#define GSM_PCM_FRAME_SAMPLES         0xA0
#define GSM_PCM_FRAME_BYTES           0x140
#define GSM_MIN_FRAME_BYTES_U         0x25U
#define AUDIO_STREAM_STATE_PLAYING_U  3U

typedef void (*GsmDecodeSubmitFn)(s32, u32, s32, void *);

typedef struct AudStream {
    u8 pad0[0x190];
    F5_FPTR_CELL(GsmDecodeSubmitFn) decode_submit_fn;
    s32 src_buf_ptr_s32;
    u32 frame_buf_ptr_u32;
    u32 buf_size_u32;
    u8 dst_buf_ptr_u8[4];
    u32 stream_pos_packed_u32;
    u32 stream_len_packed_u32;
    u8 pad1AC[0xFF4];
    u16 stream_frames_hi_u16;
    u16 stream_bytes_lo_u16;
    u32 bytes_left_u32;
    u32 reload_size_u32;
    u8 mesg_queue_id_u8[0x1C];
    u32 bits_total_u32;
    u32 decoded_bytes_u32;
    u32 recv_pos_u32;
    u32 decode_base_pos_u32;
    u32 write_pos_u32;
    u8 msg_pending_u8;
    u8 stream_state_u8;
    u8 pump_frame_count_u8;
} AudStream;

typedef struct AudStreamGsmBits {
    u8 pad0[0x18A];
    s16 frame_bits_a_s16;
    s16 frame_bits_b_s16;
    u8 pad18E[0x12];
    u32 bit_ring_ptr_u32[1024];
    u8 pad11A0[0x28];
    s32 bit_pos_s32;
} AudStreamGsmBits;

typedef union AudStreamU {
    AudStream a;
    AudStreamGsmBits g;
} AudStreamU;

extern void bzero(void *, unsigned long);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 gsm_frame_bits_decode(AudStreamU *pStream, u8 *pcmOutBuf);

void audio_stream_slot_init(STREAM_SLOT_N64 *st, int gate_val_194, void *store_val_198,
                 u32 store_val_19c, F5_RET_ABI(void *, int) gate_val_190) {
  bzero((u8 *)st, AUDIO_STREAM_SLOT_CLEAR_BYTES);
  st->frame_stride = GSM_FRAME_STRIDE_BYTES;
  st->gate_val_194 = gate_val_194;
  st->stream_buf_ptr = (F5Ptr32)F5_PTR_ADDR(store_val_198);
  st->stream_buf_len = store_val_19c;
  st->decode_remaining = 0;
  st->gate_val_190 = (int)F5_PTR_ADDR(gate_val_190);
  osCreateMesgQueue(&st->decode_mq, &st->decode_msg_slot, 1);
  if (gate_val_194 == 0 || gate_val_190 == 0) {
    st->decode_state = AUDIO_STREAM_STATE_IDLE;
  } else {
    st->decode_state = AUDIO_STREAM_STATE_PRIMING;
  }
  st->decode_paused = 0;
  st->frame_cursor = 0;
  st->decoded_samples = 0;
  st->total_frames = 0;
  st->decode_stream_pos = 0;
  st->decode_error_flag = 0;
  st->decode_eof_flag = 0;
  st->decode_write_pos = 0;
  st->decode_read_pos = 0;
  st->decode_mode = AUDIO_STREAM_DEFAULT_MODE;
  return;
}

void audio_stream_decode_pump(AudStreamU *pAudStream) {
    s32 cnt = pAudStream->a.pump_frame_count_u8;
    if (pAudStream->a.msg_pending_u8 != 0) {
        if (osRecvMesg(pAudStream->a.mesg_queue_id_u8, 0, 0) >= 0) {
            if (pAudStream->a.recv_pos_u32 == 0) {
                pAudStream->a.bits_total_u32 = GSM_HEADER_BITS;
                pAudStream->a.stream_frames_hi_u16 = F5_BE32(pAudStream->a.stream_pos_packed_u32) >> 16;
                pAudStream->a.stream_bytes_lo_u16 = F5_BE32(pAudStream->a.stream_pos_packed_u32);
                pAudStream->a.bytes_left_u32 = F5_BE32(pAudStream->a.stream_len_packed_u32) & GSM_STREAM_LEN_MASK_U;
            }
            pAudStream->a.recv_pos_u32 += GSM_DMA_CHUNK_BYTES;
            if (pAudStream->a.bytes_left_u32 > GSM_DMA_CHUNK_WORDS_U) {
                pAudStream->a.bytes_left_u32 -= GSM_DMA_CHUNK_WORDS;
            } else {
                pAudStream->a.bytes_left_u32 = 0;
            }
            pAudStream->a.msg_pending_u8 = 0;
        }
    }
    if (pAudStream->a.msg_pending_u8 == 0) {
        if (pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_PRIMING || pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_READY || pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_PLAYING) {
            if (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 <= GSM_RING_LOW_WATER_BYTES_U) {
                s32 n;
                if (pAudStream->a.recv_pos_u32 == 0) {
                    n = GSM_DMA_CHUNK_BYTES;
                } else if (pAudStream->a.bytes_left_u32 <= GSM_DMA_CHUNK_WORDS_U) {
                    n = pAudStream->a.bytes_left_u32 * 4;
                } else {
                    n = GSM_DMA_CHUNK_BYTES;
                }
                if (n > 0) {
                    pAudStream->a.msg_pending_u8 = 1;
                    F5_FPTR_GET(pAudStream->a.decode_submit_fn, GsmDecodeSubmitFn)(pAudStream->a.src_buf_ptr_s32 + pAudStream->a.recv_pos_u32, F5_PTR_ADDR(pAudStream->a.dst_buf_ptr_u8) + (pAudStream->a.recv_pos_u32 & GSM_RING_OFFSET_MASK), n, pAudStream->a.mesg_queue_id_u8);
                }
            }
        }
    }
    while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - GSM_PCM_FRAME_SAMPLES) {
        if (pAudStream->a.stream_state_u8 != AUDIO_STREAM_STATE_PRIMING && pAudStream->a.stream_frames_hi_u16 == 0) {
            break;
        }
        if ((pAudStream->a.recv_pos_u32 == 0 || pAudStream->a.bytes_left_u32 != 0) && (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 < GSM_MIN_FRAME_BYTES_U)) {
            break;
        }
        if (cnt <= 0) {
            break;
        }
        gsm_frame_bits_decode(pAudStream, F5_PTR(u8, pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8));
        pAudStream->a.decoded_bytes_u32 = (pAudStream->a.bits_total_u32 >> 3) & ~3;
        pAudStream->a.write_pos_u32 += GSM_PCM_FRAME_SAMPLES;
        if (--pAudStream->a.stream_frames_hi_u16 == 0) {
            pAudStream->a.reload_size_u32 = pAudStream->a.buf_size_u32;
        }
        cnt--;
    }
    if ((pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_PLAYING || pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_DRAINING) && (pAudStream->a.stream_frames_hi_u16 == 0)) {
        while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - GSM_PCM_FRAME_SAMPLES && cnt > 0) {
            bzero(F5_PTR(u8, pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8), GSM_PCM_FRAME_BYTES);
            pAudStream->a.write_pos_u32 += GSM_PCM_FRAME_SAMPLES;
            cnt--;
        }
    }
    if (pAudStream->a.stream_state_u8 == AUDIO_STREAM_STATE_PRIMING && pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 >= pAudStream->a.buf_size_u32 - GSM_PCM_FRAME_BYTES) {
        pAudStream->a.stream_state_u8 = AUDIO_STREAM_STATE_READY;
    }
}

s32 consume_stream_counter_clamped_by_remaining(STREAM_SLOT_N64 *slot, u32 consumeCountWord) {
    s32 streamCounterValue;
    s32 streamCounterAfterConsume;
    u32 rem;
    u32 clampedCount;

    if (slot->decode_state == AUDIO_STREAM_STATE_PLAYING) {
        streamCounterValue = slot->decode_remaining;
        if (streamCounterValue > 0) {
            streamCounterAfterConsume = streamCounterValue - (s32)consumeCountWord;
            slot->decode_remaining = streamCounterAfterConsume;
            if (streamCounterAfterConsume <= 0) {
                slot->decode_state = AUDIO_STREAM_STATE_DRAINING;
                slot->decode_remaining = 0;
            }
        }
        rem = slot->decode_write_pos - slot->decode_read_pos;
        if (consumeCountWord < rem) {
            clampedCount = consumeCountWord;
        } else {
            clampedCount = rem;
        }
        slot->decode_read_pos += clampedCount;
        return clampedCount;
    }
    return 0;
}

void audio_stream_slot_activate_decode(void *rec_ptr) {
    if ((((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) == AUDIO_STREAM_STATE_READY) {
        (((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) = AUDIO_STREAM_STATE_PLAYING_U;
    }
}

void audio_stream_slot_stop_decode(STREAM_SLOT_N64 *slot) {
  slot->decode_state = AUDIO_STREAM_STATE_DRAINING;
}
