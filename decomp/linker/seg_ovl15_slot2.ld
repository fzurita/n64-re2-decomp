OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl15.text 0x8016e880 : {
        build/matching/enemies/alligator/em_alligator_main.o(.ovl15.text)
        build/matching/enemies/alligator/em_alligator_fx.o(.ovl15.text)
        build/res/ovl15_slot2/ovl15_text_000.o(.ovl15.text)
    }
    .ovl15.data 0x80172a80 : {
        build/matching/enemies/alligator/em_alligator_main.o(.rodata* .rdata*)
        build/res/ovl15_slot2/ovl15_data_000.o(.ovl15.data)
        build/matching/enemies/alligator/em_alligator_fx.o(.rodata* .rdata*)
        build/res/ovl15_slot2/ovl15_data_001.o(.ovl15.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
