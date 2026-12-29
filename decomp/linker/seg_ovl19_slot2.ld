OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl19.text 0x8016e880 : {
        build/matching/ovl19/ovl19_mod_01.o(.ovl19.text)
        build/matching/ovl19/ovl19_mod_02.o(.ovl19.text)
        build/matching/ovl19/ovl19_mod_03.o(.ovl19.text)
    }
    .ovl19.data 0x80171f20 : {
        build/res/ovl19_slot2/ovl19_data_000.o(.ovl19.data)
        build/matching/ovl19/ovl19_mod_02.o(.rodata* .rdata*)
        build/res/ovl19_slot2/ovl19_data_001.o(.ovl19.data)
        build/matching/ovl19/ovl19_mod_03.o(.rodata* .rdata*)
        build/res/ovl19_slot2/ovl19_data_002.o(.ovl19.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
