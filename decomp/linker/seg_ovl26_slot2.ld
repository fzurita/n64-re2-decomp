OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl26.text 0x8016e880 : {
        build/matching/enemies/em_ivy.o(.ovl26.text)
        build/res/ovl26_slot2/ovl26_text_000.o(.ovl26.text)
    }
    .ovl26.data 0x80173cf0 : {
        build/res/ovl26_slot2/ovl26_data_000.o(.ovl26.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
