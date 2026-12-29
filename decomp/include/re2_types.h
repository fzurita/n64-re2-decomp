#ifndef RE2_TYPES_H
#define RE2_TYPES_H

#include "types.h"

/*
 * Canonical shared data structures for Resident Evil 2 (USA, Rev A, N64).
 * Every guest-memory pointer field uses F5_PTR_CELL / F5_FPTR_CELL so struct
 * layouts remain byte-identical on both N64 MIPS32 (ILP32) and 64-bit hosts
 * (LP64 / LLP64).
 */

/* Standard PS1/N64 GTE math primitives */
typedef struct Re2SVec {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Re2SVec;

typedef struct Re2Vec {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Re2Vec;

typedef struct Re2Matrix {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Re2Matrix;

/* Packed 4-byte RE2 actor routine state (routine_0..3) */
typedef union Re2RoutineState {
    u32 word;
    struct {
        u8 routine_0;
        u8 routine_1;
        u8 routine_2;
        u8 routine_3;
    } bytes;
} Re2RoutineState;

/*
 * Angel Studios N64 zlib 1.0.4 ROM-streaming inflation context (0x54 bytes).
 * Embeds the standard 0x38-byte zlib 1.0.4 z_stream header followed by the
 * 7 N64 cartridge/RAM streaming state fields (zero padding bytes).
 */
typedef struct Re2ZlibStream {
    /* Standard zlib 1.0.4 z_stream (0x00..0x37) */
    F5_PTR_CELL(u8)   next_in;       /* 0x00 */
    u32               avail_in;      /* 0x04 */
    u32               total_in;      /* 0x08 */
    F5_PTR_CELL(u8)   next_out;      /* 0x0C */
    u32               avail_out;     /* 0x10 */
    u32               total_out;     /* 0x14 */
    F5_PTR_CELL(char) msg;           /* 0x18 */
    F5_PTR_CELL(void) state;         /* 0x1C */
    F5_PTR_CELL(void) zalloc;        /* 0x20 */
    F5_PTR_CELL(void) zfree;         /* 0x24 */
    F5_PTR_CELL(void) opaque;        /* 0x28 */
    s32               data_type;     /* 0x2C */
    u32               adler;         /* 0x30 */
    u32               reserved;      /* 0x34 */
    /* N64 ROM-streaming extension (0x38..0x53) */
    s32               eof_flag;      /* 0x38 */
    s32               total_src_len; /* 0x3C */
    u32               z_status;      /* 0x40 */
    u32               src_addr;      /* 0x44 */
    u32               src_rem;       /* 0x48 */
    F5_PTR_CELL(void) in_buf;        /* 0x4C */
    F5_PTR_CELL(u8)   out_cursor;    /* 0x50 */
} Re2ZlibStream;

#endif /* RE2_TYPES_H */
