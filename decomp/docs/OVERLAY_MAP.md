# Resident Evil 2 (USA, Rev A, N64) — Overlay & Segment Architecture

This document maps the ROM code segments, overlay load slots, dual-slot enemy
relocation architecture, and compiler profiles verified in `n64-re2-decomp`.

## Memory & Load-Slot Overview

| Blob | Load VMA | Uncompressed Size | Code Fns | Role / Subsystem |
|---|---:|---:|---:|---|
| `boot` | `0x80000480` | `78,880 B` | 242 | Bootloader, `libultra` 2.0J, `zlib 1.0.4` (`-DMAX_WBITS=14`), `libgcc.a` (`__udivdi3`, `__divdi3`, `__umoddi3`), z104 overlay/asset loader (`func_80001180`) |
| `ovl01` | `0x80018a80` | `1,172,240 B` | 2,019 | Resident core game engine, Angel Studios / Factor 5 N64 runtime, IJG JPEG background decoder, MusyX audio engine, RSP microcode (`rsp_g3d`, `rsp_asp`), plus folded PS1 overlays 6/8/9 |
| `ovl03` | `0x8015b030` | `27,840 B` | 43 | Title / Prologue / Attract Demo (`PDEM_DAT`, mode table `D_8010b2e0[1]`) |
| `ovl07` | `0x8016e880` | `15,104 B` | 22 | Special / Ending room sound & sequence overlay (`ROOM800_SND_LD`, mode table `D_8010b2e0[6]`; shares Slot 1 VMA `0x8016e880`) |
| `ovl02` | `0x8017b410` | `49,312 B` | 113 | MPEG-2 / FMV video decoder + 4 hand-written RSP IDCT microcode blocks (entry `0x80180cd0`, mode table `D_8010b2e0[0]`) |
| `ovl04` | `0x8017b410` | `58,848 B` | 29 | Save / Load / Controller Pak UI (entry `0x8017b410`, mode table `D_8010b2e0[2]`) |
| `ovl05` | `0x8017b410` | `20,992 B` | 20 | Options / Configuration screen (`CONF_LD`, entry `0x8017b4a4`, mode table `D_8010b2e0[4]`) |
| `ovl10` | `0x8017b410` | `13,568 B` | 26 | End / Mode UI overlay (entry `0x8017b410`, mode table `D_8010b2e0[3]`) |
| `ovl11`–`ovl38` | `0x80161cf0` (Slot 0) / `0x8016e880` (Slot 1) | `464`–`52,112 B` | 1,531 | 28 dual-slot Enemy / Entity AI overlays (see table below) |

> **Why are `ovl06`, `ovl08`, `ovl09` absent as separate blobs?**
> In `ovl01`'s mode dispatch table `D_8010b2e0` (`src/matching/ovl01/game/ovl01_mod_143.c`),
> entries 6, 8, and 9 point directly into resident `ovl01` functions (`0x800995fc`, `0x8009c370`, `0x8008b794`),
> showing those PS1 overlays were linked statically into `ovl01` on N64.

---

## Dual-Slot Enemy Overlay Architecture (`ovl11`–`ovl38`)

Resident Evil 2 N64 can keep **two enemy overlays loaded simultaneously**:
- **Slot 0 (`0x80161cf0`)**: Decompressed directly from ROM table entries `11..38` via `func_8003287c` (`src/matching/ovl01/game/ovl01_mod_093.c`).
- **Slot 1 (`0x8016e880`)**: Decompresses the exact same `ovl11..ovl38` binary into `0x8016e880`, then applies a compact word-delta relocation patch from ROM table entries `39..66` (`reloc_entries` in `config/segments.json`, generated automatically during `make` as `ovlXX_slot2.bin` diffs).

Enemy IDs `0x10..0x3F` map to overlay indices via `D_800eb264[0][em_id - 0x10]` (Slot 0) and `D_800eb264[1][em_id - 0x10]` (Slot 1 relocation patch). Enemy IDs `0x10..0x1F` all share `ovl11` (Zombies), and `0x39` aliases `0x2E` (`ovl26`).

| Overlay | Enemy ID (`em_id`) | Slot 0 Entry | Slot 1 Reloc Entry | Uncompressed Size | Code Fns |
|---|---:|---:|---:|---:|---:|
| `ovl11` | `0x10`–`0x1F` (Zombies) | 11 | 39 | `52,112 B` | 80 |
| `ovl12` | `0x20` | 12 | 40 | `21,216 B` | 99 |
| `ovl13` | `0x21` | 13 | 41 | `18,960 B` | 68 |
| `ovl14` | `0x22` | 14 | 42 | `28,800 B` | 73 |
| `ovl15` | `0x23` | 15 | 43 | `18,048 B` | 60 |
| `ovl16` | `0x24` | 16 | 44 | `22,624 B` | 59 |
| `ovl17` | `0x25` | 17 | 45 | `25,440 B` | 104 |
| `ovl18` | `0x26` | 18 | 46 | `4,256 B` | 24 |
| `ovl19` | `0x27` | 19 | 47 | `14,432 B` | 30 |
| `ovl20` | `0x28` | 20 | 48 | `26,096 B` | 47 |
| `ovl21` | `0x29` | 21 | 49 | `7,728 B` | 27 |
| `ovl22` | `0x2A` | 22 | 50 | `19,504 B` | 72 |
| `ovl23` | `0x2B` | 23 | 51 | `18,880 B` | 59 |
| `ovl24` | `0x2C` | 24 | 52 | `464 B` | 4 |
| `ovl25` | `0x2D` | 25 | 53 | `5,200 B` | 32 |
| `ovl26` | `0x2E` (and `0x39`) | 26 | 54 | `22,288 B` | 94 |
| `ovl27` | `0x2F` | 27 | 55 | `8,736 B` | 46 |
| `ovl28` | `0x30` | 28 | 56 | `29,584 B` | 64 |
| `ovl29` | `0x31` | 29 | 57 | `31,728 B` | 61 |
| `ovl30` | `0x33` | 30 | 58 | `25,408 B` | 79 |
| `ovl31` | `0x34` | 31 | 59 | `43,488 B` | 83 |
| `ovl32` | `0x36` | 32 | 60 | `22,560 B` | 56 |
| `ovl33` | `0x37` | 33 | 61 | `22,416 B` | 62 |
| `ovl34` | `0x38` | 34 | 62 | `3,632 B` | 38 |
| `ovl35` | `0x3A` | 35 | 63 | `19,536 B` | 79 |
| `ovl36` | `0x3B` | 36 | 64 | `5,088 B` | 25 |
| `ovl37` | `0x3E` | 37 | 65 | `672 B` | 5 |
| `ovl38` | `0x3F` | 38 | 66 | `880 B` | 5 |

---

## Compiler & Assembler Profile Map

| Profile | Compiler / Assembler | Usage in RE2 N64 |
|---|---|---|
| `gcc281_o2_asn64` | GCC 2.8.1 (`-O2 -mfix4300`) | Default profile for gameplay (`ovl01/game`, `ovl02..ovl38`), `boot/app`, and `boot/zlib` |
| `gcc281_o2_nofix4300_asn64` | GCC 2.8.1 (`-O2`, no `-mfix4300`) | Factor 5 N64 engine & `ovl01/audio` + 1 TU each in `ovl03`/`ovl07` |
| `gcc281_o2_uchar_asn64` | GCC 2.8.1 (`-O2 -funsigned-char`) | MusyX (`ovl01/musyx`), `boot/zlib/inflate`, and select `ovl01/game` modules |
| `kmc_o3_libultra` / `kmc_o3_libultra_as` | KMC GCC 2.7.2 (`-O3`) | Nintendo `libultra` 2.0J (`boot/libultra`) |
| `kmc_o2_asn64` / `kmc_o2_schar_asn64` / `kmc_o2_r4k_g32_asn64` | KMC GCC 2.7.2 (`-O2`) | Precompiled `libultra` & `ovl01/text2` helper TUs |
| `ido53_o2_mul` | SGI IDO 5.3 (`-O2`) | Single IDO-compiled `boot/libultra` TU |
| `gcc280_pre97_libgcc` | Pre-Jul-11-1997 GCC 2.8.x + GNU binutils 2.8.1 (`-O2 -mips3`) | `boot/libgcc/{udivdi3,divdi3,umoddi3}` (`libgcc.a` 64-bit integer helpers) |
