/* boot/app/rom_archive.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_debug.h"
#include "re2_constants.h"

#define ROM_ARCHIVE_SEG_ID       0x43
#define ROM_ARCHIVE_HDR_SIZE     0x28
#define ROM_GAME_FLAG_VOICE_BUSY 0x20
#define ROM_VOICE_LOW_RATE_FLAG  0x8000
#define ROM_VOICE_RATE_8KHZ      8000
#define ROM_VOICE_RATE_16KHZ     16000
#define ROM_VOICE_PRIORITY       127
#define ROM_VOICE_PAN_CENTER     63
#define ROM_VOICE_VOL_DIV        100U
#define ROM_ZLIB_CTX_SIZE        0x58
#define ROM_CHUNK_ENTRY_MASK     0xFFF
#define ROM_BIT_RUN_16BIT_FLAG   0x10
#define ROM_BIT_DELTA_14BIT_FLAG 0x10
#define ROM_BIT_DELTA_NEG2_FLAG  0x20
#define ROM_DELTA_12BIT_MASK_U   0xFFFU
#define ROM_OFFSET_MED_BASE      0x10
#define ROM_OFFSET_LONG_BASE     0x50
#define ROM_SCRATCH_TOP_OFFSET        0xAF800
#define ROM_PAIRED_ENTRY_BASE         0x49B
#define ROM_BITSTREAM_INIT_BITS       32
#define ROM_BITSTREAM_REFILL_BITS     16
#define ROM_BIT_HDR_HI_WIDTH          15
#define ROM_BIT_FIRST_VAL_WIDTH       12
#define ROM_BIT_RUN_MED_WIDTH         12
#define ROM_BIT_RUN_LONG_WIDTH        16
#define ROM_BIT_SECTION_END_BITS      16
#define ROM_BIT_DELTA_MED_WIDTH       14
#define ROM_BIT_DELTA_12BIT_WIDTH     12
#define ROM_BIT_PATCH_RUN_WIDTH       10
#define ROM_BIT_PATCH_OFF_LONG_WIDTH  13

enum RomArchiveCodecMode {
    ROM_CODEC_RAW   = 0,
    ROM_CODEC_RLE8  = 1,
    ROM_CODEC_RLE16 = 3,
    ROM_CODEC_RLE32 = 7,
    ROM_CODEC_ZLIB  = 15
};

typedef struct { s32 off; s32 len; } RomArchiveEntry;
typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;
typedef struct {
    u32 header_word;
    RE2_BE_PAIR(u16 chunk_stride, u16 header_pad);
} RomChunkTableHeader;

typedef void (*RomVoiceStateFn)(void);

extern RE2_PTR_CELL(u8) g_rom_archive_dir_buf;
extern s32 g_rom_archive_dir_size;
extern s32 g_rom_archive_entry_count;
extern RE2_PTR_CELL(u8) g_rom_archive_name_ptr;
extern s32 g_rom_archive_load_state;
extern s32 g_rom_voice_state;
extern s32 g_rom_voice_handle;
extern u8 g_rom_voice_volume;
extern u8 g_rom_voice_master_vol_alias;
extern RE2_PTR_CELL(u16) g_rom_voice_table_ptr_alias;
extern RE2_FPTR_CELL(RomVoiceStateFn) k_rom_voice_state_table[];
extern RE2_PTR_CELL(void) g_gfx_bg_zbuf_scratch_addr;
extern RE2_PTR_CELL(u16) g_rom_bitstream_ptr;
extern u32 g_rom_bitstream_buf;
extern s32 g_rom_bitstream_bits_left;
extern RE2_PTR_CELL(u8) g_arena_room_scratch_buf;
extern RE2_PTR_CELL(FileEntry) g_rom_archive_entries;
extern u32 g_rom_archive_rom_base;
extern Re2GameState g_game_state;
extern RE2_PTR_CELL(u8) g_rom_unpack_scratch_top;

extern void romdma_read_sync_swapped_args(u32, void *, s32);

extern s32 *rom_get_segment_entry(s32);
extern u8 *arena_alloc_top_down(s32);
extern s32 speech_player_play(u32, s32, s32, u8, s32, s32, s32);
extern u8 speech_player_stop(s32);
extern u8 speech_player_is_playing(s32);
extern void *zlib_stream_open_default(void *);
extern void zlib_stream_close(void *, s32);
extern s32 zlib_inflate_buffer(void *, u32, void *, s32);
void rom_voice_dispatch_state(void);
s32 rom_decompress_rle8(u8 *dst, u8 *src);
s32 rom_decompress_rle16(u16 *dst, u16 *src);
s32 rom_decompress_rle32(s32 *dst, s32 *src);

s32 rom_archive_get_entry_addr(s32 entry_idx) {
    return g_rom_archive_rom_base + (*(s32 *)((u8 *)RE2_PTR_GET(g_rom_archive_entries, FileEntry) + (entry_idx * 8)));
}

void rom_archive_init(void) {
    s32 buf[64];
    s32 *p = RE2_PTR(s32, RE2_PTR_ADDR(buf) | ((RE2_PTR_ADDR(buf) << 1) & 1U));
    s32 rom = *rom_get_segment_entry(ROM_ARCHIVE_SEG_ID);
    s32 count;
    s32 sz;

    g_rom_archive_rom_base = rom;
    romdma_read_sync_swapped_args(rom, p, ROM_ARCHIVE_HDR_SIZE);
    count = *p;
    sz = count * 8 + ROM_ARCHIVE_HDR_SIZE;
    g_rom_archive_entry_count = count;
    g_rom_archive_dir_size = sz;
    RE2_PTR_SET(g_rom_archive_dir_buf, u8, arena_alloc_top_down(sz));
    romdma_read_sync_swapped_args(g_rom_archive_rom_base, RE2_PTR_GET(g_rom_archive_dir_buf, u8), sz);
    g_rom_archive_load_state = 0;
    RE2_PTR_SET(g_rom_archive_entries, FileEntry, (FileEntry *)(RE2_PTR_GET(g_rom_archive_dir_buf, u8) + ROM_ARCHIVE_HDR_SIZE));
    RE2_PTR_SET(g_rom_archive_name_ptr, u8, RE2_PTR_GET(g_rom_archive_dir_buf, u8) + 8);
    g_game_state.status_flg &= ~ROM_GAME_FLAG_VOICE_BUSY;
}

void rom_voice_reset(void) {
    g_rom_voice_state = 0;
    g_game_state.status_flg &= ~ROM_GAME_FLAG_VOICE_BUSY;
}

void rom_voice_update(void) {
    rom_voice_dispatch_state();
}

void rom_voice_play(s32 bank_id, s32 voice_idx) {
    u16 val;
    if (RE2_PTR_GET(g_rom_voice_table_ptr_alias, u16) == NULL) {
        return;
    }
    g_game_state.status_flg |= ROM_GAME_FLAG_VOICE_BUSY;
    g_rom_voice_state = 1;
    val = RE2_PTR_GET(g_rom_voice_table_ptr_alias, u16)[voice_idx];
    if (val & ROM_VOICE_LOW_RATE_FLAG) {
        g_rom_voice_handle = speech_player_play(val & S16_MAX_VAL, ROM_VOICE_RATE_8KHZ, ROM_VOICE_PRIORITY, (u8)((u32)(g_rom_voice_volume * g_rom_voice_master_vol_alias) / ROM_VOICE_VOL_DIV), ROM_VOICE_PAN_CENTER, 0, 0);
    } else {
        g_rom_voice_handle = speech_player_play(val, ROM_VOICE_RATE_16KHZ, ROM_VOICE_PRIORITY, (u8)((u32)(g_rom_voice_volume * g_rom_voice_master_vol_alias) / ROM_VOICE_VOL_DIV), ROM_VOICE_PAN_CENTER, 0, 0);
    }
}

void rom_voice_stop(void) {
    if (speech_player_is_playing(g_rom_voice_handle) & BYTE_MASK) {
        speech_player_stop(g_rom_voice_handle);
    }
    g_rom_voice_state = 3;
}

void rom_voice_dispatch_state(void) {
    RE2_FPTR_GET(k_rom_voice_state_table[g_rom_voice_state], RomVoiceStateFn)();
}

void rom_voice_state_idle(void) {
    g_rom_voice_state = 0;
    g_game_state.status_flg &= ~ROM_GAME_FLAG_VOICE_BUSY;
}

void rom_voice_state_start(void) {
    g_rom_voice_state = 2;
}

void rom_voice_stub_prepare(void) {

}

void rom_voice_stub_sync(void) {

}

void rom_voice_state_wait_end(void) {
    if (!(speech_player_is_playing(g_rom_voice_handle) & BYTE_MASK)) {
        g_rom_voice_state = 3;
    }
}

void rom_voice_state_finish(void) {
    g_rom_voice_state = 0;
    g_game_state.status_flg &= ~ROM_GAME_FLAG_VOICE_BUSY;
}

s32 rom_archive_get_unpacked_size(s32 entry_idx) {
    s32 buf[2];
    RomArchiveEntry *e = RE2_PTR(RomArchiveEntry, (u32)(entry_idx * 8) + RE2_PTR_ADDR(RE2_PTR_GET(g_rom_archive_entries, FileEntry)));
    s32 base = g_rom_archive_rom_base + e->off;
    s32 len = e->len;
    if (len == 0) return 0;
    if (len & 1) len++;
    romdma_read_sync_swapped_args(base + len, buf, 8);
    return buf[1];
}

s32 rom_archive_load_entry(s32 entry_idx, void *dst_buf, s32 flags, void *tag) {
    u8 ctx[ROM_ZLIB_CTX_SIZE];
    u16 hdr[4];
    s32 size;
    s32 off;
    u32 base;

    zlib_stream_open_default(ctx);
    if (entry_idx == INVALID_IDX_U16 || entry_idx == -1 || (size = RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].size) == 0) {
        zlib_stream_close(ctx, 2);
        return 0;
    }
    off = RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].off;
    base = g_rom_archive_rom_base;
    if (off < 0) {
        RE2_BREAK0();
    }
    base += off;
    if (size & 1) {
        size++;
    }
    romdma_read_sync_swapped_args(base + size, hdr, 8);
    switch ((s16)(hdr[0] - 1)) {
        case ROM_CODEC_RAW:
            romdma_read_sync_swapped_args(base, dst_buf, size);
            size = RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].size;
            break;
        case ROM_CODEC_RLE8:
            romdma_read_sync_swapped_args(base, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, void), size);
            size = rom_decompress_rle8(dst_buf, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, u8));
            break;
        case ROM_CODEC_RLE16:
            romdma_read_sync_swapped_args(base, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, void), size);
            size = rom_decompress_rle16(dst_buf, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, u16));
            break;
        case ROM_CODEC_RLE32:
            romdma_read_sync_swapped_args(base, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, void), size);
            size = rom_decompress_rle32(dst_buf, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, s32));
            break;
        case ROM_CODEC_ZLIB:
            size = zlib_inflate_buffer(ctx, base, dst_buf, RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].size);
            break;
    }
    zlib_stream_close(ctx, 2);
    return size;
}

s32 rom_archive_load_entry_sync(s32 entry_idx, void *dst_buf, s32 flags, void *tag) {

    return rom_archive_load_entry(entry_idx, dst_buf, flags, tag);
}

s32 rom_archive_read_raw_slice(s32 entry_idx, void *dst_buf, s32 offset, s32 length) {
    u32 base;
    s32 size;

    if (entry_idx == INVALID_IDX_U16 || entry_idx == -1) {
        return 0;
    }
    base = g_rom_archive_rom_base;
    size = RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].size;
    if (RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].off < 0 || size == 0) {
        RE2_BREAK0();
    }
    base += RE2_PTR_GET(g_rom_archive_entries, FileEntry)[entry_idx].off + offset;
    if (size & 1) {
        size++;
    }
    romdma_read_sync_swapped_args(base, dst_buf, length);
    return size;
}

void rom_cd_stub_init(void) {

}

void rom_cd_stub_poll(void) {

}

void rom_cd_stub_pause(void) {

}

void rom_cd_stub_set_mode(s32 mode) {

}

void rom_voice_set_volume(u8 volume) {
    g_rom_voice_volume = volume;
}

void rom_cd_stub_stop(void) {

}

s32 rom_decompress_rle8(u8 *dst, u8 *src) {
    u8 *start = dst;
    s8 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u8 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)RE2_PTR_ADDR(dst) - (s32)RE2_PTR_ADDR(start);
}

s32 rom_decompress_rle16(u16 *dst, u16 *src) {
    u16 *start = dst;
    s16 n;
    do {
        n = (s16)RE2_BE16(*src++);
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u16 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)RE2_PTR_ADDR(dst) - (s32)RE2_PTR_ADDR(start);
}

s32 rom_decompress_rle32(s32 *dst, s32 *src) {
    s32 *start = dst;
    s32 n;
    do {
        n = (s32)RE2_BE32(*src++);
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            s32 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)RE2_PTR_ADDR(dst) - (s32)RE2_PTR_ADDR(start);
}

u32 rom_unpack_load_scratch(u16 entry_idx) {
    u32 size = rom_archive_get_unpacked_size(entry_idx);
    RE2_PTR_SET(g_rom_unpack_scratch_top, u8, RE2_PTR(u8, (RE2_PTR_ADDR(RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) - size) & ~7U));
    if (rom_archive_load_entry(entry_idx, RE2_PTR_GET(g_rom_unpack_scratch_top, void), 0, 0) == 0) {
        RE2_BREAK0();
    }
    return size;
}

u32 *rom_unpack_chunk_table(u16 entry_idx, u32 *dst_buf) {
    u32 *dst;
    u16 *src;
    s32 count;
    u32 stride;

    rom_unpack_load_scratch(entry_idx);
    dst = dst_buf;
    {
        u16 *p = RE2_PTR_GET(g_rom_unpack_scratch_top, u16);
        u32 a = RE2_BE16(p[0]) | ((u32)RE2_BE16(p[1]) << 16);
        p += 2;
        *dst++ = a;
        *dst++ = RE2_BE16(p[0]) | ((u32)RE2_BE16(p[1]) << 16);
        p += 2;
        src = p;
    }
    count = RE2_BE16(*src++);
    stride = ((RomChunkTableHeader *)dst_buf)->chunk_stride;

    while (1) {
        u32 idx;
        u32 rep;
        if (--count == -1) {
            break;
        }
        idx = RE2_BE16(*src++);
        rep = (idx >> 12) + 1;
        idx &= ROM_CHUNK_ENTRY_MASK;

        if (idx == 0) {
            s32 n = (u32)(rep * stride) >> 2;
            while (--n != -1) {
                *dst++ = 0;
            }
        } else {
            u32 *start = dst;
            s32 len;

            dst = RE2_PTR(u32, (RE2_PTR_ADDR(start) + 7) & ~7U);
            len = rom_archive_load_entry(idx, dst, 0, 0);
            RE2_BE32_ARRAY_SWAP(dst, len >> 2);
            if (dst != start) {
                s32 n = len >> 2;
                u32 *q = start;
                while (--n != -1) {
                    *q++ = *dst++;
                }
                dst = start + (len >> 2);
            } else {
                dst = dst + (len >> 2);
            }
            if (rep >= 2U) {
                s32 n = (u32)((rep - 1) * len) >> 2;
                while (--n != -1) {
                    *dst++ = *start++;
                }
            }
        }
    }
    if (RE2_PTR_ADDR(RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) < RE2_PTR_ADDR(dst)) {
        RE2_BREAK0();
    }
    return dst;
}

void rom_bitstream_init(u16 *stream_ptr) {
    RE2_PTR_SET(g_rom_bitstream_ptr, u16, stream_ptr);
    g_rom_bitstream_buf = RE2_BE16(*RE2_PTR_POSTINC(g_rom_bitstream_ptr, u16));
    g_rom_bitstream_buf |= ((u32)RE2_BE16(*RE2_PTR_POSTINC(g_rom_bitstream_ptr, u16))) << 16;
    g_rom_bitstream_bits_left = ROM_BITSTREAM_INIT_BITS;
}

#define RE2_BOOST_PTR_1(p)  ((p) = RE2_PTR(u32, RE2_PTR_ADDR(p) | ((RE2_PTR_ADDR(p) << 1) & 1U)))
#define RE2_BOOST_PTR_4(p)  RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p)
#define RE2_BOOST_PTR_16(p) RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p)
#define RE2_BOOST_PTR_52(p) RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_4(p)
static inline u32 get_bits(s32 n) {
    u32 val = g_rom_bitstream_buf & ((1U << n) - 1U);
    g_rom_bitstream_buf >>= n;
    g_rom_bitstream_bits_left -= n;
    if (g_rom_bitstream_bits_left < ROM_BITSTREAM_REFILL_BITS) {
        g_rom_bitstream_buf |= ((u32)RE2_BE16(*RE2_PTR_POSTINC(g_rom_bitstream_ptr, u16))) << g_rom_bitstream_bits_left;
        g_rom_bitstream_bits_left += ROM_BITSTREAM_REFILL_BITS;
    }
    return val;
}

static inline void skip_bits(s32 n) {
    g_rom_bitstream_buf >>= n;
    g_rom_bitstream_bits_left -= n;
    if (g_rom_bitstream_bits_left < ROM_BITSTREAM_REFILL_BITS) {
        g_rom_bitstream_buf |= ((u32)RE2_BE16(*RE2_PTR_POSTINC(g_rom_bitstream_ptr, u16))) << g_rom_bitstream_bits_left;
        g_rom_bitstream_bits_left += ROM_BITSTREAM_REFILL_BITS;
    }
}

u32 *rom_unpack_delta_bitstream(u16 entry_idx, u32 *dst_buf) {
    s32 count;
    u32 *dst;
    u32 *ptr;
    u32 first;
    u32 acc;

    rom_unpack_load_scratch(entry_idx);
    rom_bitstream_init(RE2_PTR_GET(g_rom_unpack_scratch_top, u16));
    count = get_bits(8);
    dst = dst_buf;
    RE2_BOOST_PTR_52(dst);
    while (1) {
        u32 lo;
        u32 hi;
        ptr = dst;
        if (--count == -1) {
            break;
        }
        lo = get_bits(9);
        hi = get_bits(ROM_BIT_HDR_HI_WIDTH);
        *dst++ = lo | (hi << 16);
    }
    first = get_bits(ROM_BIT_FIRST_VAL_WIDTH);
    *dst++ = first;
    acc = first * 2;
    while (1) {
        s32 run;
        u32 delta;

        if (g_rom_bitstream_buf & 1) {
            skip_bits(1);
            run = 1;
        } else if (g_rom_bitstream_buf & 2) {
            skip_bits(2);
            run = 2;
        } else if (g_rom_bitstream_buf & 4) {
            skip_bits(3);
            run = 3;
        } else if (g_rom_bitstream_buf & 8) {
            run = get_bits(ROM_BIT_RUN_MED_WIDTH) >> 4;
        } else if (g_rom_bitstream_buf & ROM_BIT_RUN_16BIT_FLAG) {
            run = get_bits(ROM_BIT_RUN_LONG_WIDTH) >> 5;
        } else {
            skip_bits(ROM_BIT_SECTION_END_BITS);
            break;
        }

        if (g_rom_bitstream_buf & 1) {
            skip_bits(1);
            delta = 2;
        } else if (g_rom_bitstream_buf & 2) {
            skip_bits(2);
            delta = 1;
        } else if (g_rom_bitstream_buf & 4) {
            skip_bits(3);
            delta = 0;
        } else if (g_rom_bitstream_buf & 8) {
            delta = get_bits(8) >> 4;
        } else if (g_rom_bitstream_buf & ROM_BIT_DELTA_14BIT_FLAG) {
            delta = get_bits(ROM_BIT_DELTA_MED_WIDTH) >> 5;
        } else if (g_rom_bitstream_buf & ROM_BIT_DELTA_NEG2_FLAG) {
            skip_bits(6);
            delta = ~get_bits(2);
        } else {
            skip_bits(7);
            delta = get_bits(ROM_BIT_DELTA_12BIT_WIDTH) | ~ROM_DELTA_12BIT_MASK_U;
        }

        acc &= ~1U;
        while (--run != -1) {
            acc += delta;
            *dst++ = acc >> 1;
        }
    }
    while (1) {
        s32 run;
        u32 off;
        u32 bits;
        u32 mask;

        bits = g_rom_bitstream_buf;
        if (bits & 1) {
            skip_bits(1);
            run = 1;
        } else if (bits & 2) {
            bits = get_bits(ROM_BIT_PATCH_RUN_WIDTH);
            run = bits >> 2;
        } else {
            skip_bits(ROM_BIT_SECTION_END_BITS);
            break;
        }

        bits = g_rom_bitstream_buf;
        if (bits & 1) {
            bits = get_bits(5);
            off = bits >> 1;
        } else if (bits & 2) {
            bits = get_bits(8);
            off = (bits >> 2) + ROM_OFFSET_MED_BASE;
        } else if (bits & 4) {
            bits = get_bits(ROM_BIT_PATCH_OFF_LONG_WIDTH);
            off = (bits >> 3) + ROM_OFFSET_LONG_BASE;
        }

        bits = get_bits(3);
        mask = 0;
        if (bits & 1) {
            mask = get_bits(4) << 12;
        }
        if (bits & 2) {
            mask |= get_bits(8) << 16;
        }
        if (bits & 4) {
            mask |= get_bits(8) << 24;
        }

        ptr += off;
        while (--run != -1) {
            *ptr++ |= mask;
        }
        ptr--;
    }
    *dst = RE2_PTR_ADDR(dst) - RE2_PTR_ADDR(dst_buf);
    dst++;
    if (RE2_PTR_ADDR(RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) < RE2_PTR_ADDR(dst)) {
        RE2_BREAK0();
    }
    return dst;
}

u8 *rom_load_delta_stream(u16 entry_idx, u8 *dst_buf) {
    u8 *ret;

    if (entry_idx == INVALID_IDX_U16) {
        return dst_buf;
    }
    RE2_PTR_SET(g_rom_unpack_scratch_top, u8, RE2_PTR_GET(g_arena_room_scratch_buf, u8) + ROM_SCRATCH_TOP_OFFSET);
    ret = (u8 *)rom_unpack_delta_bitstream(entry_idx, (u32 *)dst_buf);
    if (ret > RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) {
        RE2_BREAK0();
    }
    return ret;
}

u8 *rom_load_chunk_table(u16 entry_idx, u8 *dst_buf) {
    u8 *ret;

    if (entry_idx == INVALID_IDX_U16) {
        return dst_buf;
    }
    RE2_PTR_SET(g_rom_unpack_scratch_top, u8, RE2_PTR_GET(g_arena_room_scratch_buf, u8) + ROM_SCRATCH_TOP_OFFSET);
    ret = (u8 *)rom_unpack_chunk_table(entry_idx, (u32 *)dst_buf);
    if (ret > RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) {
        RE2_BREAK0();
    }
    return ret;
}

u32 *rom_load_paired_bundle(u16 entry_idx, u32 *dst_buf) {
    u32 *ptrs1[6];
    u32 *ptrs0[6];
    u32 *dst;
    u32 *base;
    u32 *saved;
    u32 *src;
    s32 total;
    s32 i;
    s32 k;

    if (entry_idx == INVALID_IDX_U16) {
        return dst_buf;
    }
    RE2_PTR_SET(g_rom_unpack_scratch_top, u8, RE2_PTR_GET(g_arena_room_scratch_buf, u8) + ROM_SCRATCH_TOP_OFFSET);
    rom_unpack_load_scratch(entry_idx);
    dst = dst_buf;
    base = dst;
    saved = RE2_PTR_GET(g_rom_unpack_scratch_top, u32);
    dst++;
    src = saved;
    total = (s32)RE2_BE32(*src++);
    *dst++ = total;
    k = 0;
    i = total;
    while (1) {
        u32 pair;
        u32 val;
        u32 lo;
        if (--i == -1) {
            break;
        }
        RE2_PTR_SET(g_rom_unpack_scratch_top, u8, (u8 *)saved);
        pair = RE2_BE32(*src++);
        val = RE2_BE32(*src++);
        ptrs0[k] = dst;
        *dst++ = val;
        lo = pair & HALFWORD_MASK;
        dst = rom_unpack_chunk_table((u16)((pair >> 16) + ROM_PAIRED_ENTRY_BASE), dst);
        ptrs1[k] = dst;
        dst = rom_unpack_delta_bitstream((u16)(lo + ROM_PAIRED_ENTRY_BASE), dst);
        k++;
    }
    *base = (dst - base) << 2;
    for (i = 0; i < total; i++) {
        *dst++ = (ptrs0[i] - base) << 2;
        *dst++ = (ptrs1[i] - base) << 2;
    }
    if (RE2_PTR_ADDR(RE2_PTR_GET(g_rom_unpack_scratch_top, u8)) < RE2_PTR_ADDR(dst)) {
        RE2_BREAK0();
    }
    return dst;
}
