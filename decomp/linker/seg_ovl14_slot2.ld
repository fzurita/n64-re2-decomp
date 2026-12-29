OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl14.text 0x8016e880 : {
        build/matching/ovl14/ovl14_mod_01.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_02.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_03.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_04.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_05.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_06.o(.ovl14.text)
        build/matching/ovl14/ovl14_mod_07.o(.ovl14.text)
        build/res/ovl14_slot2/ovl14_text_000.o(.ovl14.text)
    }
    .ovl14.data 0x80175250 : {
        build/res/ovl14_slot2/ovl14_data_000.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_01.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_001.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_02.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_002.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_03.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_003.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_04.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_004.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_05.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_005.o(.ovl14.data)
        build/matching/ovl14/ovl14_mod_06.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_006.o(.ovl14.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
