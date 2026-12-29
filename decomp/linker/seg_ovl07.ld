OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8016e880;
    .ovl07.text 0x8016e880 : {
        build/matching/ovl07/ovl07_mod_01.o(.ovl07.text)
        build/matching/ovl07/ovl07_mod_02.o(.ovl07.text)
        build/matching/ovl07/ovl07_mod_03.o(.ovl07.text)
        build/matching/ovl07/ovl07_mod_04.o(.ovl07.text)
    }
    .ovl07.data 0x80171770 : {
        build/res/ovl07/ovl07_data_000.o(.ovl07.data)
        build/matching/ovl07/ovl07_mod_01.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_001.o(.ovl07.data)
        build/matching/ovl07/ovl07_mod_02.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_002.o(.ovl07.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
