OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl16.text 0x80161cf0 : {
        build/matching/ovl16/ovl16_mod_01.o(.ovl16.text)
        build/matching/ovl16/ovl16_mod_02.o(.ovl16.text)
        build/matching/ovl16/ovl16_mod_03.o(.ovl16.text)
        build/matching/ovl16/ovl16_mod_04.o(.ovl16.text)
        build/matching/ovl16/ovl16_mod_05.o(.ovl16.text)
        build/res/ovl16/ovl16_text_000.o(.ovl16.text)
    }
    .ovl16.data 0x80166f50 : {
        build/res/ovl16/ovl16_data_000.o(.ovl16.data)
        build/matching/ovl16/ovl16_mod_01.o(.rodata* .rdata*)
        build/res/ovl16/ovl16_data_001.o(.ovl16.data)
        build/matching/ovl16/ovl16_mod_02.o(.rodata* .rdata*)
        build/res/ovl16/ovl16_data_002.o(.ovl16.data)
        build/matching/ovl16/ovl16_mod_03.o(.rodata* .rdata*)
        build/res/ovl16/ovl16_data_003.o(.ovl16.data)
        build/matching/ovl16/ovl16_mod_04.o(.rodata* .rdata*)
        build/res/ovl16/ovl16_data_004.o(.ovl16.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
