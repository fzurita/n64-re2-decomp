# `tools/` — Compiler Patches & Matching Utilities

- [`compiler_patches/gcc280_pre97/`](compiler_patches/gcc280_pre97/BUILD.md): Reproducible host-port and epilogue-revert patches + `MD5SUMS.txt` to build the authentic pre-July-11-1997 GCC 2.8.x (`cc1`/`cpp`) and `binutils-2.8.1` (`as`) toolchain used to compile the 3 `.boot.text` `libgcc.a` 64-bit integer helpers (`__udivdi3`, `__divdi3`, `__umoddi3`) byte-exact.
- [`permuter/`](permuter/): Helper scripts for running `decomp-permuter` against RE2 N64 TUs.
- [`requirements.txt`](requirements.txt): Python dependencies for extraction, disassembly, and verification (`rabbitizer`, `pyelftools`).
