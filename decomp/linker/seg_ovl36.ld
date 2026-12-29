OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl36.text 0x80161cf0 : {
        build/matching/enemies/em_larva.o(.ovl36.text)
    }
    .ovl36.data 0x80162ff0 : {
        build/res/ovl36/ovl36_data_000.o(.ovl36.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
