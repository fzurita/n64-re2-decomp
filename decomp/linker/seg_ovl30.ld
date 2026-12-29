OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl30.text 0x80161cf0 : {
        build/matching/enemies/em_birkin_g3.o(.ovl30.text)
        build/res/ovl30/ovl30_text_000.o(.ovl30.text)
    }
    .ovl30.data 0x80167c90 : {
        build/matching/enemies/em_birkin_g3.o(.rodata* .rdata*)
        build/res/ovl30/ovl30_data_000.o(.ovl30.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
