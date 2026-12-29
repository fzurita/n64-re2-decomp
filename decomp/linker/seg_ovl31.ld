OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl31.text 0x80161cf0 : {
        build/matching/enemies/birkin_g4/em_birkin_g4_ai.o(.ovl31.text)
        build/matching/enemies/birkin_g4/em_birkin_g4_sub.o(.ovl31.text)
        build/res/ovl31/ovl31_text_000.o(.ovl31.text)
    }
    .ovl31.data 0x8016c150 : {
        build/matching/enemies/birkin_g4/em_birkin_g4_ai.o(.rodata* .rdata*)
        build/res/ovl31/ovl31_data_000.o(.ovl31.data)
        build/matching/enemies/birkin_g4/em_birkin_g4_sub.o(.rodata* .rdata*)
        build/res/ovl31/ovl31_data_001.o(.ovl31.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
