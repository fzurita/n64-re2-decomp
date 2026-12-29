OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl21.text 0x80161cf0 : {
        build/matching/enemies/em_roach.o(.ovl21.text)
        build/res/ovl21/ovl21_text_000.o(.ovl21.text)
    }
    .ovl21.data 0x801637c0 : {
        build/res/ovl21/ovl21_data_000.o(.ovl21.data)
        build/matching/enemies/em_roach.o(.rodata* .rdata*)
        build/res/ovl21/ovl21_data_001.o(.ovl21.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
