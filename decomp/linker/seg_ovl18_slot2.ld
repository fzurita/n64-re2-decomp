OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl18.text 0x8016e880 : {
        build/matching/ovl18/ovl18_mod_01.o(.ovl18.text)
        build/matching/ovl18/ovl18_mod_02.o(.ovl18.text)
        build/matching/ovl18/ovl18_mod_03.o(.ovl18.text)
        build/res/ovl18_slot2/ovl18_text_000.o(.ovl18.text)
    }
    .ovl18.data 0x8016f880 : {
        build/matching/ovl18/ovl18_mod_01.o(.rodata* .rdata*)
        build/res/ovl18_slot2/ovl18_data_000.o(.ovl18.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
