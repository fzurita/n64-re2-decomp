/* Merged Pure-C TU: ovl02/ovl02_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u8 pad0C[0x106];
} S_80134510;
typedef struct {
    s32 f0;
    s32 f4;
} Pair;
typedef struct {
    s32 f0;
    s32 f4;
} LayerBase;
typedef struct {
    u8 *Rdbfr;
    s32 Infile;
    u8 *Rdptr;
    u8 pad0C[0x0C];
    s32 Rdmax;
} LayerData;
typedef struct {
    u8 *buf;
    s32 f4;
    u8 *cur;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Stream;
typedef struct {
    u8 *Rdbfr;
    u8 pad4[4];
    u8 *Rdptr;
    u8 padC[0xC];
    u8 *Rdmax;
} LayerData_u2;
typedef struct {
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData_u5;
typedef struct {
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData_u6;

extern s32 g_mpeg_rom_stream_offset;
extern s32 g_mpeg_rom_stream_dma_ctx;
extern s32 g_mpeg_rom_stream_remaining;
extern s32 g_mpeg_yuv_planes[];
extern s32 g_gfx_fb_addr_0;
extern s32 g_gfx_fb_addr_1;
extern volatile s32 g_fmvplay_movie_idx;
extern S_80134510 k_fmvplay_movie_table[];
extern Pair g_mpeg_fb_addrs;
extern LayerBase g_mpeg_base_layer;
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
s32 mpeg_get_bits(s32 arg0);

void mpeg_rom_stream_init(void) {
    extern s32 g_mpeg_rom_stream_buf;
    extern s32 g_mpeg_rom_stream_avail;

    g_mpeg_rom_stream_offset = 0;
    g_mpeg_rom_stream_avail = 0;
    g_mpeg_rom_stream_buf = mpeg_arena_alloc(0x1000);
}

void mpeg_rom_stream_refill(s32 arg0) {
    extern s32 g_mpeg_rom_stream_buf;
    extern s32 g_mpeg_rom_stream_avail;

    if (*(s32 *)((s32)&g_mpeg_rom_stream_avail) == 0) {
        osInvalDCache(*(s32 *)((s32)&g_mpeg_rom_stream_buf), 0x1000);
        rom_archive_read_raw_slice(arg0, *(s32 *)((s32)&g_mpeg_rom_stream_buf), *(s32 *)((s32)&g_mpeg_rom_stream_offset), 0x1000, 0, ((s32)&g_mpeg_rom_stream_dma_ctx));
        *(s32 *)((s32)&g_mpeg_rom_stream_avail) = 0x1000;
        *(s32 *)((s32)&g_mpeg_rom_stream_offset) += 0x1000;
    }
}

s32 mpeg_rom_stream_open(s32 arg0) {
    *(s32 *)((s32)&g_mpeg_rom_stream_remaining) = rom_archive_get_unpacked_size();
    mpeg_rom_stream_refill(arg0);
    return arg0;
}

s32 mpeg_rom_stream_read(s32 arg0, s32 *arg1, u32 arg2) {
    extern u32 g_mpeg_rom_stream_buf;
    extern u32 g_mpeg_rom_stream_avail;

    u32 var_s0;

    var_s0 = arg2;
    if (g_mpeg_rom_stream_avail == 0) {
        mpeg_rom_stream_refill(arg0);
    }
    *arg1 = g_mpeg_rom_stream_buf + (0x1000 - g_mpeg_rom_stream_avail);
    g_mpeg_rom_stream_avail -= var_s0;
    if ((u32) g_mpeg_rom_stream_remaining < var_s0) {
        var_s0 = (u32) g_mpeg_rom_stream_remaining;
    }
    g_mpeg_rom_stream_remaining -= var_s0;
    return (s32) var_s0;
}

s32 mpeg_rom_stream_close(void) {
    return 0;
}

void mpeg_clear_framebuffer(u64 *arg0, u32 arg1, u32 arg2) {
    u32 n = arg1 >> 3;
    u32 i;
    for (i = 0; i < n; i++) {
        arg0[i] = (u64)arg2;
    }
    osWritebackDCacheAll();
}

void mpeg_submit_yuv_planes(s32 *arg0) {
    g_mpeg_yuv_planes[0] = arg0[0];
    g_mpeg_yuv_planes[1] = arg0[1];
    g_mpeg_yuv_planes[2] = arg0[2];
}

void mpeg_clip_open(s32 arg0) {
    extern LayerBase *g_mpeg_cur_layer;

    mpeg_arena_init();
    mpeg_rom_stream_init();
    g_mpeg_cur_layer = &g_mpeg_base_layer;
    g_mpeg_fb_addrs.f0 = g_gfx_fb_addr_0;
    g_mpeg_fb_addrs.f4 = g_gfx_fb_addr_1;
    g_mpeg_base_layer.f4 = mpeg_rom_stream_open(arg0);
    fmvrsp_config_yuv2rgb(
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f4,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f6,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f8,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fA,
        1
    );
    fmvrsp_config_fb_blend(
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f4,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f6,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].f8,
        k_fmvplay_movie_table[g_fmvplay_movie_idx].fA,
        1
    );
}

void mpeg_clip_close_noop(void) {

}

void mpeg_init_buffer(void) {
    s32 temp_v1;
    void *temp_v0;

    temp_v0 = *(void **)0x80186C94;
    (*(s32 *)((s8 *)(temp_v0) + (0x10))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = 0;
    temp_v1 = (*(s32 *)(temp_v0)) + 0x800;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = temp_v1;
    (*(s32 *)((s8 *)(temp_v0) + (0x18))) = temp_v1;
    mpeg_flush_buffer(0);
}

void mpeg_fill_buffer(void) {
    extern LayerData *g_mpeg_cur_layer;

    s32 Buffer_Level;

    Buffer_Level = mpeg_rom_stream_read(g_mpeg_cur_layer->Infile, g_mpeg_cur_layer, 2048);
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
    extern Stream *g_mpeg_cur_layer;

    while (g_mpeg_cur_layer->cur >= g_mpeg_cur_layer->buf + 0x800) {
        mpeg_rom_stream_read(g_mpeg_cur_layer->f4, g_mpeg_cur_layer, 0x800);
        g_mpeg_cur_layer->cur -= 0x800;
        g_mpeg_cur_layer->f18 -= 0x800;
    }
    return *g_mpeg_cur_layer->cur++;
}

s32 mpeg_get_word(void) {

    s32 temp_s0;

    temp_s0 = mpeg_get_byte();
    return (temp_s0 << 8) | mpeg_get_byte();
}

s32 mpeg_get_long(void) {
    s32 temp_s0;

    temp_s0 = mpeg_get_word();
    return (temp_s0 << 0x10) | mpeg_get_word();
}

void mpeg_next_packet(void) {
    extern LayerData_u2 *g_mpeg_cur_layer;

    u32 code;
    s32 l;

    for (;;) {
        code = mpeg_get_long();
        switch (code) {
        case 0x1BA:
            g_mpeg_cur_layer->Rdptr += 8;
            break;
        case 0x1E0:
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
        case 0x1B9:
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

u32 mpeg_show_bits(s32 arg0) {
    extern s32 g_mpeg_cur_layer;

    return (u32) (*(u32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0xC))) >> (0x20 - arg0);
}

void mpeg_get_bits1(void) {
    mpeg_get_bits(1);
}

void mpeg_flush_buffer(s32 N) {
    extern LayerData_u5 *g_mpeg_cur_layer;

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
    extern LayerData_u6 *g_mpeg_cur_layer;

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

s32 mpeg_get_bits(s32 arg0) {
    s32 temp_s0;

    temp_s0 = mpeg_show_bits(arg0);
    mpeg_flush_buffer(arg0);
    return temp_s0;
}

s32 mpeg_get_bits32(void) {
    s32 temp_s0;

    temp_s0 = mpeg_show_bits(0x20);
    mpeg_flush_buffer32();
    return temp_s0;
}
