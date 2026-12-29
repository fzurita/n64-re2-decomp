OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl12.text 0x80161cf0 : {
        build/matching/enemies/em_cerberus.o(.ovl12.text)
        build/res/ovl12/ovl12_text_000.o(.ovl12.text)
    }
    .ovl12.data 0x80166c80 : {
        build/res/ovl12/ovl12_data_000.o(.ovl12.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
