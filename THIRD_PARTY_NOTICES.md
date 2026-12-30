# Third-Party Notices & Attributions

This repository and its binary releases do **not** contain any retail N64 ROM
images, compressed/uncompressed game assets, IPL3 binaries, RSP microcode
binaries, raw retail data tables, or proprietary SDK headers/binaries. Users
must supply their own legally obtained retail `.z64` copy (`NREE`, USA Rev A,
`67,108,864 B`, `MD5: 1add2c0217662b307cdfd876b35fbf7a`).

All trademarks (*Resident Evil*, *Capcom*, *Nintendo 64*, etc.) are the
property of their respective owners. This project is unofficial, non-commercial,
and not affiliated with or endorsed by any original rights holder.

External tools, upstream dependencies, and vendored open-source libraries used
by the source repository or binary releases retain their respective licenses:

| Component | Upstream / Provenance | License | How Used |
|---|---|---|---|
| **RT64** | `rt64/rt64` (`d9817c68`) / `fzurita/rt64` (`f5-pc-port`) | MIT (with bundled third-party contribs) | Hardware N64 RDP/RSP renderer (Direct3D 12 & Vulkan) fetched at a pinned SHA by `pc_port/tools/vendor_rt64.sh`. |
| **DirectX Shader Compiler (`dxcompiler.dll`, `dxil.dll`)** | Microsoft `microsoft/DirectXShaderCompiler` | University of Illinois / NCSA Open Source License & Apache-2.0 with LLVM Exception | Redistributable runtime shader compiler DLLs bundled by RT64 for Windows Direct3D 12 builds. |
| **SDL3** | `libsdl-org/SDL` (`release-3.2.10`) | zlib License | Cross-platform windowing, gamepad/rumble input, and live audio output for `pc_port` and `re2_launcher`. |
| **Dear ImGui** | `ocornut/imgui` (`docking`) | MIT | In-game menu bar overlay and GUI launcher interface. |
| **stb_image.h** | Sean Barrett (`nothings/stb`) | MIT / Public Domain | Header-only image helper in `pc_port/include/stb_image.h`. |
| **zlib 1.0.4** | Jean-loup Gailly & Mark Adler (`1995-1996`) | zlib License | Vendored open-source headers & compressor in `decomp/tools/zlib104/` (for `z104_compress`); matched C decompilation in `decomp/src/boot/zlib/`. |
| **IJG libjpeg v5** | Independent JPEG Group (Thomas G. Lane, `1991-1994`) | IJG License | Open-source JPEG headers in `decomp/include/ijg_v5/`; matched C decompilation in `decomp/src/libjpeg/`. |
| **GNU GCC `libgcc2.c`** | Free Software Foundation (`gcc-2.8.x`) | GPL-2.0 with GCC Runtime Library Exception | Matched 64-bit integer helper routines (`__divdi3`, `__udivdi3`, `__umoddi3`) in `decomp/src/boot/libgcc/`. |
| **GCC 2.8.1 (`mips-nintendo-nu64`)** | `pmret/gcc-papermario` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling engine, gameplay overlays, MusyX, audio, and zlib TUs. |
| **KMC GCC 2.7.2** | `decompals/mips-gcc-2.7.2` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling `libultra` and KMC-era TUs. |
| **IDO 5.3 Static Recomp** | `Emill/ido-static-recomp` | Upstream release license | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling IDO-era `libultra` TUs. |
| **Pre-Jul-11-1997 GCC 2.8.x + GNU Binutils 2.8.1** | GNU FSF (`gcc-2.8.1`, `binutils-2.8.1`) + patches in `tools/compiler_patches/gcc280_pre97/` | GPL-2.0 | Built by `tools/setup_toolchain.sh` / `Dockerfile` for compiling `boot/libgcc/`. |
| **GNU Binutils (MIPS)** | Debian `binutils-mips-linux-gnu` | GPL-3.0 | Standard system MIPS assembler, linker, and objcopy. |
| **rabbitizer** | `Decompollaborate/rabbitizer` | MIT | Python MIPS disassembler used by matching and analysis tools. |
| **pyelftools** | `eliben/pyelftools` | Public Domain | ELF inspection for build and verification scripts. |
