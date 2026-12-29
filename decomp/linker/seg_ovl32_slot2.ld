OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl32.text 0x8016e880 : {
        build/matching/ovl32/ovl32_mod_01.o(.ovl32.text)
        build/matching/ovl32/ovl32_mod_02.o(.ovl32.text)
        build/matching/ovl32/ovl32_mod_03.o(.ovl32.text)
    }
    .ovl32.data 0x801739b0 : {
        build/res/ovl32_slot2/ovl32_data_000.o(.ovl32.data)
        build/matching/ovl32/ovl32_mod_01.o(.rodata* .rdata*)
        build/res/ovl32_slot2/ovl32_data_001.o(.ovl32.data)
        build/matching/ovl32/ovl32_mod_03.o(.rodata* .rdata*)
        build/res/ovl32_slot2/ovl32_data_002.o(.ovl32.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
