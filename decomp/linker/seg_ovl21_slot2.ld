OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl21.text 0x8016e880 : {
        build/matching/ovl21/w14_o3/ovl21_80161cf0.o(.ovl21.text)
        build/matching/ovl21/hard_h2_p0/ovl21_80161ffc.o(.ovl21.text)
        build/matching/ovl21/w2_o3/ovl21_801621d8.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80162254.o(.ovl21.text)
        build/matching/ovl21/w8_o3/ovl21_8016225c.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80162330.o(.ovl21.text)
        build/matching/ovl21/w12_o3/ovl21_80162338.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_801625a4.o(.ovl21.text)
        build/matching/ovl21/w14_o4/ovl21_801625ac.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80162b58.o(.ovl21.text)
        build/matching/ovl21/w12_o1/ovl21_80162b60.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80162d4c.o(.ovl21.text)
        build/matching/ovl21/w14_o1/ovl21_80162d54.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80163020.o(.ovl21.text)
        build/matching/ovl21/w2_o3/ovl21_80163040.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_801630c8.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_801630d0.o(.ovl21.text)
        build/matching/ovl21/w12_o1/ovl21_801630d8.o(.ovl21.text)
        build/matching/ovl21/w6_o3/ovl21_80163280.o(.ovl21.text)
        build/matching/ovl21/w4_o1/ovl21_80163338.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80163388.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_80163454.o(.ovl21.text)
        build/matching/ovl21/auto/ovl21_801634c8.o(.ovl21.text)
        build/matching/ovl21/w6_o0/ovl21_8016358c.o(.ovl21.text)
        build/matching/ovl21/w6_o1/ovl21_80163638.o(.ovl21.text)
        build/matching/ovl21/w6_o2/ovl21_801636e4.o(.ovl21.text)
        build/matching/ovl21/w6_o0/ovl21_80163760.o(.ovl21.text)
        build/res/ovl21_slot2/ovl21_text_000.o(.ovl21.text)
    }
    .ovl21.data 0x80170350 : {
        build/res/ovl21_slot2/ovl21_data_000.o(.ovl21.data)
        build/matching/ovl21/w12_o1/ovl21_801630d8.o(.rodata* .rdata*)
        build/res/ovl21_slot2/ovl21_data_001.o(.ovl21.data)
        build/matching/ovl21/w6_o1/ovl21_80163638.o(.rodata* .rdata*)
        build/res/ovl21_slot2/ovl21_data_002.o(.ovl21.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
