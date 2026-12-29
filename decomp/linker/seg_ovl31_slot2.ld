OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl31.text 0x8016e880 : {
        build/matching/ovl31/ovl31_mod_01.o(.ovl31.text)
        build/matching/ovl31/ovl31_mod_02.o(.ovl31.text)
        build/matching/ovl31/ovl31_mod_03.o(.ovl31.text)
        build/res/ovl31_slot2/ovl31_text_000.o(.ovl31.text)
    }
    .ovl31.data 0x80178ce0 : {
        build/matching/ovl31/ovl31_mod_01.o(.rodata* .rdata*)
        build/res/ovl31_slot2/ovl31_data_000.o(.ovl31.data)
        build/matching/ovl31/ovl31_mod_03.o(.rodata* .rdata*)
        build/res/ovl31_slot2/ovl31_data_001.o(.ovl31.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
