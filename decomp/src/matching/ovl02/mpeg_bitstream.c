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

extern s32 ovl02_D_80184b20;
extern s32 ovl02_D_80184ac0;
extern s32 ovl02_D_80184b2c;
extern s32 ovl02_D_80184b3c[];
extern s32 D_8010b6e0;
extern s32 D_8010b6e4;
extern volatile s32 D_801344b0;
extern S_80134510 D_80134510[];
extern Pair ovl02_D_80184b30;
extern LayerBase ovl02_D_80185824;
extern s32 ovl02_D_8018581c;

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
    extern s32 ovl02_D_80184b24;
    extern s32 ovl02_D_80184b28;

    ovl02_D_80184b20 = 0;
    ovl02_D_80184b28 = 0;
    ovl02_D_80184b24 = mpeg_arena_alloc(0x1000);
}

void mpeg_rom_stream_refill(s32 arg0) {
    extern s32 ovl02_D_80184b24;
    extern s32 ovl02_D_80184b28;

    if (*(s32 *)((s32)&ovl02_D_80184b28) == 0) {
        osInvalDCache(*(s32 *)((s32)&ovl02_D_80184b24), 0x1000);
        rom_archive_read_raw_slice(arg0, *(s32 *)((s32)&ovl02_D_80184b24), *(s32 *)((s32)&ovl02_D_80184b20), 0x1000, 0, ((s32)&ovl02_D_80184ac0));
        *(s32 *)((s32)&ovl02_D_80184b28) = 0x1000;
        *(s32 *)((s32)&ovl02_D_80184b20) += 0x1000;
    }
}

s32 mpeg_rom_stream_open(s32 arg0) {
    *(s32 *)((s32)&ovl02_D_80184b2c) = rom_archive_get_unpacked_size();
    mpeg_rom_stream_refill(arg0);
    return arg0;
}

s32 mpeg_rom_stream_read(s32 arg0, s32 *arg1, u32 arg2) {
    extern u32 ovl02_D_80184b24;
    extern u32 ovl02_D_80184b28;

    u32 var_s0;

    var_s0 = arg2;
    if (ovl02_D_80184b28 == 0) {
        mpeg_rom_stream_refill(arg0);
    }
    *arg1 = ovl02_D_80184b24 + (0x1000 - ovl02_D_80184b28);
    ovl02_D_80184b28 -= var_s0;
    if ((u32) ovl02_D_80184b2c < var_s0) {
        var_s0 = (u32) ovl02_D_80184b2c;
    }
    ovl02_D_80184b2c -= var_s0;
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
    ovl02_D_80184b3c[0] = arg0[0];
    ovl02_D_80184b3c[1] = arg0[1];
    ovl02_D_80184b3c[2] = arg0[2];
}

void mpeg_clip_open(s32 arg0) {
    extern LayerBase *ovl02_D_80186c94;

    mpeg_arena_init();
    mpeg_rom_stream_init();
    ovl02_D_80186c94 = &ovl02_D_80185824;
    ovl02_D_80184b30.f0 = D_8010b6e0;
    ovl02_D_80184b30.f4 = D_8010b6e4;
    ovl02_D_80185824.f4 = mpeg_rom_stream_open(arg0);
    fmvrsp_config_yuv2rgb(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
        1
    );
    fmvrsp_config_fb_blend(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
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
    extern LayerData *ovl02_D_80186c94;

    s32 Buffer_Level;

    Buffer_Level = mpeg_rom_stream_read(ovl02_D_80186c94->Infile, ovl02_D_80186c94, 2048);
    ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;

    if (ovl02_D_8018581c) {
        ovl02_D_80186c94->Rdmax -= 2048;
    }

    if (Buffer_Level < 2048) {
        if (Buffer_Level < 0) {
            Buffer_Level = 0;
        }
        while (Buffer_Level & 3) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
        }
        while (Buffer_Level < 2048) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 1;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0xB7;
        }
    }
}

s32 mpeg_get_byte(void) {
    extern Stream *ovl02_D_80186c94;

    while (ovl02_D_80186c94->cur >= ovl02_D_80186c94->buf + 0x800) {
        mpeg_rom_stream_read(ovl02_D_80186c94->f4, ovl02_D_80186c94, 0x800);
        ovl02_D_80186c94->cur -= 0x800;
        ovl02_D_80186c94->f18 -= 0x800;
    }
    return *ovl02_D_80186c94->cur++;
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
    extern LayerData_u2 *ovl02_D_80186c94;

    u32 code;
    s32 l;

    for (;;) {
        code = mpeg_get_long();
        switch (code) {
        case 0x1BA:
            ovl02_D_80186c94->Rdptr += 8;
            break;
        case 0x1E0:
            l = mpeg_get_word();
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdptr + l;
            while ((code = mpeg_get_byte()) == 0xFF) {
            }
            if (code >= 0x40) {
                ovl02_D_80186c94->Rdptr++;
                code = mpeg_get_byte();
            }
            if (code >= 0x30) {
                ovl02_D_80186c94->Rdptr += 9;
            } else if (code >= 0x20) {
                ovl02_D_80186c94->Rdptr += 4;
            }
            return;
        case 0x1B9:
            for (l = 0; l < 2048; l++) {
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 1;
                ovl02_D_80186c94->Rdbfr[l] = 0xB7;
            }
            ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdbfr + 2048;
            return;
        default:
            if (code >= 0x1BB) {
                l = mpeg_get_word();
                ovl02_D_80186c94->Rdptr += l;
            }
            break;
        }
    }
}

u32 mpeg_show_bits(s32 arg0) {
    extern s32 ovl02_D_80186c94;

    return (u32) (*(u32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0xC))) >> (0x20 - arg0);
}

void mpeg_get_bits1(void) {
    mpeg_get_bits(1);
}

void mpeg_flush_buffer(s32 N) {
    extern LayerData_u5 *ovl02_D_80186c94;

    s32 Incnt;

    ovl02_D_80186c94->Bfr <<= N;
    Incnt = ovl02_D_80186c94->Incnt -= N;

    if (Incnt <= 24) {
        if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                    mpeg_next_packet();
                }
                ovl02_D_80186c94->Bfr |= mpeg_get_byte() << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
            do {
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                    mpeg_fill_buffer();
                }
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        }
        ovl02_D_80186c94->Incnt = Incnt;
    }
}

void mpeg_flush_buffer32(void) {
    extern LayerData_u6 *ovl02_D_80186c94;

    s32 Incnt;

    ovl02_D_80186c94->Bfr = 0;
    Incnt = ovl02_D_80186c94->Incnt;
    Incnt -= 32;
    if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                mpeg_next_packet();
            }
            ovl02_D_80186c94->Bfr |= mpeg_get_byte() << (24 - Incnt);
            Incnt += 8;
        }
    } else {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                mpeg_fill_buffer();
            }
            ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
            Incnt += 8;
        }
    }
    ovl02_D_80186c94->Incnt = Incnt;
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
