/* pc_asset_endian.c — RE2 N64 load-boundary asset endianness conversion.
 *
 * Golden rule (from IJIM/BFN/RS64): PI DMA delivers raw big-endian ROM bytes
 * verbatim so guest zlib 1.0.4, libjpeg, MPEG-2 bitstreams, texels, and MusyX
 * ADPCM streams decode natively. Structured game assets (ROM archive header/
 * directory/footers, GSM speech bank index, MusyX proj/pool/sdir/sng, RDT/EMD/
 * TIM/etc.) are swapped once at exact load boundaries here.
 */
#include "pc_guestmem.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RE2_ARCHIVE_ROM_BASE 0x000c8624u
#define RE2_ARCHIVE_HDR_SIZE 0x28u

#define RE2_ENTRY_SPEECH_BANK 0x7BB
#define RE2_ENTRY_MUSYX_PROJ  0x7BC
#define RE2_ENTRY_MUSYX_POOL  0x7BD
#define RE2_ENTRY_MUSYX_SDIR  0x7BE
#define RE2_ENTRY_ASSET_TAG   0xFD6

/* Tag string addresses in ovl01_data */
#define RE2_TAG_TIM_VA        0x800b8934u
#define RE2_TAG_SONG_VA       0x800b99f0u
#define RE2_TAG_SND_PROJ_VA   0x800b9a00u
#define RE2_TAG_SND_POOL_VA   0x800b9a0cu
#define RE2_TAG_SND_SMPDIR_VA 0x800b9a18u

static uint32_t  g_asset_swaps;
static uint32_t  g_archive_dir_end;
static uint32_t  g_speech_hdr_start;
static uint32_t  g_speech_hdr_end;
static uint32_t *g_footer_offs;
static uint32_t  g_footer_count;

static inline uint16_t bswap16(uint16_t v) { return __builtin_bswap16(v); }
static inline uint32_t bswap32(uint32_t v) { return __builtin_bswap32(v); }

static inline uint16_t rd16be(const uint8_t *p)
{
    uint16_t v;
    memcpy(&v, p, 2);
    return bswap16(v);
}

static inline uint32_t rd32be(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v, p, 4);
    return bswap32(v);
}

static inline void swap16_at(uint8_t *buf, size_t sz, size_t off)
{
    if (off + 2 > sz) return;
    uint16_t v;
    memcpy(&v, buf + off, 2);
    v = bswap16(v);
    memcpy(buf + off, &v, 2);
}

static inline void swap32_at(uint8_t *buf, size_t sz, size_t off)
{
    if (off + 4 > sz) return;
    uint32_t v;
    memcpy(&v, buf + off, 4);
    v = bswap32(v);
    memcpy(buf + off, &v, 4);
}

static inline void swap16_span(uint8_t *buf, size_t sz, size_t off, size_t n)
{
    for (size_t i = 0; i < n; i++) swap16_at(buf, sz, off + i * 2u);
}

static inline void swap32_span(uint8_t *buf, size_t sz, size_t off, size_t n)
{
    for (size_t i = 0; i < n; i++) swap32_at(buf, sz, off + i * 4u);
}

static int cmp_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}

static int is_archive_footer_off(uint32_t rom_off)
{
    if (!g_footer_offs || g_footer_count == 0)
        return 0;
    uint32_t lo = 0, hi = g_footer_count;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        if (g_footer_offs[m] == rom_off) return 1;
        if (g_footer_offs[m] < rom_off) lo = m + 1;
        else hi = m;
    }
    return 0;
}

/* ---------------- MusyX v1.1 (identical to RS64) ------------------------- */
static void swap_sound_sdir(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 2 <= sz) {
        uint16_t id = rd16be(buf + off);
        if (id == 0xFFFFu) break;
        if (off + 24 > sz) break;
        swap16_at(buf, sz, off + 0x00); /* sampleId */
        swap16_at(buf, sz, off + 0x02); /* pad02 */
        swap32_at(buf, sz, off + 0x04); /* offset */
        swap32_at(buf, sz, off + 0x08); /* rateKey */
        swap32_at(buf, sz, off + 0x0C); /* lenFormat */
        swap32_at(buf, sz, off + 0x10); /* loopStart */
        swap32_at(buf, sz, off + 0x14); /* loopLength */
        off += 24;
    }
}

static void swap_sound_pool(uint8_t *buf, size_t sz)
{
    if (sz < 16) return;
    uint32_t macro_off  = rd32be(buf + 0x00);
    uint32_t curve_off  = rd32be(buf + 0x04);
    uint32_t keymap_off = rd32be(buf + 0x08);
    uint32_t layer_off  = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 4);

    size_t cur = macro_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_span(buf, sz, cur + 8, (nxt - 8) / 4);
        cur += nxt;
    }

    cur = curve_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        if (nxt == 16u) swap16_span(buf, sz, cur + 8, 4);
        cur += nxt;
    }

    cur = keymap_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        for (size_t p = cur + 8; p + 8 <= cur + nxt; p += 8) {
            swap16_at(buf, sz, p + 0);
            swap16_at(buf, sz, p + 4);
        }
        cur += nxt;
    }

    cur = layer_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 12 || cur + nxt > sz) break;
        uint32_t num = rd32be(buf + cur + 8);
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap16_at(buf, sz, cur + 8);
        swap16_at(buf, sz, cur + 10);
        for (uint32_t i = 0; i < num; i++) {
            size_t p = cur + 12 + (size_t)i * 12;
            if (p + 12 > cur + nxt) break;
            swap16_at(buf, sz, p + 0);
            swap16_at(buf, sz, p + 6);
        }
        cur += nxt;
    }
}

static void swap_u16_list_until_ffff(uint8_t *buf, uint8_t *vis, size_t sz, size_t off)
{
    size_t p = off;
    while (p + 2 <= sz) {
        if (vis[p]) break;
        uint16_t v = rd16be(buf + p);
        vis[p] = 1;
        if (v == 0xFFFFu) break;
        swap16_at(buf, sz, p);
        p += 2;
    }
}

static void swap_sound_proj(uint8_t *buf, size_t sz)
{
    uint8_t *vis = (uint8_t *)calloc(sz ? sz : 1, 1);
    if (!vis) return;

    size_t off = 0;
    while (off + 4 <= sz) {
        uint32_t gsz = rd32be(buf + off);
        if (gsz == 0xFFFFFFFFu) break;
        if (gsz < 32 || off + gsz > sz) break;

        size_t base = off + 8;
        size_t gend = off + gsz;
        uint16_t gtype = rd16be(buf + off + 0x06);
        uint32_t mac_o = rd32be(buf + off + 0x08);
        uint32_t smp_o = rd32be(buf + off + 0x0C);
        uint32_t crv_o = rd32be(buf + off + 0x10);
        uint32_t kmp_o = rd32be(buf + off + 0x14);
        uint32_t lyr_o = rd32be(buf + off + 0x18);

        swap32_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04);
        swap16_at(buf, sz, off + 0x06);
        swap32_span(buf, sz, off + 0x08, 5);

        swap_u16_list_until_ffff(buf, vis, gend, base + mac_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + smp_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + crv_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + kmp_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + lyr_o);

        if (gtype == 1) {
            uint32_t tbl_o = rd32be(buf + off + 0x1C);
            swap32_at(buf, sz, off + 0x1C);
            size_t tp = base + tbl_o;
            if (tp + 4 <= gend && !vis[tp]) {
                uint16_t num = rd16be(buf + tp);
                vis[tp] = 1;
                swap16_at(buf, sz, tp + 0);
                swap16_at(buf, sz, tp + 2);
                size_t stride = (tp + 4 + (size_t)num * 12 <= gend) ? 12 : 10;
                for (uint32_t i = 0; i < num; i++) {
                    size_t fp = tp + 4 + (size_t)i * stride;
                    if (fp + 4 > gend) break;
                    swap16_at(buf, sz, fp + 0);
                    swap16_at(buf, sz, fp + 2);
                }
            }
        } else if (gtype == 0 && off + 40 <= gend) {
            uint32_t norm_o = rd32be(buf + off + 0x1C);
            uint32_t drum_o = rd32be(buf + off + 0x20);
            uint32_t midi_o = rd32be(buf + off + 0x24);
            swap32_span(buf, sz, off + 0x1C, 3);

            uint32_t pages[2] = { norm_o, drum_o };
            for (int k = 0; k < 2; k++) {
                size_t p = base + pages[k];
                if (pages[k] == 0 || p >= gend || vis[p]) continue;
                vis[p] = 1;
                while (p + 8 <= gend) {
                    uint8_t idx = buf[p + 5];
                    swap16_at(buf, sz, p + 0);
                    p += 8;
                    if (idx == 0xFFu) break;
                }
            }
            size_t mp = base + midi_o;
            if (midi_o != 0 && mp < gend && !vis[mp]) {
                vis[mp] = 1;
                while (mp + 132 <= gend) {
                    uint16_t sid = rd16be(buf + mp);
                    if (sid == 0xFFFFu) break;
                    swap16_at(buf, sz, mp + 0);
                    swap16_at(buf, sz, mp + 2);
                    mp += 132;
                }
            }
        }
        off = gend;
    }
    free(vis);
}

/* Pre-index the ROM archive directory bounds, speech bank header, and all
 * 8-byte entry footer offsets once from the retail ROM buffer. */
void pc_re2_asset_endian_init(const uint8_t *rom, size_t rom_size)
{
    free(g_footer_offs);
    g_footer_offs = NULL;
    g_footer_count = 0;
    g_archive_dir_end = RE2_ARCHIVE_ROM_BASE + RE2_ARCHIVE_HDR_SIZE;
    g_speech_hdr_start = 0;
    g_speech_hdr_end = 0;

    if (!rom || RE2_ARCHIVE_ROM_BASE + RE2_ARCHIVE_HDR_SIZE > rom_size)
        return;

    uint32_t count = rd32be(rom + RE2_ARCHIVE_ROM_BASE);
    if (count == 0 || count >= 65536u)
        return;

    size_t dir_sz = (size_t)RE2_ARCHIVE_HDR_SIZE + (size_t)count * 8u;
    if (RE2_ARCHIVE_ROM_BASE + dir_sz > rom_size)
        return;

    g_archive_dir_end = RE2_ARCHIVE_ROM_BASE + (uint32_t)dir_sz;
    g_footer_offs = (uint32_t *)malloc((size_t)count * sizeof(uint32_t));
    if (!g_footer_offs)
        return;

    for (uint32_t i = 0; i < count; i++) {
        size_t pos = RE2_ARCHIVE_ROM_BASE + RE2_ARCHIVE_HDR_SIZE + (size_t)i * 8u;
        int32_t eoff = (int32_t)rd32be(rom + pos);
        int32_t esz  = (int32_t)rd32be(rom + pos + 4u);
        if (eoff >= 0 && esz > 0) {
            uint32_t asz = (uint32_t)esz + ((uint32_t)esz & 1u);
            g_footer_offs[g_footer_count++] = RE2_ARCHIVE_ROM_BASE + (uint32_t)eoff + asz;
            if (i == RE2_ENTRY_SPEECH_BANK) {
                uint32_t sbase = RE2_ARCHIVE_ROM_BASE + (uint32_t)eoff;
                if (sbase + 4u <= rom_size) {
                    uint32_t scnt = rd32be(rom + sbase);
                    if (scnt > 0 && scnt < 8192u) {
                        g_speech_hdr_start = sbase;
                        g_speech_hdr_end = sbase + 4u + scnt * 4u;
                    }
                }
            }
        }
    }
    qsort(g_footer_offs, g_footer_count, sizeof(uint32_t), cmp_u32);
    fprintf(stderr, "[re2_asset] indexed ROM archive: %u entries (dir=0x%x..0x%x, %u footers, speech_hdr=0x%x..0x%x)\n",
            count, RE2_ARCHIVE_ROM_BASE, g_archive_dir_end, g_footer_count,
            g_speech_hdr_start, g_speech_hdr_end);
}

/* Called immediately after PI DMA copies ROM bytes into guest dram_va. */
void pc_re2_on_pi_dma_complete(uint32_t dev_addr, uint32_t dram_va, uint32_t len)
{
    uint32_t rom_off = dev_addr & 0x0FFFFFFFu;
    uint32_t rom_end = rom_off + len;
    uint8_t *dst = (uint8_t *)(uintptr_t)dram_va;

    /* 1. ROM archive header / directory table */
    if (rom_off < g_archive_dir_end && rom_end > RE2_ARCHIVE_ROM_BASE) {
        uint32_t lo = (rom_off > RE2_ARCHIVE_ROM_BASE) ? rom_off : RE2_ARCHIVE_ROM_BASE;
        uint32_t hi = (rom_end < g_archive_dir_end)    ? rom_end : g_archive_dir_end;
        for (uint32_t a = lo; a + 4u <= hi; a += 4u) {
            uint32_t rel = a - RE2_ARCHIVE_ROM_BASE;
            if (rel >= 8u && rel < RE2_ARCHIVE_HDR_SIZE)
                continue;
            uint8_t *p = dst + (a - rom_off);
            uint32_t v;
            memcpy(&v, p, 4);
            v = bswap32(v);
            memcpy(p, &v, 4);
        }
        g_asset_swaps++;
        return;
    }

    /* 2. GSM speech bank header (u32 count + u32 entries[count]) */
    if (g_speech_hdr_start != 0 && rom_off < g_speech_hdr_end && rom_end > g_speech_hdr_start) {
        uint32_t lo = (rom_off > g_speech_hdr_start) ? rom_off : g_speech_hdr_start;
        uint32_t hi = (rom_end < g_speech_hdr_end)   ? rom_end : g_speech_hdr_end;
        for (uint32_t a = lo; a + 4u <= hi; a += 4u) {
            uint8_t *p = dst + (a - rom_off);
            uint32_t v;
            memcpy(&v, p, 4);
            v = bswap32(v);
            memcpy(p, &v, 4);
        }
        g_asset_swaps++;
        return;
    }

    /* 3. Archive 8-byte entry footer ({u16 codec, u16 pad, u32 unpacked_size}) */
    if (len == 8u && is_archive_footer_off(rom_off)) {
        swap16_at(dst, len, 0);
        swap16_at(dst, len, 2);
        swap32_at(dst, len, 4);
        g_asset_swaps++;
        return;
    }
}

static void swap_sound_song(uint8_t *buf, size_t sz)
{
    if (sz < 24) return;
    uint32_t tTab   = rd32be(buf + 0x00);
    uint32_t pTab   = rd32be(buf + 0x04);
    uint32_t mTrack = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 6);

    uint8_t *vis = (uint8_t *)calloc(sz ? sz : 1, 1);
    if (!vis) return;
    int32_t max_pat = -1;

    if (tTab && tTab + 64 * 4 <= sz) {
        for (int i = 0; i < 64; i++) {
            uint32_t toff = rd32be(buf + tTab + (size_t)i * 4);
            swap32_at(buf, sz, tTab + (size_t)i * 4);
            if (toff && toff < sz && !vis[toff]) {
                vis[toff] = 1;
                size_t p = toff;
                while (p + 12 <= sz) {
                    uint16_t pat = rd16be(buf + p + 8);
                    swap32_at(buf, sz, p + 0);
                    swap16_at(buf, sz, p + 6);
                    swap16_at(buf, sz, p + 8);
                    if (pat == 0xFFFFu) break;
                    if (pat == 0xFFFEu) { swap16_at(buf, sz, p + 10); break; }
                    if ((int32_t)pat > max_pat) max_pat = (int32_t)pat;
                    p += 12;
                }
            }
        }
    }
    if (mTrack && mTrack < sz) {
        size_t p = mTrack;
        while (p + 4 <= sz) {
            uint32_t t = rd32be(buf + p);
            if (t == 0xFFFFFFFFu) break;
            if (p + 8 > sz) break;
            swap32_at(buf, sz, p + 0);
            swap32_at(buf, sz, p + 4);
            p += 8;
        }
    }
    if (pTab && pTab < sz && max_pat >= 0) {
        size_t n_slots = (size_t)(max_pat + 1);
        for (size_t idx = 0; idx < n_slots && (size_t)pTab + (idx + 1) * 4 <= sz; idx++) {
            uint32_t poff = rd32be(buf + pTab + idx * 4);
            swap32_at(buf, sz, pTab + idx * 4);
            if (poff >= 24 && (size_t)poff + 12 <= sz && !vis[poff]) {
                vis[poff] = 1;
                swap32_span(buf, sz, poff, 3);
                size_t np = poff + 12;
                while (np + 4 <= sz) {
                    uint8_t k = buf[np + 2];
                    uint8_t v = buf[np + 3];
                    swap16_at(buf, sz, np + 0);
                    if (k == 0xFFu && v == 0xFFu) break;
                    if ((k & 0x80u) || (k == 0 && v == 0)) {
                        np += 4;
                    } else {
                        swap16_at(buf, sz, np + 4);
                        np += 6;
                    }
                }
            }
        }
    }
    free(vis);
}

/* Hook called after rom_archive_load_entry / rom_archive_load_entry_sync
 * completes decompression into dst_buf. */
void pc_re2_on_archive_asset_loaded(int32_t entry_id, void *dst_buf, int32_t out_size, const void *tag)
{
    static uint32_t s_log_n = 0;
    uint32_t tag_va = (uint32_t)(uintptr_t)tag;
    const char *tag_str = (tag_va >= 0x80000000u && tag_va < 0x81000000u) ? (const char *)tag : "";
    s_log_n++;
    if (s_log_n <= 60) {
        const uint8_t *b = (const uint8_t *)dst_buf;
        uint32_t w0 = 0, w1 = 0;
        if (out_size >= 4) memcpy(&w0, b, 4);
        if (out_size >= 8) memcpy(&w1, b + 4, 4);
        fprintf(stderr, "[re2_asset] load #%u entry=%d(0x%x) tag='%s'(0x%x) dst=%p sz=%d w0=0x%08x w1=0x%08x\n",
                s_log_n, entry_id, entry_id, tag_str, tag_va, dst_buf, out_size, w0, w1);
    }

    uint8_t *buf = (uint8_t *)dst_buf;
    size_t sz = (size_t)out_size;

    if (entry_id == RE2_ENTRY_MUSYX_PROJ || tag_va == RE2_TAG_SND_PROJ_VA) {
        swap_sound_proj(buf, sz);
    } else if (entry_id == RE2_ENTRY_MUSYX_POOL || tag_va == RE2_TAG_SND_POOL_VA) {
        swap_sound_pool(buf, sz);
    } else if (entry_id == RE2_ENTRY_MUSYX_SDIR || tag_va == RE2_TAG_SND_SMPDIR_VA) {
        swap_sound_sdir(buf, sz);
    } else if (tag_va == RE2_TAG_SONG_VA) {
        swap_sound_song(buf, sz);
    } else if (tag_va == RE2_TAG_TIM_VA) {
        /* PrimRomTexHdr: 5 x s32 (fmt, pitch, height, pal_w, pal_h); texels/TLUT stay raw BE for RDP! */
        swap32_span(buf, sz, 0, 5);
    } else if (entry_id == RE2_ENTRY_ASSET_TAG) {
        /* AssetTagLut: Entry { u32 tag : 3; u32 key : 29; } -> MIPS BE [31:29|28:0] to x86 LE [2:0|31:3] */
        for (size_t off = 0; off + 4u <= sz; off += 4u) {
            uint32_t v = rd32be(buf + off);
            uint32_t le_bf = ((v >> 29) & 7u) | ((v & 0x1FFFFFFFu) << 3);
            memcpy(buf + off, &le_bf, 4);
        }
    }
    g_asset_swaps++;
}

uint32_t pc_re2_asset_swap_count(void) { return g_asset_swaps; }
