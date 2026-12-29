#include "musyx_types.h"
#include "types.h"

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

extern void bzero(u8 *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 gsm_frame_bits_decode(AudStreamU *pStream, u8 *pcmOutBuf);

void audio_stream_slot_init(STREAM_SLOT_N64 *st, int gate_val_194, void *store_val_198,
                 u32 store_val_19c, F5_RET_ABI(void *, int) gate_val_190) {
  bzero((u8 *)st, 400);
  st->frame_stride = 0x28;
  st->gate_val_194 = gate_val_194;
  st->stream_buf_ptr = (F5Ptr32)(u32)store_val_198;
  st->stream_buf_len = store_val_19c;
  st->decode_remaining = 0;
  st->gate_val_190 = (int)F5_PTR_ADDR(gate_val_190);
  osCreateMesgQueue(&st->decode_mq, &st->decode_msg_slot, 1);
  if (gate_val_194 == 0 || gate_val_190 == 0) {
    st->decode_state = 0;
  } else {
    st->decode_state = 1;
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
  st->decode_mode = 2;
  return;
}

void audio_stream_decode_pump(AudStreamU *pAudStream) {
    s32 cnt = pAudStream->a.pump_frame_count_u8;
    if (pAudStream->a.msg_pending_u8 != 0) {
        if (osRecvMesg(pAudStream->a.mesg_queue_id_u8, 0, 0) >= 0) {
            if (pAudStream->a.recv_pos_u32 == 0) {
                pAudStream->a.bits_total_u32 = 0x60;
                pAudStream->a.stream_frames_hi_u16 = F5_BE32(pAudStream->a.stream_pos_packed_u32) >> 16;
                pAudStream->a.stream_bytes_lo_u16 = F5_BE32(pAudStream->a.stream_pos_packed_u32);
                pAudStream->a.bytes_left_u32 = F5_BE32(pAudStream->a.stream_len_packed_u32) & 0x00FFFFFFU;
            }
            pAudStream->a.recv_pos_u32 += 0x400;
            if (pAudStream->a.bytes_left_u32 > 0x100U) {
                pAudStream->a.bytes_left_u32 -= 0x100;
            } else {
                pAudStream->a.bytes_left_u32 = 0;
            }
            pAudStream->a.msg_pending_u8 = 0;
        }
    }
    if (pAudStream->a.msg_pending_u8 == 0) {
        if (pAudStream->a.stream_state_u8 == 1 || pAudStream->a.stream_state_u8 == 2 || pAudStream->a.stream_state_u8 == 3) {
            if (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 <= 0xC00U) {
                s32 n;
                if (pAudStream->a.recv_pos_u32 == 0) {
                    n = 0x400;
                } else if (pAudStream->a.bytes_left_u32 <= 0x100U) {
                    n = pAudStream->a.bytes_left_u32 * 4;
                } else {
                    n = 0x400;
                }
                if (n > 0) {
                    pAudStream->a.msg_pending_u8 = 1;
                    F5_FPTR_GET(pAudStream->a.decode_submit_fn, GsmDecodeSubmitFn)(pAudStream->a.src_buf_ptr_s32 + pAudStream->a.recv_pos_u32, F5_PTR_ADDR(pAudStream->a.dst_buf_ptr_u8) + (pAudStream->a.recv_pos_u32 & 0xFF8), n, pAudStream->a.mesg_queue_id_u8);
                }
            }
        }
    }
    while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - 0xA0) {
        if (pAudStream->a.stream_state_u8 != 1 && pAudStream->a.stream_frames_hi_u16 == 0) {
            break;
        }
        if ((pAudStream->a.recv_pos_u32 == 0 || pAudStream->a.bytes_left_u32 != 0) && (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 < 0x25U)) {
            break;
        }
        if (cnt <= 0) {
            break;
        }
        gsm_frame_bits_decode(pAudStream, F5_PTR(u8, pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8));
        pAudStream->a.decoded_bytes_u32 = (pAudStream->a.bits_total_u32 >> 3) & ~3;
        pAudStream->a.write_pos_u32 += 0xA0;
        if (--pAudStream->a.stream_frames_hi_u16 == 0) {
            pAudStream->a.reload_size_u32 = pAudStream->a.buf_size_u32;
        }
        cnt--;
    }
    if ((pAudStream->a.stream_state_u8 == 3 || pAudStream->a.stream_state_u8 == 4) && (pAudStream->a.stream_frames_hi_u16 == 0)) {
        while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - 0xA0 && cnt > 0) {
            bzero(F5_PTR(u8, pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8), 0x140);
            pAudStream->a.write_pos_u32 += 0xA0;
            cnt--;
        }
    }
    if (pAudStream->a.stream_state_u8 == 1 && pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 >= pAudStream->a.buf_size_u32 - 0x140) {
        pAudStream->a.stream_state_u8 = 2;
    }
}

s32 consume_stream_counter_clamped_by_remaining(STREAM_SLOT_N64 *slot, u32 consumeCountWord) {
    s32 streamCounterValue;
    s32 streamCounterAfterConsume;
    u32 rem;
    u32 clampedCount;

    if (slot->decode_state == 3) {
        streamCounterValue = slot->decode_remaining;
        if (streamCounterValue > 0) {
            streamCounterAfterConsume = streamCounterValue - (s32)consumeCountWord;
            slot->decode_remaining = streamCounterAfterConsume;
            if (streamCounterAfterConsume <= 0) {
                slot->decode_state = 4;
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
    if ((((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) == 2) {
        (((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) = 3U;
    }
}

void audio_stream_slot_stop_decode(STREAM_SLOT_N64 *slot) {
  slot->decode_state = 4;
}
