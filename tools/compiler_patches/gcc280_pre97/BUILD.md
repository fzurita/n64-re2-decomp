# gcc-2.8.0-pre97 + binutils-2.8.1 (`gcc280_pre97_libgcc`) Toolchain: BUILD.md

This directory contains the reproducible source patches to build the authentic
**pre-July-11-1997 GCC 2.8.x** (`cc1`, `cpp`) and **GNU binutils 2.8.1** (`as`)
cross-toolchain (`mips-elf` target) natively on Linux x86_64, installed to
`$RE2_TOOLCHAIN_DIR/gcc2.8.0-pre97/` (default `.toolchain/gcc2.8.0-pre97/`).

This toolchain reproduces **100% byte-exact (`dw = 0`, 0 differing bytes in
both `.boot.text` and `.rodata`)** object code for all three `libgcc.a` 64-bit
integer helpers in Resident Evil 2 (USA, Rev A, N64):
- `__udivdi3` (`0x80006100`, `1,360 B` `.boot.text` + `256 B` `.rodata` `__clz_tab` @ `0x800119c0`)
- `__divdi3` (`0x800106c0`, `1,456 B` `.boot.text` + `256 B` `.rodata` `__clz_tab` @ `0x80011f00`)
- `__umoddi3` (`0x80010ec0`, `1,224 B` `.boot.text` [`+8 B` alignment pad to `0x80011390`] + `256 B` `.rodata` `__clz_tab` @ `0x80012000`)

## Upstream source tarballs (verified before use)

- `gcc-2.8.1.tar.gz` (`https://ftp.gnu.org/gnu/gcc/gcc-2.8.1.tar.gz`)
  - MD5: `311829e9c36080fb54b0145285746a9e`
- `binutils-2.8.1.tar.gz` (`https://ftp.gnu.org/gnu/binutils/binutils-2.8.1.tar.gz`)
  - MD5: `787229d600b8bb58fe7e75ea30445e44`

## Patch summary

### 1. `gcc-2.8.1-host-x86_64.patch` (6 files — pure x86_64 / GCC-14 host port)

| File | Purpose |
|---|---|
| `gcc-2.8.1/config/i386/xm-i386.h` | Set `HOST_BITS_PER_LONG 64` for LP64 host while pinning `HOST_BITS_PER_WIDE_INT 32` and `HOST_WIDE_INT int` so RTL `INTVAL` / constant folding match 32-bit hosts bit-for-bit. |
| `gcc-2.8.1/real.h` | Replace 8-byte `bcopy` from `CONST_DOUBLE_LOW` with explicit `CONST_DOUBLE_LOW`/`CONST_DOUBLE_HIGH` extraction using non-shadowing `_real_extract_u`. |
| `gcc-2.8.1/emit-rtl.c` | Store `CONST_DOUBLE_LOW`/`CONST_DOUBLE_HIGH` explicitly instead of `bcopy` across LP64 `rtx` slots. |
| `gcc-2.8.1/varasm.c` | Use `REAL_VALUE_FROM_CONST_DOUBLE` in `decode_rtx_const` and `output_constant_pool`. |
| `gcc-2.8.1/config/mips/mips.c` | Mask `value_long` with `& 0xffffffffUL` in `mips_output_double` and `mips_output_float`. |
| `gcc-2.8.1/obstack.h` | Rewrite legacy GNU cast-as-lvalue increment macros (`obstack_ptr_grow`, `obstack_int_grow`, `_fast` variants) for GCC 14 compatibility. |

### 2. `gcc-2.8.1-revert-jul11-1997-mips-epilogue.patch` (3 files — authentic pre-Jul-11-1997 MIPS epilogue)

Cleanly reverts Jeffrey A. Law's `Fri Jul 11 09:49:15 1997` commit recorded in
`gcc-2.8.1/ChangeLog`:
- `gcc-2.8.1/config/mips/mips.h`: restores `DELAY_SLOTS_FOR_EPILOGUE` and `ELIGIBLE_FOR_EPILOGUE_DELAY`.
- `gcc-2.8.1/config/mips/mips.c`: restores `epilogue_reg_mentioned_p`, pre-Jul-11 text `function_epilogue`, `mips_epilogue_delay_slots`, and `simple_epilogue_p` (removing `mips_can_use_return_insn`).
- `gcc-2.8.1/config/mips/mips.md`: disables `(define_expand "epilogue")` and restores pre-Jul-11 `(define_expand "return")` / `(define_insn "return_internal")`.

This restores exact pre-Jul-11-1997 epilogue behavior:
- `__umoddi3`: emits `addu $sp,$sp,8; j $31` (in reorder mode, assembling to `addiu $sp,$sp,8; jr $ra; nop`) instead of post-Jul-11 `jr $ra; addiu $sp,$sp,8`.
- `__udivdi3`: `DELAY_SLOTS_FOR_EPILOGUE` hides `move $v1,$t5` in `current_function_epilogue_delay_list`, causing `fill_eager_delay_slots` to keep `$v1` live at exit and fill `beqz`'s delay slots at `+0x124` and `+0x35c` with `sll $v0,$a3,16` instead of `addu $v1,$v1,$t1`.

### 3. `binutils-2.8.1-trad-elf.patch` (2 files — SVR4 ELF linker & `-O0` flag compatibility)

| File | Purpose |
|---|---|
| `binutils-2.8.1/bfd/elf32-mips.c` | Use standard SVR4 (`elf32-tradbigmips`) `sym_is_global` instead of the IRIX-5 section-symbol split so modern GNU `mips-linux-gnu-ld` accepts `.symtab` `sh_info` (zero effect on `.text`/`.rodata` bytes or relocations). |
| `binutils-2.8.1/gas/config/tc-mips.c` | Fix upstream option parser bug `if (arg && arg[1] == '0')` -> `if (arg && (arg[0] == '0' \|\| arg[1] == '0'))` so `-O0` sets `mips_optimize = 1` (disabling branch delay-slot swapping) as documented. |

## Exact build recipe (verified on Debian GCC 14.2.0, x86_64)

```bash
PATCH_DIR=/path/to/tools/compiler_patches/gcc280_pre97
PREFIX="${RE2_TOOLCHAIN_DIR:-.toolchain}/gcc2.8.0-pre97"
mkdir -p work build-gcc build-binutils "$PREFIX"

tar -xzf gcc-2.8.1.tar.gz -C work
tar -xzf binutils-2.8.1.tar.gz -C work
chmod -R u+w work

patch -d work -p1 < "$PATCH_DIR/gcc-2.8.1-host-x86_64.patch"
patch -d work -p1 < "$PATCH_DIR/gcc-2.8.1-revert-jul11-1997-mips-epilogue.patch"
patch -d work -p1 < "$PATCH_DIR/binutils-2.8.1-trad-elf.patch"

export CFLAGS="-g -O2 -std=gnu89 -fcommon -fwrapv -fno-strict-aliasing \
  -Wno-error=implicit-int -Wno-error=implicit-function-declaration \
  -Wno-error=int-conversion -Wno-error=return-mismatch \
  -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"

( cd build-gcc && \
  ../work/gcc-2.8.1/configure \
    --target=mips-elf --host=i386-pc-linux-gnu --build=i386-pc-linux-gnu \
    --enable-languages=c && \
  make -j4 cc1 cpp "CFLAGS=$CFLAGS" )

( cd build-binutils && \
  ../work/binutils-2.8.1/configure \
    --target=mips-elf --host=i386-pc-linux-gnu --build=i386-pc-linux-gnu \
    --disable-nls && \
  make -j4 all-gas "CFLAGS=$CFLAGS" )

install -m 755 build-gcc/cc1 "$PREFIX/cc1"
install -m 755 build-gcc/cpp "$PREFIX/cpp"
install -m 755 build-binutils/gas/as.new "$PREFIX/as"
```

## Exact invocation flags (`gcc280_pre97_libgcc` profile)

```bash
$PREFIX/cpp -D__mips__ input.c input.i
$PREFIX/cc1 -quiet -O2 -mips3 -mcpu=4300 -mgp32 -mfp32 -G 0 input.i -o input.s
# Place text in target section (do NOT rewrite `move` -> `addu`; GAS -mips3 expands `move` to `daddu`):
sed 's/^\t\.text$/\t.section .boot.text,"ax",@progbits/' input.s > input_sec.s
$PREFIX/as -EB -mips3 -mcpu=4300 -G 0 -O0 -o output.o input_sec.s
```

## Verification

All 3 TUs (`decomp/src/matching/boot/libgcc/{udivdi3,divdi3,umoddi3}.c`) were
compiled with the installed binaries, linked with the repo's
`mips-linux-gnu-ld` (`OUTPUT_FORMAT(elf32-tradbigmips)`) at their retail VMAs,
extracted via `mips-linux-gnu-objcopy -O binary`, and compared byte-for-byte
against `decomp/extracted/segments/boot.bin` (base `0x80000480`):

- `__udivdi3` (`0x80006100`): `.boot.text` `1360/1360 B` (`dw = 0`, `0` diff bytes), `.rodata` `256/256 B` (`0` diff bytes)
- `__divdi3` (`0x800106c0`): `.boot.text` `1456/1456 B` (`dw = 0`, `0` diff bytes), `.rodata` `256/256 B` (`0` diff bytes)
- `__umoddi3` (`0x80010ec0`): `.boot.text` `1224/1224 B` (`dw = 0`, `0` diff bytes; `+8 B` alignment pad to `0x80011390`), `.rodata` `256/256 B` (`0` diff bytes)
