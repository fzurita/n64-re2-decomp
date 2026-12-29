OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl35.text 0x80161cf0 : {
        build/matching/enemies/em_moth.o(.ovl35.text)
        build/res/ovl35/ovl35_text_000.o(.ovl35.text)
    }
    .ovl35.data 0x801665f0 : {
        build/matching/enemies/em_moth.o(.rodata* .rdata*)
        build/res/ovl35/ovl35_data_000.o(.ovl35.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
