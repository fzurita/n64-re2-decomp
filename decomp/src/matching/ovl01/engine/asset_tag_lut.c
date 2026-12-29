/* Merged Pure-C TU: ovl01/game/ovl01_mod_094 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 tag : 3;
    u32 key : 29;
} Entry;

extern s32 rom_archive_load_entry();

u32 asset_tag_lookup_key(u32 arg0) {
    extern Entry D_800ea290[];

    s32 var_a0;
    s32 var_a1;
    s32 mid;

    var_a0 = -1;
    var_a1 = 0x1D9;
    do {
        mid = (var_a1 + var_a0) / 2;
        if (D_800ea290[mid].key >= arg0) {
            var_a1 = mid;
        } else {
            var_a0 = mid;
        }
    } while ((var_a1 - var_a0) >= 2);
    return (arg0 == D_800ea290[var_a1].key) ? D_800ea290[var_a1].tag : 5;
}

void asset_tag_load_table(void) {
    extern s32 D_800ea290;

    rom_archive_load_entry(0xFD6, &D_800ea290, 0, 0);
}
