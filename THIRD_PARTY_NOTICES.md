# Third-Party Notices & Attributions

This repository does **not** contain any retail N64 ROM images,
compressed/uncompressed game assets, IPL3 binaries, RSP microcode binaries,
raw retail data tables, or proprietary SDK binaries. Users must supply their
own legally obtained retail `.z64` copy (`NREE`, USA Rev A, `67,108,864 B`,
`MD5: 1add2c0217662b307cdfd876b35fbf7a`).

External tools, upstream dependencies, and vendored open-source libraries used
by the build scripts retain their respective licenses:

| Component | Upstream / Provenance | License | How Used |
|---|---|---|---|
| **GCC 2.8.1 (`mips-nintendo-nu64`)** | `pmret/gcc-papermario` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling Factor 5 engine, gameplay overlays, MusyX, audio, and zlib TUs. |
| **KMC GCC 2.7.2** | `decompals/mips-gcc-2.7.2` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling `libultra` and KMC-era TUs. |
| **IDO 5.3 Static Recomp** | `Emill/ido-static-recomp` | Upstream release license | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling the IDO-era `libultra` TU. |
| **Pre-Jul-11-1997 GCC 2.8.x + GNU Binutils 2.8.1** | GNU FSF (`gcc-2.8.1`, `binutils-2.8.1`) + patches in `tools/compiler_patches/gcc280_pre97/` | GPL-2.0 | Built by `tools/setup_toolchain.sh` / `Dockerfile` for compiling the 3 `boot/libgcc/` 64-bit integer helpers (`__udivdi3`, `__divdi3`, `__umoddi3`). |
| **GNU Binutils (MIPS)** | Debian `binutils-mips-linux-gnu` | GPL-3.0 | Standard system MIPS assembler, linker, and objcopy. |
| **zlib 1.0.4** | Jean-loup Gailly & Mark Adler (`1995-1996`) | zlib License | Vendored open-source headers & compressor in `decomp/tools/zlib104/` (for `z104_compress` and `boot/zlib/` builds); decompiled retail copy in `decomp/src/matching/boot/zlib/`. |
| **rabbitizer** | `Decompollaborate/rabbitizer` | MIT | Python MIPS disassembler used by matching and analysis tools. |
| **pyelftools** | `eliben/pyelftools` | Public Domain | ELF inspection for build and verification scripts. |
