OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl33.text 0x8016e880 : {
        build/matching/ovl33/ovl33_mod_01.o(.ovl33.text)
        build/matching/ovl33/ovl33_mod_02.o(.ovl33.text)
        build/matching/ovl33/ovl33_mod_03.o(.ovl33.text)
        build/matching/ovl33/ovl33_mod_04.o(.ovl33.text)
        build/res/ovl33_slot2/ovl33_text_000.o(.ovl33.text)
    }
    .ovl33.data 0x80173ad0 : {
        build/matching/ovl33/ovl33_mod_01.o(.rodata* .rdata*)
        build/res/ovl33_slot2/ovl33_data_000.o(.ovl33.data)
        build/matching/ovl33/ovl33_mod_02.o(.rodata* .rdata*)
        build/matching/ovl33/ovl33_mod_04.o(.rodata* .rdata*)
        build/res/ovl33_slot2/ovl33_data_001.o(.ovl33.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
