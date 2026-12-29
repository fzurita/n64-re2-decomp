OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl33.text 0x8016e880 : {
        build/matching/enemies/g5_tentacle/em_g5_tentacle_ai.o(.ovl33.text)
        build/matching/enemies/g5_tentacle/em_g5_tentacle_attack.o(.ovl33.text)
        build/res/ovl33_slot2/ovl33_text_000.o(.ovl33.text)
    }
    .ovl33.data 0x80173ad0 : {
        build/matching/enemies/g5_tentacle/em_g5_tentacle_ai.o(.rodata* .rdata*)
        build/res/ovl33_slot2/ovl33_data_000.o(.ovl33.data)
        build/matching/enemies/g5_tentacle/em_g5_tentacle_attack.o(.rodata* .rdata*)
        build/res/ovl33_slot2/ovl33_data_001.o(.ovl33.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
