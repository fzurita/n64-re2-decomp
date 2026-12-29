OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8015b030;
    .ovl03.text 0x8015b030 : {
        build/matching/ovl03/ovl03_mod_01.o(.ovl03.text)
        build/matching/ovl03/ovl03_mod_02.o(.ovl03.text)
        build/matching/ovl03/ovl03_mod_03.o(.ovl03.text)
        build/matching/ovl03/ovl03_mod_04.o(.ovl03.text)
    }
    .ovl03.data 0x80160410 : {
        build/res/ovl03/ovl03_data_000.o(.ovl03.data)
        build/matching/ovl03/ovl03_mod_01.o(.rodata* .rdata*)
        build/res/ovl03/ovl03_data_001.o(.ovl03.data)
        build/matching/ovl03/ovl03_mod_03.o(.rodata* .rdata*)
        build/res/ovl03/ovl03_data_002.o(.ovl03.data)
        build/matching/ovl03/ovl03_mod_04.o(.rodata* .rdata*)
        build/res/ovl03/ovl03_data_003.o(.ovl03.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
