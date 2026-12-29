OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl02.text 0x8017b410 : {
        build/matching/ovl02/ovl02_mod_01.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_02.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_03.o(.ovl02.text)
        build/res/ovl02/ovl02_text_000.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_04.o(.ovl02.text)
        build/res/ovl02/ovl02_text_001.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_05.o(.ovl02.text)
        build/res/ovl02/ovl02_text_002.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_06.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_07.o(.ovl02.text)
        build/res/ovl02/ovl02_text_003.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_08.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_09.o(.ovl02.text)
        build/res/ovl02/ovl02_text_004.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_10.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_11.o(.ovl02.text)
        build/res/ovl02/ovl02_text_005.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_12.o(.ovl02.text)
        build/res/ovl02/ovl02_text_006.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_13.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_14.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_15.o(.ovl02.text)
        build/res/ovl02/ovl02_text_007.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_16.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_17.o(.ovl02.text)
        build/res/ovl02/ovl02_text_008.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_18.o(.ovl02.text)
        build/matching/ovl02/ovl02_mod_19.o(.ovl02.text)
        build/res/ovl02/ovl02_text_009.o(.ovl02.text)
    }
    .ovl02.data 0x80184ac0 : {
        build/res/ovl02/ovl02_data_000.o(.ovl02.data)
        build/matching/ovl02/ovl02_mod_05.o(.rodata* .rdata*)
        build/res/ovl02/ovl02_data_001.o(.ovl02.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
