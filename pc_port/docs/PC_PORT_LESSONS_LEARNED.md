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

---

## 9. Complete Bug-Class Audit Checklist for Future N64 PC Ports

This master taxonomy synthesizes every real bug class uncovered across **IJIM**, **Battle for Naboo**, **Rogue Squadron**, and **Resident Evil 2** (including RE2's post-boot gameplay/endianness/timing/UI/CI sweep) so future N64 PC ports can audit and prevent them upfront as whole classes rather than one-off patches.

### 9.1 Endianness & Data-Layout Bug Classes (Audit Systematically via Static Scans)
1. **Packed Multi-Byte Constants & Bitmasks Written to Byte-Array Unions (`routine_0..3`, `anim_state`, `move_no/step`, `repeat_delay/rate`)**:
   - *Symptom*: Boss AI freezes, weapon states misfire, menu key-repeat fires every 2 frames (`0x0A02` read as `delay=2, rate=10`), or enemy animations lock.
   - *Root cause*: N64 MIPS GCC merges adjacent `u8` writes (`a=1; b=2; c=0; d=0;`) into a single `sw`/`sh` (`0x01020000` / `0x0A02`), or masks a `u32` byte-quad with `~0xFF` intending to clear byte 3. On LE hosts, byte order reverses.
   - *Prevention*: Keep byte-struct member order natural `[b0, b1, b2, b3]` and wrap every packed word/halfword constant or mask with header macros `RE2_BE4(...)` / `RE2_BE2(...)` (`__builtin_bswap32/16`, single-evaluation). Beware the inverse false positive: never wrap a native scalar passed by value as a `u32` integer argument (e.g. `blend_param` or `u16` bitflag `0x8000`).
2. **Split-Word Unions (`u32` ↔ `{u16 hi, lo}`, `u32` ↔ `{u8 b0..b3}`, `u16` ↔ `{u8 hi, lo}`)**:
   - *Symptom*: Controller Pak saving reads instead of writing (`SiPfsRwParam.mode.bytes`), item pickups / event triggers / typewriters / item boxes silently fail (`aot_trigger.c` SCD `u16`-swapped byte pairs), or MusyX voice/fader fields corrupt.
   - *Root cause*: Arithmetic unions or `bswap16`-loaded `u16` words overlaid with `{u8 hi, lo}` structs assume big-endian MSB-at-offset-0.
   - *Prevention*: Use `RE2_BE_PAIR(a, b)` and `RE2_BE_QUAD(a, b, c, d)` in `types.h` (zero `#ifdef`s in `.c` files). Audit every `union` containing both scalar (`u16`/`u32`/`s32`) and sub-word (`u8`/`u16`) members, AND check the inverse: independent `{ s16 x, s16 y }` spatial/rotation/velocity pairs (`SkelRotXY` passed to `gte_rot_matrix_yxz`, `{ s16 vel_x, vel_y }` / `{ s16 spd_z, pad }` at `Re2Actor+0x1E0`, `EspSlot.pos_xy`/`local_xy`/`offset_z_clut`) or independent `u8` counters merged into a `u16` zero-clear union must **not** use `RE2_BE_PAIR` — keep their natural memory order and use `RE2_BE_HW_SWAP` on any packed `(x << 16) | y` 32-bit writes instead!
3. **Sub-Word Global & Struct Offset Aliases (`+1`, `+2`, `+3` m2c/linker folds & local view overlays)**:
   - *Symptom*: Reading a `u8` or `u16` alias at `&word_global + 1/+2/+3` (e.g. `g_ending_snapshot_save_count`, `g_alligator_blast_yaw_lo`, `g_tyrant_bleed_hit_zone`), `*(u16 *)&actor->u32_field`, or a local TU struct defining a bare `u16`/`s16` at an offset written as `u32`/`s32` in another TU (e.g. `PlLocomotionActor.col_flg` / `PlayerTurnActor.col_flags` at `0x1AC` overlaying `Re2Actor.move_flags_1ac` breaking stair climbing, or `pos_x_lo`/`pos_z_lo`/`col_x_lo`/`col_z_lo` at `+2` inside `s32` coords) reads the wrong half/byte on LE.
   - *Prevention*: Bind low-subword linker aliases to the base word address on LE in `gen_*_meta.py` (`LE_SUBWORD_LOW_ALIASES`), read through `RE2_U32_HI16` / `RE2_U32_LO16` / `RE2_U32_B3` / `RE2_BE_SUBWORD_U16`, and audit all local struct views for bare `u16`/`s16`/`u8`/`s8` fields overlapping canonical `u32`/`s32` fields — wrapping them in `RE2_BE_PAIR(hi, lo)`.
4. **Static `.data`/`.rodata` Span Generator Pitfalls (`gen_*_meta.py`)**:
   - **Mid-array scalar alias truncation & array-to-scalar downgrade**: An `extern u16 elem_7;` pointing into the middle of a `u16[]` or `struct[]` array cuts the array's span short, leaving the rest of the table at default `width=4`; similarly, merging `extern Foo tbl[];` (`is_array=True`) with `extern Foo2 tbl;` (`is_array=False`) in another TU must never downgrade `is_array` to `False` (which truncated `g_wpn_aim_frame_params` to 4 bytes and scrambled every gun's aim/fire frame counts). Also audit every `extern u8 k_*[]` / `extern s32 k_*` global that is pointer-cast to another element width (`k_wpn_fire_aim_anim_ids` cast to `s16[5]`, `k_esp_common_bank_ids` cast to `u8*`, `k_partner_walk_anim_ids` cast to `S16x3`, etc.) so `gen_*_meta.py` emits exact `EXPLICIT_SPANS` for them.
   - **ASCII detector eating preceding KSEG0 pointers**: A 4-byte-aligned KSEG0 pointer whose trailing byte happens to be printable ASCII (e.g. `0x800eb234` ending in `'4'` immediately before `"d:/bio2/..."`, or `0x80002158` before `"invalid..."`) gets partially marked `w=1`, leaving the pointer unswapped BE and segfaulting on dereference! Protect 4-byte-aligned KSEG0 pointers **before** ASCII scanning, never override `w=2`/`w=8` spans (avoiding `{0x8000, 0x2000}` button bitmasks!), and reject mid-word string starts preceded by non-ASCII/non-NUL or IEEE-754 float bytes.
   - **IEEE-754 floats masquerading as ASCII (and vice versa)**: Reject float prefixes (`0x3F666666` = `"?fff"`, `0x3F743256`) while allowing genuine prose strings (`"At marker ..."`, `"DIE EDH"`).
   - **Double-swapping archive/DMA structs or PS1-origin LE tables**: Know whether each table is consumed natively (swap at load) or via explicit `bswap16`/`bswap32` (keep raw `w=1`).
5. **CPU-Rasterized RDRAM Depth Masks, Textures & CLUT Reads (`S2DEX` / `TMEM` BE16 Layout)**:
   - *Symptom*: Rectangular depth-mask tiles on pre-rendered backgrounds randomly fail to occlude 3D actors/props whenever the encoded 16-bit RDP Z value has a large low byte, or CPU-cleared RGBA5551 strips turn dark green.
   - *Root cause*: `S2DEX_G_BG_COPY` / `G_LOADTILE` / `G_LOADTLUT` read RDRAM as raw linear big-endian `u16`s (`[hi, lo]`). Any CPU routine writing depth/pixel/palette `u16`/`u64` words directly into RDRAM for RSP/RDP consumption (`bg_mask_rasterize_zbuf`, `MAIN_ZBUF_CLEAR_PATTERN`, `MAIN_BG_BLACK_STRIP_PACKED`) or reading a BE16 TLUT palette on CPU (`gfx_prim2d.c`) must byte-swap with `RE2_BE16` / `RE2_IF_BE`.

### 9.2 C ABI, Pointer-Width & Compiler UB Bug Classes
1. **Narrow-Return x86-64 ABI Mismatches (`RE2_RET_ABI`)**:
   - *Root cause*: MIPS ABI sign/zero-extends `s8`/`u8`/`s16`/`u16` return values to 32 bits in `$v0`, so callers declaring `extern s32 fn()` when the definition returns `s16`/`s8`/`u8` work on N64 but read garbage upper bits in `eax` on x86-64!
   - *Prevention*: Run an automated cross-TU prototype checker comparing every definition return type against every `extern` declaration and function-pointer cast; fix with `RE2_RET_ABI(mips_ret, pc_ret)` (widens the definition return type to `s32`/`u32` on PC while staying byte-matching on MIPS).
2. **LP64 `s32` Pointer Sign-Extension, `**` Out-Pointers into `PTR_CELL`, and Win64 LLP64 `long`**:
   - Never round-trip KSEG0 pointers through `s32` (x86-64 `cltq` turns `0x80xxxxxx` into `0xFFFFFFFF80xxxxxx`).
   - Never compare a zero-extended 32-bit guest pointer (`RE2_PTR_GET(...)`, which produces `0x00000000FFFFFFFFULL`) against `(T *)-1` (`0xFFFFFFFFFFFFFFFFULL` on LP64/LLP64): GCC proves the comparison is always false and optimizes out the guard completely, crashing at `0x00000000FFFFFFFF`! Always compare against `RE2_PTR(T, -1)` (or compare the 32-bit `RE2_PTR_ADDR(p) == (u32)-1`).
   - Never pass `&struct->ptr_cell` (4 bytes) to a `T **` parameter (writes 8 bytes on 64-bit PC).
   - Never use `long` / `unsigned long` for pointer-sized integers (4 bytes on Win64 LLP64).
3. **Negative `float → unsigned` UB, Unsequenced Args, In-Place ASM Aliasing, and NULL/0xFFFF Reads**:
   - Cast negative floats through `(s32)` before `(u16)`/`(u32)`.
   - Never rely on MIPS left-to-right argument evaluation order with `++`/`--` side effects.
   - Buffer outputs in locals for every MIPS math ASM → C rewrite so `dst == src` is safe.
   - Guard phys-0 (`NULL`) dereferences and `0xFFFF` sentinel indices (`RE2_PHYS0_GUARD`).
   - Compile matched game code with `-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations`.

### 9.3 Timing, Scheduling, Input & Graphics/RT64 Bug Classes
1. **Virtual Timer Advance vs. VI Retrace Ordering (Half-Speed Cutscenes/Menus)**:
   - *Symptom*: FMVs, menus, or polling loops run at half speed while audio runs at normal speed.
   - *Root cause*: Advancing virtual `OSTimer`s *after* posting `OS_EVENT_RETRACE` makes a 1-field (`1/60 s`) timer miss the current VI wake-up and wait an extra field.
   - *Fix*: Advance `pc_hle_timers_tick(781250ull)` **before** delivering `OS_EVENT_RETRACE`.
2. **Dynamic RT64 Refresh Rate & `fullSync()` Reset**:
   - `RT64::State::fullSync()` resets `extended.refreshRate` to `UINT16_MAX` every frame — re-assert `setRefreshRate()` before every `processDisplayLists()` call, and switch dynamically between 60 Hz (menus/FMV/fades) and native 30 Hz gameplay so RT64 interpolation never doubles 60 Hz menus or stutters 30 Hz gameplay.
3. **Widescreen Viewport & `G_MODIFYVTX(G_MWO_POINT_XYSCREEN)` Clipping**:
   - Full-screen fades, transitions, and 2D overlays often emit raw `G_MODIFYVTX(XYSCREEN)` or scissor rects sized to 4:3 (`320×240` / `640×480`). Ensure full-screen fade/clear rects and viewports cover the full widescreen canvas without corrupting pre-rendered 2D room projection.
4. **Analog Stick Menu Sensitivity (Missing Hysteresis / Deadzone)**:
   - Raw N64 stick thresholds (`±40`) have physical spring centering on OEM hardware; modern hall-effect/XInput sticks flutter right around the threshold and fire repeated menu steps. Add Schmitt-trigger hysteresis (press `40` / release `28`) via a header macro (`RE2_STICK_THRESH`) so MIPS ROM match stays untouched.
5. **Pre-Rendered 2D / FMV Presentation Quality & Stride-Reinterpreted Framebuffers**:
   - Upscaling 16-bit RGBA5551 pre-rendered backgrounds or JPEG/MPEG-2 frames benefits from neighbor-guarded `FbChanges` bilinear filtering (skipping `alpha == 0` cutout edges so sprites/masks stay sharp) and optional JPEG deblocking/dithering, while keeping a clean toggle for authentic N64 pixels.
   - *Black bottom strip on frames with short 3D/2D draw bounds*: When a game renders a full-screen background/Z-buffer into RDRAM at one stride (e.g., RE2's S2DEX2 pass at `512×509`) and then switches `G_SETCIMG` to the display stride (`596`) to draw 3D actors and 2D overlays on top, `FramebufferManager::get()` resets `fb.maxHeight` to `drawColorRect.bottom(true)`. Whenever the lowest 3D/2D primitive stops above the bottom of the screen (e.g., row `391` of `437`), RT64's `clearColorTarget` + `readChangeFromStorage` uploads only `391` rows from RDRAM and leaves a solid black strip at the bottom. Fix in RT64 (`fzurita/rt64` `f5-pc-port` `52ca478`): preserve the byte-covered row count (`oldRowBytes * oldH / newRowBytes`, clamped `<= 512`) across same-`siz` stride changes when `IJIM_FBLC_KEEP_STALE_RAM` is set, and size render targets in `State::fullSync` and `WorkloadQueue` to at least `colorFb->height`.
6. **Unlimited (Turbo) Speed UI Starvation & Speed-Transition Pacing**:
   - *Symptom*: Switching to `Unlimited (Turbo)` floods RT64's `PresentQueue` (`skipPresent = true`) and starves the ImGui menu so clicking `1x (Normal)` lags/drops, while `F8` toggling `(cur == 2) ? 1 : 2` switches from Unlimited (`0`) to `2x` instead of `1x`.
   - *Fix*: Throttle `pc_gfx_on_vi_swap()` to ~60 Hz (16 ms) whenever `spd != 1` so `PresentQueue` never floods and menus remain crisp at 60 FPS without slowing emulation down when opening menus; make `F8` toggle `(cur != 1) ? 1 : 2`; re-anchor the VI pacing clock on every speed transition; and use exact 64-bit integer `QueryPerformanceCounter` math on Windows.
   - *Never double-swap byte-addressed unions*: When a `union` already writes packed bytes via `RE2_BE2`/`RE2_BE4` (e.g., `Re2RoutineState` / `WpnFirePlayer.routine_23`), its `u8` subfields live at fixed byte offsets `+0, +1, ...` — do **not** wrap them in `RE2_BE_PAIR`/`RE2_BE_QUAD` or they double-swap on little-endian!
7. **Zero-`#ifdef` Header Portability & Clean CI Hygiene**:
   - Keep `decomp/src/*.c` free of `#ifdef PC_PORT` clutter by placing all portability abstractions (`RE2_BE*`, `RE2_BE_PAIR/QUAD`, `RE2_U32_*`, `RE2_RET_ABI`, `RE2_STICK_THRESH`, `RE2_PTR_CELL`) in `decomp/include/types.h`, keeping `pc_port/patches/decomp/` down to a handful of PC-only feature patches.
   - Always push RT64 fixes directly to the shared `fzurita/rt64` fork (`f5-pc-port`) rather than maintaining brittle local RT64 patches.
   - In GitHub Actions YAML, always indent multi-line inline scripts inside `run: |` blocks (never start a `python3 - <<'EOF'` body at column 0!) and validate workflows immediately on push.
   - Keep repositories 100% DMCA-safe: zero retail ROM bytes, zero hardcoded RSP microcode LUTs (read MusyX's resample LUT from guest `OSTask.t.ucode_data + 0x20` at runtime with a mathematical Catmull-Rom fallback), and clean-room libultra headers.
- In CI binary-file guards, explicitly allow verified screenshot PNGs strictly under `docs/images/*.png` (validating the `\x89PNG\r\n\x1a\n` magic header) so documentation showcases pass without weakening the zero-binary gate.

---

## 10. Systematic Whole-Game Bug-Hunting Playbook (RE2 v0.2.0 → v0.2.1 Discoveries)

Manual playtesting misses late-game bosses, alternate scenarios, rare enemy attacks, and ending credits. Combining **4 static whole-codebase audits** with an **automated headless full-game sweeper** uncovered **14+ real crash/audio/corruption bugs** in a single pass across RE2 (`a2ca972`..`22ee7e6`):

### 10.1 Four Automated Static Audits to Run on Every N64 PC Port
1. **GCC `-flto -Wlto-type-mismatch -Wodr` Cross-TU ABI Audit**:
   - Compile all unified decomp TUs in a scratch build with `-flto -Wlto-type-mismatch -Wodr`.
   - Catches **float-vs-integer ABI mismatches** (`f32` vs `s32`, e.g., `sndAddEmitter` passing arg 5 as `s32` in GPR instead of `f32` in XMM — silently passed `0.0f` and muted **all** 3D SFX in the game!), missing variadic `...` prototypes (`msg_printf_small`), narrow returns (`u16` vs `s32` on `task_get_state`), and wrong `extern` element types (`k_ending_glyph_uv_table`, `k_g5_tentacle_slam_rot_tbl`).
2. **All-Overlay Function-Pointer & Data-Pointer Span Audit (`gen_*_meta.py`)**:
   - Scan every 4-byte-aligned word in `.data`/`.rodata` across `boot` and **all overlays** for values matching any valid guest function VA or data/BSS symbol VA that fall inside an `elem != 4` span.
   - *Real bug caught*: An unsized struct array (`k_spider_floor_walk_params[]` in `ovl17`) whose first field was 4 bytes treated the following scalar-declared fnptr table (`extern RE2_FPTR_CELL(Fn) k_spider_ceiling_state_tbl;`) as a mid-array alias and smeared `elem = 2` across all 20 Giant Spider ceiling/wall state pointers (`rip = 0x26008016` = halfword-swapped `0x80162600`!).
   - *Class-wide fix*: Lock every 4-byte-aligned word matching a valid guest function VA to `elem = 4` **before** symbol-width inference, stop array scans before fnptr sites or `*_tbl`/`*_table`/`*_funcs` symbols, teach struct-pattern inference all project typedef aliases (`Re2I16/Re2U16/...`) and `RE2_BE_PAIR`/`RE2_BE_QUAD`, and enforce a **build-time assertion** in `gen_*_meta.py` that zero non-explicit fnptr words have `elem != 4`.
3. **Whole-Repo `T **` Double-Pointer & Raw Fnptr-Table Audit**:
   - Grep every `T **` declaration/cast and raw `((Fn *)tbl)[i]` / `(*p)(...)` across `decomp/src/`.
   - *Real bugs caught*:
     - `void **slot; slot += 0x5E;` in `morph_vertex_anim.c` wrote 8 bytes into a 4-byte `Re2PartsWork` cell and strided by `0x5E * 8` instead of `0x5E * 4` → replace with `RE2_PTR_CELL(void) *slot`.
     - `(u8 **)&g_ending_credits_chunk_buf` in `ending_credits.c` read/wrote 8 bytes on a 4-byte guest `.bss` global → guaranteed segfault when the ending credits begin!
     - Raw 64-bit host fnptr derefs in late-game enemies (`em_ivy.c`, `em_birkin_g1.c`, `em_g5_tentacle_ai.c`) → replace with `RE2_FPTR_LOAD` / `RE2_FPTR_GET`.
4. **Runtime Asset Sub-Block & Endian-Macro Self-Audit**:
   - Audit **every** pointer field relocated by model/level/archive fixup functions (`mdlutil_fixup_model_ptrs`, etc.) and verify `pc_asset_endian.c` byte-swaps the pointed-to sub-table. Missing `TM3 ver >= 0x140` `ent->extra_data` (`SkinSrcModel.morph` / `MorphModelView.vert_table`) crashed **16 rooms** (every skinned NPC and boss: Ada, Sherry, Irons, Ben, Annette, Tyrant, Super Tyrant, Birkin G1–G5, Ivy Tendril).
   - Audit every secondary/helper struct viewing the same unpacked archive format (e.g., `MorphBoneTableHdr` missed `RE2_BE_PAIR` that `SkelAnimTableHdr` already had, causing out-of-bounds bone writes that overwrote adjacent texture bucket tables; `MorphChunkHdr.count` read via `((u16 *)p)[5]` wrapped `rem` to `0` → 4-billion-iteration segfault).
   - Audit every endianness macro definition in `types.h` itself (`RE2_U32_B3_MASK` had byte `[3]` instead of `[0]` on LE!).

### 10.2 Cross-Build Semantic Save States (`IJWORLD1`) & Automated Full-Game Sweepers
- **Semantic Save States (`pc_worldsnap.c`)**: Raw RDRAM + x86-64 fiber-stack dumps break whenever code addresses or stack frames shift across builds. Serializing the game's pure logical save block + exact actor transform/room/cut/flags into a ~2 KiB canonical little-endian CRC-verified snapshot (`IJWORLD1`) makes save states survive arbitrary binary rebuilds, work identically across Linux and Windows, and load cleanly from any screen (Gameplay, Pause/Status, Title, Demo, Game Over).
- **Automated Headless Full-Game Sweeper**: Because `IJWORLD1` files are tiny and deterministic, a 50-line parallel Python script can patch `stage_no`/`room_no`/`scenario`/`weapon` + CRC-32 and sweep the **entire game** on `build_stub` in ~2 minutes:
  - Sweep **every valid room/mission** across all scenarios/characters (in RE2: all **242 / 242** valid rooms across Leon A, Claire B, and Extra mode, exercising **21 distinct enemy/boss overlays**).
  - Sweep **every weapon/vehicle** with scripted fire inputs, asserting zero crashes, non-zero synthesized PCM output, and zero `sndFXStart(fid == 0)` invalid SFX calls.
  - Follow up with a **60-second attract-mode soak** (`3600` VIs) and **RT64 `build_offline` screenshot inspection** of representative rooms/bosses/UI to verify clean geometry, Z-masks (note: avoid `+1px` horizontal Z-mask dilation on HD PC rendering in `bg_mask_rasterize_zbuf`), and textures.
