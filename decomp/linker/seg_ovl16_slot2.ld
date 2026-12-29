OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl16.text 0x8016e880 : {
        build/matching/enemies/licker_lab/em_licker_lab_util.o(.ovl16.text)
        build/matching/enemies/licker_lab/em_licker_lab_actions.o(.ovl16.text)
        build/matching/enemies/licker_lab/em_licker_lab_main.o(.ovl16.text)
        build/matching/enemies/licker_lab/em_licker_lab_damage.o(.ovl16.text)
        build/res/ovl16_slot2/ovl16_text_000.o(.ovl16.text)
    }
    .ovl16.data 0x80173ae0 : {
        build/res/ovl16_slot2/ovl16_data_000.o(.ovl16.data)
        build/matching/enemies/licker_lab/em_licker_lab_util.o(.rodata* .rdata*)
        build/res/ovl16_slot2/ovl16_data_001.o(.ovl16.data)
        build/matching/enemies/licker_lab/em_licker_lab_actions.o(.rodata* .rdata*)
        build/res/ovl16_slot2/ovl16_data_002.o(.ovl16.data)
        build/matching/enemies/licker_lab/em_licker_lab_main.o(.rodata* .rdata*)
        build/res/ovl16_slot2/ovl16_data_003.o(.ovl16.data)
        build/matching/enemies/licker_lab/em_licker_lab_damage.o(.rodata* .rdata*)
        build/res/ovl16_slot2/ovl16_data_004.o(.ovl16.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
