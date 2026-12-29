OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl22.text 0x80161cf0 : {
        build/matching/ovl22/ovl22_mod_01.o(.ovl22.text)
        build/matching/ovl22/ovl22_mod_02.o(.ovl22.text)
        build/res/ovl22/ovl22_text_000.o(.ovl22.text)
    }
    .ovl22.data 0x80166070 : {
        build/matching/ovl22/ovl22_mod_01.o(.rodata* .rdata*)
        build/res/ovl22/ovl22_data_000.o(.ovl22.data)
        build/matching/ovl22/ovl22_mod_02.o(.rodata* .rdata*)
        build/res/ovl22/ovl22_data_001.o(.ovl22.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
