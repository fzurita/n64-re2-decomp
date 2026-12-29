OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl37.text 0x8016e880 : {
        build/matching/ovl37/w4_o3/ovl37_80161cf0.o(.ovl37.text)
        build/matching/ovl37/auto/ovl37_80161d50.o(.ovl37.text)
        build/matching/ovl37/hard_h1_p6/ovl37_80161df8.o(.ovl37.text)
        build/matching/ovl37/auto/ovl37_80161f3c.o(.ovl37.text)
        build/matching/ovl37/auto/ovl37_80161f44.o(.ovl37.text)
        build/res/ovl37_slot2/ovl37_text_000.o(.ovl37.text)
    }
    .ovl37.data 0x8016eae0 : {
        build/res/ovl37_slot2/ovl37_data_000.o(.ovl37.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
