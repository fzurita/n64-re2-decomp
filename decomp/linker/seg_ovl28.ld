OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl28.text 0x80161cf0 : {
        build/matching/ovl28/ovl28_mod_01.o(.ovl28.text)
        build/matching/ovl28/ovl28_mod_02.o(.ovl28.text)
        build/res/ovl28/ovl28_text_000.o(.ovl28.text)
    }
    .ovl28.data 0x80168d60 : {
        build/res/ovl28/ovl28_data_000.o(.ovl28.data)
        build/matching/ovl28/ovl28_mod_01.o(.rodata* .rdata*)
        build/matching/ovl28/ovl28_mod_02.o(.rodata* .rdata*)
        build/res/ovl28/ovl28_data_001.o(.ovl28.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
