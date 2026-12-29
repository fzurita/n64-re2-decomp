OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl29.text 0x80161cf0 : {
        build/matching/enemies/em_birkin_g2.o(.ovl29.text)
        build/res/ovl29/ovl29_text_000.o(.ovl29.text)
    }
    .ovl29.data 0x80169680 : {
        build/res/ovl29/ovl29_data_000.o(.ovl29.data)
        build/matching/enemies/em_birkin_g2.o(.rodata* .rdata*)
        build/res/ovl29/ovl29_data_001.o(.ovl29.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
