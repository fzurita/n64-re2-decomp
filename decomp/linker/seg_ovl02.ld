OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl02.text 0x8017b410 : {
        build/matching/fmv/getbits.o(.ovl02.text)
        build/res/ovl02/ovl02_text_000.o(.ovl02.text)
        build/matching/fmv/getblk.o(.ovl02.text)
        build/res/ovl02/ovl02_text_001.o(.ovl02.text)
        build/matching/fmv/gethdr.o(.ovl02.text)
        build/res/ovl02/ovl02_text_002.o(.ovl02.text)
        build/matching/fmv/getpic.o(.ovl02.text)
        build/res/ovl02/ovl02_text_003.o(.ovl02.text)
        build/matching/fmv/getvlc.o(.ovl02.text)
        build/res/ovl02/ovl02_text_004.o(.ovl02.text)
        build/matching/fmv/idct.o(.ovl02.text)
        build/res/ovl02/ovl02_text_005.o(.ovl02.text)
        build/matching/fmv/mpeg_mem.o(.ovl02.text)
        build/res/ovl02/ovl02_text_006.o(.ovl02.text)
        build/matching/fmv/motion.o(.ovl02.text)
        build/res/ovl02/ovl02_text_007.o(.ovl02.text)
        build/matching/fmv/mpeg_player.o(.ovl02.text)
        build/res/ovl02/ovl02_text_008.o(.ovl02.text)
        build/matching/fmv/recon.o(.ovl02.text)
        build/res/ovl02/ovl02_text_009.o(.ovl02.text)
    }
    .ovl02.data 0x80184ac0 : {
        build/res/ovl02/ovl02_data_000.o(.ovl02.data)
        build/matching/fmv/gethdr.o(.rodata* .rdata*)
        build/res/ovl02/ovl02_data_001.o(.ovl02.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
