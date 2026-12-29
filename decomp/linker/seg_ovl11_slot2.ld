OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs_slot2.ld
SECTIONS {
    . = 0x8016e880;
    .ovl11.text 0x8016e880 : {
        build/matching/enemies/zombie/em_zombie_main.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_actions.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_damage.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_death.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_event.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_gore.o(.ovl11.text)
        build/matching/enemies/zombie/em_zombie_limb.o(.ovl11.text)
    }
    .ovl11.data 0x8017a870 : {
        build/res/ovl11_slot2/ovl11_data_000.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_main.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_001.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_actions.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_002.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_damage.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_003.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_death.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_004.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_event.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_005.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_gore.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_006.o(.ovl11.data)
        build/matching/enemies/zombie/em_zombie_limb.o(.rodata* .rdata*)
        build/res/ovl11_slot2/ovl11_data_007.o(.ovl11.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
