OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl26.text 0x80161cf0 : {
        build/matching/enemies/em_ivy.o(.ovl26.text)
        build/res/ovl26/ovl26_text_000.o(.ovl26.text)
    }
    .ovl26.data 0x80167160 : {
        build/res/ovl26/ovl26_data_000.o(.ovl26.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
