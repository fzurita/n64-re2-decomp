OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl25.text 0x8016e880 : {
        build/matching/ovl25/w6_o1/ovl25_80161cf0.o(.ovl25.text)
        build/matching/ovl25/hard_h2_p5/ovl25_80161dc0.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162084.o(.ovl25.text)
        build/matching/ovl25/w2_o0/ovl25_801620bc.o(.ovl25.text)
        build/matching/ovl25/w2_o1/ovl25_80162138.o(.ovl25.text)
        build/matching/ovl25/w10_o0/ovl25_801621b4.o(.ovl25.text)
        build/matching/ovl25/w8_o3/ovl25_80162304.o(.ovl25.text)
        build/matching/ovl25/w2_o2/ovl25_80162438.o(.ovl25.text)
        build/matching/ovl25/w8_o3/ovl25_801624b8.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162620.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162628.o(.ovl25.text)
        build/matching/ovl25/w6_o0/ovl25_80162630.o(.ovl25.text)
        build/matching/ovl25/w6_o2/ovl25_80162704.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_801627d0.o(.ovl25.text)
        build/matching/ovl25/hard_h3_sw/ovl25_801627d8.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_801629e4.o(.ovl25.text)
        build/matching/ovl25/w2_o3/ovl25_801629ec.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162ae8.o(.ovl25.text)
        build/matching/ovl25/w4_o2/ovl25_80162af0.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162b94.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162b9c.o(.ovl25.text)
        build/matching/ovl25/w2_o2/ovl25_80162ba4.o(.ovl25.text)
        build/matching/ovl25/w6_o3/ovl25_80162bd8.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162c28.o(.ovl25.text)
        build/matching/ovl25/w6_o1/ovl25_80162c5c.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162d14.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162d48.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162d50.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162d58.o(.ovl25.text)
        build/matching/ovl25/w8_o2/ovl25_80162d8c.o(.ovl25.text)
        build/matching/ovl25/auto/ovl25_80162e38.o(.ovl25.text)
        build/matching/ovl25/w4_o2/ovl25_80162e6c.o(.ovl25.text)
        build/res/ovl25_slot2/ovl25_text_000.o(.ovl25.text)
    }
    .ovl25.data 0x8016fb60 : {
        build/matching/ovl25/w4_o2/ovl25_80162e6c.o(.rodata* .rdata*)
        build/res/ovl25_slot2/ovl25_data_000.o(.ovl25.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
