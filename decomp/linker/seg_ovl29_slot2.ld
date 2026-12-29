OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl29.text 0x8016e880 : {
        build/matching/ovl29/ovl29_mod_01.o(.ovl29.text)
        build/matching/ovl29/ovl29_mod_02.o(.ovl29.text)
        build/matching/ovl29/ovl29_mod_03.o(.ovl29.text)
        build/res/ovl29_slot2/ovl29_text_000.o(.ovl29.text)
    }
    .ovl29.data 0x80176210 : {
        build/res/ovl29_slot2/ovl29_data_000.o(.ovl29.data)
        build/matching/ovl29/ovl29_mod_01.o(.rodata* .rdata*)
        build/res/ovl29_slot2/ovl29_data_001.o(.ovl29.data)
        build/matching/ovl29/ovl29_mod_03.o(.rodata* .rdata*)
        build/res/ovl29_slot2/ovl29_data_002.o(.ovl29.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
