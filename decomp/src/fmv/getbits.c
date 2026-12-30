/* fmv/getbits.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "mpeg2dec.h"

#define MPEG_ROM_STREAM_CHUNK_SIZE  0x1000
#define MPEG_RDBFR_SIZE             2048
#define MPEG_RDBFR_REFILL_GUARD     (MPEG_RDBFR_SIZE - 4)
#define MPEG_SEQ_END_CODE_BYTE      0xB7
#define MPEG_WORD_BITS              16
#define MPEG_BFR_BITS               32
#define MPEG_BFR_REFILL_BITS        24
#define MPEG_PACK_STUFFING_BYTE     0xFF
#define MPEG_STD_BUF_SCALE_PREFIX   0x40
#define MPEG_PTS_DTS_PREFIX         0x30
#define MPEG_PTS_ONLY_PREFIX        0x20
#if defined(__mips__) || defined(_MIPS_SZPTR)
#define MPEG_CUR_LAYER_PTR_SLOT     RE2_PTR_LOAD(0x80186C94, struct layer_data)
#else
#define MPEG_CUR_LAYER_PTR_SLOT     RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)
#endif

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
extern struct layer_data g_mpeg_base_layer;
extern RE2_PTR_CELL(struct layer_data) g_mpeg_cur_layer;
extern s32 g_mpeg_system_stream_flag;

extern void *mpeg_arena_alloc(s32);
extern s32 rom_archive_read_raw_slice(s32, void *, s32, s32);
extern void osInvalDCache(void *, s32);
extern s32 rom_archive_get_unpacked_size(s32);
extern void osWritebackDCacheAll(void);
extern void fmvrsp_config_yuv2rgb(u16, u16, u16, u16, s32);
extern s32 fmvrsp_config_fb_blend(u32, u32, u32, s32, s32);
extern void mpeg_arena_init(void);
void Flush_Buffer(s32 N);
s32 Get_Bits(s32 num_bits);

void mpeg_rom_stream_init(void) {
    g_mpeg_rom_stream_offset = 0;
    g_mpeg_rom_stream_avail = 0;
    g_mpeg_rom_stream_buf = RE2_PTR_ADDR(mpeg_arena_alloc(MPEG_ROM_STREAM_CHUNK_SIZE));
}

void mpeg_rom_stream_refill(s32 file_id) {
    if (*(s32 *)&g_mpeg_rom_stream_avail == 0) {
        osInvalDCache(RE2_PTR(void, *(s32 *)&g_mpeg_rom_stream_buf), MPEG_ROM_STREAM_CHUNK_SIZE);
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((s32 (*)(s32, void *, s32, s32, s32, void *))rom_archive_read_raw_slice)(file_id, RE2_PTR(void, *(s32 *)&g_mpeg_rom_stream_buf), *(s32 *)&g_mpeg_rom_stream_offset, MPEG_ROM_STREAM_CHUNK_SIZE, 0, &g_mpeg_rom_stream_dma_ctx);
#else
        rom_archive_read_raw_slice(file_id, RE2_PTR(void, *(s32 *)&g_mpeg_rom_stream_buf), *(s32 *)&g_mpeg_rom_stream_offset, MPEG_ROM_STREAM_CHUNK_SIZE);
#endif
        *(s32 *)&g_mpeg_rom_stream_avail = MPEG_ROM_STREAM_CHUNK_SIZE;
        *(s32 *)&g_mpeg_rom_stream_offset += MPEG_ROM_STREAM_CHUNK_SIZE;
    }
}

s32 mpeg_rom_stream_open(s32 file_id) {
    *(s32 *)&g_mpeg_rom_stream_remaining = rom_archive_get_unpacked_size(file_id);
    mpeg_rom_stream_refill(file_id);
    return file_id;
}

s32 mpeg_rom_stream_read(s32 file_id, s32 *out_buf_ptr, u32 req_bytes) {
    u32 read_bytes;

    read_bytes = req_bytes;
    if (g_mpeg_rom_stream_avail == 0) {
        mpeg_rom_stream_refill(file_id);
    }
    *out_buf_ptr = g_mpeg_rom_stream_buf + (MPEG_ROM_STREAM_CHUNK_SIZE - g_mpeg_rom_stream_avail);
    g_mpeg_rom_stream_avail -= read_bytes;
    if ((u32) g_mpeg_rom_stream_remaining < read_bytes) {
        read_bytes = (u32) g_mpeg_rom_stream_remaining;
    }
    g_mpeg_rom_stream_remaining -= read_bytes;
    return (s32) read_bytes;
}

s32 mpeg_rom_stream_close(s32 file_id) {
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
    RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_base_layer);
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

void Initialize_Buffer(void) {
    u8 *buf_end;
    struct layer_data *ld;

    ld = MPEG_CUR_LAYER_PTR_SLOT;
    ld->Incnt = 0;
    ld->Bitcnt = 0;
    ld->Bfr = 0;
    buf_end = RE2_PTR_GET(ld->Rdbfr, u8) + MPEG_RDBFR_SIZE;
    RE2_PTR_SET(ld->Rdptr, u8, buf_end);
    RE2_PTR_SET(ld->Rdmax, u8, buf_end);
    Flush_Buffer(0);
}

void Fill_Buffer(void) {
    s32 Buffer_Level;

    Buffer_Level = mpeg_rom_stream_read(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Infile, (s32 *)RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data), MPEG_RDBFR_SIZE);
    RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8));

    if (g_mpeg_system_stream_flag) {
        RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8, -MPEG_RDBFR_SIZE);
    }

    if (Buffer_Level < MPEG_RDBFR_SIZE) {
        if (Buffer_Level < 0) {
            Buffer_Level = 0;
        }
        while (Buffer_Level & 3) {
            RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[Buffer_Level++] = 0;
        }
        while (Buffer_Level < MPEG_RDBFR_SIZE) {
            RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[Buffer_Level++] = 0;
            RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[Buffer_Level++] = 0;
            RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[Buffer_Level++] = 1;
            RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[Buffer_Level++] = MPEG_SEQ_END_CODE_BYTE;
        }
    }
}

s32 Get_Byte(void) {
    while (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
        mpeg_rom_stream_read(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Infile, (s32 *)RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data), MPEG_RDBFR_SIZE);
        RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, -MPEG_RDBFR_SIZE);
        RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8, -MPEG_RDBFR_SIZE);
    }
    return *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);
}

s32 Get_Word(void) {

    s32 hi_byte;

    hi_byte = Get_Byte();
    return (hi_byte << 8) | Get_Byte();
}

s32 Get_Long(void) {
    s32 hi_word;

    hi_word = Get_Word();
    return (hi_word << MPEG_WORD_BITS) | Get_Word();
}

enum MpegStartCode {
    MPEG_START_CODE_PROGRAM_END    = 0x1B9,
    MPEG_START_CODE_PACK           = 0x1BA,
    MPEG_START_CODE_SYSTEM_HEADER  = 0x1BB,
    MPEG_START_CODE_VIDEO_STREAM_0 = 0x1E0
};

void Next_Packet(void) {
    u32 code;
    s32 l;

    for (;;) {
        code = Get_Long();
        switch (code) {
        case MPEG_START_CODE_PACK:
            RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, 8);
            break;
        case MPEG_START_CODE_VIDEO_STREAM_0:
            l = Get_Word();
            RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8, RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) + l);
            while ((code = Get_Byte()) == MPEG_PACK_STUFFING_BYTE) {
            }
            if (code >= MPEG_STD_BUF_SCALE_PREFIX) {
                RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);
                code = Get_Byte();
            }
            if (code >= MPEG_PTS_DTS_PREFIX) {
                RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, 9);
            } else if (code >= MPEG_PTS_ONLY_PREFIX) {
                RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, 4);
            }
            return;
        case MPEG_START_CODE_PROGRAM_END:
            for (l = 0; l < MPEG_RDBFR_SIZE; l++) {
                RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[l++] = 0;
                RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[l++] = 0;
                RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[l++] = 1;
                RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8)[l] = MPEG_SEQ_END_CODE_BYTE;
            }
            RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8));
            RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8, RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE);
            return;
        default:
            if (code >= MPEG_START_CODE_SYSTEM_HEADER) {
                l = Get_Word();
                RE2_PTR_ADD(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, l);
            }
            break;
        }
    }
}

u32 Show_Bits(s32 num_bits) {
    return RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr >> (MPEG_BFR_BITS - num_bits);
}

s32 Get_Bits1(void) {
    return Get_Bits(1);
}

void Flush_Buffer(s32 N) {
    s32 Incnt;

    RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr <<= N;
    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt -= N;

    if (Incnt <= MPEG_BFR_REFILL_BITS) {
        if (g_mpeg_system_stream_flag && (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8) - 4)) {
            do {
                if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8)) {
                    Next_Packet();
                }
                RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr |= Get_Byte() << (MPEG_BFR_REFILL_BITS - Incnt);
                Incnt += 8;
            } while (Incnt <= MPEG_BFR_REFILL_BITS);
        } else if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) < RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_REFILL_GUARD) {
            do {
                RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                Incnt += 8;
            } while (Incnt <= MPEG_BFR_REFILL_BITS);
        } else {
            do {
                if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                    Fill_Buffer();
                }
                RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                Incnt += 8;
            } while (Incnt <= MPEG_BFR_REFILL_BITS);
        }
        RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
    }
}

void Flush_Buffer32(void) {
    s32 Incnt;

    RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = 0;
    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
    Incnt -= MPEG_BFR_BITS;
    if (g_mpeg_system_stream_flag && (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8) - 4)) {
        while (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8)) {
                Next_Packet();
            }
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr |= Get_Byte() << (MPEG_BFR_REFILL_BITS - Incnt);
            Incnt += 8;
        }
    } else {
        while (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                Fill_Buffer();
            }
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
            Incnt += 8;
        }
    }
    RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
}

s32 Get_Bits(s32 num_bits) {
    s32 val;

    val = Show_Bits(num_bits);
    Flush_Buffer(num_bits);
    return val;
}

s32 Get_Bits32(void) {
    s32 val;

    val = Show_Bits(MPEG_BFR_BITS);
    Flush_Buffer32();
    return val;
}
