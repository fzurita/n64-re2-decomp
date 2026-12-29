OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl05.text 0x8017b410 : {
        build/matching/ovl05/ovl05_mod_01.o(.ovl05.text)
        build/matching/ovl05/ovl05_mod_02.o(.ovl05.text)
        build/res/ovl05/ovl05_text_000.o(.ovl05.text)
    }
    .ovl05.data 0x8017dde0 : {
        build/matching/ovl05/ovl05_mod_01.o(.rodata* .rdata*)
        build/res/ovl05/ovl05_data_000.o(.ovl05.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
