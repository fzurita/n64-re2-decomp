# N64 PC Port Lessons Learned (IJIM → Battle for Naboo → Rogue Squadron → Resident Evil 2)

This document synthesizes the engineering lessons, architecture evolution, and concrete bug fixes mined from **163 PC port commits** across the three sibling Factor 5 N64 decompilations:

- **`n64-ijim-decomp`** (*Indiana Jones and the Infernal Machine*, 67 `pc_port/` commits, `de1d766`..`37683d2`)
- **`n64-battle_for_naboo_decomp`** (*Star Wars: Episode I — Battle for Naboo*, 51 `pc_port/` commits, `847b973`..`d8f60d8`)
- **`n64-rs-decomp`** (*Star Wars: Rogue Squadron*, 45 `pc_port/` commits, `cd86467`..`5adbd6f`)

Every section captures **what broke in practice**, **the exact fix that won**, and **how it applies directly to Resident Evil 2 N64 (`n64-re2-decomp`)**.

---

## 1. Core Architectural Choices That Won

### 1.1 Zero-Duplication Build Against `decomp/src/`
- **Compile matched C TUs directly** into a single static library (`libmatched_game.a`) linked with `-Wl,--whole-archive` so every matched function appears in the host binary's symbol table for runtime guest-VA ↔ host-fnptr binding.
- **Keep `decomp/src/` 100% N64 byte-exact (`VERIFY_ROM: GREEN`)**:
  - Use the zero-overhead portability macros already in `decomp/include/types.h` (`RE2_PTR_CELL`, `RE2_FPTR_CELL`, `RE2_PTR`, `RE2_PTR_ADDR`, `RE2_BE16/32`, `RE2_U32_*`, `RE2_RET_ABI`, `RE2_PHYS0_GUARD`).
  - Keep compatibility overrides (`pc_port/src/matched_compat/`) minimal (RS64 has 5; BFN64 has 8; IJIM shrank from 62 → 4).
  - Apply PC-only enhancements (widescreen, 60 FPS, HD HUD, savestate hooks) as **zero-fuzz unified diffs** (`pc_port/patches/decomp/*.patch`) via a pure-Python applier (`apply_decomp_patches.py`) into `${CMAKE_BINARY_DIR}/patched_decomp` at configure time.
  - Use GNU `ld --wrap=<sym>` + `-u __wrap_<sym>` to cleanly intercept DMA, overlay loads, audio/SP tasks, asset loaders, and inert audit hooks without modifying game C files.
- **Do NOT use Libultraship** (IJIM abandoned it: unified TUs broke per-TU exclusion and caused symbol collisions/crashes). A compact custom `libultra` HLE (`pc_hle_os.c`, `pc_hle_thread.c`, `pc_hle_spdma.c`, `pc_hle_libultra.c`) is dramatically smaller, faster, and deterministic.
- **ROM-free builds & distribution** (IJIM `2b8c78b`, BFN, RS): Commit **zero** retail ROM bytes or binary blobs. Commit only metadata (`pc_port/src/loader/pc_embedded_meta.c`: section `(guest_va, size, rom_off, kind, ovl_id)` + `(guest_va, ovl_id, sym_name)` fnptr rows). At runtime, load all `.data`/`.rodata`/compressed assets directly from the user's retail `.z64`.

### 1.2 Sparse 32-Bit Guest Virtual Address Mirror (`pc_guestmem.c`)
- Map N64 address space verbatim so `(void *)(uintptr_t)guest_va` works natively with zero pointer translation:
  - **`[0x20000000, 0x30000000)`**: Pre-reserved `< 2 GiB` fiber stack pool (64 slots × 4 MiB + guard pages), reserved **before** SDL3/Vulkan/audio init so stack-local addresses (`&local`) fit losslessly in 32-bit `Re2Ptr32` cells.
  - **`[0x80000000, 0xA0000000)` (KSEG0)** and **`[0xA0000000, 0xC0000000)` (KSEG1)**: Mapped to offset `0` of the **same** sparse backing (`memfd_create` on Linux; `CreateFileMappingA` + `MapViewOfFileEx` on Win64), giving hardware-exact KSEG0/KSEG1 uncached aliasing.
  - **Guard regions (`PROT_NONE` / `PAGE_NOACCESS`)**: Leave unmapped holes non-accessible identically on Linux and Windows (BFN `f02cd03`) so wild pointers fail loudly and consistently.
- **Critical OS Traps**:
  1. **Linux 6.10+ `brk`-ASLR collision** (IJIM `6049004`, BFN `62d514a`, RS): Modern Linux kernels can randomize `[heap]` up to +1 GiB past `end_data`, colliding with `[0x20000000, 0x30000000)` or `[0x80000000, 0xC0000000)`. At the top of `main()`, check `sbrk(0) >= 0x18000000`; if so, call `personality(ADDR_NO_RANDOMIZE)` and `execv("/proc/self/exe", argv)` once (guarded by an env var). Always use `MAP_FIXED_NOREPLACE` so collisions fail loudly with `EEXIST`.
  2. **Win64 `KUSER_SHARED_DATA` & `MapViewOfFileEx`** (IJIM `7ba4bdd`, BFN, RS): NT permanently reserves `0x7FFE0000..0x7FFF0000` (so any low/KUSEG mapping must stop at `0x7FFE0000`), and `MapViewOfFileEx` returns `ERROR_INVALID_ADDRESS` (487) over an existing `VirtualAlloc(MEM_RESERVE)` range — map directly into free VA space instead.
  3. **Non-PIE `< 4 GiB` code model**: Compile with `-fno-pie -mcmodel=large` + `-no-pie` (Linux) and `-Wl,--image-base,0x00400000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va` (Win64) so **every host function pointer fits in 32 bits** and can be stored directly in guest `RE2_FPTR_CELL` fields with zero trampolines.
  4. **Writable `.rodata` / `.rdata`** (RS `204fa05`, BFN `e7a8f03`): N64 string literals live in writable RDRAM and retail C occasionally mutates them in place. Make the host binary's `.rodata` (`mprotect`) / PE `.rdata` (`VirtualProtect`) read-write at startup.
  5. **Do not strip `pc_port_boot.exe` on Windows** (BFN/RS): Runtime fnptr joining reads `/proc/self/exe` ELF64 `.symtab` on Linux and PE-COFF symtab via `GetModuleFileNameA` on Windows.

### 1.3 Compiler Safety Flags for Decompiled C
Decompiled C inherits GCC 2.8.1/2.95.1/KMC idioms that modern GCC treats as UB and aggressively miscompiles. Always compile `matched_game` with:
```cmake
-std=gnu99 -O2 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks
-fno-aggressive-loop-optimizations -fno-inline -fno-ipa-cp -fno-ipa-sra -fno-peephole2
-fno-pie -mcmodel=large
```
- **`-fno-aggressive-loop-optimizations`** (IJIM `54ee20c`): Without this, GCC `-O2` proved adjacent-struct-field array indexing was UB and silently deleted an entire ledge-grab return path!
- **`musyx/runtime/snd_midictrl.c` pinned to `-O0`** (IJIM/BFN): Bisected `-O2` divergence in MusyX MIDI voice control (~0.01% CPU cost).
- **Avoid `PC_PORT_HLE_ZLIB=ON` by default** (BFN `6cfe8a2`, IJIM `312f070`): Compiling retail `boot/zlib/*.c` natively avoids both MinGW cross-build failures (no host `libz`/`dlfcn`) and Linux `libz.so.1` PLT/GOT symbol collisions (where host libraries calling `inflate*` accidentally jump into guest `zlib`!). If host PNG writing is needed, write a tiny self-contained stored-DEFLATE `pc_png_*` writer without linking `<zlib.h>`.

---

## 2. Threading, Fibers, Timing & Determinism

### 2.1 Cooperative User-Space Fibers + Tick-Token Scheduler
- Execute all guest `OSThread`s cooperatively on **one host OS thread** using a 16-instruction x86-64 assembly fiber switch (`pc_fiber_switch.S`, ~4 ns/switch vs ~22 µs futex). Strictly one guest thread executes at a time, matching single-CPU R4300i semantics and eliminating data races in game code.
- **Win64 Fiber Switch Mandatory Requirements** (IJIM `7ba4bdd`, `c4d70b1`; BFN `dd6f854`; RS `544cf2e`):
  - MS x64 ABI requires a 256-byte context saving `rbx, rbp, rdi, rsi, r12-r15, rsp, rip`, **`xmm6..xmm15`**, AND **NT TEB `StackBase` (`%gs:0x08`) + `StackLimit` (`%gs:0x10`)**, plus 32-byte shadow space in trampolines. Without TEB updates, NT APIs and `__chkstk` fault on custom `< 2 GiB` stacks.
  - **MinGW `winpthreads` stack trap**: `pthread_attr_setstack()` is silently ignored by winpthreads, leaving threads on `> 4 GiB` ASLR stacks! Any fallback pthread must explicitly switch `%rsp` + TEB onto a `< 2 GiB` slot and restore them via `pc_hle_pthread_exit()` before exiting.
  - **MinGW `emutls` trap** (BFN `179aa1d`, IJIM `00a227c`, `ffe65b3`): Never use host `__thread` TLS for per-guest-thread state! In cooperative fibers all guest threads share one OS thread (so `__thread` leaks across yields), and on MinGW GCC hoists `__emutls_get_address()` across `pc_fiber_switch()` (crashing after savestate restore). Index per-fiber state by guest fiber slot (`[0..63]`), clear on `osDestroyThread`, and serialize in savestates.
- **Cooperative Yield Points**:
  - Switch on natural blocking points (`osRecvMesg`/`osSendMesg`, `osYieldThread`, `osStopThread`/`osStartThread`, `osSetThreadPri`, VI-field quantum).
  - Empty `OS_MESG_NOBLOCK` poll loops must yield after a miss threshold (raised to `1024` in BFN `dd6f854` / RS `4042fd7`, reset on PI DMA so streaming bursts don't falsely yield).
  - Pure memory-polling spin-waits across threads (e.g. MusyX `_streamWaitAllIdle` in BFN `b1fef0b`, IJIM `7048d69`) MUST call an explicit cooperative yield under `PC_PORT`.
  - **Reclaim exited thread slots** (IJIM `085b7e6`) when `PC_MAX_THREADS` is hit during long sessions.
- **Host-Atomic Message Queues**: Replace libultra's 4 message-queue TUs (`createmesgqueue`, `jammesg`, `recvmesg`, `sendmesg`) with host-atomic 4-byte slot HLE (`pc_hle_os.c`).

### 2.2 Virtual Clock & Pacing
- **Zero wall-clock leaks into guest** (IJIM `a48be9e`, `dfc904e`; RS `86974f8`, `c7629b1`): Every guest-visible clock (`osGetCount`, `osGetTime`, `__osBaseCounter`, VI retraces) MUST derive solely from the virtual tick counter (`osClockRate = 62.5 MHz * 3 / 4 = 46.875 MHz`, `781,250` COP0 counts per 60 Hz NTSC VI field). Wall-clock leaks cause RT64 shader-compile hitches to spike guest `dt` and break physics/collision!
- **Default PI DMA to instant on PC** (IJIM `f1d847d`, BFN `dd6f854`): Emulating slow DOM1 cart latency causes multi-frame streaming stalls; keep optional `PI_TIMING=1` only for differential oracle testing.
- **Win64 high-resolution pacing** (IJIM `085b7e6`, BFN `95aa287`, RS `a71dcf1`): MinGW `clock_nanosleep(CLOCK_MONOTONIC, ...)` fails with `EINVAL` and returns immediately! Use `timeBeginPeriod(1)` + `CreateWaitableTimerExW(..., CREATE_WAITABLE_TIMER_HIGH_RESOLUTION)` + sub-0.5 ms spin finish + drift re-anchor.
- **Exact `OSViContext` sizing & swap parity** (RS `a9bb231`): Assert `sizeof(GuestOSViContext) == 0x30` with `_Static_assert` and ensure `__osViSwapContext` copies `*__osViNext = *__osViCurr`, or every alternate VI retrace is silently dropped (halving framerate!).

---

## 3. Endianness, Static Data Layout & ABI Pitfalls

### 3.1 Static `.data` / `.rodata` Endian Conversion (`gen_data_layout.py`)
Never blindly byte-swap `.data` as `u32[]` or guess ASCII strings heuristically!
1. Generate a compiler-verified span table `pc_data_layout_table.c` assigning **100% of every static data section** an explicit width (`1`, `2`, `4`, `8`), aborting at boot if coverage != `section_size`.
2. **Watch for IEEE-754 float/double constants masquerading as ASCII** (RS `107509d`, BFN `43c1f42`): e.g. `3.8f = 0x40733333 = "@s33"`, `0.9f = 0x3F666666 = "?fff"`. Reject float/double prefixes in any string heuristic!
3. **Watch for oversized `width=1` blobs** (RS `978e014`): Marking `msx_hw_ucode` too large suppressed endian-swapping of 7 adjacent MusyX pitch/volume/sine tables, causing total silence.
4. **Watch for special non-ASCII string bytes** (BFN `509fd8f`): Copyright/trademark/color-escape control bytes (`0x01..0x07`, `0x99`, `0xA9`, `0xAE`) appear inside valid strings; multi-dimensional C arrays (`s8[][4]`, `u16[][18]`) must be parsed cleanly by `gen_data_layout.py`.
5. **Only patch guest fnptrs inside `width=4` spans** (`pc_loader.c`).

### 3.2 Streamed ROM Assets (`pc_asset_endian.c`)
- **Golden rule**: PI DMA delivers **raw big-endian ROM bytes verbatim** so guest `zlib 1.0.4`, `libjpeg`, MPEG-2 bitstream, texels, and MusyX ADPCM streams run unmodified.
- Swap structured game assets **once** at exact load boundaries via `--wrap=` hooks, double-checking every mixed-width struct (especially `s16[3]` + `s8[3]` normal tails and `u8` vs `u16` trailing fields — IJIM `3de77de`, `ebac8f1`; BFN `fb6487a`).

### 3.3 C ABI & Endianness Bug Taxonomy (Audit Early!)
1. **x86-64 `s32` → Pointer Sign-Extension (`cltq`)** (IJIM `d3f6035`, `ffe65b3`; BFN `b1fef0b`): Any KSEG0 pointer (`0x80xxxxxx`) passed through `s32` gets sign-extended to `0xFFFFFFFF80xxxxxx` → instant SIGSEGV. *(RE2 Wave 4A–4D already eliminated all 158 non-upstream TUs' `-Wint-to-pointer-cast` / `-Wpointer-to-int-cast` / ABI conflicts!)*
2. **Narrow-Return ABI Mismatches (`RE2_RET_ABI`)** (IJIM `4008c37`, BFN `2213932`, RS `d5b94f3`): MIPS promotes `u8`/`s8`/`u16`/`s16` returns to full 32-bit `$v0`; x86-64 leaves upper bits of `eax` garbage. Verify return signedness/width across every cross-TU extern and dispatch table.
3. **Win64 LLP64 `long` Truncation** (IJIM `81c6b36`, BFN `1c7eb43`, RS `9d8780e`): On Win64 `sizeof(unsigned long) == 4`! Never use `long`/`unsigned long` for pointer-sized integers or `size_t`/`uintptr_t` (`musyx_types.h` and `types.h` in RE2 already use `__SIZE_TYPE__` / `__UINTPTR_TYPE__` / `unsigned long long`).
4. **BE Sub-Word & Union Puns** (IJIM `899fb77`, `01225b0`, `ebac8f1`; BFN `71f4626`, `95aa287`; RS `358c33a`, `e284e61`): Retail C frequently reads byte `+3` or low halfword `+2` of a BE `u32` (including MusyX `voiceFree` slot byte `+0x27` and `SynthMasterFaderVoiceView` `{hi, lo}` union!). Use `RE2_U32_B*` / `RE2_U32_LO16` / `RE2_BE_SUBWORD_U16`.
5. **Negative `float → (u32)` UB on x86-64** (RS `e284e61`): MIPS `cvt.w.s`/`trunc.w.s` produces signed 32-bit; `(u16)(u32)neg_float` is UB/saturated on x86-64 → cast `(s16)(s32)f`.
6. **In-Place Pointer Aliasing in ASM→C Rewrites** (IJIM `085b7e6`, `01225b0`): MIPS math ASM loads inputs into registers before writing outputs, so callers freely pass `dst == src`. Every C rewrite of MIPS math ASM (especially RE2's 9 GTE matrix/vector ops!) MUST write results via temporary locals before storing to `dst`.
7. **Unsequenced Argument Evaluation & Stack Spills** (BFN `159576d`, `179aa1d`): MIPS GCC 2.8.1/2.95.1 evaluates arguments left-to-right; x86-64 GCC evaluates right-to-left. Out-of-bounds negative array indices harmlessly hitting MIPS stack padding can corrupt spilled locals on x86-64.
8. **N64 Lacks MMU Faults on NULL/0xFFFF Reads** (IJIM `ffe65b3`, RS `114edd1`, `bf290fe`): Reading phys 0 (`NULL`) or sentinel `0xFFFF` indices reads harmless data on N64 but SIGSEGVs on x86-64 → guard with `RE2_PHYS0_GUARD` / bounds checks.

---

## 4. Graphics, RT64, Interactive Chrome & Win64 Cross-Build

### 4.1 Unified RT64 Fork (`fzurita/rt64` branch `f5-pc-port`)
- All three sibling ports consolidated ~30+ local RT64 patches into **`https://github.com/fzurita/rt64` branch `f5-pc-port`** (fetched via `pc_port/tools/vendor_rt64.sh` with pinned SHA `fbdada36482a27f2dd3d8af5d0d0e34e86aebfbf`), giving zero repo-local RT64 patches.
- **Sync & Reset Invariants**:
  - Guard all RT64 bridge calls with `std::recursive_mutex g_gfx_mu` + `g_gfx_closing` shutdown flag (RS `a266667`, BFN `18813b3`).
  - Re-assert `setRefreshRate()` before **every** `processDisplayLists()` call because `RT64::State::fullSync()` resets `extended.refreshRate` to `UINT16_MAX` every frame (RS `4042fd7`).
  - Service SP DMA synchronously inside `--wrap=__osSpRawStartDma` with full 64-bit `host_dram_ptr` (Win64 `204fa05`, IJIM `c4d70b1`), and keep an 8-entry OSTask snapshot ring because audio and graphics tasks overwrite the same `DMEM+0xFC0` slot (IJIM `pc_hle_spdma.c`).
- **Single-Window / Single-ImGui-Context (`ws2Window`)** (IJIM/BFN/RS):
  - Own **one** SDL3 window (RT64's) and **one** Dear ImGui context (RT64 Inspector's). Draw custom menus inside `Inspector::newFrame()` under `inspectorMutex`.
  - Disable Dear ImGui's automatic gamepad polling (fixes Windows deadlock on first analog-stick move between `inspectorMutex` and SDL joystick lock — IJIM `e220aad`), drain SDL's event queue every poll tick (prevents 65k event queue freeze — IJIM `d3f6035`), and queue SDL events for the ImGui thread (RS `c7629b1`).
- **Win64 Cross-Build Hygiene** (IJIM/BFN/RS):
  - Use `x86_64-w64-mingw32-{gcc,g++}-posix` with `-static -static-libgcc -static-libstdc++` and header-only `win32_shims/{dlfcn.h,execinfo.h}`.
  - **Never** force-include a `winport.h` with `#define free(...)` (breaks RT64/plume C++ methods!).
  - Use `MoveFileExA(..., MOVEFILE_REPLACE_EXISTING)` instead of POSIX `rename()` for atomic saves on Windows (IJIM `42b66fd`).
  - Install a Win32 Vectored Exception Handler (`win_crash_veh`) printing module RVA + stack trace on crash (RS `d287274`, BFN `1c7eb43`).

---

## 5. Audio: MusyX RSP HLE & Glitch-Free SDL3 Output

- **Direct MusyX v1 DSP HLE** (`pc_hle_spdma.c`, proven in RS64 for the exact same `RSP mixer V1.1` / `VOICE_REC_RS` microcode used by RE2!):
  - 4-bit MusyX ADPCM (raw BE16 codebook + 40B frames from ROM) + CPU-decoded GSM PCM16 streams (host-LE in RAM), 4-tap polyphase resampling LUT, 4-ch Q16 envelope ramps, studio reverb, Dolby Pro Logic fold into 192-frame (`0x300` B) stereo subframes.
  - **Three-part anti-crackling architecture from RS64 (`978e014`, `e6c1cf1`, `86974f8`)**:
    1. **Direct DSP audio sink (`pc_spdma_set_audio_sink`)**: Push freshly synthesized 192-frame subframes straight to SDL3 from the DSP output stage instead of tapping the 8-slot RDRAM AI ring (which laps and replays stale audio during GPU hitches).
    2. **Sub-VI AI DAC interrupt pacing**: Pace `OS_EVENT_AI` independently from 60 Hz VI at the exact `AI_DACRATE` period (`48681812 / (dac + 1)` → ~8.7 ms at RE2's `22,050 Hz`), not once per VI tick!
    3. **Adaptive SDL3 rate control**: Target ~100 ms buffered and steer `SDL_SetAudioStreamFrequencyRatio` within `±2%` with 64-frame clickless fade-in on flush/underrun/speed change; ensure queue cap > preroll threshold so fast-forward never deadlocks audio resume.
- **MusyX Known LE Fixes**: Check `voiceFree` slot byte (`899fb77`), `SynthMasterFaderVoiceView` `{hi, lo}` union (`01225b0`), ADSR table endianness (`ebac8f1`), and division-toward-zero in DC decay (`ab1468f`).

---

## 6. Verification & Testing Strategy (Build Early!)

1. **Four Build Targets**:
   - `build_stub`: Fast headless stub (no GPU/SDL, ~500× realtime) for boot/logic/determinism/CI soaks.
   - `build_offline`: RT64 headless Vulkan PNG capture (`--shot-vi` / `--shot`) for visual regression testing.
   - `build_interactive`: Full windowed SDL3 + RT64 (Vulkan/D3D12) + Dear ImGui + audio + gamepad + launcher.
   - `build_win`: Linux → Win64 MinGW static cross-build with automated ROM-free & DLL-allowlist release audit.
2. **Differential Verification**:
   - Unit/fuzz tests for the 12 ASM→C rewrites (9 GTE matrix/vector ops + 3 GSM 06.10 DSP ops) and 5 custom RSP pixel tasks (`scale_blit`, `yuv2rgb_16/32`, `fb_blend_16/32`) directly against retail MIPS / Ares reference output.
   - Deterministic `[virtsig]` virtual-clock checksums + scripted pad replay (`RE2_PAD_SCRIPT`) + Ares differential oracle for boot, title, new game, room transitions, combat, pause/inventory, saves, and FMV.
   - Inert env-gated `--wrap` audit hooks (`RE2_AUDIT_ROOM`, `RE2_AUDIT_INVARIANTS`) for automated room/enemy/4MB+8MB soak tests.

---

## 7. Resident Evil 2 N64-Specific Architectural Advantages & Blueprint

Applying the lessons above to RE2 N64's verified runtime architecture yields major simplifications over IJIM/BFN/RS:

| Area | RE2 N64 Specifics | PC Port Design |
|---|---|---|
| **3D / 2D Graphics Microcode** | **Stock Nintendo `F3DEX.Rej fifo 2.06` + `S2DEX fifo 2.06`** (with mid-DL `G_LOAD_UCODE` switching) — NOT custom Factor 5 3D ucode! | **Supported out-of-the-box by `fzurita/rt64` (`f5-pc-port`)!** Zero custom 3D RSP microcode HLE required. |
| **5 Custom RSP Pixel Tasks** | `scale_blit` (JPEG BGR24→RGBA5551 for every pre-rendered room BG), `yuv2rgb_16/32`, `fb_blend_16/32` (FMV) — dispatched via `n64_sched_submit_custom_task` | Intercept the 5 ucode addresses inside `pc_hle_spdma.c` and execute clean ~150-LOC host C implementations directly on RDRAM! |
| **Audio** | **MusyX v1.1 (`RSP mixer V1.1`, `22,050 Hz`)** + GSM 06.10 speech (3 ASM DSP fns) | Reuse RS64's proven MusyX v1 DSP HLE + direct sink + sub-VI AI pacing + IJIM/RS/BFN's bit-exact C GSM 06.10 decoder! |
| **PSX GTE Math ASM** | 9 MIPS-III functions (`0x80041fe0..0x80042824`; note `gte_mul_matrix2_asm` is 32B copy and `gte_transpose_matrix_asm` is 20B rot copy!) | Clean ~120-LOC C implementations in `pc_hle_re2_asm.c` with temporary output buffering for in-place aliasing safety (`out == in`). |
| **34 Dynamic Overlays (`ovl02..38`)** | Zero cross-overlay symbol collisions, zero shared overlay globals; 33/34 overlays have mutable `.data` (98.6 KiB total); dual-slot enemy relocation (`0x80161cf0` / `0x8016e880`) | Compile **all 34 overlays natively** into `libmatched_game.a`! Assign each overlay a **dedicated non-overlapping `.data` guest-VA range** (keep `ovl03_data` at `0x80160410`, place the rest in `[0x80800000, 0x80880000)` inside the KSEG0 mirror). Point both `g_em_slot0_*_entry` and `g_em_slot1_*_entry` to the single native C entry function, and `--wrap` `mode_ovl_decompress` / `em_mgr_load_enemy_overlay` to refresh that overlay's `.data` from its pristine ROM snapshot on load! |
| **Saves & Expansion Pak** | 32 KiB Cartridge SRAM (`0x08000000`, `'BIO2'`, default enabled) + optional Controller Pak (`osPfs*`); 4 MiB or 8 MiB Expansion Pak (`g_os_mem_size`) | Back `osEPiStartDma` at `0x08000000` with atomic `.sra` persistence (`MoveFileExA`/`rename`), plus `osPfs*` HLE for Controller Pak; default `osMemSize = 8 MiB` (`0x00800000`) for 640×480 hi-res + dual BG cache. |
| **64 MiB ROM Archive (`rom_archive.c`)** | 8,091 entries (`zlib 1.0.4`, `RAW`, `RLE8`, `RLE16`, `RLE32`) | PI DMA reads raw BE bytes from the 64 MiB `.z64`; guest `zlib 1.0.4` + `rom_archive.c` + `libjpeg` + `ovl02` MPEG-2 decode natively; `pc_asset_endian.c` swaps structured game assets (RDT/SCD/SCA/EMD/TIM/MusyX) at load boundaries. |
| **LP64 / LLP64 Readiness** | Waves 0–4 already finished: `0` Wave 4A/4B/4C issues, **`158/158` non-upstream TUs compile `-Werror` clean on 64-bit GCC 14** | Ready for immediate compilation against `pc_port/` substrate on Day 1! |

---

## 8. PS1 → N64 Port Endianness & Data-Layout Pitfalls (RE2 Milestone 2 Discoveries)

Because *Resident Evil 2* N64 was ported from a little-endian PS1 codebase to big-endian MIPS (Angel Studios + Factor 5), it exhibits a unique hybrid of PS1 little-endian binary formats and N64 big-endian C codegen idioms that must be handled systematically on little-endian x86-64/ARM64 PCs:

1. **In-Memory 4-Byte Actor State Quads (`routine_0..3`, `move_no/move_cnt/blend_flg/step`)**:
   - Do **not** reverse the byte order of `{ u8 r0, r1, r2, r3 }` structs — hundreds of engine/animation/SCD functions read them as individual `u8` fields without unions.
   - Instead, keep memory layout natural `[b0, b1, b2, b3]` and wrap every packed 32-bit/16-bit constant or shift expression (`0x01010000`, `(r0 << 24) | (r1 << 16)`) with `RE2_BE4(...)` (`__builtin_bswap32`) / `RE2_BE2(...)` (`__builtin_bswap16`). **Critical**: use `__builtin_bswap32/16` rather than multi-evaluation shift macros so expressions like `actor_rand_u8()` inside packed writes are evaluated exactly once!
   - By contrast, genuine arithmetic `s32`/`u32`↔`{hi, lo}` and `u16`/`s16`↔`{hi, lo}` split-word unions (e.g., fixed-point 16.16 positions, `MATRIX` `tx_lo`/`tz_lo`) **must** flip to `{lo, hi}` on little-endian hosts (`z1_le_hilo_unions.patch`).
2. **N64 `.data`/`.rodata` Struct Layout Table (`gen_re2_meta.py`)**:
   - Scanning only primitive `u8`/`u16`/`u32` externs causes every `typedef struct` table (e.g., `StatUvRectU8`, `StatPosU16`, `MATRIX`, `SVECTOR`, `Vtx`, `uObjBg`) to default to `width=4`, corrupting UI coordinates, UVs, and identity matrices (`k_gte_identity_mtx` `0x1000` becoming `0x0010`).
   - Parse flat `typedef struct` definitions from both `decomp/include/**/*.h` and `decomp/src/**/*.c` into per-byte width patterns and walk **field-by-field** (checking alignment at each field's start offset, never per-byte!).
   - Verify whether each `u16[]` offset table is read via `camutil_bswap16` (PS1 LE, keep `width=1`) or indexed directly (N64 BE, swap at `width=2` — e.g., `k_msg_item_name_offsets_en` is native BE!).
3. **Avoid Double-Swapping Archive-Loaded Structures**:
   - When `rom_unpack_chunk_table` unpacks RLE/LZ chunks via `p0 | (p1 << 16)`, preserve the exact 32-bit word values rather than halfword-swapping twice between `rom_archive.c` and `skel_anim_engine.c` (`SkelAnimTableHdr`, `SkelHierarchyHdr`, `SkelRebuildHdr`).
   - Keep `E64`/`TIM` CLUT palettes in N64 BE RGBA5551 order so `G_LOADTLUT` feeds RT64 directly; `bswap16` only on CPU-side palette reads (`prim_draw_poly_ft4_rect`, `esp_swizzle_blood_clut`) and in `prim_load_clut_rect_swap`.
4. **Packed 2D Sprite / Quad Coordinates (`SPRT`, `POLY_FT4`, `POLY_GT4`)**:
   - `gfx_prim2d.c` reads natural `{ s16 x, y; u8 u, v; u16 tpage; }` structs, while PS1-origin callers (`esp_renderer.c`, `font_render.c`, `gameover_main.c`) packed BE `(x << 16) | y` words or called `gte_read_sxy_packed` into `{s16 x, y}` pairs. Always pack `(x & 0xFFFF) | (y << 16)` on LE (and beware `esprnd_emit_billboard_quads`, which reads `gte_read_sxy_packed` as an integer `(vx << 16) | vy`, so swap only at the struct-address call sites).
5. **LP64 `**` Out-Pointers into `RE2_PTR_CELL` & Big-Endian Bitfields**:
   - Never pass `&actor->shadow_info` (a 4-byte `RE2_PTR_CELL`) to a `void **` parameter on 64-bit PC (writes 8 bytes and clobbers the adjacent field!). Always type out-parameters as `RE2_PTR_CELL(T) *` (`lp64_outptr_and_bitfields.patch`).
   - Reverse GCC big-endian bitfield member order inside packed `u32`/`u16` structs on LE (`actor_kinematics.c`, `wpn_projectile.c`, `title_menus.c`, `asset_tag_lut.c`, `em_licker_*`).
