OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl21.text 0x8016e880 : {
        build/matching/enemies/em_roach.o(.ovl21.text)
        build/res/ovl21_slot2/ovl21_text_000.o(.ovl21.text)
    }
    .ovl21.data 0x80170350 : {
        build/res/ovl21_slot2/ovl21_data_000.o(.ovl21.data)
        build/matching/enemies/em_roach.o(.rodata* .rdata*)
        build/res/ovl21_slot2/ovl21_data_001.o(.ovl21.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
