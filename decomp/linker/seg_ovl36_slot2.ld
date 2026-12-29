OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl36.text 0x8016e880 : {
        build/matching/enemies/em_larva.o(.ovl36.text)
    }
    .ovl36.data 0x8016fb80 : {
        build/res/ovl36_slot2/ovl36_data_000.o(.ovl36.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
