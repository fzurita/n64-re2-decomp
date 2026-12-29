OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl25.text 0x8016e880 : {
        build/matching/enemies/em_ivy_vine.o(.ovl25.text)
        build/res/ovl25_slot2/ovl25_text_000.o(.ovl25.text)
    }
    .ovl25.data 0x8016fb60 : {
        build/matching/enemies/em_ivy_vine.o(.rodata* .rdata*)
        build/res/ovl25_slot2/ovl25_data_000.o(.ovl25.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
