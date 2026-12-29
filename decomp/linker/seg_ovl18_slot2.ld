OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl18.text 0x8016e880 : {
        build/matching/ovl18/w12_o1/ovl18_80161cf0.o(.ovl18.text)
        build/matching/ovl18/w8_o2/ovl18_80161db8.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80161f74.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80161fa8.o(.ovl18.text)
        build/matching/ovl18/w10_o0/ovl18_80161fc4.o(.ovl18.text)
        build/matching/ovl18/w10_o2/ovl18_801621e4.o(.ovl18.text)
        build/matching/ovl18/w2_o2/ovl18_80162308.o(.ovl18.text)
        build/matching/ovl18/w8_o0/ovl18_80162428.o(.ovl18.text)
        build/matching/ovl18/w8_o1/ovl18_80162554.o(.ovl18.text)
        build/matching/ovl18/w12_o2/ovl18_801626bc.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_8016287c.o(.ovl18.text)
        build/matching/ovl18/w2_o0/ovl18_80162884.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_801628ac.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_801628b4.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_801628bc.o(.ovl18.text)
        build/matching/ovl18/w6_o0/ovl18_80162938.o(.ovl18.text)
        build/matching/ovl18/w2_o1/ovl18_801629d0.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80162a54.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80162a5c.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80162a64.o(.ovl18.text)
        build/matching/ovl18/w8_o2/ovl18_80162a6c.o(.ovl18.text)
        build/matching/ovl18/w8_o2/ovl18_80162b9c.o(.ovl18.text)
        build/matching/ovl18/auto/ovl18_80162c6c.o(.ovl18.text)
        build/matching/ovl18/hard_h2_p6/ovl18_80162c90.o(.ovl18.text)
        build/res/ovl18_slot2/ovl18_text_000.o(.ovl18.text)
    }
    .ovl18.data 0x8016f880 : {
        build/matching/ovl18/w8_o2/ovl18_80161db8.o(.rodata* .rdata*)
        build/res/ovl18_slot2/ovl18_data_000.o(.ovl18.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
