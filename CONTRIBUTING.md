# Contributing to `n64-re2-decomp`

Contributions are welcome across all areas of the repository:

1. **`decomp/` (N64 Matching Decompilation):**
   - Improving readability, comments, symbol/struct naming, or reconciling C prototypes across translation units.
   - **Hard invariants:**
     - `make -C decomp verify` **must** remain `VERIFY_ROM: GREEN` (`MD5 1add2c0217662b307cdfd876b35fbf7a`, `0` differing bytes vs `Resident Evil 2 (USA) (Rev A).z64`).
     - `make -C decomp hygiene` (`asm_hygiene_check.py --strict src`) **must** pass with `FAIL=0`.
     - `python3 decomp/tools/check_all_dw.py` **must** report `0 diffs` across every matched TU.
     - **Never** commit retail ROM images, extracted assets, IPL3 binaries, RSP microcode binaries/LUTs, proprietary SDK headers, or raw retail `.s` data dumps.

2. **`tools/` (Toolchain & Matching Kit):**
   - Avoid hardcoding personal host paths (`/home/...`, `/Users/...`, private LAN IPs); use environment variables (`RE2_TOOLCHAIN_DIR`, `M2C_PYTHON`) and repo-relative paths.
   - Run the hygiene and leak checks in `.github/workflows/ci.yml` locally before opening a PR.
