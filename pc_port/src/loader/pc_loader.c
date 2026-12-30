/* pc_loader.c — RE2 N64 ROM-only loader for boot + ovl01 + all 34 overlays.
 *
 * Inflates ovl01 and all 34 code overlays directly from the user's retail .z64
 * using the compiled retail zlib 1.0.4 inflate engine (zero host libz dependency,
 * identical on Linux and Win64!). Applies compiler-verified typed endian spans
 * from pc_data_layout_table.c, relocates internal overlay .data pointers into
 * each overlay's dedicated PC guest VA slot (0x80800000+), patches 4-byte guest
 * function pointers to <4 GiB host C function addresses, and caches pristine
 * overlay .data snapshots so overlay reloads restore exact N64 initial state.
 */
#define _GNU_SOURCE
#include "pc_loader.h"
#include "pc_guestmem.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

/* Use our compiled retail zlib 1.0.4 directly (from decomp/src/boot/zlib/) */
#define MAX_WBITS 14
#include "zlib.h"

static void *loader_zalloc(void *opaque, unsigned int items, unsigned int size)
{
    (void)opaque;
    return calloc((size_t)items, (size_t)size);
}

static void loader_zfree(void *opaque, void *addr)
{
    (void)opaque;
    free(addr);
}

static int inflate_re2_blob(const uint8_t *src, size_t comp_size,
                            uint8_t *dst, size_t raw_size)
{
    z_stream strm;
    static const int wbits_try[2] = { 14, -14 };
    for (int t = 0; t < 2; t++) {
        memset(&strm, 0, sizeof(strm));
        strm.zalloc = loader_zalloc;
        strm.zfree = loader_zfree;
        strm.next_in = (Bytef *)src;
        strm.avail_in = (uInt)comp_size;
        strm.next_out = (Bytef *)dst;
        strm.avail_out = (uInt)raw_size;
        int rc = inflateInit2_(&strm, wbits_try[t], ZLIB_VERSION, (int)sizeof(z_stream));
        if (rc != Z_OK)
            continue;
        rc = inflate(&strm, Z_FINISH);
        unsigned long got = strm.total_out;
        inflateEnd(&strm);
        if (got == (unsigned long)raw_size)
            return 0;
    }
    return -1;
}

/* ---------------- Host symbol table reader (ELF64 Linux / PE-COFF Win64) - */
typedef struct {
    const char *name;
    uintptr_t addr;
} hostsym_t;

static int cmp_hostsym(const void *a, const void *b)
{
    return strcmp(((const hostsym_t *)a)->name, ((const hostsym_t *)b)->name);
}

static uintptr_t hostsym_lookup(const hostsym_t *t, uint32_t n, const char *name)
{
    uint32_t lo = 0, hi = n;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        int c = strcmp(name, t[m].name);
        if (c == 0) return t[m].addr;
        if (c < 0) hi = m;
        else lo = m + 1;
    }
    return 0;
}

static hostsym_t *read_host_syms(uint32_t *out_n)
{
    *out_n = 0;
#ifdef _WIN32
    char exepath[1024];
    DWORD plen = GetModuleFileNameA(NULL, exepath, sizeof(exepath));
    if (!plen || plen >= sizeof(exepath)) return NULL;
    FILE *f = fopen(exepath, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *img = (uint8_t *)malloc((size_t)sz);
    if (!img || fread(img, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); free(img); return NULL; }
    fclose(f);
    if (sz < 64 || memcmp(img, "MZ", 2) != 0) { free(img); return NULL; }
    uint32_t peoff;
    memcpy(&peoff, img + 0x3C, 4);
    if ((long)peoff + 24 > sz || memcmp(img + peoff, "PE\0\0", 4) != 0) { free(img); return NULL; }
    const uint8_t *coff = img + peoff + 4;
    uint16_t nsects, optsize;
    uint32_t symoff, nsyms;
    memcpy(&nsects, coff + 2, 2);
    memcpy(&symoff, coff + 8, 4);
    memcpy(&nsyms, coff + 12, 4);
    memcpy(&optsize, coff + 16, 2);
    const uint8_t *opt = coff + 20;
    const uint8_t *sec_hdrs = opt + optsize;
    uint64_t imgbase = (uint64_t)(uintptr_t)GetModuleHandleA(NULL);
    if (!symoff || !nsyms || (long)(symoff + (size_t)nsyms * 18) > sz) { free(img); return NULL; }
    const char *strtab = (const char *)img + symoff + (size_t)nsyms * 18;
    hostsym_t *tab = NULL;
    uint32_t n = 0, cap = 0;
    for (uint32_t k = 0; k < nsyms; ) {
        const uint8_t *s = img + symoff + (size_t)k * 18;
        uint32_t nameoff32, value;
        int16_t sected;
        uint8_t sclass = s[16], naux = s[17];
        memcpy(&value, s + 8, 4);
        memcpy(&sected, s + 12, 2);
        const char *name = NULL;
        memcpy(&nameoff32, s, 4);
        if (nameoff32 == 0) {
            uint32_t stoff;
            memcpy(&stoff, s + 4, 4);
            name = strtab + stoff;
        } else {
            char *short_nm = (char *)malloc(9);
            if (short_nm) { memcpy(short_nm, s, 8); short_nm[8] = '\0'; }
            name = short_nm;
        }
        if (sclass == 2 && sected >= 1 && sected <= (int16_t)nsects && name && name[0]) {
            uint32_t sec_rva = 0;
            memcpy(&sec_rva, sec_hdrs + (size_t)(sected - 1) * 40u + 12u, 4);
            if (n == cap) { cap = cap ? cap * 2 : 4096; tab = (hostsym_t *)realloc(tab, cap * sizeof(*tab)); }
            tab[n].name = name;
            tab[n].addr = (uintptr_t)(imgbase + (uint64_t)sec_rva + (uint64_t)value);
            n++;
        }
        k += 1u + naux;
    }
    if (tab) qsort(tab, n, sizeof(*tab), cmp_hostsym);
    *out_n = n;
    return tab;
#else
    FILE *f = fopen("/proc/self/exe", "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *img = (uint8_t *)malloc((size_t)sz);
    if (!img || fread(img, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); free(img); return NULL; }
    fclose(f);
    if (sz < 64 || memcmp(img, "\177ELF\002\001", 6) != 0) { free(img); return NULL; }
    uint64_t shoff;
    memcpy(&shoff, img + 40, 8);
    uint16_t shentsize, shnum;
    memcpy(&shentsize, img + 58, 2);
    memcpy(&shnum, img + 60, 2);
    hostsym_t *tab = NULL;
    uint32_t n = 0, cap = 0;
    for (int i = 0; i < shnum; i++) {
        const uint8_t *p = img + shoff + (size_t)i * shentsize;
        uint32_t type, link;
        uint64_t off, size, entsize;
        memcpy(&type, p + 4, 4);
        memcpy(&off, p + 24, 8);
        memcpy(&size, p + 32, 8);
        memcpy(&link, p + 40, 4);
        memcpy(&entsize, p + 56, 8);
        if (type != 2 || entsize == 0) continue;
        const uint8_t *sp = img + shoff + (size_t)link * shentsize;
        uint64_t stroff;
        memcpy(&stroff, sp + 24, 8);
        const char *str = (const char *)img + stroff;
        uint64_t cnt = size / entsize;
        for (uint64_t k = 0; k < cnt; k++) {
            const uint8_t *s = img + off + k * entsize;
            uint32_t nameoff;
            uint8_t info;
            uint16_t shndx;
            uint64_t value;
            memcpy(&nameoff, s, 4);
            info = s[4];
            memcpy(&shndx, s + 6, 2);
            memcpy(&value, s + 8, 8);
            if (nameoff == 0 || value == 0) continue;
            if (shndx == 0 || shndx == 0xFFF1u) continue;
            int bind = info >> 4;
            if (bind != 1 && bind != 2) continue;
            if (n == cap) { cap = cap ? cap * 2 : 4096; tab = (hostsym_t *)realloc(tab, cap * sizeof(*tab)); }
            tab[n].name = str + nameoff;
            tab[n].addr = (uintptr_t)value;
            n++;
        }
        break;
    }
    if (tab) qsort(tab, n, sizeof(*tab), cmp_hostsym);
    *out_n = n;
    return tab;
#endif
}

/* ---------------- Per-blob fnptr tables & pristine .data snapshots ------- */
#define MAX_ENTRY_IDX 40

typedef struct {
    uint32_t va;
    uintptr_t host;
} fnrow_t;

static fnrow_t  *g_fnrows[MAX_ENTRY_IDX];
static uint32_t  g_fncount[MAX_ENTRY_IDX];
static uint32_t  g_fn_resolved;
static uint32_t  g_fn_total;

static uint8_t  *g_ovl_snapshots[MAX_ENTRY_IDX];
static uint32_t  g_ovl_snap_sizes[MAX_ENTRY_IDX];

static int cmp_fnrow(const void *a, const void *b)
{
    uint32_t x = ((const fnrow_t *)a)->va, y = ((const fnrow_t *)b)->va;
    return (x > y) - (x < y);
}

static void *fnrow_bsearch(const fnrow_t *rows, uint32_t cnt, uint32_t guest_va)
{
    uint32_t lo = 0, hi = cnt;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        if (rows[m].va == guest_va) return (void *)rows[m].host;
        if (rows[m].va < guest_va) lo = m + 1;
        else hi = m;
    }
    return NULL;
}

void *pc_fnptr_lookup_blob(uint32_t guest_va, int32_t entry_idx)
{
    if (guest_va < 0x80018a80u)
        return fnrow_bsearch(g_fnrows[0], g_fncount[0], guest_va);
    if (guest_va < 0x8015b030u)
        return fnrow_bsearch(g_fnrows[1], g_fncount[1], guest_va);
    if (entry_idx >= 0 && entry_idx < MAX_ENTRY_IDX) {
        void *h = fnrow_bsearch(g_fnrows[entry_idx], g_fncount[entry_idx], guest_va);
        if (h) return h;
    }
    return fnrow_bsearch(g_fnrows[1], g_fncount[1], guest_va);
}

void *pc_fnptr_lookup(uint32_t guest_va)
{
    return pc_fnptr_lookup_blob(guest_va, 1);
}

void *pc_fnptr_lookup_any(uint32_t guest_va)
{
    if (guest_va < 0x80018a80u)
        return fnrow_bsearch(g_fnrows[0], g_fncount[0], guest_va);
    if (guest_va < 0x8015b030u)
        return fnrow_bsearch(g_fnrows[1], g_fncount[1], guest_va);
    /* Check resident ovl03 (title_main @ 0x8015b030) first, then all overlays. */
    void *h = fnrow_bsearch(g_fnrows[3], g_fncount[3], guest_va);
    if (h) return h;
    for (int32_t i = 2; i < MAX_ENTRY_IDX; i++) {
        if (i == 3 || g_fncount[i] == 0) continue;
        h = fnrow_bsearch(g_fnrows[i], g_fncount[i], guest_va);
        if (h) return h;
    }
    return NULL;
}

uint32_t pc_fnptr_table_resolved(void) { return g_fn_resolved; }
uint32_t pc_fnptr_table_total(void)    { return g_fn_total; }

/* ---------------- Typed endian conversion & fixups ----------------------- */
static void convert_blob_data(const pc_re2_blob_t *b, const uint8_t *src, uint8_t *dst,
                              pc_loader_stats_t *stats)
{
    size_t sec_sz = b->data_size;
    uint32_t sec_va = b->orig_data_va;
    int32_t eid = b->entry_idx;
    int32_t data_delta = (int32_t)(b->pc_data_va - b->orig_data_va);
    size_t covered = 0;

    memcpy(dst, src, sec_sz);
    for (size_t s = 0; s < g_pc_data_layout_count; s++) {
        if (g_pc_data_layout[s].entry_idx != eid)
            continue;
        uint32_t sva = g_pc_data_layout[s].va;
        uint32_t ssz = g_pc_data_layout[s].size;
        uint8_t  w   = g_pc_data_layout[s].width;
        if (sva < sec_va || (uint64_t)sva + ssz > (uint64_t)sec_va + sec_sz)
            continue;
        size_t off = (size_t)(sva - sec_va);
        covered += ssz;
        if (w == 1) {
            memcpy(dst + off, src + off, ssz);
        } else if (w == 2) {
            for (size_t k = 0; k + 2 <= ssz; k += 2) {
                uint16_t v;
                memcpy(&v, src + off + k, 2);
                v = __builtin_bswap16(v);
                memcpy(dst + off + k, &v, 2);
            }
        } else if (w == 4) {
            for (size_t k = 0; k + 4 <= ssz; k += 4) {
                uint32_t v;
                memcpy(&v, src + off + k, 4);
                v = __builtin_bswap32(v);

                /* 1. Relocate internal overlay .data pointers when pc_data_va != orig_data_va */
                if (data_delta != 0 && v >= sec_va && v < sec_va + sec_sz) {
                    v = (uint32_t)((int32_t)v + data_delta);
                    if (stats) stats->data_reloc_fixups++;
                }
                /* 2. Patch 4-byte guest function pointers -> <4 GiB host C function pointers.
                 * Note: skip k_fmvrsp_*_task_tpl OSTask ucode pointers (0x80133150..0x80133290)
                 * and k_rom_overlay_table (0x80012150..0x80012590) which hold N64 VMAs! */
                else if (v >= 0x80000480u && v < 0x801899f0u) {
                    uint32_t cur_va = sec_va + (uint32_t)(off + k);
                    int skip_fn = 0;
                    if (eid == 0 && cur_va >= 0x80012150u && cur_va < 0x80012600u)
                        skip_fn = 1; /* k_rom_overlay_table */
                    if (eid == 1 && cur_va >= 0x80133150u && cur_va < 0x80133290u)
                        skip_fn = 1; /* k_fmvrsp_*_task_tpl OSTask structs */
                    if (eid == 1 && cur_va >= 0x8010b2e0u && cur_va < 0x8010b330u)
                        skip_fn = 1; /* k_task_mode_ovl_table patched explicitly below! */
                    if (!skip_fn) {
                        void *host_fn = pc_fnptr_lookup_blob(v, eid);
                        if (host_fn) {
                            v = (uint32_t)(uintptr_t)host_fn;
                            if (stats) stats->fnptr_fixups++;
                        }
                    }
                }
                memcpy(dst + off + k, &v, 4);
            }
        } else if (w == 8) {
            for (size_t k = 0; k + 8 <= ssz; k += 8) {
                uint64_t v;
                memcpy(&v, src + off + k, 8);
                v = __builtin_bswap64(v);
                memcpy(dst + off + k, &v, 8);
            }
        }
    }
    if (covered != sec_sz) {
        fprintf(stderr, "[pc_loader] WARN: typed layout covered %zu / %zu B of %s\n",
                covered, sec_sz, b->name);
    }
}

/* Explicitly patch k_task_mode_ovl_table[0..8] @ 0x8010b2e0 in ovl01_data
 * using each entry's seg_id so ovl04 and ovl10 (both @ 0x8017b410) resolve unambiguously! */
static void patch_mode_ovl_table(const hostsym_t *hsyms, uint32_t nhsyms, pc_loader_stats_t *stats)
{
    typedef struct {
        uint8_t  seg_id;
        uint8_t  pad[3];
        uint32_t fn_va;
    } ModeEntry;
    static const struct { uint8_t seg_id; const char *sym; } k_mode_map[] = {
        { 2,  "mpeg_play_movie"     },
        { 3,  "title_main"          },
        { 4,  "saveui_main"         },
        { 5,  "optui_main"          },
        { 6,  "gameloop_main_entry" },
        { 7,  "ending_main"         },
        { 8,  "prologue_main_entry" },
        { 9,  "statcore_main_entry" },
        { 10, "gameover_main"       },
    };
    ModeEntry *tbl = (ModeEntry *)pc_guest_ptr(0x8010b2e0u);
    for (int i = 0; i < 9; i++) {
        uint8_t seg = tbl[i].seg_id;
        /* Note: ModeEntry +0 is u8 seg_id; because the span was width=4 swapped
         * if not marked width=1, check both byte 0 and byte 3! */
        uint32_t raw_w0;
        memcpy(&raw_w0, &tbl[i], 4);
        if (seg == 0 && (raw_w0 >> 24) != 0) {
            /* Span was bswap32'd: restore byte 0 = seg_id! */
            seg = (uint8_t)(raw_w0 >> 24);
            tbl[i].seg_id = seg;
            tbl[i].pad[0] = tbl[i].pad[1] = tbl[i].pad[2] = 0;
        }
        uintptr_t target = 0;
        for (size_t k = 0; k < sizeof(k_mode_map) / sizeof(k_mode_map[0]); k++) {
            if (k_mode_map[k].seg_id == seg) {
                target = hostsym_lookup(hsyms, nhsyms, k_mode_map[k].sym);
                break;
            }
        }
        if (!target && tbl[i].fn_va >= 0x80018a80u && tbl[i].fn_va < 0x8015b030u) {
            void *h = pc_fnptr_lookup_blob(tbl[i].fn_va, 1);
            if (h) target = (uintptr_t)h;
        }
        if (target) {
            tbl[i].fn_va = (uint32_t)target;
            if (stats) stats->fnptr_fixups++;
        }
    }
}

int pc_loader_init_from_rom(const uint8_t *rom, size_t rom_size,
                            pc_loader_stats_t *stats)
{
    if (stats) memset(stats, 0, sizeof(*stats));
    if (!rom || rom_size < 0x100000u) {
        fprintf(stderr, "[pc_loader] invalid ROM buffer (size=%zu)\n", rom_size);
        return -1;
    }

    /* 1. Read host binary symbol table & build per-blob fnptr lookup tables */
    uint32_t nhsyms = 0;
    hostsym_t *hsyms = read_host_syms(&nhsyms);
    if (!hsyms || nhsyms == 0) {
        fprintf(stderr, "[pc_loader] FATAL: failed to read host symbol table\n");
        return -1;
    }

    uint32_t cnts[MAX_ENTRY_IDX] = {0};
    for (unsigned i = 0; i < pc_re2_fns_count; i++) {
        int eid = pc_re2_fns[i].entry_idx;
        if (eid >= 0 && eid < MAX_ENTRY_IDX) cnts[eid]++;
    }
    for (int e = 0; e < MAX_ENTRY_IDX; e++) {
        if (cnts[e] > 0)
            g_fnrows[e] = (fnrow_t *)calloc(cnts[e], sizeof(fnrow_t));
        g_fncount[e] = 0;
    }
    g_fn_total = pc_re2_fns_count;
    g_fn_resolved = 0;
    for (unsigned i = 0; i < pc_re2_fns_count; i++) {
        int eid = pc_re2_fns[i].entry_idx;
        if (eid < 0 || eid >= MAX_ENTRY_IDX) continue;
        uintptr_t addr = hostsym_lookup(hsyms, nhsyms, pc_re2_fns[i].name);
        if (addr != 0) {
            uint32_t k = g_fncount[eid]++;
            g_fnrows[eid][k].va = pc_re2_fns[i].guest_va;
            g_fnrows[eid][k].host = addr;
            g_fn_resolved++;
        } else if (stats) {
            stats->fnptr_unresolved++;
        }
    }
    for (int e = 0; e < MAX_ENTRY_IDX; e++) {
        if (g_fncount[e] > 1)
            qsort(g_fnrows[e], g_fncount[e], sizeof(fnrow_t), cmp_fnrow);
    }

    /* 2. Inflate & load every blob (boot, ovl01, ovl02..ovl38) */
    for (unsigned i = 0; i < pc_re2_blobs_count; i++) {
        const pc_re2_blob_t *b = &pc_re2_blobs[i];
        if ((uint64_t)b->rom_off + b->comp_size > rom_size) {
            fprintf(stderr, "[pc_loader] ROM too small for %s\n", b->name);
            return -1;
        }
        uint8_t *raw = (uint8_t *)malloc(b->raw_size);
        if (!raw) return -1;

        if (b->comp_size == b->raw_size) {
            memcpy(raw, rom + b->rom_off, b->raw_size);
        } else {
            if (inflate_re2_blob(rom + b->rom_off, b->comp_size, raw, b->raw_size) != 0) {
                fprintf(stderr, "[pc_loader] FATAL: failed to inflate %s (rom=0x%x comp=0x%x raw=0x%x)\n",
                        b->name, b->rom_off, b->comp_size, b->raw_size);
                free(raw);
                return -1;
            }
        }

        /* For boot and ovl01, mirror .text/RSP microcode into native N64 VA in
         * 32-bit word-swapped order (matching RT64's Mupen64Plus RDRAM layout so
         * RT64 hashes S2DEX2 2.06 @0x8001b740 and F3DEX2.Rej 2.06 @0x8001f7c0!). */
        if (b->entry_idx == 0 || b->entry_idx == 1) {
            uint32_t text_sz = b->orig_data_va ? (b->orig_data_va - b->orig_vma) : b->raw_size;
            uint8_t *tdst = (uint8_t *)pc_guest_ptr(b->orig_vma);
            memcpy(tdst, raw, text_sz);
            for (uint32_t k = 0; k + 4u <= text_sz; k += 4u) {
                uint32_t w;
                memcpy(&w, tdst + k, 4);
                w = __builtin_bswap32(w);
                memcpy(tdst + k, &w, 4);
            }
        }

        /* Convert & load .data into pc_data_va */
        if (b->data_size > 0 && b->pc_data_va != 0) {
            uint32_t data_off = b->orig_data_va - b->orig_vma;
            uint8_t *dst = (uint8_t *)pc_guest_ptr(b->pc_data_va);
            convert_blob_data(b, raw + data_off, dst, stats);
            if (stats) stats->data_bytes_loaded += b->data_size;

            /* Cache pristine snapshot for overlays (entry_idx >= 2) */
            if (b->entry_idx >= 2 && b->entry_idx < MAX_ENTRY_IDX) {
                g_ovl_snapshots[b->entry_idx] = (uint8_t *)malloc(b->data_size);
                if (g_ovl_snapshots[b->entry_idx]) {
                    memcpy(g_ovl_snapshots[b->entry_idx], dst, b->data_size);
                    g_ovl_snap_sizes[b->entry_idx] = b->data_size;
                }
            }
        }

        /* Zero BSS for boot and ovl01 */
        if (b->bss_size > 0 && b->bss_va != 0) {
            memset(pc_guest_ptr(b->bss_va), 0, b->bss_size);
            if (stats) stats->bss_bytes_zeroed += b->bss_size;
        }

        free(raw);
        if (stats) stats->blobs_loaded++;
    }

    /* 3. Patch k_task_mode_ovl_table[0..8] explicitly */
    patch_mode_ovl_table(hsyms, nhsyms, stats);

    fprintf(stderr, "[pc_loader] loaded %u blobs, %u B data, %u B bss, "
                    "%u/%u fns resolved, %u fnptr fixups, %u ovl data relocs\n",
            stats ? stats->blobs_loaded : 0u,
            stats ? stats->data_bytes_loaded : 0u,
            stats ? stats->bss_bytes_zeroed : 0u,
            g_fn_resolved, g_fn_total,
            stats ? stats->fnptr_fixups : 0u,
            stats ? stats->data_reloc_fixups : 0u);
    return 0;
}

int32_t pc_loader_refresh_overlay_by_entry(int32_t entry_idx)
{
    for (unsigned i = 0; i < pc_re2_blobs_count; i++) {
        const pc_re2_blob_t *b = &pc_re2_blobs[i];
        if (b->entry_idx == entry_idx) {
            if (entry_idx >= 2 && entry_idx < MAX_ENTRY_IDX &&
                g_ovl_snapshots[entry_idx] && b->pc_data_va != 0) {
                memcpy(pc_guest_ptr(b->pc_data_va), g_ovl_snapshots[entry_idx],
                       g_ovl_snap_sizes[entry_idx]);
            }
            return (int32_t)b->raw_size;
        }
    }
    return -1;
}

int32_t pc_loader_find_entry_by_rom_off(uint32_t rom_off)
{
    uint32_t phys = rom_off & 0x0FFFFFFFu;
    for (unsigned i = 0; i < pc_re2_blobs_count; i++) {
        if ((pc_re2_blobs[i].rom_off & 0x0FFFFFFFu) == phys)
            return pc_re2_blobs[i].entry_idx;
    }
    return -1;
}
