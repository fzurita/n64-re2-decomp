OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl04.text 0x8017b410 : {
        build/matching/ovl04/ovl04_mod_01.o(.ovl04.text)
        build/matching/ovl04/ovl04_mod_02.o(.ovl04.text)
        build/matching/ovl04/ovl04_mod_03.o(.ovl04.text)
        build/matching/ovl04/ovl04_mod_04.o(.ovl04.text)
        build/matching/ovl04/ovl04_mod_05.o(.ovl04.text)
        build/matching/ovl04/ovl04_mod_06.o(.ovl04.text)
        build/res/ovl04/ovl04_text_000.o(.ovl04.text)
    }
    .ovl04.data 0x801801f0 : {
        build/matching/ovl04/ovl04_mod_02.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_000.o(.ovl04.data)
        build/matching/ovl04/ovl04_mod_03.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_001.o(.ovl04.data)
        build/matching/ovl04/ovl04_mod_04.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_002.o(.ovl04.data)
        build/matching/ovl04/ovl04_mod_05.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_003.o(.ovl04.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
