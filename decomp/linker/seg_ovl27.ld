OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl27.text 0x80161cf0 : {
        build/matching/ovl27/ovl27_mod_01.o(.ovl27.text)
        build/matching/ovl27/ovl27_mod_02.o(.ovl27.text)
        build/matching/ovl27/ovl27_mod_03.o(.ovl27.text)
    }
    .ovl27.data 0x80163cf0 : {
        build/matching/ovl27/ovl27_mod_02.o(.rodata* .rdata*)
        build/res/ovl27/ovl27_data_000.o(.ovl27.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
