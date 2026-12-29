OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl32.text 0x8016e880 : {
        build/matching/enemies/em_birkin_g5.o(.ovl32.text)
    }
    .ovl32.data 0x801739b0 : {
        build/res/ovl32_slot2/ovl32_data_000.o(.ovl32.data)
        build/matching/enemies/em_birkin_g5.o(.rodata* .rdata*)
        build/res/ovl32_slot2/ovl32_data_001.o(.ovl32.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
