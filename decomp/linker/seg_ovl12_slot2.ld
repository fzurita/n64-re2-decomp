OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl12.text 0x8016e880 : {
        build/matching/ovl12/ovl12_mod_01.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_02.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_03.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_04.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_05.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_06.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_07.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_08.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_09.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_10.o(.ovl12.text)
        build/matching/ovl12/ovl12_mod_11.o(.ovl12.text)
        build/res/ovl12_slot2/ovl12_text_000.o(.ovl12.text)
    }
    .ovl12.data 0x80173810 : {
        build/res/ovl12_slot2/ovl12_data_000.o(.ovl12.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
