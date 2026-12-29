OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8016e880;
    .ovl07.text 0x8016e880 : {
        build/matching/ovl07/w2_o1/ovl07_8016e880.o(.ovl07.text)
        build/matching/ovl07/w12_o0/ovl07_8016e8d0.o(.ovl07.text)
        build/matching/ovl07/w2_o3/ovl07_8016eb74.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_8016ebd0.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_8016ecb8.o(.ovl07.text)
        build/matching/ovl07/w14_o6/ovl07_8016edb4.o(.ovl07.text)
        build/matching/ovl07/w14_o0/ovl07_8016fb54.o(.ovl07.text)
        build/matching/ovl07/hard_h1_p1/ovl07_8016fe30.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_801700ac.o(.ovl07.text)
        build/matching/ovl07/hard_h3_p1/ovl07_80170104.o(.ovl07.text)
        build/matching/ovl07/w8_o2/ovl07_801707d8.o(.ovl07.text)
        build/matching/ovl07/w14_o7/ovl07_801708a4.o(.ovl07.text)
        build/matching/ovl07/w12_o2/ovl07_80171000.o(.ovl07.text)
        build/matching/ovl07/w4_o2/ovl07_80171240.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_80171294.o(.ovl07.text)
        build/matching/ovl07/w6_o1/ovl07_801712bc.o(.ovl07.text)
        build/matching/ovl07/w2_o3/ovl07_80171320.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_8017138c.o(.ovl07.text)
        build/matching/ovl07/hard_h2_p0/ovl07_801713b0.o(.ovl07.text)
        build/matching/ovl07/w4_o2/ovl07_80171484.o(.ovl07.text)
        build/matching/ovl07/auto/ovl07_801714e0.o(.ovl07.text)
        build/matching/ovl07/w14_o3/ovl07_80171540.o(.ovl07.text)
    }
    .ovl07.data 0x80171770 : {
        build/res/ovl07/ovl07_data_000.o(.ovl07.data)
        build/matching/ovl07/w14_o6/ovl07_8016edb4.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_001.o(.ovl07.data)
        build/matching/ovl07/w14_o7/ovl07_801708a4.o(.rodata* .rdata*)
        build/res/ovl07/ovl07_data_002.o(.ovl07.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
