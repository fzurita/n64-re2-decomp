OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl24.text 0x8016e880 : {
        build/matching/ovl24/ovl24_mod_01.o(.ovl24.text)
        build/matching/ovl24/ovl24_mod_02.o(.ovl24.text)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
