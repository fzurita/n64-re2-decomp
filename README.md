# RE2-N64 (`n64-re2-decomp`)

An unofficial, open-source, **100% byte-exact C decompilation** and **native
source-level PC port (`pc_port/`)** compatible with the USA Rev A N64 ROM of
*Resident Evil 2* (`NREE`, `67,108,864 B`,
`MD5: 1add2c0217662b307cdfd876b35fbf7a`,
`SHA1: 62ec19bead748c12d38f6c5a7ab0831edbd3d44b`).

> **Legal, Copyright & Trademark Notice:** RE2-N64 is an unofficial,
> non-commercial, open-source software preservation project and is **not**
> affiliated with, endorsed by, or sponsored by Capcom Co., Ltd., Nintendo
> Co., Ltd., or any other original game publisher, developer, licensor, or
> hardware manufacturer. *Resident Evil* and *Capcom* are registered trademarks
> of Capcom Co., Ltd.; *Nintendo 64* is a registered trademark of Nintendo
> Co., Ltd. All trademarks and copyrights belong to their respective owners.
>
> This repository and its binary releases contain **zero** copyrighted retail
> ROM bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data
> tables, proprietary SDK headers/binaries, or retail hand-written assembly
> dumps. Every build and PC-port launch loads ROM assets directly from your
> own legally obtained retail `.z64` copy
> (`MD5: 1add2c0217662b307cdfd876b35fbf7a`).

---

## Status Summary

| Segment | C Functions Matched | Raw Functions | `.text` Bytes (raw) | Non-C Hand-Written ASM / RSP (extracted at build) |
|---|---:|---:|---:|---|
| **`boot`** | `214 / 214` (**`100.00%`**) | `214 / 242` (`88.43%`) | `64,308 / 69,968 B` (`91.91%`) | `28` fns (`4,960 B`: `crt0`, `exceptasm.s`, CP0 helpers, 17 `libultra` `.s`) |
| **`ovl01`** | `2,006 / 2,006` (**`100.00%`**) | `2,006 / 2,019` (`99.36%`) | `589,704 / 595,676 B` (`99.00%`) | `13` fns (`5,312 B`: PSX GTE matrix/vector, GSM 06.10 DSP, RSP/COP2) |
| **`ovl02..38`** | `1,784 / 1,784` (**`100.00%`**) | `1,784 / 1,788` (`99.78%`) | `603,860 / 606,784 B` (`99.52%`) | `4` fns (`2,656 B`: `ovl02` MPEG-2 IDCT RSP microcode) |
| **Total** | **`4,004 / 4,004` (`100.00%`)** | **`4,004 / 4,049` (`98.89%`)** | **`1,257,872 / 1,272,428 B` (`98.86%`)** | **`45` fns (`12,928 B`)** *(+ `1,628 B` inter-TU align pad)* |

- **Consolidated TUs**: **`313`** verified C translation units organized semantically under `decomp/src/` (`+14,631 B` matched `.rodata`, `0` diffs across all 313 TUs via `check_all_dw.py`)
- **ROM Verification**: `VERIFY_ROM: GREEN` — **`0` differing bytes** vs `Resident Evil 2 (USA) (Rev A).z64`
- **Pure-C Hygiene**: `asm_hygiene_check.py --strict src` -> **`scanned=313 FAIL=0 legacy-baselined=0`**
- **Clean-Room Portability & Struct Consolidation**:
  - Clean-room N64 OS ABI header ([`decomp/include/libultra_os.h`](decomp/include/libultra_os.h)) — zero proprietary Nintendo/SGI SDK headers
  - Endianness & LP64 portability built cleanly into zero-cost `RE2_*` macros in [`decomp/include/types.h`](decomp/include/types.h) and [`decomp/include/re2_types.h`](decomp/include/re2_types.h) (`RE2_PTR_CELL`, `RE2_FPTR_CELL`, `RE2_BE4`, `RE2_BE2`, `RE2_BE_PAIR`, `RE2_BE_QUAD`)
  - Only **9** small PC-port feature/runtime patches (`pc_port/patches/decomp/`, 10 files, 0 fuzz / 0 offset)

---

## Project Layout

| Directory | Purpose |
|---|---|
| [`decomp/`](decomp/README.md) | 100% byte-exact N64 C decompilation (`313` TUs under `decomp/src/` across `boot`, `engine`, `audio`, `libjpeg`, `fmv`, `menus`, `game`, and `enemies`), clean-room headers, linker scripts, vendored `zlib 1.0.4` + `z104` packer, extraction/verification/LP64-audit tooling, [overlay architecture map](decomp/docs/OVERLAY_MAP.md), [GCC 2.8.1 matching tricks](decomp/docs/MATCHING_TRICKS.md), and [post-match cleanup playbook](decomp/docs/POST_MATCH_CLEANUP_PLAYBOOK.md) |
| [`pc_port/`](pc_port/) | Native source-level PC port (`RE2-N64`): compiles the matched C decompilation directly to x86_64 with RT64 (D3D12 & Vulkan), SDL3 audio/gamepad/rumble, Dear ImGui menu bar, GUI launcher (`re2_launcher`), 60/120 FPS motion interpolation, Lock Hi-Res 640×480 & Crisp 2D UI, Smart Widescreen, SRAM persistence, and deterministic save states |
| [`tools/`](tools/README.md) | Reproducible toolchain installer ([`tools/setup_toolchain.sh`](tools/setup_toolchain.sh)), Windows release packager & zero-ROM auditor ([`tools/create_release.py`](tools/create_release.py)), compiler patches ([`tools/compiler_patches/gcc280_pre97/`](tools/compiler_patches/gcc280_pre97/BUILD.md)), and permuter configuration |
| [`Dockerfile`](Dockerfile) | Self-contained Debian container preinstalling all 4 authentic compilers, `binutils-mips-linux-gnu`, and Python deps |

---

## Quick Start

### 1. Build & Verify the 100% Byte-Exact N64 ROM

Place your legally obtained big-endian USA Rev A `.z64` ROM (`MD5: 1add2c0217662b307cdfd876b35fbf7a`) in the repository root, install the authentic N64 compilers via `bash tools/setup_toolchain.sh` (or use `Dockerfile`), then run:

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

```bash
# A. Fast headless stub build (no GPU required):
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build pc_port/build_stub -j4 --target pc_port_boot

# B. Interactive RT64 + SDL3 + Dear ImGui build (Linux):
bash pc_port/tools/vendor_rt64.sh
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_RT64=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j4 --target pc_port_boot re2_launcher

# C. Windows x86_64 cross-build from Linux (requires mingw-w64):
python3 tools/create_release.py --version v0.1.0 --jobs 4
```

## License

Original repository code is licensed under the [MIT License](LICENSE). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party upstream toolchains, patches, and libraries.
