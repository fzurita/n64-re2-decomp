OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl13.text 0x8016e880 : {
        build/matching/enemies/em_crow.o(.ovl13.text)
        build/res/ovl13_slot2/ovl13_text_000.o(.ovl13.text)
    }
    .ovl13.data 0x80172f90 : {
        build/matching/enemies/em_crow.o(.rodata* .rdata*)
        build/res/ovl13_slot2/ovl13_data_000.o(.ovl13.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
