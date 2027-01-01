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
#define RE2_TAG_T64_VA        0x800b9dccu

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
        if (id == 0xFFFFu) {
            swap16_at(buf, sz, off);
            break;
        }
        if (off + 28 > sz) break;
        swap16_at(buf, sz, off + 0x00); /* id */
        swap16_at(buf, sz, off + 0x02); /* ref_cnt */
        swap32_at(buf, sz, off + 0x04); /* offset */
        swap32_at(buf, sz, off + 0x08); /* addr */
        swap32_at(buf, sz, off + 0x0C); /* header.info */
        swap32_at(buf, sz, off + 0x10); /* header.length */
        swap32_at(buf, sz, off + 0x14); /* header.loopOffset */
        swap32_at(buf, sz, off + 0x18); /* header.loopLength */
        off += 28;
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

/* ---------------- RE2 Room (RDT) & SCD Bytecode Swappers ----------------- */
typedef struct {
    uint8_t  size;
    uint32_t u16_mask; /* bit (off/2) => big-endian u16/s16 at byte offset `off` */
} ScdOpDesc;

#define SM1(a) (1u<<((a)/2))
#define SM2(a,b) (SM1(a)|SM1(b))
#define SM3(a,b,c) (SM2(a,b)|SM1(c))
#define SM4(a,b,c,d) (SM2(a,b)|SM2(c,d))
#define SM_RANGE(lo,hi) (((1u<<(((hi)/2)+1))-1u) & ~((1u<<((lo)/2))-1u))

static const ScdOpDesc k_scd_op_table[0x8D] = {
    [0x00] = {  1, 0 },
    [0x01] = {  2, 0 },
    [0x02] = {  1, 0 },
    [0x03] = {  4, 0 },
    [0x04] = {  4, 0 },
    [0x05] = {  2, 0 },
    [0x06] = {  4, SM1(2) },                     /* if_start: rel_ofs */
    [0x07] = {  4, SM1(2) },                     /* else_start: rel_ofs */
    [0x08] = {  2, 0 },
    [0x09] = {  4, SM1(2) },                     /* sleep: frames */
    [0x0A] = {  3, 0 },
    [0x0B] = {  1, 0 },
    [0x0C] = {  1, 0 },
    [0x0D] = {  6, SM2(2, 4) },                  /* for: end_ofs, count */
    [0x0E] = {  2, 0 },
    [0x0F] = {  4, SM1(2) },                     /* while: end_ofs */
    [0x10] = {  2, 0 },
    [0x11] = {  4, SM1(2) },                     /* do: end_ofs */
    [0x12] = {  2, 0 },
    [0x13] = {  4, SM1(2) },                     /* switch: end_ofs */
    [0x14] = {  6, SM2(2, 4) },                  /* case: next_ofs, value */
    [0x15] = {  2, 0 },
    [0x16] = {  2, 0 },
    [0x17] = {  6, SM1(4) },                     /* goto: rel_ofs */
    [0x18] = {  2, 0 },
    [0x19] = {  2, 0 },
    [0x1A] = {  2, 0 },
    [0x1B] = {  6, SM1(2) },                     /* for2: end_ofs */
    [0x1C] = {  1, 0 },
    [0x1D] = {  4, 0 },
    [0x1E] = {  1, 0 }, [0x1F] = { 1, 0 }, [0x20] = { 1, 0 },
    [0x21] = {  4, 0 },                          /* ck_flag */
    [0x22] = {  4, 0 },                          /* set_flag */
    [0x23] = {  6, SM2(2, 4) },                  /* cmp: var_op, imm */
    [0x24] = {  4, SM1(2) },                     /* save: imm */
    [0x25] = {  3, 0 },                          /* copy */
    [0x26] = {  6, SM1(4) },                     /* calc: imm */
    [0x27] = {  4, 0 },                          /* calc2 */
    [0x28] = {  1, 0 },
    [0x29] = {  2, 0 },
    [0x2A] = {  1, 0 },
    [0x2B] = {  6, SM1(4) },                     /* message_on */
    [0x2C] = { 20, SM_RANGE(6, 18) },            /* aot_set */
    [0x2D] = { 38, SM_RANGE(8, 36) },            /* obj_model_set */
    [0x2E] = {  3, 0 },
    [0x2F] = {  4, SM1(2) },                     /* speed_set */
    [0x30] = {  1, 0 },
    [0x31] = {  1, 0 },
    [0x32] = {  8, SM3(2, 4, 6) },               /* pos_set */
    [0x33] = {  8, SM3(2, 4, 6) },               /* dir_set */
    [0x34] = {  4, SM1(2) },                     /* member_set */
    [0x35] = {  3, 0 },
    [0x36] = { 12, SM_RANGE(2, 10) },            /* se_on */
    [0x37] = {  4, SM1(2) },                     /* sca_id_set */
    [0x38] = {  3, 0 },
    [0x39] = {  8, SM3(2, 4, 6) },               /* dir_ck */
    [0x3A] = { 16, SM_RANGE(2, 14) },            /* espr_on */
    [0x3B] = { 32, SM_RANGE(6, 20) },            /* door_aot_set */
    [0x3C] = {  2, 0 },
    [0x3D] = {  3, 0 },
    [0x3E] = {  6, SM2(2, 4) },                  /* member_cmp */
    [0x3F] = {  4, 0 },
    [0x40] = {  8, SM2(4, 6) },                  /* plc_dest */
    [0x41] = { 10, SM_RANGE(2, 8) },             /* plc_neck */
    [0x42] = {  1, 0 },
    [0x43] = {  4, SM1(2) },                     /* plc_flg */
    [0x44] = { 22, SM1(4) | SM_RANGE(10, 20) },  /* em_set */
    [0x45] = {  5, 0 },
    [0x46] = { 10, SM3(4, 6, 8) },               /* aot_reset */
    [0x47] = {  2, 0 },
    [0x48] = { 16, SM_RANGE(4, 14) },            /* super_set */
    [0x49] = {  8, SM3(2, 4, 6) },               /* super_reset */
    [0x4A] = {  2, 0 },
    [0x4B] = {  3, 0 },
    [0x4C] = {  5, 0 },
    [0x4D] = { 22, SM_RANGE(6, 20) },            /* doortrans_scd_spawn_obj */
    [0x4E] = { 22, SM_RANGE(6, 18) },            /* item_aot_set */
    [0x4F] = {  4, SM1(2) },                     /* sce_key_ck */
    [0x50] = {  4, SM1(2) },                     /* sce_trg_ck */
    [0x51] = {  6, 0 },
    [0x52] = {  6, 0 },
    [0x53] = {  6, SM1(4) },                     /* fade_set */
    [0x54] = { 22, SM_RANGE(2, 20) },            /* espr3d_on */
    [0x55] = {  6, SM2(2, 4) },                  /* member_calc */
    [0x56] = {  4, 0 },
    [0x57] = {  8, SM3(2, 4, 6) },               /* sce_bgmtbl_set */
    [0x58] = {  4, SM1(2) },                     /* plc_rot */
    [0x59] = {  4, SM1(2) },                     /* xa_on */
    [0x5A] = {  2, 0 },
    [0x5B] = {  2, 0 },
    [0x5C] = {  3, 0 },
    [0x5D] = {  2, 0 },
    [0x5E] = {  2, 0 },
    [0x5F] = {  2, 0 },
    [0x60] = { 14, SM_RANGE(6, 12) },            /* kage_set */
    [0x61] = {  4, 0 },
    [0x62] = {  2, 0 },
    [0x63] = {  1, 0 },
    [0x64] = { 16, SM_RANGE(2, 14) },            /* espr_on2 */
    [0x65] = {  2, 0 },
    [0x66] = {  1, 0 },
    [0x67] = { 28, SM_RANGE(6, 26) },            /* aot_set_4p */
    [0x68] = { 40, SM_RANGE(6, 28) },            /* door_aot_set_4p */
    [0x69] = { 30, SM_RANGE(6, 26) },            /* item_aot_set_4p */
    [0x6A] = {  6, SM1(4) },                     /* light_pos_set */
    [0x6B] = {  4, SM1(2) },                     /* light_kido_set */
    [0x6C] = {  1, 0 },
    [0x6D] = {  4, SM1(2) },                     /* sce_scr_move */
    [0x6E] = {  6, SM1(4) },                     /* parts_set */
    [0x6F] = {  2, 0 },
    [0x70] = {  1, 0 },
    [0x71] = {  1, 0 },
    [0x72] = { 16, SM_RANGE(4, 14) },            /* super_on */
    [0x73] = {  8, SM3(2, 4, 6) },               /* mirror_set */
    [0x74] = {  4, SM1(2) },                     /* fade_adjust */
    [0x75] = { 22, SM_RANGE(2, 20) },            /* espr3d_on2 */
    [0x76] = {  3, 0 },
    [0x77] = {  4, 0 },
    [0x78] = {  6, 0 },
    [0x79] = {  1, 0 },
    [0x7A] = { 16, SM_RANGE(6, 14) },            /* sce_parts_bomb */
    [0x7B] = { 16, SM3(2, 4, 6) | SM3(10, 12, 14) }, /* sce_parts_down */
    [0x7C] = {  6, 0 },
    [0x7D] = {  6, SM1(4) },                     /* light_pos_set2 */
    [0x7E] = {  6, SM1(4) },                     /* light_kido_set2 */
    [0x7F] = {  6, 0 },
    [0x80] = {  2, 0 },
    [0x81] = {  3, 0 },
    [0x82] = {  3, 0 },
    [0x83] = {  1, 0 },
    [0x84] = {  2, 0 },
    [0x85] = {  6, SM1(4) },                     /* los_ck */
    [0x86] = {  1, 0 },
    [0x87] = {  1, 0 },
    [0x88] = {  3, 0 },
    [0x89] = {  1, 0 },
    [0x8A] = {  6, SM2(2, 4) },                  /* rumble_small */
    [0x8B] = {  6, SM2(2, 4) },                  /* rumble_large */
    [0x8C] = {  8, SM2(4, 6) },                  /* rumble_ramp */
};

static void swap_scd_bytecode(uint8_t *buf, size_t sz)
{
    if (sz < 4) return;
    uint16_t first_off = rd16be(buf);
    if (first_off < 2 || first_off > sz || (first_off & 1u))
        return;
    swap16_span(buf, sz, 0, first_off / 2u);
    size_t pos = first_off;
    while (pos < sz) {
        uint8_t op = buf[pos];
        if (op >= 0x8Du) break;
        uint8_t isz = k_scd_op_table[op].size;
        uint32_t m  = k_scd_op_table[op].u16_mask;
        if (isz == 0 || pos + isz > sz) break;
        for (uint32_t bit = 1; m != 0; bit++) {
            if (m & (1u << bit)) {
                swap16_at(buf, sz, pos + (size_t)bit * 2u);
                m &= ~(1u << bit);
            }
        }
        pos += isz;
    }
}

static void swap_rdt_rid(uint8_t *buf, size_t sz)
{
    if (sz < 36) return;
    /* Entries are 32 B each; leave final 4-byte nCut tail raw so byte[sz-1] stays nCut! */
    size_t n = (sz - 4u) / 32u;
    for (size_t i = 0; i < n; i++) {
        size_t o = i * 32u;
        swap16_at(buf, sz, o + 0);   /* end_flag */
        swap16_at(buf, sz, o + 2);   /* fov */
        swap32_span(buf, sz, o + 4, 7); /* v1[3], v2[3], pPri */
    }
}

static void swap_rdt_flr(uint8_t *buf, size_t sz)
{
    if (sz < 2) return;
    uint16_t cnt = rd16be(buf);
    swap16_at(buf, sz, 0);
    for (uint32_t i = 0; i < cnt; i++) {
        size_t o = 2u + (size_t)i * 12u;
        if (o + 12u > sz) break;
        swap16_span(buf, sz, o, 4);      /* x, z, w, h */
        /* o+8 pad, o+9 sound_type are u8 bytes */
        swap16_at(buf, sz, o + 10u);     /* floor_flags */
    }
}

static void swap_rdt_sca(uint8_t *buf, size_t sz)
{
    if (sz < 16) return;
    uint32_t cnt = rd32be(buf + 4);
    swap16_span(buf, sz, 0, 2);   /* cx, cz */
    swap32_span(buf, sz, 4, 3);   /* count, ceil, pad */
    if (cnt == 0) return;
    for (uint32_t i = 1; i < cnt; i++) {
        size_t o = (size_t)i * 16u;
        if (o + 16u > sz) break;
        swap16_span(buf, sz, o, 6);     /* x, z, w, h, attr, floor_info */
        swap32_at(buf, sz, o + 12u);    /* floor_mask */
    }
}

static void swap_rdt_rvd(uint8_t *buf, size_t sz)
{
    for (size_t o = 0; o + 4u <= sz; o += 20u) {
        if (rd32be(buf + o) == 0xFFFFFFFFu) break;
        if (o + 20u > sz) break;
        /* o+0..3: be_flg, floor_id, from_cut, to_cut are raw u8 */
        swap16_span(buf, sz, o + 4u, 8); /* x1,z1,x2,z2,x3,z3,x4,z4 */
    }
}

static void swap_rdt_lit(uint8_t *buf, size_t sz)
{
    for (size_t o = 0; o + 40u <= sz; o += 40u) {
        /* o+0..15: ambient_mode, light_types[3], rgb[3][3], light_bright[3] are u8 */
        swap16_span(buf, sz, o + 16u, 12); /* pos[3][3], light_radius[3] */
    }
}

static void swap_rdt_blk(uint8_t *buf, size_t sz)
{
    if (sz < 4) return;
    uint16_t cnt = rd16be(buf);
    swap16_span(buf, sz, 0, 2);
    for (uint32_t i = 0; i < cnt; i++) {
        size_t o = 4u + (size_t)i * 12u;
        if (o + 12u > sz) break;
        swap16_span(buf, sz, o, 6);
    }
}

static void swap_sabun_morph(uint8_t *buf, size_t sz)
{
    if (sz < 12u) return;
    uint32_t part_mask = rd32be(buf + 0);
    swap32_span(buf, sz, 0u, 3u); /* part_mask, frames_offset, frame_stride */
    size_t off = 12u;
    for (int bit = 0; bit < 32 && off + 12u <= sz; bit++) {
        if ((part_mask & (1u << bit)) == 0) continue;
        int32_t cnt = (int32_t)rd32be(buf + off + 8u);
        swap32_span(buf, sz, off, 3u); /* MorphChunkHdr: base_offset, frame_stride, count */
        if (cnt < 0 || off + 12u + (size_t)cnt * 4u > sz) break;
        if (cnt > 0) {
            swap16_span(buf, sz, off + 12u, (size_t)cnt * 2u); /* u16 pairs[2*cnt] */
        }
        off += 12u + (size_t)cnt * 4u;
    }
    if (off < sz) {
        swap16_span(buf, sz, off, (sz - off) / 2u); /* s16 bone & vertex delta frames */
    }
}

/* Hook called after rom_archive_load_entry / rom_archive_load_entry_sync
 * completes decompression into dst_buf. */
void pc_re2_on_archive_asset_loaded(int32_t entry_id, void *dst_buf, int32_t out_size, const void *tag)
{
    static int s_verbose = -1;
    static uint32_t s_log_n = 0;
    uint32_t tag_va = (uint32_t)(uintptr_t)tag;
    const char *tag_str = (tag != NULL && (uintptr_t)tag >= 0x10000u) ? (const char *)tag : "";
    if (s_verbose < 0) s_verbose = (getenv("RE2_VERBOSE") != NULL);
    if (s_verbose && strcmp(tag_str, "ITPS") != 0) {
        s_log_n++;
        if (s_log_n <= 150) {
            const uint8_t *b = (const uint8_t *)dst_buf;
            uint32_t w0 = 0, w1 = 0;
            if (out_size >= 4) memcpy(&w0, b, 4);
            if (out_size >= 8) memcpy(&w1, b + 4, 4);
            fprintf(stderr, "[re2_asset] load #%u entry=%d(0x%x) tag='%s'(0x%x) dst=%p sz=%d w0=0x%08x w1=0x%08x\n",
                    s_log_n, entry_id, entry_id, tag_str, tag_va, dst_buf, out_size, w0, w1);
        }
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
    } else if (tag_va == 0 && entry_id != RE2_ENTRY_ASSET_TAG && sz >= 24 &&
               rd32be(buf + 0) == 0x18u && rd32be(buf + 4) >= 0x18u && rd32be(buf + 4) < sz &&
               rd32be(buf + 12) < sz) {
        /* Untagged MusyX .sng loaded by FMV mpeg_motion.c */
        swap_sound_song(buf, sz);
    } else if (tag_va == RE2_TAG_TIM_VA || strcmp(tag_str, "E64") == 0) {
        /* PrimRomTexHdr / E64Hdr: 5 x s32; texels/TLUT stay raw BE for RDP! */
        swap32_span(buf, sz, 0, 5);
    } else if (tag_va == RE2_TAG_T64_VA) {
        /* T64TexHeader: 6 x u16 (magic, w, h, flags, fmt, pal_id) + u32 data_size; TLUT/pixels stay BE for RDP */
        swap16_span(buf, sz, 0, 6);
        swap32_at(buf, sz, 12);
    } else if (strcmp(tag_str, "RID") == 0) {
        swap_rdt_rid(buf, sz);
    } else if (strcmp(tag_str, "FLR") == 0) {
        swap_rdt_flr(buf, sz);
    } else if (strcmp(tag_str, "SCA") == 0) {
        swap_rdt_sca(buf, sz);
    } else if (strcmp(tag_str, "RVD") == 0) {
        swap_rdt_rvd(buf, sz);
    } else if (strcmp(tag_str, "LIT") == 0) {
        swap_rdt_lit(buf, sz);
    } else if (strcmp(tag_str, "BLK") == 0) {
        swap_rdt_blk(buf, sz);
    } else if (strcmp(tag_str, "SCD") == 0 || strcmp(tag_str, "SCD (X)") == 0 || strcmp(tag_str, "DOOR_SCD") == 0) {
        swap_scd_bytecode(buf, sz);
    } else if (strcmp(tag_str, "SABUN") == 0) {
        swap_sabun_morph(buf, sz);
    } else if (entry_id == RE2_ENTRY_ASSET_TAG) {
        /* AssetTagLut: Entry { u32 key : 29; u32 tag : 3; } (swapped bitfield in patch) */
        swap32_span(buf, sz, 0, sz / 4u);
    } else if (entry_id >= 0x1F95 && entry_id <= 0x1F9A && sz >= 0x3Eu) {
        /* Attract demo buffer (g_title_attract_demo_buf / g_gameloop_ctrl+0x48):
         * +0x00..+0x33 are byte fields (stage/room/cut/equip/pad/pl/inv_slots),
         * +0x34..end are u16/s16 (demo_max_frames, pos_x/y/z, rot_y, demo_inputs[900]). */
        swap16_span(buf, sz, 0x34u, (sz - 0x34u) / 2u);
    }
    g_asset_swaps++;
}

static int seen_u32(uint32_t *arr, uint32_t *cnt, uint32_t cap, uint32_t val)
{
    for (uint32_t i = 0; i < *cnt; i++) {
        if (arr[i] == val) return 1;
    }
    if (*cnt < cap) arr[(*cnt)++] = val;
    return 0;
}

/* Swap big-endian N64 TM3 3D model (headers, prim groups, Vtx s16s, F3DEX2
 * display lists, and material tex_idx/flags) in place before mdlutil_fixup_model_ptrs
 * relocates relative offsets to pointers. */
void pc_re2_swap_tm3_model(void *hdr_in)
{
    uint8_t *base = (uint8_t *)hdr_in;
    if (!base) return;
    uint16_t raw_ver, raw_flag;
    memcpy(&raw_ver, base + 0, 2);
    memcpy(&raw_flag, base + 2, 2);
    uint16_t ver = bswap16(raw_ver);
    if (raw_flag != 0 || ver < 0x100u || ver >= 0x200u)
        return;

    const size_t BIG = 0x1000000u; /* bounds handled by structure traversal */
    swap16_at(base, BIG, 0);
    swap16_at(base, BIG, 2);
    swap32_span(base, BIG, 4, 2); /* count, entries */
    int32_t count;
    uint32_t ent_off;
    memcpy(&count, base + 4, 4);
    memcpy(&ent_off, base + 8, 4);

    if (ver >= 0x12Du) {
        swap32_span(base, BIG, 12, 3); /* extra_ptr, tex_list, tex_count */
        uint32_t tex_off;
        int32_t tex_cnt;
        memcpy(&tex_off, base + 16, 4);
        memcpy(&tex_cnt, base + 20, 4);
        if (tex_off != 0 && tex_cnt > 0 && tex_cnt < 1024) {
            swap32_span(base, BIG, tex_off, (size_t)tex_cnt);
        }
    }

    uint32_t seen_vtx[512], seen_dl[512], seen_mat[512], seen_grp[512], seen_extra[512];
    uint32_t nv = 0, nd = 0, nm = 0, ng = 0, ne = 0;

    if (ent_off == 0 || count <= 0 || count > 256)
        return;

    for (int32_t i = 0; i < count; i++) {
        size_t eo = (size_t)ent_off + (size_t)i * 16u;
        swap32_span(base, BIG, eo, 4);
        int32_t pcnt;
        uint32_t grps[2];
        uint32_t extra_off;
        memcpy(&pcnt, base + eo + 0, 4);
        memcpy(&grps[0], base + eo + 4, 4);
        memcpy(&grps[1], base + eo + 8, 4);
        memcpy(&extra_off, base + eo + 12, 4);
        /* Skin/morph vertex group table (ver >= 0x140 MDL_VER_OBJ_EXTRA):
         * u32 grp_cnt; struct { u16 cnt, off; } grps[grp_cnt]; struct { u16 bi, vi; } pairs[]; */
        if (ver >= 0x140u && extra_off != 0 && !seen_u32(seen_extra, &ne, 512, extra_off)) {
            uint32_t grp_cnt = rd32be(base + extra_off);
            if (grp_cnt > 0 && grp_cnt < 16384u) {
                swap32_at(base, BIG, (size_t)extra_off);
                uint32_t max_end = 0;
                uint32_t sum_cnt = 0;
                for (uint32_t g = 0; g < grp_cnt; g++) {
                    size_t goff = (size_t)extra_off + 4u + (size_t)g * 4u;
                    swap16_span(base, BIG, goff, 2u);
                    uint16_t cnt16, off16;
                    memcpy(&cnt16, base + goff + 0, 2);
                    memcpy(&off16, base + goff + 2, 2);
                    sum_cnt += cnt16;
                    if (off16 < 32768u && (uint32_t)off16 + (uint32_t)cnt16 > max_end) {
                        max_end = (uint32_t)off16 + (uint32_t)cnt16;
                    }
                }
                uint32_t total_pairs = (max_end > sum_cnt) ? max_end : sum_cnt;
                if (total_pairs > 0 && total_pairs < 65536u) {
                    swap16_span(base, BIG, (size_t)extra_off + 4u + (size_t)grp_cnt * 4u,
                                (size_t)total_pairs * 2u);
                }
            }
        }
        if (pcnt <= 0 || pcnt > 256)
            continue;
        for (int g = 0; g < 2; g++) {
            uint32_t go = grps[g];
            if (go == 0 || seen_u32(seen_grp, &ng, 512, go))
                continue;
            for (int32_t j = 0; j < pcnt; j++) {
                size_t so = (size_t)go + (size_t)j * 16u;
                swap32_span(base, BIG, so, 3);      /* vtx_ptr, dl_ptr, mat_ptr */
                swap16_span(base, BIG, so + 12u, 2); /* u16 vtx_offset (+12), u16 vtx_count (+14) */
                uint32_t vp, dp, mp;
                uint16_t vcnt;
                memcpy(&vp, base + so + 0, 4);
                memcpy(&dp, base + so + 4, 4);
                memcpy(&mp, base + so + 8, 4);
                memcpy(&vcnt, base + so + 14, 2);

                /* Vtx[vcnt]: 6 x s16 (x,y,z,flag,s,t) + 4 x u8 (nx,ny,nz,a) */
                if (vp != 0 && vcnt > 0 && vcnt < 4096 && !seen_u32(seen_vtx, &nv, 512, vp)) {
                    for (uint32_t v = 0; v < vcnt; v++) {
                        swap16_span(base, BIG, (size_t)vp + (size_t)v * 16u, 6);
                    }
                }
                /* F3DEX2 Gfx DL: bswap32 each w0/w1 until G_ENDDL (0xDF......) */
                if (dp != 0 && !seen_u32(seen_dl, &nd, 512, dp)) {
                    for (uint32_t c = 0; c < 4096; c++) {
                        size_t co = (size_t)dp + (size_t)c * 8u;
                        uint32_t w0 = rd32be(base + co + 0);
                        uint32_t w1 = rd32be(base + co + 4);
                        memcpy(base + co + 0, &w0, 4);
                        memcpy(base + co + 4, &w1, 4);
                        if ((w0 >> 24) == 0xDFu)
                            break;
                    }
                }
                /* Material: 8 raw RGBA/env bytes + s32 tex_idx + u32 flags */
                if (mp != 0 && !seen_u32(seen_mat, &nm, 512, mp)) {
                    swap32_at(base, BIG, (size_t)mp + 8u);
                    swap32_at(base, BIG, (size_t)mp + 12u);
                }
            }
        }
    }
    g_asset_swaps++;
}

uint32_t pc_re2_asset_swap_count(void) { return g_asset_swaps; }
