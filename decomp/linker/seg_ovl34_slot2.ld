OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl34.text 0x8016e880 : {
        build/matching/ovl34/ovl34_mod_01.o(.ovl34.text)
        build/matching/ovl34/ovl34_mod_02.o(.ovl34.text)
        build/matching/ovl34/ovl34_mod_03.o(.ovl34.text)
        build/matching/ovl34/ovl34_mod_04.o(.ovl34.text)
        build/matching/ovl34/ovl34_mod_05.o(.ovl34.text)
        build/res/ovl34_slot2/ovl34_text_000.o(.ovl34.text)
    }
    .ovl34.data 0x8016f130 : {
        build/matching/ovl34/ovl34_mod_05.o(.rodata* .rdata*)
        build/res/ovl34_slot2/ovl34_data_000.o(.ovl34.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
