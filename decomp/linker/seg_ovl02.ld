OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl02.text 0x8017b410 : {
        build/matching/ovl02/mpeg_bitstream.o(.ovl02.text)
        build/res/ovl02/ovl02_text_000.o(.ovl02.text)
        build/matching/ovl02/mpeg_block.o(.ovl02.text)
        build/res/ovl02/ovl02_text_001.o(.ovl02.text)
        build/matching/ovl02/mpeg_header.o(.ovl02.text)
        build/res/ovl02/ovl02_text_002.o(.ovl02.text)
        build/matching/ovl02/mpeg_picture.o(.ovl02.text)
        build/res/ovl02/ovl02_text_003.o(.ovl02.text)
        build/matching/ovl02/mpeg_vlc.o(.ovl02.text)
        build/res/ovl02/ovl02_text_004.o(.ovl02.text)
        build/matching/ovl02/mpeg_idct.o(.ovl02.text)
        build/res/ovl02/ovl02_text_005.o(.ovl02.text)
        build/matching/ovl02/mpeg_mem.o(.ovl02.text)
        build/res/ovl02/ovl02_text_006.o(.ovl02.text)
        build/matching/ovl02/mpeg_motion.o(.ovl02.text)
        build/res/ovl02/ovl02_text_007.o(.ovl02.text)
        build/matching/ovl02/mpeg_player.o(.ovl02.text)
        build/res/ovl02/ovl02_text_008.o(.ovl02.text)
        build/matching/ovl02/mpeg_recon.o(.ovl02.text)
        build/res/ovl02/ovl02_text_009.o(.ovl02.text)
    }
    .ovl02.data 0x80184ac0 : {
        build/res/ovl02/ovl02_data_000.o(.ovl02.data)
        build/matching/ovl02/mpeg_header.o(.rodata* .rdata*)
        build/res/ovl02/ovl02_data_001.o(.ovl02.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
