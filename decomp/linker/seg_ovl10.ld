OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl10.text 0x8017b410 : {
        build/matching/ovl10/ovl10_mod_01.o(.ovl10.text)
        build/matching/ovl10/ovl10_mod_02.o(.ovl10.text)
        build/matching/ovl10/ovl10_mod_03.o(.ovl10.text)
        build/matching/ovl10/ovl10_mod_04.o(.ovl10.text)
        build/res/ovl10/ovl10_text_000.o(.ovl10.text)
    }
    .ovl10.data 0x8017e370 : {
        build/res/ovl10/ovl10_data_000.o(.ovl10.data)
        build/matching/ovl10/ovl10_mod_04.o(.rodata* .rdata*)
        build/res/ovl10/ovl10_data_001.o(.ovl10.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
