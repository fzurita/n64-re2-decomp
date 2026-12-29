/* fmv/mpeg_idct.c (2 TUs, profile=gcc281_o2_asn64) */
#include "common.h"
#include "types.h"

extern s16 g_mpeg_idct_clip_buf[];
extern s16 *g_mpeg_idct_clip_ptr;

#define W1 2841 /* 2048*sqrt(2)*cos(1*pi/16) */
#define W2 2676 /* 2048*sqrt(2)*cos(2*pi/16) */
#define W3 2408 /* 2048*sqrt(2)*cos(3*pi/16) */
#define W5 1609 /* 2048*sqrt(2)*cos(5*pi/16) */
#define W6 1108 /* 2048*sqrt(2)*cos(6*pi/16) */
#define W7 565  /* 2048*sqrt(2)*cos(7*pi/16) */
void mpeg_idct_row(s16 *blk) {
    s32 x0, x1, x2, x3, x4, x5, x6, x7, x8;

    if (!((x1 = blk[4] << 11) | (x2 = blk[6]) | (x3 = blk[2]) |
          (x4 = blk[1]) | (x5 = blk[7]) | (x6 = blk[5]) | (x7 = blk[3]))) {
        blk[0] = blk[1] = blk[2] = blk[3] = blk[4] = blk[5] = blk[6] = blk[7] = blk[0] << 3;
        return;
    }

    x0 = (blk[0] << 11) + 128;

    x8 = W7 * (x4 + x5);
    x4 = x8 + (W1 - W7) * x4;
    x5 = x8 - (W1 + W7) * x5;
    x8 = W3 * (x6 + x7);
    x6 = x8 - (W3 - W5) * x6;
    x7 = x8 - (W3 + W5) * x7;

    x8 = x0 + x1;
    x0 -= x1;
    x1 = W6 * (x3 + x2);
    x2 = x1 - (W2 + W6) * x2;
    x3 = x1 + (W2 - W6) * x3;
    x1 = x4 + x6;
    x4 -= x6;
    x6 = x5 + x7;
    x5 -= x7;

    x7 = x8 + x3;
    x8 -= x3;
    x3 = x0 + x2;
    x0 -= x2;
    x2 = (181 * (x4 + x5) + 128) >> 8;
    x4 = (181 * (x4 - x5) + 128) >> 8;

    blk[0] = (x7 + x1) >> 8;
    blk[1] = (x3 + x2) >> 8;
    blk[2] = (x0 + x4) >> 8;
    blk[3] = (x8 + x6) >> 8;
    blk[4] = (x8 - x6) >> 8;
    blk[5] = (x0 - x4) >> 8;
    blk[6] = (x3 - x2) >> 8;
    blk[7] = (x7 - x1) >> 8;
}

void mpeg_idct_col(s16 *blk) {
    s32 x0, x1, x2, x3, x4, x5, x6, x7, x8;

    if (!((x1 = (blk[8 * 4] << 8)) | (x2 = blk[8 * 6]) | (x3 = blk[8 * 2]) |
          (x4 = blk[8 * 1]) | (x5 = blk[8 * 7]) | (x6 = blk[8 * 5]) | (x7 = blk[8 * 3]))) {
        blk[8 * 0] = blk[8 * 1] = blk[8 * 2] = blk[8 * 3] = blk[8 * 4] = blk[8 * 5] =
            blk[8 * 6] = blk[8 * 7] = (blk[8 * 0] + 32) >> 6;
        return;
    }

    x8 = W7 * (x4 + x5) + 4;
    x4 = (x8 + (W1 - W7) * x4) >> 3;
    x5 = (x8 - (W1 + W7) * x5) >> 3;
    x8 = W3 * (x6 + x7) + 4;
    x6 = (x8 - (W3 - W5) * x6) >> 3;
    x7 = (x8 - (W3 + W5) * x7) >> 3;

    x0 = (blk[8 * 0] << 8) + 8192;
    x8 = x0 + x1;
    x0 -= x1;
    x1 = W6 * (x3 + x2) + 4;
    x2 = (x1 - (W2 + W6) * x2) >> 3;
    x3 = (x1 + (W2 - W6) * x3) >> 3;
    x1 = x4 + x6;
    x4 -= x6;
    x6 = x5 + x7;
    x5 -= x7;

    x7 = x8 + x3;
    x8 -= x3;
    x3 = x0 + x2;
    x0 -= x2;
    x2 = (181 * (x4 + x5) + 128) >> 8;
    x4 = (181 * (x4 - x5) + 128) >> 8;

    blk[8 * 0] = (x7 + x1) >> 14;
    blk[8 * 1] = (x3 + x2) >> 14;
    blk[8 * 2] = (x0 + x4) >> 14;
    blk[8 * 3] = (x8 + x6) >> 14;
    blk[8 * 4] = (x8 - x6) >> 14;
    blk[8 * 5] = (x0 - x4) >> 14;
    blk[8 * 6] = (x3 - x2) >> 14;
    blk[8 * 7] = (x7 - x1) >> 14;
}

void mpeg_fast_idct(s32 block_addr) {
    mpeg_idct_row((s16 *)block_addr);
    mpeg_idct_row((s16 *)(block_addr + 0x10));
    mpeg_idct_row((s16 *)(block_addr + 0x20));
    mpeg_idct_row((s16 *)(block_addr + 0x30));
    mpeg_idct_row((s16 *)(block_addr + 0x40));
    mpeg_idct_row((s16 *)(block_addr + 0x50));
    mpeg_idct_row((s16 *)(block_addr + 0x60));
    mpeg_idct_row((s16 *)(block_addr + 0x70));
    mpeg_idct_col((s16 *)block_addr);
    mpeg_idct_col((s16 *)(block_addr + 2));
    mpeg_idct_col((s16 *)(block_addr + 4));
    mpeg_idct_col((s16 *)(block_addr + 6));
    mpeg_idct_col((s16 *)(block_addr + 8));
    mpeg_idct_col((s16 *)(block_addr + 0xA));
    mpeg_idct_col((s16 *)(block_addr + 0xC));
    mpeg_idct_col((s16 *)(block_addr + 0xE));
}

void mpeg_init_fast_idct(void) {
    s32 i;

    g_mpeg_idct_clip_ptr = g_mpeg_idct_clip_buf;
    for (i = -0x200; i < 0x200; i++) {
        g_mpeg_idct_clip_buf[i] = (i < -0x100) ? -0x100 : (i >= 0x100) ? 0xFF : i;
    }
}
