/* Merged Pure-C TU: boot/app/boot_app_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

enum RomArchiveCodecMode {
    ROM_CODEC_RAW   = 0,
    ROM_CODEC_RLE8  = 1,
    ROM_CODEC_RLE16 = 3,
    ROM_CODEC_RLE32 = 7,
    ROM_CODEC_ZLIB  = 15
};

typedef struct { u8 pad[0x19a5c]; u32 flags; } GameState4954;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a20;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a6c;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4be4;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4c6c;
typedef struct { s32 off; s32 len; } RomArchiveEntry;
typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;

extern u8 *g_rom_archive_dir_buf;
extern s32 g_rom_archive_dir_size;
extern s32 g_rom_archive_entry_count;
extern u8 *g_rom_archive_name_ptr;
extern s32 g_rom_archive_load_state;
extern s32 g_rom_voice_state;
extern s32 g_rom_voice_handle;
extern u8 g_rom_voice_volume;
extern u8 g_rom_voice_master_vol_alias;
extern u16 *g_rom_voice_table_ptr_alias;
extern void (*k_rom_voice_state_table[])(void);
extern void *g_gfx_bg_zbuf_scratch_addr;
extern u16 *g_rom_bitstream_ptr;
extern u32 g_rom_bitstream_buf;
extern s32 g_rom_bitstream_bits_left;
extern u8 *g_arena_room_scratch_buf;

extern s32 *rom_get_segment_entry(s32);
extern u8 *arena_alloc_top_down(s32);
extern s32 speech_player_play(u32, s32, s32, u8, s32, s32, s32);
extern s32 speech_player_stop();
extern s32 speech_player_is_playing();
extern void z104_stream_open_default(void *);
extern void z104_stream_close(void *, s32);
extern s32 z104_inflate_buffer(void *, u32, void *, s32);
void rom_voice_dispatch_state(void);
s32 rom_decompress_rle8(u8 *dst, u8 *src);
s32 rom_decompress_rle16(u16 *dst, u16 *src);
s32 rom_decompress_rle32(s32 *dst, s32 *src);

s32 rom_archive_get_entry_addr(s32 arg0) {
    extern s32 g_rom_archive_entries;
    extern s32 g_rom_archive_rom_base;

    return g_rom_archive_rom_base + (*(s32 *)(((arg0 * 8) + g_rom_archive_entries)));
}

void rom_archive_init(void) {
    extern void romdma_read_sync_swapped_args(s32, void *, s32);
    extern u8 *g_rom_archive_entries;
    extern s32 g_rom_archive_rom_base;
    extern GameState4954 g_game_state;

    s32 buf[64];
    s32 *p = (s32 *)((u32)buf | (((u32)buf << 1) & 1U));
    s32 rom = *rom_get_segment_entry(0x43);
    s32 count;
    s32 sz;

    g_rom_archive_rom_base = rom;
    romdma_read_sync_swapped_args(rom, p, 0x28);
    count = *p;
    sz = count * 8 + 0x28;
    g_rom_archive_entry_count = count;
    g_rom_archive_dir_size = sz;
    g_rom_archive_dir_buf = arena_alloc_top_down(sz);
    romdma_read_sync_swapped_args(g_rom_archive_rom_base, g_rom_archive_dir_buf, sz);
    g_rom_archive_load_state = 0;
    g_rom_archive_entries = g_rom_archive_dir_buf + 0x28;
    g_rom_archive_name_ptr = g_rom_archive_dir_buf + 8;
    g_game_state.flags &= ~0x20;
}

void rom_voice_reset(void) {
    extern GameState4a20 g_game_state;

    g_rom_voice_state = 0;
    g_game_state.flags &= ~0x20;
}

void rom_voice_update(void) {
    rom_voice_dispatch_state();
}

void rom_voice_play(s32 arg0, s32 arg1) {
    extern GameState4a6c g_game_state;

    u16 val;
    if (g_rom_voice_table_ptr_alias == NULL) {
        return;
    }
    g_game_state.flags |= 0x20;
    g_rom_voice_state = 1;
    val = g_rom_voice_table_ptr_alias[arg1];
    if (val & 0x8000) {
        g_rom_voice_handle = speech_player_play(val & 0x7fff, 8000, 127, (u8)((u32)(g_rom_voice_volume * g_rom_voice_master_vol_alias) / 100U), 63, 0, 0);
    } else {
        g_rom_voice_handle = speech_player_play(val, 16000, 127, (u8)((u32)(g_rom_voice_volume * g_rom_voice_master_vol_alias) / 100U), 63, 0, 0);
    }
}

void rom_voice_stop(void) {
    if (speech_player_is_playing(g_rom_voice_handle) & 0xFF) {
        speech_player_stop(g_rom_voice_handle);
    }
    g_rom_voice_state = 3;
}

void rom_voice_dispatch_state(void) {
    k_rom_voice_state_table[g_rom_voice_state]();
}

void rom_voice_state_idle(void) {
    extern GameState4be4 g_game_state;

    g_rom_voice_state = 0;
    g_game_state.flags &= ~0x20;
}

void rom_voice_state_start(void) {
    g_rom_voice_state = 2;
}

void rom_voice_stub_prepare(void) {

}

void rom_voice_stub_sync(void) {

}

void rom_voice_state_wait_end(void) {
    if (!(speech_player_is_playing(g_rom_voice_handle) & 0xFF)) {
        g_rom_voice_state = 3;
    }
}

void rom_voice_state_finish(void) {
    extern GameState4c6c g_game_state;

    g_rom_voice_state = 0;
    g_game_state.flags &= ~0x20;
}

s32 rom_archive_get_unpacked_size(s32 arg0) {
    extern void romdma_read_sync_swapped_args(s32, void *, s32);
    extern RomArchiveEntry *g_rom_archive_entries;
    extern s32 g_rom_archive_rom_base;

    s32 buf[2];
    RomArchiveEntry *e = (RomArchiveEntry *)((u32)(arg0 * 8) + (u32)g_rom_archive_entries);
    s32 base = g_rom_archive_rom_base + e->off;
    s32 len = e->len;
    if (len == 0) return 0;
    if (len & 1) len++;
    romdma_read_sync_swapped_args(base + len, buf, 8);
    return buf[1];
}

s32 rom_archive_load_entry(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    extern u32 g_rom_archive_rom_base;
    extern FileEntry *g_rom_archive_entries;
    extern void romdma_read_sync_swapped_args(u32, void *, s32);

    u8 ctx[0x58];
    u16 hdr[4];
    s32 size;
    s32 off;
    u32 base;

    z104_stream_open_default(ctx);
    if (arg0 == 0xFFFF || arg0 == -1 || (size = g_rom_archive_entries[arg0].size) == 0) {
        z104_stream_close(ctx, 2);
        return 0;
    }
    off = g_rom_archive_entries[arg0].off;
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
            romdma_read_sync_swapped_args(base, arg1, size);
            size = g_rom_archive_entries[arg0].size;
            break;
        case ROM_CODEC_RLE8:
            romdma_read_sync_swapped_args(base, g_gfx_bg_zbuf_scratch_addr, size);
            size = rom_decompress_rle8(arg1, g_gfx_bg_zbuf_scratch_addr);
            break;
        case ROM_CODEC_RLE16:
            romdma_read_sync_swapped_args(base, g_gfx_bg_zbuf_scratch_addr, size);
            size = rom_decompress_rle16(arg1, g_gfx_bg_zbuf_scratch_addr);
            break;
        case ROM_CODEC_RLE32:
            romdma_read_sync_swapped_args(base, g_gfx_bg_zbuf_scratch_addr, size);
            size = rom_decompress_rle32(arg1, g_gfx_bg_zbuf_scratch_addr);
            break;
        case ROM_CODEC_ZLIB:
            size = z104_inflate_buffer(ctx, base, arg1, g_rom_archive_entries[arg0].size);
            break;
    }
    z104_stream_close(ctx, 2);
    return size;
}

void rom_archive_load_entry_sync(s32 arg0, void *arg1, s32 arg2, s32 arg3) {

    rom_archive_load_entry(arg0, arg1, arg2, arg3);
}

s32 rom_archive_read_raw_slice(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    extern u32 g_rom_archive_rom_base;
    extern FileEntry *g_rom_archive_entries;
    extern void romdma_read_sync_swapped_args(u32, void *, s32);

    u32 base;
    s32 size;

    if (arg0 == 0xFFFF || arg0 == -1) {
        return 0;
    }
    base = g_rom_archive_rom_base;
    size = g_rom_archive_entries[arg0].size;
    if (g_rom_archive_entries[arg0].off < 0 || size == 0) {
        RE2_BREAK0();
    }
    base += g_rom_archive_entries[arg0].off + arg2;
    if (size & 1) {
        size++;
    }
    romdma_read_sync_swapped_args(base, arg1, arg3);
    return size;
}

void rom_cd_stub_init(void) {

}

void rom_cd_stub_poll(void) {

}

void rom_cd_stub_pause(void) {

}

void rom_cd_stub_set_mode(void) {

}

void rom_voice_set_volume(u8 arg0) {
    g_rom_voice_volume = arg0;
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
    return (s32)dst - (s32)start;
}

s32 rom_decompress_rle16(u16 *dst, u16 *src) {
    u16 *start = dst;
    s16 n;
    do {
        n = *src++;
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
    return (s32)dst - (s32)start;
}

s32 rom_decompress_rle32(s32 *dst, s32 *src) {
    s32 *start = dst;
    s32 n;
    do {
        n = *src++;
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
    return (s32)dst - (s32)start;
}

u32 rom_unpack_load_scratch(u16 arg0) {
    extern u32 g_rom_unpack_scratch_top;

    u32 size = rom_archive_get_unpacked_size(arg0);
    g_rom_unpack_scratch_top = (g_rom_unpack_scratch_top - size) & ~7U;
    if (rom_archive_load_entry(arg0, (void *)g_rom_unpack_scratch_top, 0, 0) == 0) {
        RE2_BREAK0();
    }
    return size;
}

u32 *rom_unpack_chunk_table(u16 arg0, u32 *arg1) {
    extern u16 *g_rom_unpack_scratch_top;

    u32 *dst;
    u16 *src;
    s32 count;
    u32 stride;

    rom_unpack_load_scratch(arg0);
    dst = arg1;
    {
        u16 *p = g_rom_unpack_scratch_top;
        u32 a = p[0] | (p[1] << 16);
        p += 2;
        *dst++ = a;
        *dst++ = p[0] | (p[1] << 16);
        p += 2;
        src = p;
    }
    count = *src++;
    stride = *(u16 *)((u8 *)arg1 + 4);

    while (1) {
        u32 idx;
        u32 rep;
        if (--count == -1) {
            break;
        }
        idx = *src++;
        rep = (idx >> 12) + 1;
        idx &= 0xFFF;

        if (idx == 0) {
            s32 n = (u32)(rep * stride) >> 2;
            while (--n != -1) {
                *dst++ = 0;
            }
        } else {
            u32 *start = dst;
            s32 len;

            dst = (u32 *)(((u32)start + 7) & ~7U);
            len = rom_archive_load_entry(idx, dst, 0, 0);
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
    if ((u32)g_rom_unpack_scratch_top < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}

void rom_bitstream_init(u16 *arg0) {
    g_rom_bitstream_ptr = arg0;
    g_rom_bitstream_buf = *g_rom_bitstream_ptr++;
    g_rom_bitstream_buf |= (*g_rom_bitstream_ptr++) << 16;
    g_rom_bitstream_bits_left = 32;
}

#define RE2_BOOST_PTR_1(p)  ((p) = (u32 *)((u32)(p) | (((u32)(p) << 1) & 1U)))
#define RE2_BOOST_PTR_4(p)  RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p)
#define RE2_BOOST_PTR_16(p) RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p)
#define RE2_BOOST_PTR_52(p) RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_4(p)
static inline u32 get_bits(s32 n) {
    u32 val = g_rom_bitstream_buf & ((1U << n) - 1U);
    g_rom_bitstream_buf >>= n;
    g_rom_bitstream_bits_left -= n;
    if (g_rom_bitstream_bits_left < 16) {
        g_rom_bitstream_buf |= ((u32)(*g_rom_bitstream_ptr++)) << g_rom_bitstream_bits_left;
        g_rom_bitstream_bits_left += 16;
    }
    return val;
}

static inline void skip_bits(s32 n) {
    g_rom_bitstream_buf >>= n;
    g_rom_bitstream_bits_left -= n;
    if (g_rom_bitstream_bits_left < 16) {
        g_rom_bitstream_buf |= ((u32)(*g_rom_bitstream_ptr++)) << g_rom_bitstream_bits_left;
        g_rom_bitstream_bits_left += 16;
    }
}

u32 *rom_unpack_delta_bitstream(u16 arg0, u32 *arg1) {
    extern u16 *g_rom_unpack_scratch_top;

    s32 count;
    u32 *dst;
    u32 *ptr;
    u32 first;
    u32 acc;

    rom_unpack_load_scratch(arg0);
    rom_bitstream_init(g_rom_unpack_scratch_top);
    count = get_bits(8);
    dst = arg1;
    RE2_BOOST_PTR_52(dst);
    while (1) {
        u32 lo;
        u32 hi;
        ptr = dst;
        if (--count == -1) {
            break;
        }
        lo = get_bits(9);
        hi = get_bits(15);
        *dst++ = lo | (hi << 16);
    }
    first = get_bits(12);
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
            run = get_bits(12) >> 4;
        } else if (g_rom_bitstream_buf & 0x10) {
            run = get_bits(16) >> 5;
        } else {
            skip_bits(16);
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
        } else if (g_rom_bitstream_buf & 0x10) {
            delta = get_bits(14) >> 5;
        } else if (g_rom_bitstream_buf & 0x20) {
            skip_bits(6);
            delta = ~get_bits(2);
        } else {
            skip_bits(7);
            delta = get_bits(12) | ~0xFFFU;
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
            bits = get_bits(10);
            run = bits >> 2;
        } else {
            skip_bits(16);
            break;
        }

        bits = g_rom_bitstream_buf;
        if (bits & 1) {
            bits = get_bits(5);
            off = bits >> 1;
        } else if (bits & 2) {
            bits = get_bits(8);
            off = (bits >> 2) + 0x10;
        } else if (bits & 4) {
            bits = get_bits(13);
            off = (bits >> 3) + 0x50;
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
    *dst = (u32)dst - (u32)arg1;
    dst++;
    if ((u32)g_rom_unpack_scratch_top < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}

u8 *rom_load_delta_stream(u16 arg0, u8 *arg1) {
    extern u8 *g_rom_unpack_scratch_top;

    u8 *ret;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    g_rom_unpack_scratch_top = g_arena_room_scratch_buf + 0xAF800;
    ret = rom_unpack_delta_bitstream(arg0, arg1);
    if (ret > g_rom_unpack_scratch_top) {
        RE2_BREAK0();
    }
    return ret;
}

u8 *rom_load_chunk_table(u16 arg0, u8 *arg1) {
    extern u8 *g_rom_unpack_scratch_top;

    u8 *ret;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    g_rom_unpack_scratch_top = g_arena_room_scratch_buf + 0xAF800;
    ret = rom_unpack_chunk_table(arg0, arg1);
    if (ret > g_rom_unpack_scratch_top) {
        RE2_BREAK0();
    }
    return ret;
}

u32 *rom_load_paired_bundle(u16 arg0, u32 *arg1) {
    extern u32 *g_rom_unpack_scratch_top;

    u32 *ptrs1[6];
    u32 *ptrs0[6];
    u32 *dst;
    u32 *base;
    u32 *saved;
    u32 *src;
    s32 total;
    s32 i;
    s32 k;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    g_rom_unpack_scratch_top = (u32 *)(g_arena_room_scratch_buf + 0xAF800);
    rom_unpack_load_scratch(arg0);
    dst = arg1;
    base = dst;
    saved = g_rom_unpack_scratch_top;
    dst++;
    src = saved;
    total = *src++;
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
        g_rom_unpack_scratch_top = saved;
        pair = *src++;
        val = *src++;
        ptrs0[k] = dst;
        *dst++ = val;
        lo = pair & 0xFFFF;
        dst = rom_unpack_chunk_table((u16)((pair >> 16) + 0x49B), dst);
        ptrs1[k] = dst;
        dst = rom_unpack_delta_bitstream((u16)(lo + 0x49B), dst);
        k++;
    }
    *base = (dst - base) << 2;
    for (i = 0; i < total; i++) {
        *dst++ = (ptrs0[i] - base) << 2;
        *dst++ = (ptrs1[i] - base) << 2;
    }
    if ((u32)g_rom_unpack_scratch_top < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}
