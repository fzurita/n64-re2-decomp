OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl23.text 0x80161cf0 : {
        build/matching/ovl23/ovl23_mod_01.o(.ovl23.text)
        build/matching/ovl23/ovl23_mod_02.o(.ovl23.text)
        build/matching/ovl23/ovl23_mod_03.o(.ovl23.text)
        build/res/ovl23/ovl23_text_000.o(.ovl23.text)
    }
    .ovl23.data 0x80165ff0 : {
        build/matching/ovl23/ovl23_mod_01.o(.rodata* .rdata*)
        build/res/ovl23/ovl23_data_000.o(.ovl23.data)
        build/matching/ovl23/ovl23_mod_03.o(.rodata* .rdata*)
        build/res/ovl23/ovl23_data_001.o(.ovl23.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
