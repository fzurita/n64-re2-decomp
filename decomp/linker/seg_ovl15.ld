OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl15.text 0x80161cf0 : {
        build/matching/ovl15/ovl15_mod_01.o(.ovl15.text)
        build/matching/ovl15/ovl15_mod_02.o(.ovl15.text)
        build/matching/ovl15/ovl15_mod_03.o(.ovl15.text)
        build/matching/ovl15/ovl15_mod_04.o(.ovl15.text)
        build/res/ovl15/ovl15_text_000.o(.ovl15.text)
    }
    .ovl15.data 0x80165ef0 : {
        build/matching/ovl15/ovl15_mod_02.o(.rodata* .rdata*)
        build/res/ovl15/ovl15_data_000.o(.ovl15.data)
        build/matching/ovl15/ovl15_mod_03.o(.rodata* .rdata*)
        build/res/ovl15/ovl15_data_001.o(.ovl15.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
