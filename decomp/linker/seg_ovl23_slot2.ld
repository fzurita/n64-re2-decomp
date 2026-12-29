OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl23.text 0x8016e880 : {
        build/matching/ovl23/ovl23_mod_01.o(.ovl23.text)
        build/matching/ovl23/ovl23_mod_02.o(.ovl23.text)
        build/matching/ovl23/ovl23_mod_03.o(.ovl23.text)
        build/res/ovl23_slot2/ovl23_text_000.o(.ovl23.text)
    }
    .ovl23.data 0x80172b80 : {
        build/matching/ovl23/ovl23_mod_01.o(.rodata* .rdata*)
        build/res/ovl23_slot2/ovl23_data_000.o(.ovl23.data)
        build/matching/ovl23/ovl23_mod_03.o(.rodata* .rdata*)
        build/res/ovl23_slot2/ovl23_data_001.o(.ovl23.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
