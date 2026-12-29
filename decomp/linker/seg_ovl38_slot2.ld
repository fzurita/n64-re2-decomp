OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl38.text 0x8016e880 : {
        build/matching/ovl38/w6_o2/ovl38_80161cf0.o(.ovl38.text)
        build/matching/ovl38/auto/ovl38_80161d6c.o(.ovl38.text)
        build/matching/ovl38/auto/ovl38_80161dec.o(.ovl38.text)
        build/matching/ovl38/auto/ovl38_80161f7c.o(.ovl38.text)
        build/matching/ovl38/auto/ovl38_80161f84.o(.ovl38.text)
        build/res/ovl38_slot2/ovl38_text_000.o(.ovl38.text)
    }
    .ovl38.data 0x8016ebb0 : {
        build/res/ovl38_slot2/ovl38_data_000.o(.ovl38.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
