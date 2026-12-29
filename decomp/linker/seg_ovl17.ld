OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x80161cf0;
    .ovl17.text 0x80161cf0 : {
        build/matching/enemies/spider/em_spider_main.o(.ovl17.text)
        build/matching/enemies/spider/em_spider_ai.o(.ovl17.text)
    }
    .ovl17.data 0x80167bd0 : {
        build/matching/enemies/spider/em_spider_main.o(.rodata* .rdata*)
        build/res/ovl17/ovl17_data_000.o(.ovl17.data)
        build/matching/enemies/spider/em_spider_ai.o(.rodata* .rdata*)
        build/res/ovl17/ovl17_data_001.o(.ovl17.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
