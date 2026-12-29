/* fmv/mpeg_bitstream.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    u16 src_width;
    u16 src_height;
    u16 fb_width;
    u16 fb_height;
    u8 pad0C[0x106];
} FmvMovieEntry;
typedef struct {
    s32 buf0;
    s32 buf1;
} MpegFbPair;
typedef struct {
    u8 *Rdbfr;
    s32 Infile;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    s32 Bitcnt;
    u8 *Rdmax;
} MpegLayer;

extern s32 g_mpeg_rom_stream_offset;
extern s32 g_mpeg_rom_stream_dma_ctx;
extern s32 g_mpeg_rom_stream_remaining;
extern u32 g_mpeg_rom_stream_buf;
extern u32 g_mpeg_rom_stream_avail;
extern s32 g_mpeg_yuv_planes[];
extern s32 g_gfx_fb_addr_0;
extern s32 g_gfx_fb_addr_1;
extern volatile s32 g_fmvplay_movie_idx;
extern FmvMovieEntry k_fmvplay_movie_table[];
extern MpegFbPair g_mpeg_fb_addrs;
extern MpegLayer g_mpeg_base_layer;
extern MpegLayer *g_mpeg_cur_layer;
extern s32 g_mpeg_system_stream_flag;

extern void *mpeg_arena_alloc();
extern s32 rom_archive_read_raw_slice();
extern s32 osInvalDCache();
extern s32 rom_archive_get_unpacked_size();
extern void osWritebackDCacheAll(void);
extern void fmvrsp_config_yuv2rgb(u16, u16, u16, u16, s32);
extern void fmvrsp_config_fb_blend(u16, u16, u16, u16, s32);
extern void mpeg_arena_init(void);
void mpeg_flush_buffer(s32 N);
s32 mpeg_get_bits(s32 num_bits);

void mpeg_rom_stream_init(void) {
    g_mpeg_rom_stream_offset = 0;
    g_mpeg_rom_stream_avail = 0;
    g_mpeg_rom_stream_buf = (u32)mpeg_arena_alloc(0x1000);
}

void mpeg_rom_stream_refill(s32 file_id) {
    if (*(s32 *)((s32)&g_mpeg_rom_stream_avail) == 0) {
        osInvalDCache(*(s32 *)((s32)&g_mpeg_rom_stream_buf), 0x1000);
        rom_archive_read_raw_slice(file_id, *(s32 *)((s32)&g_mpeg_rom_stream_buf), *(s32 *)((s32)&g_mpeg_rom_stream_offset), 0x1000, 0, ((s32)&g_mpeg_rom_stream_dma_ctx));
        *(s32 *)((s32)&g_mpeg_rom_stream_avail) = 0x1000;
        *(s32 *)((s32)&g_mpeg_rom_stream_offset) += 0x1000;
    }
}

s32 mpeg_rom_stream_open(s32 file_id) {
    *(s32 *)((s32)&g_mpeg_rom_stream_remaining) = rom_archive_get_unpacked_size();
    mpeg_rom_stream_refill(file_id);
    return file_id;
}

s32 mpeg_rom_stream_read(s32 file_id, s32 *out_buf_ptr, u32 req_bytes) {
    u32 read_bytes;

    read_bytes = req_bytes;
    if (g_mpeg_rom_stream_avail == 0) {
        mpeg_rom_stream_refill(file_id);
    }
    *out_buf_ptr = g_mpeg_rom_stream_buf + (0x1000 - g_mpeg_rom_stream_avail);
    g_mpeg_rom_stream_avail -= read_bytes;
    if ((u32) g_mpeg_rom_stream_remaining < read_bytes) {
        read_bytes = (u32) g_mpeg_rom_stream_remaining;
    }
    g_mpeg_rom_stream_remaining -= read_bytes;
    return (s32) read_bytes;
}

s32 mpeg_rom_stream_close(void) {
    return 0;
}

void mpeg_clear_framebuffer(u64 *fb_ptr, u32 byte_size, u32 fill_val) {
    u32 n = byte_size >> 3;
    u32 i;
    for (i = 0; i < n; i++) {
        fb_ptr[i] = (u64)fill_val;
    }
    osWritebackDCacheAll();
}

void mpeg_submit_yuv_planes(s32 *planes) {
    g_mpeg_yuv_planes[0] = planes[0];
    g_mpeg_yuv_planes[1] = planes[1];
    g_mpeg_yuv_planes[2] = planes[2];
}

void mpeg_clip_open(s32 file_id) {
    mpeg_arena_init();
    mpeg_rom_stream_init();
    g_mpeg_cur_layer = &g_mpeg_base_layer;
    g_mpeg_fb_addrs.buf0 = g_gfx_fb_addr_0;
    g_mpeg_fb_addrs.buf1 = g_gfx_fb_addr_1;
    g_mpeg_base_layer.Infile = mpeg_rom_stream_open(file_id);
    fmvrsp_config_yuv2rgb(
        k_fmvplay_movie_table[g_fmvplay_movie_idx].src_width,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].src_height,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_width,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_height,
        1
    );
    fmvrsp_config_fb_blend(
        k_fmvplay_movie_table[g_fmvplay_movie_idx].src_width,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].src_height,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_width,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_height,
        1
    );
}

void mpeg_clip_close_noop(void) {

}

void mpeg_init_buffer(void) {
    u8 *buf_end;
    MpegLayer *ld;

    ld = *(MpegLayer **)0x80186C94;
    ld->Incnt = 0;
    ld->Bitcnt = 0;
    ld->Bfr = 0;
    buf_end = ld->Rdbfr + 0x800;
    ld->Rdptr = buf_end;
    ld->Rdmax = buf_end;
    mpeg_flush_buffer(0);
}

void mpeg_fill_buffer(void) {
    s32 Buffer_Level;

    Buffer_Level = mpeg_rom_stream_read(g_mpeg_cur_layer->Infile, (s32 *)g_mpeg_cur_layer, 2048);
    g_mpeg_cur_layer->Rdptr = g_mpeg_cur_layer->Rdbfr;

    if (g_mpeg_system_stream_flag) {
        g_mpeg_cur_layer->Rdmax -= 2048;
    }

    if (Buffer_Level < 2048) {
        if (Buffer_Level < 0) {
            Buffer_Level = 0;
        }
        while (Buffer_Level & 3) {
            g_mpeg_cur_layer->Rdbfr[Buffer_Level++] = 0;
        }
        while (Buffer_Level < 2048) {
            g_mpeg_cur_layer->Rdbfr[Buffer_Level++] = 0;
            g_mpeg_cur_layer->Rdbfr[Buffer_Level++] = 0;
            g_mpeg_cur_layer->Rdbfr[Buffer_Level++] = 1;
            g_mpeg_cur_layer->Rdbfr[Buffer_Level++] = 0xB7;
        }
    }
}

s32 mpeg_get_byte(void) {
    while (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 0x800) {
        mpeg_rom_stream_read(g_mpeg_cur_layer->Infile, (s32 *)g_mpeg_cur_layer, 0x800);
        g_mpeg_cur_layer->Rdptr -= 0x800;
        g_mpeg_cur_layer->Rdmax -= 0x800;
    }
    return *g_mpeg_cur_layer->Rdptr++;
}

s32 mpeg_get_word(void) {

    s32 hi_byte;

    hi_byte = mpeg_get_byte();
    return (hi_byte << 8) | mpeg_get_byte();
}

s32 mpeg_get_long(void) {
    s32 hi_word;

    hi_word = mpeg_get_word();
    return (hi_word << 0x10) | mpeg_get_word();
}

enum MpegStartCode {
    MPEG_START_CODE_PROGRAM_END    = 0x1B9,
    MPEG_START_CODE_PACK           = 0x1BA,
    MPEG_START_CODE_VIDEO_STREAM_0 = 0x1E0
};

void mpeg_next_packet(void) {
    u32 code;
    s32 l;

    for (;;) {
        code = mpeg_get_long();
        switch (code) {
        case MPEG_START_CODE_PACK:
            g_mpeg_cur_layer->Rdptr += 8;
            break;
        case MPEG_START_CODE_VIDEO_STREAM_0:
            l = mpeg_get_word();
            g_mpeg_cur_layer->Rdmax = g_mpeg_cur_layer->Rdptr + l;
            while ((code = mpeg_get_byte()) == 0xFF) {
            }
            if (code >= 0x40) {
                g_mpeg_cur_layer->Rdptr++;
                code = mpeg_get_byte();
            }
            if (code >= 0x30) {
                g_mpeg_cur_layer->Rdptr += 9;
            } else if (code >= 0x20) {
                g_mpeg_cur_layer->Rdptr += 4;
            }
            return;
        case MPEG_START_CODE_PROGRAM_END:
            for (l = 0; l < 2048; l++) {
                g_mpeg_cur_layer->Rdbfr[l++] = 0;
                g_mpeg_cur_layer->Rdbfr[l++] = 0;
                g_mpeg_cur_layer->Rdbfr[l++] = 1;
                g_mpeg_cur_layer->Rdbfr[l] = 0xB7;
            }
            g_mpeg_cur_layer->Rdptr = g_mpeg_cur_layer->Rdbfr;
            g_mpeg_cur_layer->Rdmax = g_mpeg_cur_layer->Rdbfr + 2048;
            return;
        default:
            if (code >= 0x1BB) {
                l = mpeg_get_word();
                g_mpeg_cur_layer->Rdptr += l;
            }
            break;
        }
    }
}

u32 mpeg_show_bits(s32 num_bits) {
    return g_mpeg_cur_layer->Bfr >> (0x20 - num_bits);
}

void mpeg_get_bits1(void) {
    mpeg_get_bits(1);
}

void mpeg_flush_buffer(s32 N) {
    s32 Incnt;

    g_mpeg_cur_layer->Bfr <<= N;
    Incnt = g_mpeg_cur_layer->Incnt -= N;

    if (Incnt <= 24) {
        if (g_mpeg_system_stream_flag && (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax - 4)) {
            do {
                if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax) {
                    mpeg_next_packet();
                }
                g_mpeg_cur_layer->Bfr |= mpeg_get_byte() << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else if (g_mpeg_cur_layer->Rdptr < g_mpeg_cur_layer->Rdbfr + 2044) {
            do {
                g_mpeg_cur_layer->Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else {
            do {
                if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                    mpeg_fill_buffer();
                }
                g_mpeg_cur_layer->Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        }
        g_mpeg_cur_layer->Incnt = Incnt;
    }
}

void mpeg_flush_buffer32(void) {
    s32 Incnt;

    g_mpeg_cur_layer->Bfr = 0;
    Incnt = g_mpeg_cur_layer->Incnt;
    Incnt -= 32;
    if (g_mpeg_system_stream_flag && (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax - 4)) {
        while (Incnt <= 24) {
            if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax) {
                mpeg_next_packet();
            }
            g_mpeg_cur_layer->Bfr |= mpeg_get_byte() << (24 - Incnt);
            Incnt += 8;
        }
    } else {
        while (Incnt <= 24) {
            if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                mpeg_fill_buffer();
            }
            g_mpeg_cur_layer->Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
            Incnt += 8;
        }
    }
    g_mpeg_cur_layer->Incnt = Incnt;
}

s32 mpeg_get_bits(s32 num_bits) {
    s32 val;

    val = mpeg_show_bits(num_bits);
    mpeg_flush_buffer(num_bits);
    return val;
}

s32 mpeg_get_bits32(void) {
    s32 val;

    val = mpeg_show_bits(0x20);
    mpeg_flush_buffer32();
    return val;
}
