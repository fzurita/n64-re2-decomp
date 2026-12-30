# Resident Evil 2 (N64) — Native PC Port

Native source-level PC port of **Resident Evil 2** (USA, Rev A, N64) compiled directly from the 100%-matching C decompilation in [`../decomp`](../decomp).

> **Note:** No copyrighted retail game assets, code bytes, or ROM data are included in this repository. You must supply your own legally obtained *Resident Evil 2 (USA) (Rev A)* N64 ROM (`67,108,864` bytes, `.z64` MD5 `1add2c0217662b307cdfd876b35fbf7a`; `.v64` and `.n64` byte orders are also accepted and automatically normalized on load).

## Features

- **Native Compiled Game Logic**: All 208 unified retail translation units (`boot`, `ovl01`, and all 34 dynamic mode/enemy overlays) compiled natively for 64-bit x86-64.
- **RT64 Hardware-Accelerated Graphics**: Stock Nintendo `S2DEX2` + `F3DEX2.Rej` rendering with mid-display-list microcode switching, pre-rendered high-res room backgrounds, `PR2` Z-buffer occlusion masks, lighting, additive fire/particle effects, and native MPEG-2 FMV playback (`scale_blit` / `yuv2rgb` / `fb_blend` custom RSP HLE).
- **PC Port Visual & Framerate Enhancements** (all live-toggleable from the **Display** menu and persisted in `re2_pc.cfg`):
  - **60 / 120 FPS Smooth Motion Interpolation** (`zz_02_fps_interp.patch`): Native RT64 extended-GBI matrix-group tagging (`gEXMatrixGroupDecomposed`) with automatic fixed-camera cut discontinuity snap (`g_pc_re2_cam_cut_gen`) so 30 Hz gameplay interpolates cleanly to 60/120 Hz without camera-cut smearing.
  - **Lock Hi-Res 640×480 / No Dynamic Downscale** (`zz_04_hires_hd_ui.patch`, default ON, `RE2_HIRES_LOCK=0|1`): Disables RE2's dynamic LOD resolution downscaler so every room decodes backgrounds and `PR2` depth masks at full Expansion-Pak Hi-Res (e.g. `596×448` interlaced instead of dropping to `328×240`).
  - **HD Crisp Text & 2D UI** (`zz_04_hires_hd_ui.patch`, default ON, `RE2_HD_UI=0|1`): Enables RT64 `gEXForceUpscale2D` + point-sampled filtering on 2D UI/font sprites for razor-sharp serif typography and crisp inventory icons while preserving bilinear filtering on 3D geometry and fire/particle effects.
  - **Aspect Ratio Modes** (`RE2_WIDESCREEN=0|1|2`): Choose between **Original (4:3)**, **Widescreen 16:9 (Zoom / Crop)**, or **Widescreen 16:9 (Stretch)** — keeping internal RT64 3D geometry aligned 1:1 with RE2's pre-rendered 4:3 room backgrounds and `PR2` depth masks so 3D models never spill into sidebars.
- **Deterministic Full-VM Savestates**: Cooperative fiber scheduler (`ucontext` / Windows Fibers) with verified bit-exact full-VM `F5` Quick Save / `F9` Quick Load across 10 slots (captures 8 MiB RDRAM, all 34 overlay mutable `.data` slots, RCP DMEM/IMEM, threads, message queues, and audio/VI state).
- **Audio**: MusyX v1.1 ADPCM + GSM 06.10 speech DSP HLE with direct SDL3 audio output, sub-VI AI DAC pacing, and adaptive rate control.
- **Interactive SDL3 + Dear ImGui Shell**: Single-window menus (Fullscreen `F11`, Display enhancement toggles, 1x/2x/4x/Turbo speed, Pause, Audio volume/mute, interactive Controls & Gamepad rebinding, Quick Save `F5` / Quick Load `F9`).
- **Gamepad & Rumble Pak**: SDL3 gamepad hotplug with octagonal-gated analog stick and `SDL_RumbleGamepad` wired to N64 `osMotor*`.
- **Automatic Saves**: 32 KiB N64 Cartridge SRAM persisted atomically to `re2_sram.sav` (`~/.config/re2/` on Linux, `%LOCALAPPDATA%\re2\` on Windows).
- **GUI Launcher (`re2_launcher`)**: Drag-and-drop ROM selector with RFC 1321 MD5 verification.

## Quick Start (Linux)

### 1. Vendor RT64 (once)
```bash
bash pc_port/tools/vendor_rt64.sh
```

### 2. Build Interactive Port + Launcher
Requires `cmake`, `g++`, `python3`, `libx11-dev`, and `libsdl3-dev` (if SDL3 is not installed system-wide, CMake automatically fetches SDL 3.2.10 statically):
```bash
cmake -S pc_port -B pc_port/build_interactive \
  -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_RT64=ON \
  -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j$(nproc)
```

### 3. Run
Launch via the GUI launcher:
```bash
./pc_port/build_interactive/re2_launcher
```
Or launch directly from the command line:
```bash
./pc_port/build_interactive/pc_port_boot --rom="/path/to/Resident Evil 2 (USA) (Rev A).z64"
```

## Other Build Targets

### Headless Stub (ROM-free build, fast logic/CI soak)
```bash
cmake -S pc_port -B pc_port/build_stub -DCMAKE_BUILD_TYPE=Release
cmake --build pc_port/build_stub -j$(nproc)
```

### Offline RT64 PNG Capture (headless Vulkan regression tests)
```bash
cmake -S pc_port -B pc_port/build_offline \
  -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_RT64_OFFLINE=ON
cmake --build pc_port/build_offline -j$(nproc)
```

### Windows x64 Cross-Build (from Linux via MinGW-w64 POSIX)
```bash
cmake -S pc_port -B pc_port/build_win \
  -DCMAKE_TOOLCHAIN_FILE=pc_port/cmake/toolchain-mingw-pcport.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_RT64=ON \
  -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j$(nproc)
```

## Default Controls

| Resident Evil 2 Action | N64 Button | Default Keyboard | Default Gamepad |
|---|---|---|---|
| Move / Tank Turn | Stick / D-Pad | `W A S D` or Arrow Keys | Left Stick / D-Pad |
| Action / Fire / Confirm | **A** / **Z** | `Space` / `J` / `Z` | South (`A` / Cross) |
| Run / Cancel | **B** | `Left Shift` / `K` | East / West (`B`/`X` / Circle/Square) |
| Aim Weapon | **R** | `E` / `Right Shift` | `RT` / `RB` (`R2` / `R1`) |
| Inventory / Status / Skip | **START** | `Tab` / `Enter` / `I` | `Start` |
| Map | **C-Left** | `M` | `LB` (`L1`) |
| Pause / Options | **C-Up** | `P` | `Back` / `Select` |
| Quick Target Switch | **C-Down** | `Q` | `LT` (`L2`) |
| Quick Save / Load / Fullscreen | — | `F5` / `F9` / `F11` | — |

All bindings can be customized live from **Controls → Configure Controls & Gamepad...** and are saved to `re2_pc.cfg`.
