# `tools/algo_matcher` — Zero-LLM Algorithmic C Matching Toolkit (v6)

Modular, zero-peeking, Pure-C-hygiene-verified algorithmic C matching suite for N64 GCC 2.8.1 / 2.95.1 / KMC binaries.

## Architecture

1. **`binary_oracle.py`** — Zero-peeking ROM/binary static analysis:
   - Pure-Python MIPS instruction decoder & diff classifier (`frame_delta`, `reg_swaps`, `addu_commutes`, `sign_diffs`, `branch_likely_diffs`, `sched_swap_pairs`, `mul_nop_diffs`, `mem_off_diffs`).
   - Static compiler-profile fingerprinting (`gcc281_o2_asn64`, `gcc281_o2_nofix4300_asn64`, `gcc281_o2_uchar_asn64`, `kmc_o3_libultra`) + FPU intrinsic detection (`sqrt.s`/`abs.s`) + retail `.rodata` float/double binding (`@rodata_f32`/`@rodata_f64`) + `.rodata` verification (pure bytes, `<4 B` strings, pure `R_MIPS_32` jump tables, and reloc-masked tables).
   - Whole-program interprocedural ABI inference combining callee live-in/return writes with all callers' `$v0`/`$f0` reads across `boot + ovl01 + active overlay`.
2. **`global_struct_db.py`** — Whole-program zero-peeking shared struct, stride-array & interprocedural pointer-argument DB (~0.2–0.7 s per overlay group, cached):
   - Scans all retail functions in `boot + ovl01 + active overlay` (`config/functions.json` + extracted binary segments + `.s` symbol labels; zero peeking at `src/matching/`).
   - Builds symbol-independent `flat_addr_votes[exact_vma]` across the entire game, tracking GCC 2.8.1 `lui+ori` large-struct offsets (`0x18000` / `0x20000`, e.g. `D_800c76b0`), global pointers (`D_800ebb94`), and stride-iterated global arrays (`D_801310fc` stride 4).
   - Runs type-compatibility-guarded Union-Find over interprocedural call-site edges `(caller, arg_i) -> (callee, arg_k)` to unify shared pointer-argument structs (e.g., 133-field `Actor` struct + 53-field nested `f_234` sub-struct up to offset `0x4000`).
3. **`ir_context_m2c.py`** — **Tier A0** whole-program struct + ABI context -> native `m2c` re-decompilation:
   - Projects whole-program unified struct types and stride arrays into a compact `--context <ctx.c>` (using K&R `extern ret sym();` for pure-integer callees so `m2c` never drops unused call-site dummy arguments, while keeping explicit `f32`/`f64` prototypes) and invokes native `m2c --target mips-gcc-c --valid-syntax --stack-structs`.
4. **`tier_a_frontend.py`** — **Tier A** deterministic compiler-inverse C front-end passes (0 search):
   - A0 (`ir_context_m2c` whole-program + per-function fallback candidates in `seed_pool`), A1 (auto-profile, FPU intrinsics, `@rodata_f32`/`@rodata_f64`).
   - A3: Interprocedural callee prototypes, retail-verified `s16`/`u16` subword return inference (`sll/sra 16`, `andi 0xFFFF`), own `s32 -> void` fix, leading & middle pass-through arg recovery, and indirect fn-ptr pass-through.
   - A4/A2: Stack-struct coalescing (`&sp10/sp12/sp14`), split `spXX[N]` arrays, global aggregate-copy coalescing (`tbl = D_...`), exact stack-frame delta padding (Levers 8 & 40), and stack-slot decl-order swaps.
   - A6_pre/A6: Coupled loop-pointer GIV un-splitting (`var_a1 = var_a0 + K`), split global base folding (`&D_... + 0x6000` / `+ 0x18000`), and alignment-checked `typedef struct` / `union` synthesis (with pointer-scaling guards on bare `ptr + off`).
   - A5: Unconditional overflowing-store fixes (`*(u8*)=0x100 -> s16*`), odd-offset-safe signedness/width flips, and raw numeric pointer symbolization (`*(T *)0x80XXXXXX -> extern T D_80XXXXXX`).
   - A7: Int-to-float cast split, safe single-use temp un-hoisting (no memory-deref duplication), comparison flipping, switch tail-unmerging, GIV `for` un-reduction, loop countdown normalization, post-increment `while` tests, and sign-bit / flag ternary recovery.
5. **`tier_b_whitebox.py`** — **Tier B** parallel white-box GCC `-g -dl -dg -dS` RTL/STABS analytical solver:
   - Exact `PC -> C line` hotspot mapping via `mips-linux-gnu-objdump -d -l` (including `static __inline__` helpers above the target function), `.stabs` variable-to-hard-reg, and `.lreg`/`.greg` priority & `REG_N_SETS` parsing.
   - Parallel rules (up to 240 candidates/round) covering Levers 1/13/15 (decl/stack-slot swaps, analytical `do{}while(0)` depth `k`, loop-latch `do{}while(0)`, prioritized contiguous 2–4 statement slice moves, single moves, pairwise swaps), Levers 26/42 (`REG_N_SETS == 1`, block-to-function hoisting), Levers 18/39/41/47 (`extern [1]` scalars & structs, alias-set-0 unions), Levers 20/22/24/30/38/43/44 (safe-anchor `.greg`-targeted dead blocks & exit XOR cycles), hotspot expression rewrites (balanced RS-2 `addu` / bound-temp / inverse RS-2 / pointer `+=`, call-arg & `if` subexpr extraction, balanced comparison-operand commute, pure-regalloc temp splitting, indirect callee extraction, subword param widening, repeated-lvalue CSE, Lever 36 masks), and Levers 6/33/45 (`reorg.c` branch/return shapes).
6. **`tier_c_hotspot_search.py`** — **Tier C** parallel STABS-hotspot-scoped beam search + `decomp-permuter` fallback:
   - Focuses parallel compilation on mismatching C lines with adaptive STABS hotspot refresh, balanced-paren subexpr hoisting, contiguous slice moves, and strict `asm_hygiene_check.py --strict` gating.
   - Automatic `decomp-permuter` AST randomizer fallback on tight near-misses (`1 <= dw <= 12`, `size_diff <= 8`), running a STABS-hotspot `#pragma _permuter randomizer start/end` scoped pass (40% budget) followed by full-function fallback (60% budget), returning partial improvements for a final white-box Tier B polish (`Tier_C_perm+B`).
7. **`solver.py`** — End-to-end CLI/library orchestrator (`Tier A -> Tier B -> Tier C -> Tier C+B -> Tier_C_perm -> Tier_C_perm+B`) with an exact-`dw` non-regression safeguard.
8. **`first_pass_hillclimb.py`** — Automated zero-LLM batch first-pass hill-climbing runner (`Tier A0/A -> Tier B -> multi-restart clean-first STABS-hotspot hill-climbing -> post-HC Tier B`). Accepts `--group <ovl|all>`, `--wip-pack <glob>`, `--manifest <json>`, or single `--input`, and exports `matched/*.c`, `near_misses/*.c`, and `near_misses_queue.json` ready for `batch_permuter.py` or an LLM wave.
9. **`batch_permuter.py`** — Automated zero-peeking batch `decomp-permuter` runner. Auto-detects profile, preserves `@rodata_*` directives, assembles `target.o` from `m2c_asm/*.s` (or raw retail `.word` fallback), runs a 2-phase STABS-scoped + full-function `--stack-diffs` schedule, verifies strict Pure-C hygiene, hands partial improvements to a final Tier B polish (`perm+Tier_B`), and optionally exports persistent workspaces via `--keep-workspaces`.
10. **`benchmark.py`** — Zero-peeking stratified trial runner & post-hoc ground-truth comparator against `decomp/src/matching/`.

## Usage

### Recommended Automated 2-Stage Pipeline (First-Pass Hill-Climb → Batch Permuter)
```bash
# Stage 1: Fast zero-LLM first pass over an overlay (or --wip-pack for LLM WIPs)
python3 tools/algo_matcher/first_pass_hillclimb.py \
  --group ovl22 --max-size 600 --hc-iters 45 --hc-time 12 --jobs 4 \
  --out-dir /tmp/ovl22_pass1

# Stage 2: Automatically permute all dw <= 12 near-misses from Stage 1 (+ Tier B polish)
python3 tools/algo_matcher/batch_permuter.py \
  --manifest /tmp/ovl22_pass1/near_misses_queue.json \
  --max-dw 12 --timeout 30 --jobs 4 \
  --out-dir /tmp/ovl22_perm --keep-workspaces /tmp/ovl22_perm_ws

# Or run the same 2-stage flow on pre-Hard / post-LLM WIP packs:
python3 tools/algo_matcher/first_pass_hillclimb.py \
  --wip-pack "decomp/build/hard_h1_packs/*.json" --max-dw 20 --jobs 4 \
  --out-dir /tmp/h1_pass1
python3 tools/algo_matcher/batch_permuter.py \
  --manifest /tmp/h1_pass1/near_misses_queue.json --max-dw 12 --timeout 45 --jobs 4 \
  --out-dir /tmp/h1_perm
```

### Single Function
```bash
python3 tools/algo_matcher/solver.py \
  --input <m2c_or_wip.c> --vma 0x80035c9c --size 288 --sec .ovl01.text1 \
  --name func_80035c9c --out /tmp/matched.c
```

### Stratified Zero-Peeking Trials
```bash
# End-to-end from raw m2c baselines
python3 tools/algo_matcher/benchmark.py --mode m2c \
  --n-w1-6 20 --n-w7-12 20 --n-w13-14 10 --n-hard 10 \
  --tier-c-iters 35 --tier-c-time 8 --jobs 4 --seed 42 \
  --json-out /tmp/trial_m2c.json

# Endgame polish from pre-Hard WIPs (hybrid LLM-draft + algo-polish workflow)
python3 tools/algo_matcher/benchmark.py --mode wip \
  --n-wip 30 --max-wip-dw 25 --tier-c-iters 45 --tier-c-time 12 --jobs 4 --seed 42 \
  --json-out /tmp/trial_wip.json
```

## Empirical Progression (Zero-Peeking RE2 Benchmarks, v3 → v5 → v6)

All 96/96 saved v6 matched `.c` outputs pass `decomp/tools/asm_hygiene_check.py --strict` (`FAIL=0`) with 100% profile agreement against `decomp/config/tu_map.json` and 0% Lever 30 usage on `m2c` matches.

| Benchmark Tier | v3 (`s42+s99`) | v5 Same 4 Seeds (`s42..s2025`, uniq / trial-avg) | v6 Same 4 Seeds (`s42..s2025`, uniq / trial-avg) | v6 All 5 Seeds incl. untouched `s31415` (330 uniq funcs) |
|---|---:|---:|---:|---:|
| `w1_6` (raw `m2c`) | 27.5% (19.7% B) | 39.2% / 40.0% (38.6% B) | **45.6% / 46.2%** (44.6% B) | **38.4% / 39.0%** (35.8% B) |
| `w7_12` (raw `m2c`) | 5.0% (4.2% B) | 9.8% / 10.8% (9.0% B) | **13.1% / 13.8%** (11.1% B) | **11.7% / 12.9%** (11.3% B) |
| `w13_14` (raw `m2c`) | 0.0% | 3.4% / 3.3% | **3.4% / 3.3%** | **2.6% / 2.5%** |
| `hard_wip` (WIP `dw<=25`) | 22.2% (19.1% B) | 28.9% / 31.7% (25.7% B) | **31.1% / 33.3%** (26.3% B) | **28.3% / 30.0%** (25.1% B) |
| Lever 30 usage (`m2c` / `wip`) | 0% / 16.7% | 0% / 7.7% | **0% / 7.1%** | **0% / 6.7%** |
| Est. RE2 token savings (strict / hybrid) | 11.4% / 16.7–29.3% | 17.0–18.1% / 23.5–34.9% | **19.2–20.1% / 26.0–36.4%** | **16.9–17.8% / 23.2–34.5%** |
