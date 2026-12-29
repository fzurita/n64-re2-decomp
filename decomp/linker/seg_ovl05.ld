OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl05.text 0x8017b410 : {
        build/matching/ovl05/w6_o3/ovl05_8017b410.o(.ovl05.text)
        build/matching/ovl05/w6_o0/ovl05_8017b4a4.o(.ovl05.text)
        build/matching/ovl05/auto/ovl05_8017b558.o(.ovl05.text)
        build/matching/ovl05/w2_o1/ovl05_8017b574.o(.ovl05.text)
        build/matching/ovl05/w6_o2/ovl05_8017b5cc.o(.ovl05.text)
        build/matching/ovl05/w8_o3/ovl05_8017b6b0.o(.ovl05.text)
        build/matching/ovl05/w8_o3/ovl05_8017b89c.o(.ovl05.text)
        build/matching/ovl05/w6_o3/ovl05_8017ba84.o(.ovl05.text)
        build/matching/ovl05/w4_o0/ovl05_8017bb98.o(.ovl05.text)
        build/matching/ovl05/w14_o3/ovl05_8017bc1c.o(.ovl05.text)
        build/matching/ovl05/w6_o1/ovl05_8017bf9c.o(.ovl05.text)
        build/matching/ovl05/w14_o5/ovl05_8017c020.o(.ovl05.text)
        build/matching/ovl05/w14_o4/ovl05_8017c480.o(.ovl05.text)
        build/matching/ovl05/w6_o1/ovl05_8017cfe4.o(.ovl05.text)
        build/matching/ovl05/w12_o0/ovl05_8017d07c.o(.ovl05.text)
        build/matching/ovl05/w8_o2/ovl05_8017d468.o(.ovl05.text)
        build/matching/ovl05/hard_h3_p0/ovl05_8017d5c4.o(.ovl05.text)
        build/matching/ovl05/w12_o2/ovl05_8017d9a0.o(.ovl05.text)
        build/matching/ovl05/w6_o2/ovl05_8017db90.o(.ovl05.text)
        build/matching/ovl05/w10_o1/ovl05_8017dc48.o(.ovl05.text)
        build/res/ovl05/ovl05_text_000.o(.ovl05.text)
    }
    .ovl05.data 0x8017dde0 : {
        build/matching/ovl05/w14_o3/ovl05_8017bc1c.o(.rodata* .rdata*)
        build/res/ovl05/ovl05_data_000.o(.ovl05.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
