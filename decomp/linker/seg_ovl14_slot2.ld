OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl14.text 0x8016e880 : {
        build/matching/enemies/licker/em_licker_util.o(.ovl14.text)
        build/matching/enemies/licker/em_licker_actions.o(.ovl14.text)
        build/matching/enemies/licker/em_licker_main.o(.ovl14.text)
        build/matching/enemies/licker/em_licker_leap.o(.ovl14.text)
        build/matching/enemies/licker/em_licker_ceiling.o(.ovl14.text)
        build/matching/enemies/licker/em_licker_damage.o(.ovl14.text)
        build/res/ovl14_slot2/ovl14_text_000.o(.ovl14.text)
    }
    .ovl14.data 0x80175250 : {
        build/res/ovl14_slot2/ovl14_data_000.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_util.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_001.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_actions.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_002.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_main.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_003.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_leap.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_004.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_ceiling.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_005.o(.ovl14.data)
        build/matching/enemies/licker/em_licker_damage.o(.rodata* .rdata*)
        build/res/ovl14_slot2/ovl14_data_006.o(.ovl14.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
