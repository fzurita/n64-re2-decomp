OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl30.text 0x8016e880 : {
        build/matching/enemies/em_birkin_g3.o(.ovl30.text)
        build/res/ovl30_slot2/ovl30_text_000.o(.ovl30.text)
    }
    .ovl30.data 0x80174820 : {
        build/matching/enemies/em_birkin_g3.o(.rodata* .rdata*)
        build/res/ovl30_slot2/ovl30_data_000.o(.ovl30.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
