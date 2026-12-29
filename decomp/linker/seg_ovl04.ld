OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl04.text 0x8017b410 : {
        build/matching/ovl04/auto/ovl04_8017b410.o(.ovl04.text)
        build/matching/ovl04/w6_o0/ovl04_8017b4c8.o(.ovl04.text)
        build/matching/ovl04/w6_o2/ovl04_8017b580.o(.ovl04.text)
        build/matching/ovl04/w14_o7/ovl04_8017b630.o(.ovl04.text)
        build/matching/ovl04/w14_o5/ovl04_8017cf0c.o(.ovl04.text)
        build/matching/ovl04/w10_o0/ovl04_8017e0cc.o(.ovl04.text)
        build/matching/ovl04/w4_o1/ovl04_8017e248.o(.ovl04.text)
        build/matching/ovl04/w14_o5/ovl04_8017e31c.o(.ovl04.text)
        build/matching/ovl04/w4_o1/ovl04_8017f150.o(.ovl04.text)
        build/matching/ovl04/w6_o2/ovl04_8017f190.o(.ovl04.text)
        build/matching/ovl04/w10_o2/ovl04_8017f210.o(.ovl04.text)
        build/matching/ovl04/auto/ovl04_8017f3b4.o(.ovl04.text)
        build/matching/ovl04/w4_o1/ovl04_8017f3bc.o(.ovl04.text)
        build/matching/ovl04/w10_o2/ovl04_8017f430.o(.ovl04.text)
        build/matching/ovl04/w10_o2/ovl04_8017f61c.o(.ovl04.text)
        build/matching/ovl04/w8_o0/ovl04_8017f770.o(.ovl04.text)
        build/matching/ovl04/auto/ovl04_8017f844.o(.ovl04.text)
        build/matching/ovl04/auto/ovl04_8017f84c.o(.ovl04.text)
        build/matching/ovl04/auto/ovl04_8017f854.o(.ovl04.text)
        build/matching/ovl04/hard_h3_p5/ovl04_8017f85c.o(.ovl04.text)
        build/matching/ovl04/hard_h2_p7/ovl04_8017facc.o(.ovl04.text)
        build/matching/ovl04/w10_o3/ovl04_8017fc34.o(.ovl04.text)
        build/matching/ovl04/w6_o1/ovl04_8017fdbc.o(.ovl04.text)
        build/matching/ovl04/w4_o1/ovl04_8017fe54.o(.ovl04.text)
        build/matching/ovl04/w4_o1/ovl04_8017feb8.o(.ovl04.text)
        build/matching/ovl04/w14_o3/ovl04_8017ff0c.o(.ovl04.text)
        build/matching/ovl04/auto/ovl04_8017ff80.o(.ovl04.text)
        build/matching/ovl04/hard_h2_p5/ovl04_8017ff88.o(.ovl04.text)
        build/matching/ovl04/hard_h3_p7/ovl04_80180020.o(.ovl04.text)
        build/res/ovl04/ovl04_text_000.o(.ovl04.text)
    }
    .ovl04.data 0x801801f0 : {
        build/matching/ovl04/w14_o5/ovl04_8017cf0c.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_000.o(.ovl04.data)
        build/matching/ovl04/w14_o5/ovl04_8017e31c.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_001.o(.ovl04.data)
        build/matching/ovl04/w4_o1/ovl04_8017feb8.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_002.o(.ovl04.data)
        build/matching/ovl04/w14_o3/ovl04_8017ff0c.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_003.o(.ovl04.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
