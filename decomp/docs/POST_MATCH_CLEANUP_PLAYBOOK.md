# Post-100%-Matching N64 Decompilation Cleanup Playbook

This playbook documents the complete, battle-tested cleanup pipeline used across
`n64-ijim-decomp`, `n64-battle_for_naboo_decomp`, `n64-rs-decomp`, and
`n64-re2-decomp` **after reaching 100.00% byte-exact matching C**, before
starting a native source-level PC port (`pc_port/`).

## Hard Invariants (Enforced After Every Single Wave / Commit)

Never break any of these invariants at any step:

1. **Byte-exact retail ROM match**: `make -C decomp -j8 verify` → **`VERIFY_ROM: GREEN`** (`0` differing bytes vs retail `.z64`).
2. **Zero per-TU instruction/rodata diffs**: `python3 decomp/tools/check_all_dw.py` → **`ALL N TUs: 0 diffs`**.
3. **Strict Pure-C hygiene**: `make -C decomp hygiene` (`asm_hygiene_check.py --strict src/matching`) → **`FAIL=0`** (zero unapproved inline `asm`, zero `volatile` local objects, zero permuter residue).
4. **Zero copyrighted retail bytes in git**: never commit `.z64` ROMs, extracted assets, IPL3, RSP microcode, or raw retail `.s` dumps.
5. **Zero host-path / LAN leaks**: no `/home/...`, `/Users/...`, or private IP references anywhere in tracked files.

---

## Wave 0 — Audit, Rename, & Verification Tooling + Baseline Scorecard

Before touching a single `.c` file for cleanup, establish quantitative metrics and
safe single-TU verification tooling:

1. **Port / adapt the 4 core tools** in `decomp/tools/`:
   - `matching_kit/decomp_audit.py` — C-lexer-aware auditor for `undefined*` types, raw pointer-offset casts (`*(T *)((u8 *)p + 0xNN)`), TBAA casts, `pad_*` field accesses, `goto block_N`, mid-file/block-scope `extern`s, generic typedefs, address-suffixed identifiers, and raw integer `switch` cases.
   - `naming_status.py` — aggregates ELF symbol naming coverage (`func_*`/`ovl*_80*`), `symbol_addrs*.ld` (`D_*`/`func_*`), anonymous TU filenames, `Unk*`/`_uN`/address typedefs, offset-named fields (`unk*`/`f_0x*`/`fNN`), `m2c` locals/args (`argN`, `temp_*`, `var_*`, `sp*`, `phi_*`), and `decomp_audit.py` metrics into `decomp/config/naming_progress.json`.
   - `rename_symbols.py` — C-lexer-aware (skips comments/strings/chars) atomic cross-repo symbol & TU renamer with `--allow-alias`, `--skip-member-dot`, `--rename-tu-map`, `--prune-dead-ld`, and synchronized updates of linker symbol files (`symbol_addrs.ld` + any relocated slot files such as `symbol_addrs_slot2.ld`).
   - `verify_tu_edit.py` — compiles a single edited TU into an isolated `--scratch-dir`, verifies exact `.text`/`.rodata` bytes & relocations against `decomp/build/matching/<tu>.o`, runs strict hygiene, and prints per-file audit counts (essential for parallel subagents!).
2. **Record the baseline**: `python3 decomp/tools/naming_status.py --write` plus a baseline LP64 scan (raw struct pointer fields, raw global pointer externs, `*(T **)` derefs, inline function-pointer casts).
3. **Commit Wave 0**.

---

## Wave 1 — Full Retail TU Consolidation & Header / Build Hygiene

Goal: Collapse per-function wave/auto/hard TUs down to authentic original `.c`
translation units (~250–350 TUs instead of 2,000–3,500) and remove external or
sibling-repo dependencies.

1. **Profile normalization check**: Test whether TUs tagged with alternate compiler flags (e.g. `-mfix4300` vs `-mno-fix4300`, `-funsigned-char`) genuinely need those flags or were tagged spuriously by batch matching. Normalizing spurious profile differences eliminates artificial merge boundaries.
2. **Fix TU merger edge cases** in `merge_tus.py` before mass consolidation:
   - Multi-dimensional function-pointer array `extern` parsing (`(?:\[[^\]]*\])*`).
   - Pass-2 extraction/stripping of block-scope `extern` declarations inside function bodies (for symbols now defined in the merged TU or conflicting across passes).
   - Pre-seed `used_names` with all existing typedef/tag/enum/global names across all input TUs before allocating `_u<ti>` disambiguation suffixes.
   - Hoist header-controlling defines (e.g. `#define JPEG_INTERNALS`, `#define AM_MEMORY_MANAGER`) before `#include` directives when merging library files.
3. **Reconcile intra-run `m2c` prototype mismatches** (using parallel subagents on disjoint overlay / segment ranges, dry-run only — never running `--apply` concurrently!):
   - Fix `too few arguments` / `too many arguments` / `void value not ignored` / narrow return-type (`u8`/`s16` vs `s32`) `SIZE_DIFF` mismatches.
   - Respect genuine physical boundaries: `text_gap` alignment pads, genuine `profile_diff`, and interleaved non-zero `.rodata` tables (`RELOC_ERR` / `RODATA_WORD_DIFF`).
4. **Organize third-party libraries** into dedicated folders (`boot/libultra/`, `boot/zlib/`, `boot/libgcc/`, `ovl01/musyx/`, `ovl01/libjpeg/`, etc.) and vendor open-source build dependencies (e.g. `zlib 1.0.4` in `decomp/tools/zlib104/`).
5. **Clean `decomp/include/`**: remove unused headers copied from sibling projects; rename generic constants headers cleanly.
6. **Reproducible toolchain & CI**: eliminate all hardcoded host paths, add `tools/setup_toolchain.sh`, `Dockerfile`, `LICENSE`, `CONTRIBUTING.md`, `THIRD_PARTY_NOTICES.md`, `.github/workflows/ci.yml`, and `decomp/docs/OVERLAY_MAP.md`.
7. **Apply consolidation, regenerate `Makefile` (`gen_build.py`), re-extract residual stubs (`make extract-code`), clean rebuild (`rm -rf build/matching build/res && make -j8 verify`), verify `0 diffs` + `FAIL=0`, and commit Wave 1**.

---

## Wave 2 — 100% Meaningful Naming (Functions, TU Files, & Globals)

Goal: **`0` unnamed functions (`100.00%`)**, **`0` anonymous TU files**, **`0` `func_*` / `D_*` / `ovl*_D_*` symbols**, and dead linker symbols pruned.

### Wave 2A/2B — All C Functions & Anonymous TU Filenames
- Partition all TUs with unnamed functions or anonymous filenames into balanced parallel batches (`~400–600` functions per subagent) using exact generated input manifests (`input_<batch>.json`).
- **Collision-free architecture**: Subagents **do not edit `.c`/`.ld` files**; each writes a validated `out_<batch>.json` (`{"funcs": {...}, "tus": {...}}`) using unique domain/subsystem prefixes (e.g. `mpeg_`, `title_`, `saveui_`, `zombie_`, `birkin_g1_`, `scd_op_`, `wpn_`, `gfx_`, authentic upstream `libjpeg` / `libultra` / `musyx` names).
- Coordinator merges all batch maps, verifies **0 cross-batch collisions**, **0 ELF/LD/macro collisions**, and **100% coverage**, then applies atomically via `rename_symbols.py --map ... --rename-tu-map ... --allow-alias --skip-member-dot`.
- Rebuild, verify `VERIFY_ROM: GREEN` + `0 diffs` + `FAIL=0`, commit Wave 2A/2B.

### Wave 2C-1 — Collapse `func_*` Aliases, Name ASM Functions, & Prune Dead LD Symbols
- Collapse remaining `func_*` aliases in `symbol_addrs*.ld` that match a defined ELF VMA to their canonical function name.
  - **Pitfall to avoid**: In multi-blob/overlay ROMs linked separately (`boot`, `ovl01`, `ovl02..38`), **keep `PROVIDE(canonical_name = vma);`** in `symbol_addrs*.ld` so cross-blob references still link!
- Name all referenced hand-written ASM functions (e.g. `bzero`, `osGetCount`, `osInvalDCache`, `gte_comp_matrix_asm`) cleanly.
- Prune unreferenced dead symbols from `symbol_addrs*.ld` (`--prune-dead-ld`).
- Verify `0 func_*` left, `VERIFY_ROM: GREEN`, commit Wave 2C-1.

### Wave 2C-2 — Name All `D_*` / `ovl*_D_*` Globals
- Partition all remaining `D_*` globals into balanced parallel batches (~300–550 globals each, grouped by VMA / owning subsystem) with referencing file lists and declaration hints.
- Use consistent `g_<subsys>_*` (mutable RAM/BSS/data) and `k_<subsys>_*` (const `.rodata` tables/strings/LUTs) naming with unique per-overlay prefixes.
- Merge, verify 0 collisions & 100% coverage, apply atomically via `rename_symbols.py`, verify **`0 D_*`, `0 func_*`, `VERIFY_ROM: GREEN`**, commit Wave 2C-2.

---

## Wave 3 — Code Quality, Readability, & `m2c` Residue Elimination

Goal: Drive **every single `decomp_audit.py` and `naming_status.py` metric to `0`** across all TUs (parallelized across disjoint TU batches using `verify_tu_edit.py --scratch-dir <worker_dir>` so workers never collide!).

- **Wave 3A — Raw Pointer-Offset Casts (Disguised Structs), TBAA Casts, Pad Accesses, & `m2c` Gotos**:
  - Replace **all** raw byte-offset casts — including unparenthesized `*(T *)((u8 *)p + 0xNN)`, parenthesized `(*(T *)((s8 *)(p) + (0xNN)))`, decimal `*(T *)((u8 *)p + 4)`, and address-of offsets `(s8 *)(p) + (0xNN)` — with proper typed struct definitions and member accesses (`s->field`, `&s->field`).
  - **Auditor pitfall**: Ensure `decomp_audit.py`'s `untyped_ptr_index` regex matches optional parentheses around the pointer and offset as well as decimal offsets (`r"\*\s*\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*\([^;{}\n]*?\+\s*\(?\s*(?:0x[0-9a-fA-F]+|[1-9][0-9]*)\s*\)?"`), otherwise `m2c`'s parenthesized casts slip past Wave 3A.
  - Eliminate all TBAA field casts (`*(T *)&s->field`), `pad_*` field accesses, and `goto block_N` / generic `label_*` labels.
- **Wave 3B — Struct Typedefs & Offset-Named Fields**:
  - Eliminate all `Unk*`, `S_80*`, `Obj*`, `Arg*`, `Ctx*`, `_uN`, and address-suffixed typedefs (`0 unk_td`, `0 generic_typedef_aliases`, `0 addr_names`).
  - Rename all `unk*`, `f_0x*`, `fNN`, and short 1-digit `f0`..`f9`/`fA`..`fF` offset-named struct fields to meaningful field names (`0 unk_fields`). Tighten `UNK_FIELD_RE` to catch short `f0..f9`/`fA..fF` while excluding `f32`/`f64` and real English words (e.g. `faded`).
  - Consolidate shared engine/game structs (e.g. `GameState`, `Actor`, `EnemyWork`, `MATRIX`, `SVECTOR`, `VECTOR`) into canonical headers under `decomp/include/`.
- **Wave 3C — Named Enums & Constants**:
  - Create canonical game enum/constant headers (e.g. `decomp/include/re2_enums.h`: enemy IDs, weapon IDs, item IDs, room/stage IDs, SCD opcodes, ESP commands, menu/AI state enums).
  - Replace all raw integer `switch` cases with named enum constants (`0 raw_int_switch_cases`).
- **Wave 3D — Mid-File Externs, Function Arguments, `m2c` Locals, Inline Fn-Ptr Casts, & Formatting**:
  - Hoist & unify all mid-file / block-scope `extern` declarations to file scope or shared headers (`0 midfile_externs`).
  - Fix stale TU header banners (`/* Merged Pure-C TU: ... */`).
  - Replace all raw inline function-pointer casts `((ret (*)(...))addr)(...)` with typed typedefs / call macros.
  - **Rename ALL unnamed function parameters (`arg0`, `arg1`, ...), ALL `m2c` local variables (`temp_*`, `var_*`, `sp*`, `phi_*`), and ALL generic labels (`block_*`, `label_*`)** to clean, readable C names (`0 m2c_locals`).
  - Format code cleanly: one statement per line, closing braces on their own lines, consistent bracing.
- **Wave 3E — Magic Number Elimination**:
  - Replace non-trivial raw numeric constants in assignments, comparisons, bitmasks, buffer sizes, fixed-point angle/scale units (`0x1000`, `0x800`, `0x400`, `4096`), screen dimensions (`320`, `240`), N64 hardware/controller bitmasks, and weapon/enemy/item/routine/state IDs with semantic `#define` / `enum` constants (in shared headers or TU-local enums/defines), preserving `dw=0` across every TU.

---

## Wave 4 — LP64 / LLP64 PC-Port ABI Readiness (Zero Regression on N64)

Goal: Make the entire matched C codebase **100% safe to compile natively on 64-bit Linux (LP64) and Windows (LLP64)** with identical struct layouts and zero ABI bugs, while keeping the N64 MIPS ROM **100% byte-exact (`VERIFY_ROM: GREEN`)**.

- **Wave 4A — Cross-TU Function Prototype & ABI Unification**:
  - Fix all function definitions and cross-TU `extern` declarations to exact LP64/LLP64-safe pointer, float, and return-type signatures (never pass a pointer as `s32`, never mismatch `f32`/`s32` or `void`/`s32` across TUs).
  - Target: **`0` cross-TU function ABI conflicts across all TUs**.
- **Wave 4B — Global Pointer Externs & `*(T **)` Derefs**:
  - Convert all raw pointer extern globals (`extern T *g_foo;`) and raw `*(T **)` pointer-cell dereferences in guest memory to `RE2_PTR_CELL(T)` / `RE2_PTR_LOAD` / `RE2_PTR_STORE` (`gptr=0`, `pp=0`).
- **Wave 4C — Struct Pointer Fields**:
  - Convert every raw pointer field (`T *field`) and function-pointer field (`ret (*cb)(...)`) inside guest-memory structs to `RE2_PTR_CELL(T)` / `RE2_FPTR_CELL(FnT)` (4 bytes on both N64 ILP32 and host LP64/LLP64, preserving exact GCC 2.8.1/2.95.1 codegen on N64 and zero struct-layout shift on 64-bit hosts!).
  - Target: **`0` raw struct/global pointer cells remaining**.
- **Wave 4D — Host LP64 Warning Cleanliness**:
  - Compile every TU with a host 64-bit compiler syntax/warning check (`-Wall -Wint-to-pointer-cast -Wpointer-to-int-cast`) and eliminate all `int-to-pointer-cast` / `pointer-to-int-cast` warnings cleanly using `RE2_PTR(T, h)` / `RE2_PTR_ADDR(p)` (`uintptr_t`-safe on both Linux LP64 and Windows LLP64!).

---

## Post-Port Hygiene Rules (During `pc_port/` Development)

- Never add raw host pointers to guest N64 structs; always wrap guest pointers in `RE2_PTR_CELL` / `RE2_FPTR_CELL`.
- Document every `#ifdef PC_PORT` block with **both** the N64 big-endian/MIPS behavior and the PC host requirement, and remove unnecessary `#ifdef PC_PORT` guards whenever portable C works for both.
- Always re-verify `make -C decomp verify` (`VERIFY_ROM: GREEN`), `check_all_dw.py` (`0 diffs`), and `make -C decomp hygiene` (`FAIL=0`) after any edit under `decomp/`.
