OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl32.text 0x80161cf0 : {
        build/matching/enemies/em_birkin_g5.o(.ovl32.text)
    }
    .ovl32.data 0x80166e20 : {
        build/res/ovl32/ovl32_data_000.o(.ovl32.data)
        build/matching/enemies/em_birkin_g5.o(.rodata* .rdata*)
        build/res/ovl32/ovl32_data_001.o(.ovl32.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
