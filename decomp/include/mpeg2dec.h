/*
 * mpeg2dec.h - MPEG Software Simulation Group (mpeg2decode) shared types
 *
 * Matches the N64 VR4300 layout of Angel Studios' port of MSSG mpeg2decode
 * (ovl02, Resident Evil 2 N64): Rdbfr is an arena-allocated pointer rather
 * than an inline 2048-byte array, while all remaining layer_data, VLCtab,
 * and DCTtab fields match upstream global.h / getvlc.h.
 */
#ifndef RE2_MPEG2DEC_H
#define RE2_MPEG2DEC_H

#include "types.h"

struct layer_data {
    RE2_PTR_CELL(u8) Rdbfr;
    s32 Infile;
    RE2_PTR_CELL(u8) Rdptr;
    u32 Bfr;
    s32 Incnt;
    s32 Bitcnt;
    RE2_PTR_CELL(u8) Rdmax;
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
    s32 MPEG2_Flag;
    s32 scalable_mode;
    s32 q_scale_type;
    s32 alternate_scan;
    s32 pict_scal;
    s32 priority_breakpoint;
    s32 quantizer_scale;
    s16 block[12][64];
};

typedef struct {
    s8 val;
    s8 len;
} VLCtab;

typedef struct {
    u8 run;
    u8 level;
    u8 len;
} DCTtab;

#endif /* RE2_MPEG2DEC_H */
