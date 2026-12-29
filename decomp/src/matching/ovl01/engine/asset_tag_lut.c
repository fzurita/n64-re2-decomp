/* Merged Pure-C TU: ovl01/game/ovl01_mod_094 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 tag : 3;
    u32 key : 29;
} Entry;

extern s32 rom_archive_load_entry();

u32 asset_tag_lookup_key(u32 arg0) {
    extern Entry g_asset_tag_lut[];

    s32 var_a0;
    s32 var_a1;
    s32 mid;

    var_a0 = -1;
    var_a1 = 0x1D9;
    do {
        mid = (var_a1 + var_a0) / 2;
        if (g_asset_tag_lut[mid].key >= arg0) {
            var_a1 = mid;
        } else {
            var_a0 = mid;
        }
    } while ((var_a1 - var_a0) >= 2);
    return (arg0 == g_asset_tag_lut[var_a1].key) ? g_asset_tag_lut[var_a1].tag : 5;
}

void asset_tag_load_table(void) {
    extern s32 g_asset_tag_lut;

    rom_archive_load_entry(0xFD6, &g_asset_tag_lut, 0, 0);
}
