OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl18.text 0x80161cf0 : {
        build/matching/ovl18/ovl18_mod_01.o(.ovl18.text)
        build/matching/ovl18/ovl18_mod_02.o(.ovl18.text)
        build/matching/ovl18/ovl18_mod_03.o(.ovl18.text)
        build/res/ovl18/ovl18_text_000.o(.ovl18.text)
    }
    .ovl18.data 0x80162cf0 : {
        build/matching/ovl18/ovl18_mod_01.o(.rodata* .rdata*)
        build/res/ovl18/ovl18_data_000.o(.ovl18.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
