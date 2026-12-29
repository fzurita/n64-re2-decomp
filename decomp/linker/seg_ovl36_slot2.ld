OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl36.text 0x8016e880 : {
        build/matching/ovl36/w6_o2/ovl36_80161cf0.o(.ovl36.text)
        build/matching/ovl36/hard_h2_p8/ovl36_80161d84.o(.ovl36.text)
        build/matching/ovl36/w6_o3/ovl36_80162084.o(.ovl36.text)
        build/matching/ovl36/w6_o2/ovl36_801620fc.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_8016217c.o(.ovl36.text)
        build/matching/ovl36/w10_o3/ovl36_801621f8.o(.ovl36.text)
        build/matching/ovl36/w8_o0/ovl36_80162408.o(.ovl36.text)
        build/matching/ovl36/w2_o0/ovl36_80162540.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_8016264c.o(.ovl36.text)
        build/matching/ovl36/w10_o1/ovl36_80162694.o(.ovl36.text)
        build/matching/ovl36/w6_o1/ovl36_801627c8.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162900.o(.ovl36.text)
        build/matching/ovl36/w2_o1/ovl36_80162908.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162950.o(.ovl36.text)
        build/matching/ovl36/w10_o3/ovl36_8016296c.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162a8c.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162ad4.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162b0c.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162b14.o(.ovl36.text)
        build/matching/ovl36/hard_h2_p3/ovl36_80162b1c.o(.ovl36.text)
        build/matching/ovl36/auto/ovl36_80162c7c.o(.ovl36.text)
        build/matching/ovl36/w10_o1/ovl36_80162c84.o(.ovl36.text)
        build/matching/ovl36/w8_o3/ovl36_80162e00.o(.ovl36.text)
        build/matching/ovl36/w4_o0/ovl36_80162ee4.o(.ovl36.text)
        build/matching/ovl36/w2_o3/ovl36_80162f34.o(.ovl36.text)
    }
    .ovl36.data 0x8016fb80 : {
        build/res/ovl36_slot2/ovl36_data_000.o(.ovl36.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
