# Resident Evil 2 N64 Decompilation (`n64-re2-decomp`)

An unofficial, open-source, **100% byte-exact C decompilation** compatible with
the USA Rev A N64 ROM of *Resident Evil 2* (`NREE`, `67,108,864 B`,
`MD5: 1add2c0217662b307cdfd876b35fbf7a`, `SHA1: 62ec19bead748c12d38f6c5a7ab0831edbd3d44b`).

> **Legal & Copyright Notice:** This is an unofficial, non-commercial,
> open-source software preservation project and is **not** affiliated with,
> endorsed by, or sponsored by any original game publisher, developer,
> licensor, or hardware manufacturer. All rights belong to their respective
> owners.
>
> This repository contains **zero** copyrighted retail ROM bytes, game assets,
> IPL3 binaries, RSP microcode binaries, raw ROM data tables, or retail
> hand-written assembly dumps. Every build extracts non-C assets, tables, and
> hand-written assembly directly from your own legally obtained retail `.z64`
> copy (`MD5: 1add2c0217662b307cdfd876b35fbf7a`).

---

## Status Summary

| Segment | C Functions Matched | Raw Functions | `.text` Bytes (raw) | Non-C Hand-Written ASM / RSP (extracted at build) |
|---|---:|---:|---:|---|
| **`boot`** | `214 / 214` (**`100.00%`**) | `214 / 242` (`88.43%`) | `64,308 / 69,968 B` (`91.91%`) | `28` fns (`4,960 B`: `crt0`, `exceptasm.s`, CP0 helpers, 17 `libultra` `.s`) |
| **`ovl01`** | `2,006 / 2,006` (**`100.00%`**) | `2,006 / 2,019` (`99.36%`) | `589,704 / 595,676 B` (`99.00%`) | `13` fns (`5,312 B`: PSX GTE matrix/vector, GSM 06.10 DSP, RSP/COP2) |
| **`ovl02..38`** | `1,784 / 1,784` (**`100.00%`**) | `1,784 / 1,788` (`99.78%`) | `603,860 / 606,784 B` (`99.52%`) | `4` fns (`2,656 B`: `ovl02` MPEG-2 IDCT RSP microcode) |
| **Total** | **`4,004 / 4,004` (`100.00%`)** | **`4,004 / 4,049` (`98.89%`)** | **`1,257,872 / 1,272,428 B` (`98.86%`)** | **`45` fns (`12,928 B`)** *(+ `1,628 B` inter-TU align pad)* |

- **Consolidated TUs**: **`469`** verified C translation units (`+14,287 B` matched `.rodata`, `0` diffs across all 469 TUs via `check_all_dw.py`; 21 of 34 code overlays are single-file `.c` modules)
- **ROM Verification**: `VERIFY_ROM: GREEN` — **`0` differing bytes** vs `Resident Evil 2 (USA) (Rev A).z64`
- **Pure-C Hygiene**: `asm_hygiene_check.py --strict src/matching` -> **`scanned=469 FAIL=0 legacy-baselined=0`**

---

## Project Layout

| Directory | Purpose |
|---|---|
| [`decomp/`](decomp/README.md) | 100% byte-exact N64 C decompilation (`469` TUs across `boot`, `ovl01`, and `ovl02..38`), linker scripts, vendored `zlib 1.0.4` + `z104` packer, extraction/verification tooling, [overlay architecture map](decomp/docs/OVERLAY_MAP.md), and [GCC 2.8.1 matching tricks](decomp/docs/MATCHING_TRICKS.md) |
| [`tools/`](tools/README.md) | Reproducible toolchain installer ([`tools/setup_toolchain.sh`](tools/setup_toolchain.sh)), compiler patches ([`tools/compiler_patches/gcc280_pre97/`](tools/compiler_patches/gcc280_pre97/BUILD.md) for pre-July-11-1997 GCC 2.8.x + `binutils-2.8.1` `libgcc.a`), and permuter configuration |
| [`Dockerfile`](Dockerfile) | Self-contained Debian container preinstalling all 4 authentic compilers, `binutils-mips-linux-gnu`, and Python deps |

---

## Quick Start (Build & Verify)

Place your legally obtained `Resident Evil 2 (USA) (Rev A).z64` (`MD5: 1add2c0217662b307cdfd876b35fbf7a`) in the repository root, install the authentic N64 compilers via `bash tools/setup_toolchain.sh` (or use `Dockerfile`), then run:

```bash
cd decomp

# 1. Extract non-C assets, tables, compressed overlays, and hand-written ASM stubs from your retail ROM:
make extract

# 2. Compile all 469 matched C TUs, link all 64 ELFs, recompress with z104, pack 64 MiB ROM, and verify byte-exactness:
make -j8 verify

# 3. Run strict Pure-C hygiene and per-TU 0-diff verification:
make hygiene
python3 tools/check_all_dw.py
python3 tools/progress_report.py
```

Expected output:
```text
Byte diff  : 0 differing bytes vs ../Resident Evil 2 (USA) (Rev A).z64
VERIFY_ROM: GREEN
asm_hygiene_check: scanned=469 FAIL=0 legacy-baselined=0 (strict: baseline ignored)
ALL 469 TUs: 0 diffs (100% exact match!)
```
