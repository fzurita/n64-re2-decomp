OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl27.text 0x8016e880 : {
        build/matching/enemies/em_ivy_tendril.o(.ovl27.text)
    }
    .ovl27.data 0x80170880 : {
        build/matching/enemies/em_ivy_tendril.o(.rodata* .rdata*)
        build/res/ovl27_slot2/ovl27_data_000.o(.ovl27.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
