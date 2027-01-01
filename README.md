# RE2-N64 (`n64-re2-decomp`)

An unofficial, open-source, **100% byte-exact C decompilation** and **native
source-level PC port (`RE2-N64`, `pc_port/`)** compatible with the USA Rev A N64
ROM of *Resident Evil 2* (`NREE`, `67,108,864 B`,
`MD5: 1add2c0217662b307cdfd876b35fbf7a`,
`SHA1: 62ec19bead748c12d38f6c5a7ab0831edbd3d44b`).

> **Legal & Copyright Notice:** RE2-N64 is an unofficial, non-commercial,
> open-source software preservation project and is **not** affiliated with,
> endorsed by, or sponsored by Capcom Co., Ltd., Nintendo Co., Ltd., or any
> other original game publisher, developer, licensor, or hardware manufacturer.
> All rights belong to their respective owners.
>
> This repository and its binary releases contain **zero** copyrighted retail
> ROM bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data
> tables, proprietary SDK headers/binaries, or retail hand-written assembly
> dumps. Every build and runtime launch loads ROM data directly from your own
> legally obtained retail `.z64` copy (`MD5: 1add2c0217662b307cdfd876b35fbf7a`).

---

## Project Pillars

| Directory | What it provides | Verified Output |
|---|---|---|
| [`decomp/`](decomp/README.md) | **100% matching N64 Pure-C decompilation:** all **4,004 / 4,004** C functions reconstructed 1:1 into **313 unified retail `.o` translation units** (`boot`, `ovl01`, `ovl02..38`), clean-room N64 OS ABI header ([`decomp/include/libultra_os.h`](decomp/include/libultra_os.h)), LP64/endian-safe `RE2_*` macros, and `0` asm-hygiene violations. | `re2.z64` (`MD5 1add2c0217662b307cdfd876b35fbf7a`, `0` diff bytes, `VERIFY_ROM: GREEN`) |
| [`pc_port/`](pc_port/README.md) | **Source-level native PC port (`RE2-N64`):** compiles the matched retail C TUs directly to x86_64 with a sparse 32-bit guest VA mirror, HLE OS/threads/MusyX audio/MPEG-1 FMV playback, **RT64** (Vulkan & D3D12), SDL3 audio/gamepad/rumble, Dear ImGui menu bar, cross-build semantic save states (`IJWORLD1`), and GUI launcher (`re2_launcher`). | Linux stub, Linux RT64 offline & interactive, Windows x86_64 (`pc_port_boot.exe` + `RE2-N64.exe`, Vulkan + D3D12) |
| [`tools/`](tools/README.md) | **Reproducible matching toolchain & release kit:** automated authentic compiler installer ([`setup_toolchain.sh`](tools/setup_toolchain.sh) + [`Dockerfile`](Dockerfile)), compiler patches, and Windows release packager with automated zero-ROM-byte DMCA auditing ([`create_release.py`](tools/create_release.py)). | Reproducible on Linux & Docker |
| [`decomp/docs/`](decomp/docs/OVERLAY_MAP.md) | Overlay architecture map ([`OVERLAY_MAP.md`](decomp/docs/OVERLAY_MAP.md)), GCC 2.8.1 matching reference ([`MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md)), and post-match cleanup playbook ([`POST_MATCH_CLEANUP_PLAYBOOK.md`](decomp/docs/POST_MATCH_CLEANUP_PLAYBOOK.md)). | Complete build & engineering reference |

---

## PC Port Showcase

The native source-level PC port (`pc_port/`) compiles the matched C decompilation directly to native x86_64 and renders through **RT64** at HD resolution with 60/120 FPS motion interpolation and crisp 2D UI while keeping `decomp/` 100% byte-exact on N64.

![RE2-N64 PC Port — Raccoon City Streets rendered natively in RT64](docs/images/pc_port_raccoon_streets.png)
*Live **Raccoon City Streets** (`R100`) running natively through RT64 with crisp HD 3D characters, pixel-accurate background Z-mask occlusion, 60/120 FPS motion interpolation, and full 3D MusyX stereo audio.*

| Title Screen | Status & Inventory Screen |
| :---: | :---: |
| ![RE2-N64 PC Port — Title Screen](docs/images/pc_port_title.png) | ![RE2-N64 PC Port — Status and Inventory Screen](docs/images/pc_port_status.png) |

| Back Alley Basketball Court | Claire Redfield — R.P.D. Records Room |
| :---: | :---: |
| ![RE2-N64 PC Port — Back Alley Basketball Court](docs/images/pc_port_alley_fence.png) | ![RE2-N64 PC Port — Claire Redfield in R.P.D. Records Room](docs/images/pc_port_claire_records.png) |

| R.P.D. 2F Statue Puzzle | Back Alley Stairs |
| :---: | :---: |
| ![RE2-N64 PC Port — R.P.D. 2F Statue Puzzle](docs/images/pc_port_statue_puzzle.png) | ![RE2-N64 PC Port — Back Alley Stairs](docs/images/pc_port_alley_stairs.png) |

### Key `pc_port` Features

- **RT64 Graphics HLE (Vulkan & D3D12):** Powered by the unified RT64 fork ([`fzurita/rt64` `f5-pc-port`](https://github.com/fzurita/rt64/tree/f5-pc-port)), rendering HD 3D characters, shadows, lighting, pre-rendered JPEG room backdrops with pixel-accurate background Z-mask occlusion, S2DEX sprites, FMV video frames, **8 MiB Expansion Pak Hi-Res (`640×480`)**, and configurable display/aspect/scaling filters.
- **Minimal Non-Invasive PC Enhancement Patches (`pc_port/patches/decomp/`):** Only **7** small build-time patches keep `decomp/src/` 100% byte-exact on N64 while adding:
  - `zz_02_fps_interp.patch`: Smooth 60/120 FPS motion interpolation (toggleable back to retail 30 FPS).
  - `zz_04_hires_hd_ui.patch`: Lock Hi-Res `640×480` and Crisp 2D UI scaling.
  - `camutil_tm3_swap.patch`, `fmv_rsp_video.patch`, `mpeg_skip_yield.patch`, `boot_intro.patch`, `task_sched.patch`: Runtime TM3 asset endianness hook, MPEG-1 FMV video HLE with 8×8 deblocking/chroma filtering, and cooperative scheduler integration.
- **MusyX Audio & Voice HLE:** Native host stereo PCM synthesis for MusyX music and 3D positional SFX plus runtime-loaded resample filter LUT directly from the user's ROM (zero embedded microcode bytes), output live via SDL3 alongside ADPCM/GSM speech streams.
- **Interactive SDL3 + Dear ImGui Front-End & Launcher (`re2_launcher`):** DPI-aware launcher (`RE2-N64.exe`) with ROM picker and MD5 verification (`1add2c0217662b307cdfd876b35fbf7a`); in-game menu bar (`Game`, `States`, `Help`) with fullscreen (`F11`), display/resolution/scaling options, volume/mute, keyboard + SDL3 gamepad/rumble remapping, and persisted settings (`re2_pc.cfg`).
- **Cross-Build Semantic Save States (`IJWORLD1`) & SRAM Persistence:** Logical ~2 KiB save states (`F5`/`F9`) with zero raw pointers or build anchors — compatible across binary rebuilds and loadable from gameplay, Status/Inventory, Title, Demo, or Game Over.
- **Cross-Platform:** Native Linux builds (stub, offline RT64 capture, and interactive RT64 + `re2_launcher`) plus self-contained Windows x86_64 MinGW cross-builds (`pc_port_boot.exe`, `RE2-N64.exe`).

---

## Status Summary

| Segment | C Functions Matched | Raw Functions | `.text` Bytes (raw) | Non-C Hand-Written ASM / RSP (extracted at build) |
|---|---:|---:|---:|---|
| **`boot`** | `214 / 214` (**`100.00%`**) | `214 / 242` (`88.43%`) | `64,308 / 69,968 B` (`91.91%`) | `28` fns (`4,960 B`: `crt0`, `exceptasm.s`, CP0 helpers, 17 `libultra` `.s`) |
| **`ovl01`** | `2,006 / 2,006` (**`100.00%`**) | `2,006 / 2,019` (`99.36%`) | `589,704 / 595,676 B` (`99.00%`) | `13` fns (`5,312 B`: PSX GTE matrix/vector, GSM 06.10 DSP, RSP/COP2) |
| **`ovl02..38`** | `1,784 / 1,784` (**`100.00%`**) | `1,784 / 1,788` (`99.78%`) | `603,860 / 606,784 B` (`99.52%`) | `4` fns (`2,656 B`: `ovl02` MPEG-2 IDCT RSP microcode) |
| **Total** | **`4,004 / 4,004` (`100.00%`)** | **`4,004 / 4,049` (`98.89%`)** | **`1,257,872 / 1,272,428 B` (`98.86%`)** | **`45` fns (`12,928 B`)** *(+ `1,628 B` inter-TU align pad)* |

- **Consolidated TUs**: **`313`** verified C translation units under `decomp/src/` (`+14,631 B` matched `.rodata`, `0` diffs across all 313 TUs)
- **ROM Verification**: `VERIFY_ROM: GREEN` — **`0` differing bytes** vs `Resident Evil 2 (USA) (Rev A).z64`
- **Pure-C Hygiene**: `asm_hygiene_check.py --strict src` → **`scanned=313 FAIL=0 legacy-baselined=0`**

---

## Quick Start

### 1. Build & Verify the 100% Byte-Exact N64 ROM

Place your legally obtained big-endian USA Rev A `.z64` ROM (`MD5: 1add2c0217662b307cdfd876b35fbf7a`) in the repository root, install the authentic N64 compilers via `bash tools/setup_toolchain.sh` (or use [`Dockerfile`](Dockerfile)), then run:

```bash
cd decomp
make extract
make -j8 verify
make hygiene
```

Expected output:
```text
Byte diff  : 0 differing bytes vs ../Resident Evil 2 (USA) (Rev A).z64
VERIFY_ROM: GREEN
asm_hygiene_check: scanned=313 FAIL=0 legacy-baselined=0 (strict: baseline ignored)
```

### 2. Build & Run the Native PC Port (`pc_port`)

`pc_port` builds standalone using the committed ROM-free metadata table (`pc_port/src/loader/pc_embedded_meta.c`):

```bash
# A. Fast headless stub build (no GPU required):
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build pc_port/build_stub -j4 --target pc_port_boot

# B. Interactive RT64 + SDL3 + Dear ImGui build (Linux):
bash pc_port/tools/vendor_rt64.sh
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_RT64=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j4 --target pc_port_boot re2_launcher

# C. Windows x86_64 cross-build & release package from Linux (requires mingw-w64):
python3 tools/create_release.py --version v0.2.1 --jobs 4
```

See [`pc_port/README.md`](pc_port/README.md) for all build flavors and CLI options.

---

## Documentation

- [`decomp/README.md`](decomp/README.md) — Matching decompilation compiler profiles, build targets, and directory map
- [`pc_port/README.md`](pc_port/README.md) — Source-level PC port architecture, build flavors, and CLI options
- [`tools/README.md`](tools/README.md) — Toolchain setup scripts, release packager, and matching toolkit
- [`decomp/docs/OVERLAY_MAP.md`](decomp/docs/OVERLAY_MAP.md) — Overlay segment layout and memory map
- [`decomp/docs/MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md) — Documented GCC 2.8.1 matching levers
- [`decomp/docs/POST_MATCH_CLEANUP_PLAYBOOK.md`](decomp/docs/POST_MATCH_CLEANUP_PLAYBOOK.md) — Post-match struct/symbol cleanup playbook
- [`CONTRIBUTING.md`](CONTRIBUTING.md) — Contribution workflow and verification invariants

## License

Original repository code is licensed under the [MIT License](LICENSE). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party upstream toolchains, patches, and libraries.

---

## Legal & Trademark Disclaimer

This is an independent, non-commercial research and preservation project. It is **not** affiliated with, endorsed by, or sponsored by Capcom Co., Ltd., Angel Studios, Factor 5, Silicon Graphics, or Nintendo Co., Ltd.

*Resident Evil*, *Capcom*, *Nintendo*, and *Nintendo 64* are trademarks or registered trademarks of their respective owners.

This repository contains **zero** copyrighted retail ROM bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data tables, or proprietary Nintendo/SGI SDK headers or binaries. Building or running the software requires a legally obtained retail copy of the game provided by the user.
