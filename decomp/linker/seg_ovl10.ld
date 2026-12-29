OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl10.text 0x8017b410 : {
        build/matching/ovl10/w12_o0/ovl10_8017b410.o(.ovl10.text)
        build/matching/ovl10/w14_o1/ovl10_8017b4f8.o(.ovl10.text)
        build/matching/ovl10/w10_o0/ovl10_8017b530.o(.ovl10.text)
        build/matching/ovl10/w4_o1/ovl10_8017b710.o(.ovl10.text)
        build/matching/ovl10/w14_o0/ovl10_8017b744.o(.ovl10.text)
        build/matching/ovl10/w12_o0/ovl10_8017bb20.o(.ovl10.text)
        build/matching/ovl10/w6_o0/ovl10_8017bdb0.o(.ovl10.text)
        build/matching/ovl10/w14_o3/ovl10_8017be6c.o(.ovl10.text)
        build/matching/ovl10/w8_o2/ovl10_8017c168.o(.ovl10.text)
        build/matching/ovl10/w2_o2/ovl10_8017c234.o(.ovl10.text)
        build/matching/ovl10/w6_o1/ovl10_8017c288.o(.ovl10.text)
        build/matching/ovl10/w10_o3/ovl10_8017c31c.o(.ovl10.text)
        build/matching/ovl10/hard_h2_p3/ovl10_8017c4f0.o(.ovl10.text)
        build/matching/ovl10/w4_o0/ovl10_8017c5f0.o(.ovl10.text)
        build/matching/ovl10/w12_o0/ovl10_8017c664.o(.ovl10.text)
        build/matching/ovl10/w4_o3/ovl10_8017c8a0.o(.ovl10.text)
        build/matching/ovl10/w6_o2/ovl10_8017c8f0.o(.ovl10.text)
        build/matching/ovl10/w14_o0/ovl10_8017c9ec.o(.ovl10.text)
        build/matching/ovl10/w12_o2/ovl10_8017ccec.o(.ovl10.text)
        build/matching/ovl10/w14_o7/ovl10_8017cee8.o(.ovl10.text)
        build/matching/ovl10/hard_h3_p1/ovl10_8017d308.o(.ovl10.text)
        build/matching/ovl10/hard_h3_p1/ovl10_8017d610.o(.ovl10.text)
        build/matching/ovl10/auto/ovl10_8017d968.o(.ovl10.text)
        build/matching/ovl10/w14_o7/ovl10_8017d9a0.o(.ovl10.text)
        build/matching/ovl10/w6_o0/ovl10_8017e150.o(.ovl10.text)
        build/matching/ovl10/w14_o0/ovl10_8017e20c.o(.ovl10.text)
        build/res/ovl10/ovl10_text_000.o(.ovl10.text)
    }
    .ovl10.data 0x8017e370 : {
        build/res/ovl10/ovl10_data_000.o(.ovl10.data)
        build/matching/ovl10/w14_o0/ovl10_8017e20c.o(.rodata* .rdata*)
        build/res/ovl10/ovl10_data_001.o(.ovl10.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
