#include "musyx_types.h"
#include "types.h"
#include "re2_constants.h"

/* ETSI GSM 06.10 LARc -> LARp dequantization bias (MIC) and inverse A (INVA) constants */
#define GSM_LAR0_BIAS          0x20
#define GSM_LAR1_BIAS          0x20
#define GSM_LAR2_BIAS          0x5000
#define GSM_LAR3_BIAS          0x2C00
#define GSM_LAR4_BIAS          0x20BC
#define GSM_LAR5_BIAS          0x1200
#define GSM_LAR6_BIAS          4
#define GSM_LAR6_ADD           0x2AA
#define GSM_LAR7_BIAS          0x710
#define GSM_LAR0_INVA          0x3333
#define GSM_LAR1_INVA          0x3333
#define GSM_LAR2_INVA          0x3333
#define GSM_LAR3_INVA          0x3333
#define GSM_LAR4_INVA          0x4B17
#define GSM_LAR5_INVA          0x4444
#define GSM_LAR6_INVA          0x7ADE
#define GSM_LAR7_INVA          0x740C
#define GSM_ROUND_HALF_Q15     0x4000
#define GSM_SUBFRAME_XMC_BYTES 0x1A
#define GSM_RING_WORD_MASK     0x3FF
#define GSM_WORD_BITS            32
#define GSM_FRAME_PCM_BYTES      0x140
#define GSM_SUBFRAME_PULSES      13
#define GSM_PULSE_IDX_10         10
#define GSM_PULSE_IDX_11         11
#define GSM_PULSE_IDX_12         12
#define GSM_PACKED_SUB_BYTE5_OFS 10
#define GSM_PACKED_SUB_BYTE6_OFS 11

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

typedef struct GsmLarParamDst {
    s16 larp_0, larp_1, larp_2, larp_3, larp_4, larp_5, larp_6, larp_7;
} GsmLarParamDst;

typedef struct GsmSynthCtx {
    u8 pad0[0x168];
    GsmLarParamDst entries[2];
    s16 idx;
} GsmSynthCtx;

typedef struct GsmLarParamSrc {
    s16 larc_0, larc_1, larc_2, larc_3, larc_4, larc_5, larc_6, larc_7;
} GsmLarParamSrc;

extern void bzero(void *, unsigned long);
extern void Short_term_synthesis_filtering(GsmSynthCtx *, s32, s32);
extern void Gsm_RPE_Decoding(s16, s16, s16 *, void *);
extern void Gsm_Long_Term_Synthesis_Filtering(void *, s16, s16, void *);

void Gsm_Short_Term_Synthesis_Filter(GsmSynthCtx *pCtx, const GsmLarParamSrc *pSrcBlock, s32 stageWordA, s32 stageWordB) {
    GsmLarParamDst *dst = &pCtx->entries[pCtx->idx];

    dst->larp_0 = (s16)(((((pSrcBlock->larc_0 - GSM_LAR0_BIAS) << 10) * GSM_LAR0_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_1 = (s16)(((((pSrcBlock->larc_1 - GSM_LAR1_BIAS) << 10) * GSM_LAR1_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_2 = (s16)(((((pSrcBlock->larc_2 << 10) - GSM_LAR2_BIAS) * GSM_LAR2_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_3 = (s16)(((((pSrcBlock->larc_3 << 10) - GSM_LAR3_BIAS) * GSM_LAR3_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_4 = (s16)(((((pSrcBlock->larc_4 << 10) - GSM_LAR4_BIAS) * GSM_LAR4_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_5 = (s16)(((((pSrcBlock->larc_5 << 10) - GSM_LAR5_BIAS) * GSM_LAR5_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_6 = (s16)((((((pSrcBlock->larc_6 - GSM_LAR6_BIAS) << 10) + GSM_LAR6_ADD) * GSM_LAR6_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    dst->larp_7 = (s16)(((((pSrcBlock->larc_7 << 10) - GSM_LAR7_BIAS) * GSM_LAR7_INVA + GSM_ROUND_HALF_Q15) >> 15) * 2);
    Short_term_synthesis_filtering(pCtx, stageWordA, stageWordB);
    pCtx->idx ^= 1;
}

void Gsm_Decoder(s32 gsmHandleArg, s32 paramBlockArg1, s16 *samplePtrA, s16 *samplePtrB, s16 *samplePtrC, s16 *samplePtrD, s32 sampleOffsetArg, s32 rescaleArg7) {
    u8 buf[80];
    s32 i;

    for (i = 0; i < 4; i++) {
        Gsm_RPE_Decoding(*samplePtrD, *samplePtrC, F5_PTR(s16, sampleOffsetArg), buf);
        Gsm_Long_Term_Synthesis_Filtering(F5_PTR(void, gsmHandleArg), *samplePtrA, *samplePtrB, buf);
        samplePtrD++;
        samplePtrB++;
        samplePtrA++;
        samplePtrC++;
        sampleOffsetArg += GSM_SUBFRAME_XMC_BYTES;
    }
    Gsm_Short_Term_Synthesis_Filter(F5_PTR(GsmSynthCtx, gsmHandleArg), F5_PTR(const GsmLarParamSrc, paramBlockArg1), gsmHandleArg, rescaleArg7);
}

static inline void Gsm_Decoder_inline(
    void *S,
    s16 *LARcr,
    s16 *Ncr,
    s16 *bcr,
    s16 *Mcr,
    s16 *xmaxcr,
    s16 *xMcr,
    void *s)
{
    s32 j;
    s16 erp[40];

    for (j = 0; j <= 3; j++, xmaxcr++, bcr++, Ncr++, Mcr++, xMcr += GSM_SUBFRAME_PULSES) {
        Gsm_RPE_Decoding(*xmaxcr, *Mcr, xMcr, erp);
        Gsm_Long_Term_Synthesis_Filtering(S, *Ncr, *bcr, erp);
    }

    Gsm_Short_Term_Synthesis_Filter((GsmSynthCtx *)S, (const GsmLarParamSrc *)LARcr, (s32)F5_PTR_ADDR(S), (s32)F5_PTR_ADDR(s));
}

s32 gsm_decode(void *pGsmState, u8 *c, void *pOutFrameWord) {
    s16 LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[GSM_SUBFRAME_PULSES * 4];
    s32 i;

    LARc[0] = ((c[0] & BIT_MASK_4) << 2) | (c[1] >> 6);
    LARc[1] = c[1] & BIT_MASK_6;
    LARc[2] = c[2] >> 3;
    LARc[3] = ((c[2] & 7) << 2) | (c[3] >> 6);
    LARc[4] = (c[3] >> 2) & BIT_MASK_4;
    LARc[5] = ((c[3] & 3) << 2) | (c[4] >> 6);
    LARc[6] = (c[4] >> 3) & 7;
    LARc[7] = c[4] & 7;

    for (i = 0; i < 4; i++) {
        Nc[i] = c[5 + i * 7] >> 1;
        bc[i] = ((c[5 + i * 7] & 1) << 1) | (c[6 + i * 7] >> 7);
        Mc[i] = (c[6 + i * 7] >> 5) & 3;
        xmaxc[i] = ((c[6 + i * 7] & BIT_MASK_5) << 1) | (c[7 + i * 7] >> 7);
        xmc[i * GSM_SUBFRAME_PULSES + 0] = (c[7 + i * 7] >> 4) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 1] = (c[7 + i * 7] >> 1) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 2] = ((c[7 + i * 7] & 1) << 2) | (c[8 + i * 7] >> 6);
        xmc[i * GSM_SUBFRAME_PULSES + 3] = (c[8 + i * 7] >> 3) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 4] = c[8 + i * 7] & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 5] = c[9 + i * 7] >> 5;
        xmc[i * GSM_SUBFRAME_PULSES + 6] = (c[9 + i * 7] >> 2) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 7] = ((c[9 + i * 7] & 3) << 1) | (c[GSM_PACKED_SUB_BYTE5_OFS + i * 7] >> 7);
        xmc[i * GSM_SUBFRAME_PULSES + 8] = (c[GSM_PACKED_SUB_BYTE5_OFS + i * 7] >> 4) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + 9] = (c[GSM_PACKED_SUB_BYTE5_OFS + i * 7] >> 1) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_10] = ((c[GSM_PACKED_SUB_BYTE5_OFS + i * 7] & 1) << 2) | (c[GSM_PACKED_SUB_BYTE6_OFS + i * 7] >> 6);
        xmc[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_11] = (c[GSM_PACKED_SUB_BYTE6_OFS + i * 7] >> 3) & 7;
        xmc[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_12] = c[GSM_PACKED_SUB_BYTE6_OFS + i * 7] & 7;
    }

    Gsm_Decoder_inline(pGsmState, LARc, Nc, bc, Mc, xmaxc, xmc, pOutFrameWord);
    return 0;
}

static __inline__ void decode_subframes(AudStreamU *pStream, s16 *hdrArr, s16 *aArr, s16 *cArr, s16 *bArr, s16 *dArr, s16 *eArr, u8 *pcmOutBuf) {
    u8 buf[80];
    s32 i;

    for (i = 0; i < 4; ) {
        Gsm_RPE_Decoding(*dArr, *bArr, eArr, buf);
        Gsm_Long_Term_Synthesis_Filtering(pStream, *aArr, *cArr, buf);
        i++;
        cArr++;
        aArr++;
        dArr++;
        bArr++;
        eArr += GSM_SUBFRAME_PULSES;
    }
    Gsm_Short_Term_Synthesis_Filter((GsmSynthCtx *)pStream, (const GsmLarParamSrc *)hdrArr, (s32)F5_PTR_ADDR(pStream), (s32)F5_PTR_ADDR(pcmOutBuf));
}

#define GSM_RING_WORD(w) F5_BE32(w)

#define READ_BITS(dst, n) \
    if (rem > (n)) { \
        (dst) = cur & ((1 << (n)) - 1); \
        cur >>= (n); \
        rem -= (n); \
    } else { \
        s32 _r = rem; \
        bit_pos += GSM_WORD_BITS; \
        (dst) = cur & ((1 << _r) - 1); \
        cur = GSM_RING_WORD(ring[(bit_pos >> 5) & mask]); \
        if (_r != (n)) { \
            (dst) |= (cur & ((1 << ((n) - _r)) - 1)) << _r; \
        } \
        cur >>= ((n) - _r); \
        rem = _r + (GSM_WORD_BITS - (n)); \
    }

s32 gsm_frame_bits_decode(AudStreamU *pStream, u8 *pcmOutBuf) {
    s16 hdr[8];
    s16 a[4];
    s16 b[4];
    s16 c[4];
    s16 d[4];
    s16 e[52];
    u32 *ring;
    s32 bit_pos;
    u32 cur;
    s32 rem;
    s32 i;
    s32 mask = GSM_RING_WORD_MASK;

    bit_pos = pStream->g.bit_pos_s32;
    ring = pStream->g.bit_ring_ptr_u32;
    cur = GSM_RING_WORD(ring[(bit_pos >> 5) & GSM_RING_WORD_MASK]) >> (bit_pos & BIT_MASK_5);
    rem = GSM_WORD_BITS - (bit_pos & BIT_MASK_5);

    if (pStream->g.frame_bits_a_s16 == 0 && pStream->g.frame_bits_b_s16 == 0) {
        s32 flag;
        if (rem > 1) {
            flag = cur & 1;
            cur >>= 1;
            rem--;
        } else {
            flag = cur & ((1 << rem) - 1);
            bit_pos += GSM_WORD_BITS;
            cur = GSM_RING_WORD(ring[(bit_pos >> 5) & GSM_RING_WORD_MASK]);
            if (rem != 1) {
                flag |= (cur & ((1 << (1 - rem)) - 1)) << rem;
            }
            cur >>= (1 - rem);
            rem += BIT_MASK_5;
        }
        if (flag != 0) {
            READ_BITS(pStream->g.frame_bits_b_s16, 4);
            pStream->g.frame_bits_b_s16++;
        } else {
            READ_BITS(pStream->g.frame_bits_a_s16, 7);
            pStream->g.frame_bits_a_s16++;
        }
    }

    if (pStream->g.frame_bits_b_s16 != 0) {
        bzero(pcmOutBuf, GSM_FRAME_PCM_BYTES);
        pStream->g.frame_bits_b_s16--;
    } else {
        READ_BITS(hdr[0], 6);
        READ_BITS(hdr[1], 6);
        READ_BITS(hdr[2], 5);
        READ_BITS(hdr[3], 5);
        READ_BITS(hdr[4], 4);
        READ_BITS(hdr[5], 4);
        READ_BITS(hdr[6], 3);
        READ_BITS(hdr[7], 3);

        for (i = 0; i < 4; i++) {
            READ_BITS(a[i], 7);
            READ_BITS(c[i], 2);
            READ_BITS(b[i], 2);
            READ_BITS(d[i], 6);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 0], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 1], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 2], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 3], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 4], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 5], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 6], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 7], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 8], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + 9], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_10], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_11], 3);
            READ_BITS(e[i * GSM_SUBFRAME_PULSES + GSM_PULSE_IDX_12], 3);
        }

        pStream->g.frame_bits_a_s16--;
        decode_subframes(pStream, hdr, a, c, b, d, e, pcmOutBuf);
    }

    pStream->g.bit_pos_s32 = (bit_pos & ~BIT_MASK_5) + (GSM_WORD_BITS - rem);
    return 0;
}
