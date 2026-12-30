# `decomp/` — 100% Byte-Exact N64 C Decompilation

This directory contains the complete byte-exact matching C decompilation of the
USA Rev A N64 ROM of *Resident Evil 2* (`NREE`, `67,108,864 B`,
`MD5: 1add2c0217662b307cdfd876b35fbf7a`):

- **4,004 / 4,004** C functions (`100.00%`) matched byte-for-byte across `boot`, `ovl01` (resident game engine + MusyX + speech player + IJG JPEG), and `ovl02..38` (34 code overlays, linked for both overlay slots where applicable)
- **313** consolidated, semantically organized C translation units (`1,257,872 B` `.text` + `14,631 B` `.rodata`)
- **4 authentic retail compilers** (`decomp/config/tu_map.json`):
  1. **GCC 2.8.1 (`gcc2.8.1pm`, `-O2 -mips2 -msplit-addresses`, `asn64`)**: `gcc281_o2_nofix4300_asn64` (122 TUs), `gcc281_o2_asn64` (87 TUs), `gcc281_o2_uchar_asn64` (1 TU) — resident engine, game logic, all 34 code overlays, MusyX audio (`178/178 = 100%`), IJG JPEG, and `boot` app/zlib.
  2. **KMC GCC 2.7.2 (`kmc`)**: `kmc_o3_libultra` (69 TUs), `kmc_o3_libultra_as` (14 TUs), `kmc_o2_asn64` (13 TUs), `kmc_o2_schar_asn64` (2 TUs), `kmc_o2_r4k_g32_asn64` (1 TU) — Nintendo SDK `libgultra_rom.a` and audio/codec routines.
  3. **Pre-July-11-1997 GCC 2.8.x + `binutils-2.8.1` (`gcc280_pre97_libgcc`)**: 3 TUs (`src/boot/libgcc/{udivdi3,divdi3,umoddi3}.c`) — upstream FSF `libgcc2.c` 64-bit integer helpers (`__udivdi3`, `__divdi3`, `__umoddi3`), reproducible from [`../tools/compiler_patches/gcc280_pre97/BUILD.md`](../tools/compiler_patches/gcc280_pre97/BUILD.md).
  4. **SGI IDO 5.3 (`ido53_o2_mul`)**: 1 TU (`src/boot/libultra/`).
- **Strict Pure-C hygiene**: `0` failures under `python3 tools/asm_hygiene_check.py --strict src`, with narrow, documented owner rulings for hardware `sqrt.s`/`abs.s` (`K1-I`, `include/re2_fpu_intrinsics.h`), `leointerrupt.c` MMIO polling (`K4-L`), upstream `libgcc2.c` `umul_ppmm` (`K1-L`), and retail debug-assert `break` traps (`K1-B`, `include/re2_debug.h`).
- **Full Waves 0–4 cleanup & LP64 readiness**: `0` unnamed functions/globals/TUs, `0` `Unk*`/`unk*`/`argN`/`temp_*`/`var_*` artifacts, `0` untyped pointer offsets, `0/3,663` raw switch cases, `0` in-function magic constants, `0` Wave 4A/4B/4C ABI issues, and `158 / 158` non-upstream TUs passing host 64-bit GCC `-fsyntax-only -Werror`.
- **Zero copyrighted retail bytes in git**: IPL3, RSP microcode, compressed overlays, data tables, and the 45 hand-written MIPS ASM / RSP microcode functions (`12,928 B`, cataloged in `config/hard_functions.json`) are extracted at build time from the user's retail `.z64`.

## Commands

```bash
make extract                      # Extract segments, assets, and residual ASM stubs from retail .z64
make -j8 verify                   # Build all 313 C TUs + link 64 ELFs + pack 64 MiB ROM + verify 0 diff
make hygiene                      # Run strict Pure-C hygiene gate across all 313 TUs
python3 tools/check_all_dw.py     # Confirm 0 instruction diffs across every TU
python3 tools/progress_report.py  # Print matched C function & byte breakdown
python3 tools/naming_status.py    # Audit naming, struct, switch, and hygiene counters
python3 tools/audit_wave4_abi.py  # Audit cross-TU ABI, global/struct pointer cells (LP64)
```

## Directory Layout

| Path | Description |
|---|---|
| `src/boot/` | `app/` (5 TUs: entry, ROM archive, zlib stream/alloc), `libultra/` (109 TUs), `zlib/` (7 TUs), `libgcc/` (3 TUs) |
| `src/engine/` | 12 N64/Factor 5 engine TUs (tasks, GTE/matrix math, 2D primitives, camera, JPEG wrapper, pad ring) |
| `src/audio/` | 4 audio/speech/GSM TUs + `musyx/` (21 MusyX synth/seq/driver TUs) |
| `src/libjpeg/` | 15 IJG `libjpeg` decoder TUs |
| `src/fmv/` | 10 MPEG-2 FMV decoder TUs (`ovl02`) |
| `src/menus/` | 11 menu overlay TUs: `title/` (`ovl03`), `save/` (`ovl04`), `options/` (`ovl05`), `ending/` (`ovl07`), `gameover/` (`ovl10`) |
| `src/game/` | 68 core gameplay TUs: `sys/` (17), `world/` (17), `ui/` (10), `esp/` (7), `weapons/` (7), `player/` (5), `partners/` (3), `scd/` (2) |
| `src/enemies/` | 46 enemy AI overlay TUs (`ovl11`–`ovl38`: `zombie/`, `licker/`, `licker_lab/`, `alligator/`, `spider/`, `g_embryo/`, `super_tyrant/`, `birkin_g4/`, `g5_tentacle/`, plus 19 single-file enemy modules) |
| `include/` | Shared C89 headers (`types.h` with LP64 `RE2_PTR_CELL` macros, `re2_types.h`, `re2_constants.h`, `re2_enums.h`, `musyx_types.h`, `libultra_os.h`, `re2_fpu_intrinsics.h`, `re2_debug.h`) |
| `linker/` | Per-segment linker scripts (`seg_*.ld`) and `symbol_addrs.ld` (`PROVIDE(...)`) |
| `config/` | Pure-metadata build manifests (`segments.json`, `functions.json`, `tu_map.json`, `hard_functions.json`, `rom_extract_manifest.json`, `naming_progress.json`) |
| `tools/` | `extract_assets.py`, `pack_rom.py`, `z104_compress.c`, vendored `zlib104/`, `gen_build.py`, `sn64_cc_wrap.py`, `asm_hygiene_check.py`, `check_all_dw.py`, `naming_status.py`, `audit_wave4_abi.py`, `verify_tu_edit.py`, `progress_report.py`, `matching_kit/` |
| `docs/` | `MATCHING_TRICKS.md` (GCC 2.8.1 / 2.95.1 / KMC Pure-C matching levers incl. RE2-1..RE2-5), `OVERLAY_MAP.md` (load slots & dual-slot enemy overlay architecture), `POST_MATCH_CLEANUP_PLAYBOOK.md` (Waves 0–4 post-100%-matching cleanup pipeline for N64 decomps) |
| `extracted/`, `build/` | *(gitignored)* Populated at build time from the user's retail `.z64` |
