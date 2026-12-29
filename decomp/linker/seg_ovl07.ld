OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8016e880;
    .ovl07.text 0x8016e880 : {
        build/matching/menus/ending/ending_results.o(.ovl07.text)
        build/matching/menus/ending/ending_credits.o(.ovl07.text)
    }
    .ovl07.data 0x80171770 : {
        build/res/ovl07/ovl07_data_000.o(.ovl07.data)
        build/matching/menus/ending/ending_results.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_001.o(.ovl07.data)
        build/matching/menus/ending/ending_credits.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_002.o(.ovl07.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
