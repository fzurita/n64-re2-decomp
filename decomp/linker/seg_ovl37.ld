OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl37.text 0x80161cf0 : {
        build/matching/enemies/em_cutscene_ent.o(.ovl37.text)
        build/res/ovl37/ovl37_text_000.o(.ovl37.text)
    }
    .ovl37.data 0x80161f50 : {
        build/res/ovl37/ovl37_data_000.o(.ovl37.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
