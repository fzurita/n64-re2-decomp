OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl37.text 0x8016e880 : {
        build/matching/enemies/em_cutscene_ent.o(.ovl37.text)
        build/res/ovl37_slot2/ovl37_text_000.o(.ovl37.text)
    }
    .ovl37.data 0x8016eae0 : {
        build/res/ovl37_slot2/ovl37_data_000.o(.ovl37.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
