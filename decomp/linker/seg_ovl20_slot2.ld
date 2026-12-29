OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl20.text 0x8016e880 : {
        build/matching/ovl20/ovl20_mod_01.o(.ovl20.text)
        build/matching/ovl20/ovl20_mod_02.o(.ovl20.text)
        build/matching/ovl20/ovl20_mod_03.o(.ovl20.text)
        build/matching/ovl20/ovl20_mod_04.o(.ovl20.text)
        build/res/ovl20_slot2/ovl20_text_000.o(.ovl20.text)
    }
    .ovl20.data 0x801749c0 : {
        build/matching/ovl20/ovl20_mod_01.o(.rodata* .rdata*)
        build/matching/ovl20/ovl20_mod_03.o(.rodata* .rdata*)
        build/matching/ovl20/ovl20_mod_04.o(.rodata* .rdata*)
        build/res/ovl20_slot2/ovl20_data_000.o(.ovl20.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
