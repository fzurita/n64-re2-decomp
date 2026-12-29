OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl15.text 0x80161cf0 : {
        build/matching/enemies/alligator/em_alligator_main.o(.ovl15.text)
        build/matching/enemies/alligator/em_alligator_fx.o(.ovl15.text)
        build/res/ovl15/ovl15_text_000.o(.ovl15.text)
    }
    .ovl15.data 0x80165ef0 : {
        build/matching/enemies/alligator/em_alligator_main.o(.rodata* .rdata*)
        build/res/ovl15/ovl15_data_000.o(.ovl15.data)
        build/matching/enemies/alligator/em_alligator_fx.o(.rodata* .rdata*)
        build/res/ovl15/ovl15_data_001.o(.ovl15.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
