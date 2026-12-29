OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl17.text 0x8016e880 : {
        build/matching/ovl17/ovl17_mod_01.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_02.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_03.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_04.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_05.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_06.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_07.o(.ovl17.text)
        build/matching/ovl17/ovl17_mod_08.o(.ovl17.text)
    }
    .ovl17.data 0x80174760 : {
        build/matching/ovl17/ovl17_mod_01.o(.rodata* .rdata*)
        build/res/ovl17_slot2/ovl17_data_000.o(.ovl17.data)
        build/matching/ovl17/ovl17_mod_02.o(.rodata* .rdata*)
        build/res/ovl17_slot2/ovl17_data_001.o(.ovl17.data)
        build/matching/ovl17/ovl17_mod_03.o(.rodata* .rdata*)
        build/res/ovl17_slot2/ovl17_data_002.o(.ovl17.data)
        build/matching/ovl17/ovl17_mod_07.o(.rodata* .rdata*)
        build/res/ovl17_slot2/ovl17_data_003.o(.ovl17.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
