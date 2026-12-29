OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl30.text 0x8016e880 : {
        build/matching/ovl30/ovl30_mod_01.o(.ovl30.text)
        build/matching/ovl30/ovl30_mod_02.o(.ovl30.text)
        build/matching/ovl30/ovl30_mod_03.o(.ovl30.text)
        build/matching/ovl30/ovl30_mod_04.o(.ovl30.text)
        build/matching/ovl30/ovl30_mod_05.o(.ovl30.text)
        build/matching/ovl30/ovl30_mod_06.o(.ovl30.text)
        build/res/ovl30_slot2/ovl30_text_000.o(.ovl30.text)
    }
    .ovl30.data 0x80174820 : {
        build/matching/ovl30/ovl30_mod_02.o(.rodata* .rdata*)
        build/matching/ovl30/ovl30_mod_05.o(.rodata* .rdata*)
        build/res/ovl30_slot2/ovl30_data_000.o(.ovl30.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
