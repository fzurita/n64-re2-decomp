OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl34.text 0x80161cf0 : {
        build/matching/enemies/em_dummy.o(.ovl34.text)
        build/res/ovl34/ovl34_text_000.o(.ovl34.text)
    }
    .ovl34.data 0x801625a0 : {
        build/matching/enemies/em_dummy.o(.rodata* .rdata*)
        build/res/ovl34/ovl34_data_000.o(.ovl34.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
