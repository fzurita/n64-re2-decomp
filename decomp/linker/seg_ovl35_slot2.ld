OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl35.text 0x8016e880 : {
        build/matching/enemies/em_moth.o(.ovl35.text)
        build/res/ovl35_slot2/ovl35_text_000.o(.ovl35.text)
    }
    .ovl35.data 0x80173180 : {
        build/matching/enemies/em_moth.o(.rodata* .rdata*)
        build/res/ovl35_slot2/ovl35_data_000.o(.ovl35.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
