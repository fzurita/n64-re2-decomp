# Resident Evil 2 (USA, Rev A, N64) — Overlay & Segment Architecture

This document maps the ROM code segments, overlay load slots, dual-slot enemy
relocation architecture, and compiler profiles verified in `n64-re2-decomp`.

## Memory & Load-Slot Overview

| Blob | Load VMA | Uncompressed Size | Code Fns | Role / Subsystem |
|---|---:|---:|---:|---|
| `boot` | `0x80000480` | `78,880 B` | 242 | Bootloader, `libultra` 2.0J, `zlib 1.0.4` (`-DMAX_WBITS=14`), `libgcc.a` (`__udivdi3`, `__divdi3`, `__umoddi3`), ROM segment/zlib loader (`rom_get_segment_entry`) |
| `ovl01` | `0x80018a80` | `1,172,240 B` | 2,019 | Resident core game engine (`src/engine/`, `src/game/`), Angel Studios / Factor 5 N64 runtime, IJG JPEG (`src/libjpeg/`), MusyX (`src/audio/musyx/`), RSP microcode (`rsp_g3d`, `rsp_asp`), plus folded PS1 overlays 6/8/9 |
| `ovl03` | `0x8015b030` | `27,840 B` | 43 | Title / Prologue / Attract Demo (`src/menus/title/`, mode table `k_task_mode_ovl_table[1]`) |
| `ovl07` | `0x8016e880` | `15,104 B` | 22 | Ending / Results & Credits overlay (`src/menus/ending/`, mode table `k_task_mode_ovl_table[6]`; shares Slot 1 VMA `0x8016e880`) |
| `ovl02` | `0x8017b410` | `49,312 B` | 113 | MPEG-2 / FMV video decoder (`src/fmv/`) + 4 hand-written RSP IDCT microcode blocks (entry `0x80180cd0`, mode table `k_task_mode_ovl_table[0]`) |
| `ovl04` | `0x8017b410` | `58,848 B` | 29 | Save / Load / Controller Pak UI (`src/menus/save/`, entry `0x8017b410`, mode table `k_task_mode_ovl_table[2]`) |
| `ovl05` | `0x8017b410` | `20,992 B` | 20 | Options / Configuration screen (`src/menus/options/`, entry `0x8017b4a4`, mode table `k_task_mode_ovl_table[4]`) |
| `ovl10` | `0x8017b410` | `13,568 B` | 26 | Game Over / Mode UI overlay (`src/menus/gameover/`, entry `0x8017b410`, mode table `k_task_mode_ovl_table[3]`) |
| `ovl11`–`ovl38` | `0x80161cf0` (Slot 0) / `0x8016e880` (Slot 1) | `464`–`52,112 B` | 1,531 | 28 dual-slot Enemy / Entity AI overlays (`src/enemies/`, see table below) |

> **Why are `ovl06`, `ovl08`, `ovl09` absent as separate blobs?**
> In `ovl01`'s mode dispatch table `k_task_mode_ovl_table` (`src/engine/task_sched.c`),
> entries 6, 8, and 9 point directly into resident `ovl01` functions (`0x800995fc`, `0x8009c370`, `0x8008b794`),
> showing those PS1 overlays were linked statically into `ovl01` on N64.

---

## Dual-Slot Enemy Overlay Architecture (`ovl11`–`ovl38`)

Resident Evil 2 N64 can keep **two enemy overlays loaded simultaneously**:
- **Slot 0 (`0x80161cf0`)**: Decompressed directly from ROM table entries `11..38` via `em_mgr_load_enemy_overlay` (`src/game/sys/enemy_loader.c`).
- **Slot 1 (`0x8016e880`)**: Decompresses the exact same `ovl11..ovl38` binary into `0x8016e880`, then applies a compact word-delta relocation patch from ROM table entries `39..66` (`reloc_entries` in `config/segments.json`, generated automatically during `make` as `ovlXX_slot2.bin` diffs).

Enemy IDs `0x10..0x3F` map to overlay indices via `k_em_overlay_slot_tables[0][em_id - 0x10]` (Slot 0) and `k_em_overlay_slot_tables[1][em_id - 0x10]` (Slot 1 relocation patch). Enemy IDs `0x10..0x1F` all share `ovl11` (Zombies), and `0x39` aliases `0x2E` (`ovl26`, Ivy).

| Overlay | Enemy / Entity | Source (`decomp/src/enemies/`) | Enemy ID (`em_id`) | Slot 0 Entry | Slot 1 Reloc Entry | Uncompressed Size | Code Fns |
|---|---|---|---:|---:|---:|---:|---:|
| `ovl11` | Zombies | `zombie/` (7 TUs) | `0x10`–`0x1F` | 11 | 39 | `52,112 B` | 80 |
| `ovl12` | Cerberus | `em_cerberus.c` | `0x20` | 12 | 40 | `21,216 B` | 99 |
| `ovl13` | Crow | `em_crow.c` | `0x21` | 13 | 41 | `18,960 B` | 68 |
| `ovl14` | Licker | `licker/` (6 TUs) | `0x22` | 14 | 42 | `28,800 B` | 73 |
| `ovl15` | Alligator | `alligator/` (2 TUs) | `0x23` | 15 | 43 | `18,048 B` | 60 |
| `ovl16` | Evolved Licker (Lab) | `licker_lab/` (4 TUs) | `0x24` | 16 | 44 | `22,624 B` | 59 |
| `ovl17` | Giant Spider | `spider/` (2 TUs) | `0x25` | 17 | 45 | `25,440 B` | 104 |
| `ovl18` | Spiderling | `em_spiderling.c` | `0x26` | 18 | 46 | `4,256 B` | 24 |
| `ovl19` | G-Embryo | `g_embryo/` (2 TUs) | `0x27` | 19 | 47 | `14,432 B` | 30 |
| `ovl20` | G-Adult | `em_g_adult.c` | `0x28` | 20 | 48 | `26,096 B` | 47 |
| `ovl21` | Roach | `em_roach.c` | `0x29` | 21 | 49 | `7,728 B` | 27 |
| `ovl22` | Tyrant (Mr. X) | `em_tyrant.c` | `0x2A` | 22 | 50 | `19,504 B` | 72 |
| `ovl23` | Super Tyrant | `super_tyrant/` (2 TUs) | `0x2B` | 23 | 51 | `18,880 B` | 59 |
| `ovl24` | Wall Arms | `em_wall_arms.c` | `0x2C` | 24 | 52 | `464 B` | 4 |
| `ovl25` | Ivy Vine | `em_ivy_vine.c` | `0x2D` | 25 | 53 | `5,200 B` | 32 |
| `ovl26` | Ivy (Plant 43) | `em_ivy.c` | `0x2E` (and `0x39`) | 26 | 54 | `22,288 B` | 94 |
| `ovl27` | Ivy Tendril | `em_ivy_tendril.c` | `0x2F` | 27 | 55 | `8,736 B` | 46 |
| `ovl28` | William Birkin G1 | `em_birkin_g1.c` | `0x30` | 28 | 56 | `29,584 B` | 64 |
| `ovl29` | William Birkin G2 | `em_birkin_g2.c` | `0x31` | 29 | 57 | `31,728 B` | 61 |
| `ovl30` | William Birkin G3 | `em_birkin_g3.c` | `0x33` | 30 | 58 | `25,408 B` | 79 |
| `ovl31` | William Birkin G4 | `birkin_g4/` (2 TUs) | `0x34` | 31 | 59 | `43,488 B` | 83 |
| `ovl32` | William Birkin G5 | `em_birkin_g5.c` | `0x36` | 32 | 60 | `22,560 B` | 56 |
| `ovl33` | G5 Tentacle | `g5_tentacle/` (2 TUs) | `0x37` | 33 | 61 | `22,416 B` | 62 |
| `ovl34` | Dummy / Shared Entity | `em_dummy.c` | `0x38` | 34 | 62 | `3,632 B` | 38 |
| `ovl35` | Giant Moth | `em_moth.c` | `0x3A` | 35 | 63 | `19,536 B` | 79 |
| `ovl36` | Moth Larva | `em_larva.c` | `0x3B` | 36 | 64 | `5,088 B` | 25 |
| `ovl37` | Cutscene Entity | `em_cutscene_ent.c` | `0x3E` | 37 | 65 | `672 B` | 5 |
| `ovl38` | Event Entity | `em_event_ent.c` | `0x3F` | 38 | 66 | `880 B` | 5 |

---

## Compiler & Assembler Profile Map

| Profile | Compiler / Assembler | Usage in RE2 N64 |
|---|---|---|
| `gcc281_o2_nofix4300_asn64` | GCC 2.8.1 (`-O2`, no `-mfix4300`) | 122 TUs: resident Factor 5 N64 engine, core gameplay, audio, and select menus |
| `gcc281_o2_asn64` | GCC 2.8.1 (`-O2 -mfix4300`) | 87 TUs: enemy overlays, FMV, `libjpeg`, `boot/app`, `boot/zlib`, and MusyX |
| `gcc281_o2_uchar_asn64` | GCC 2.8.1 (`-O2 -funsigned-char`) | 1 TU (`boot/zlib/inflate`) |
| `kmc_o3_libultra` / `kmc_o3_libultra_as` | KMC GCC 2.7.2 (`-O3`) | 83 TUs: Nintendo `libultra` 2.0J (`src/boot/libultra/`) |
| `kmc_o2_asn64` / `kmc_o2_schar_asn64` / `kmc_o2_r4k_g32_asn64` | KMC GCC 2.7.2 (`-O2`) | 16 TUs: precompiled `libultra` & helper TUs |
| `ido53_o2_mul` | SGI IDO 5.3 (`-O2`) | 1 TU: IDO-compiled `src/boot/libultra/` TU |
| `gcc280_pre97_libgcc` | Pre-Jul-11-1997 GCC 2.8.x + GNU binutils 2.8.1 (`-O2 -mips3`) | 3 TUs: `src/boot/libgcc/{udivdi3,divdi3,umoddi3}.c` (`libgcc.a` 64-bit integer helpers) |
