OUTPUT_ARCH(mips)
OUTPUT_FORMAT(elf32-tradbigmips)
INCLUDE linker/symbol_addrs.ld
SECTIONS {
    . = 0x8017b410;
    .ovl04.text 0x8017b410 : {
        build/matching/menus/save/saveui_menu.o(.ovl04.text)
        build/matching/menus/save/saveui_render.o(.ovl04.text)
        build/matching/menus/save/saveui_fileio.o(.ovl04.text)
        build/matching/menus/save/saveui_pak.o(.ovl04.text)
        build/res/ovl04/ovl04_text_000.o(.ovl04.text)
    }
    .ovl04.data 0x801801f0 : {
        build/matching/menus/save/saveui_menu.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_000.o(.ovl04.data)
        build/matching/menus/save/saveui_render.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_001.o(.ovl04.data)
        build/matching/menus/save/saveui_fileio.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_002.o(.ovl04.data)
        build/matching/menus/save/saveui_pak.o(.rodata* .rdata*)
        build/res/ovl04/ovl04_data_003.o(.ovl04.data)
    }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }
}
