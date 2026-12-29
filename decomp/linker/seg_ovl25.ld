OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl25.text 0x80161cf0 : {
        build/matching/enemies/em_ivy_vine.o(.ovl25.text)
        build/res/ovl25/ovl25_text_000.o(.ovl25.text)
    }
    .ovl25.data 0x80162fd0 : {
        build/matching/enemies/em_ivy_vine.o(.rodata* .rdata*)
        build/res/ovl25/ovl25_data_000.o(.ovl25.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
