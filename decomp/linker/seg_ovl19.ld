OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl19.text 0x80161cf0 : {
        build/matching/ovl19/ovl19_mod_01.o(.ovl19.text)
        build/matching/ovl19/ovl19_mod_02.o(.ovl19.text)
        build/matching/ovl19/ovl19_mod_03.o(.ovl19.text)
    }
    .ovl19.data 0x80165390 : {
        build/res/ovl19/ovl19_data_000.o(.ovl19.data)
        build/matching/ovl19/ovl19_mod_02.o(.rodata* .rdata*)
        build/res/ovl19/ovl19_data_001.o(.ovl19.data)
        build/matching/ovl19/ovl19_mod_03.o(.rodata* .rdata*)
        build/res/ovl19/ovl19_data_002.o(.ovl19.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
