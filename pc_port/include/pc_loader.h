/* pc_loader.h — RE2 N64 ROM-only loader for boot + ovl01 + 34 overlays.
 *
 * Resident Evil 2 N64 memory layout:
 *   boot  (entry 0): 0x80000480 (.text, .data @ 0x800115d0, .bss @ 0x800138a0)
 *   ovl01 (entry 1): 0x80018a80 (.rsp_gfx, .text1, .rsp_asp, .text2,
 *                                .data @ 0x800b68c0, .bss @ 0x80136da0)
 *   ovl03 (entry 3): 0x8015b030 (.data @ 0x80160410 — stays resident at native VA)
 *   ovl02, ovl04, ovl05, ovl07, ovl10, ovl11..38 (33 overlays):
 *     All 34 overlays compile natively into libmatched_game.a (zero symbol
 *     collisions). Each of these 33 overlays gets a dedicated non-overlapping
 *     .data guest VA slot in [0x80800000, 0x80820000) inside the 512 MiB KSEG0
 *     mirror. At boot, pc_loader inflates all blobs from the user's retail .z64,
 *     applies typed endian conversion + fnptr patching + internal overlay .data
 *     pointer relocation, and stores pristine snapshots. On every overlay load
 *     (mode_ovl_decompress / em_mgr_load_enemy_overlay), pc_loader refreshes
 *     that overlay's PC .data slot from its pristine snapshot!
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int32_t  entry_idx;     /* ROM overlay table index: 0=boot, 1=ovl01, 2..38=overlays */
    uint32_t rom_off;       /* ROM byte offset (0x1000 for boot, zlib stream for overlays) */
    uint32_t comp_size;     /* Compressed size in ROM (== raw_size for boot) */
    uint32_t raw_size;      /* Uncompressed blob size */
    uint32_t orig_vma;      /* Original N64 load VMA */
    uint32_t orig_data_va;  /* Original N64 .data VMA (0 if no .data, e.g. ovl24) */
    uint32_t data_size;     /* .data size in bytes */
    uint32_t pc_data_va;    /* PC guest VA where this blob's .data lives */
    uint32_t bss_va;        /* BSS start VA (boot & ovl01; 0 for overlays) */
    uint32_t bss_size;      /* BSS size in bytes */
    const char *name;
} pc_re2_blob_t;

typedef struct {
    uint32_t guest_va;
    int32_t  entry_idx;     /* 0=boot, 1=ovl01, 2..38=overlays */
    const char *name;
} pc_re2_fn_t;

typedef struct {
    uint32_t va;            /* Original N64 VA within the blob's .data section */
    uint32_t size;
    uint8_t  width;         /* 1=raw, 2=bswap16, 4=bswap32, 8=bswap64 */
    int8_t   entry_idx;     /* 0=boot, 1=ovl01, 2..38=overlays */
} pc_data_span_t;

typedef struct {
    uint32_t blobs_loaded;
    uint32_t data_bytes_loaded;
    uint32_t bss_bytes_zeroed;
    uint32_t fnptr_fixups;
    uint32_t data_reloc_fixups;
    uint32_t fnptr_unresolved;
} pc_loader_stats_t;

extern const char          pc_embedded_elf_sha256[];
extern const pc_re2_blob_t pc_re2_blobs[];
extern const unsigned int  pc_re2_blobs_count;
extern const pc_re2_fn_t   pc_re2_fns[];
extern const unsigned int  pc_re2_fns_count;
extern const pc_data_span_t g_pc_data_layout[];
extern const size_t         g_pc_data_layout_count;

/* Load & inflate boot, ovl01, and all 34 overlays from the retail .z64 ROM,
 * apply typed endian conversion, relocate internal overlay .data pointers,
 * patch guest fnptrs to <4 GiB host C functions, and cache pristine overlay
 * .data snapshots for reload refresh. Returns 0 on success. */
int pc_loader_init_from_rom(const uint8_t *rom, size_t rom_size,
                            pc_loader_stats_t *stats);

/* Refresh a specific overlay's PC .data slot from its pristine converted
 * snapshot (preserving N64 overlay-reload initialization semantics).
 * Returns uncompressed blob size (>0), or -1 if entry_idx not found. */
int32_t pc_loader_refresh_overlay_by_entry(int32_t entry_idx);

/* Look up overlay entry_idx by ROM offset (from RomSegmentDesc->rom_offset). */
int32_t pc_loader_find_entry_by_rom_off(uint32_t rom_off);

/* Guest-VA -> host fnptr lookup (for resident boot/ovl01 or specific entry_idx). */
void *pc_fnptr_lookup(uint32_t guest_va);
void *pc_fnptr_lookup_blob(uint32_t guest_va, int32_t entry_idx);
void *pc_fnptr_lookup_any(uint32_t guest_va);
uint32_t pc_fnptr_table_resolved(void);
uint32_t pc_fnptr_table_total(void);

#ifdef __cplusplus
}
#endif
