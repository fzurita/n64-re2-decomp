OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl38.text 0x80161cf0 : {
        build/matching/enemies/em_event_ent.o(.ovl38.text)
        build/res/ovl38/ovl38_text_000.o(.ovl38.text)
    }
    .ovl38.data 0x80162020 : {
        build/res/ovl38/ovl38_data_000.o(.ovl38.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
