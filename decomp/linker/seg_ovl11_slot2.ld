OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl11.text 0x8016e880 : {
        build/matching/ovl11/ovl11_mod_01.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_02.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_03.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_04.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_05.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_06.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_07.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_08.o(.ovl11.text)
        build/matching/ovl11/ovl11_mod_09.o(.ovl11.text)
    }
    .ovl11.data 0x8017a870 : {
        build/res/ovl11_slot2/ovl11_data_000.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_01.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_001.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_02.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_002.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_04.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_003.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_06.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_004.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_07.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_005.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_08.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_006.o(.ovl11.data)
        build/matching/ovl11/ovl11_mod_09.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_007.o(.ovl11.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
