/* engine/asset_tag_lut.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 tag : 3;
    u32 key : 29;
} Entry;

extern Entry g_asset_tag_lut[];
extern s32 rom_archive_load_entry();

u32 asset_tag_lookup_key(u32 key) {
    s32 lo;
    s32 hi;
    s32 mid;

    lo = -1;
    hi = 0x1D9;
    do {
        mid = (hi + lo) / 2;
        if (g_asset_tag_lut[mid].key >= key) {
            hi = mid;
        } else {
            lo = mid;
        }
    } while ((hi - lo) >= 2);
    return (key == g_asset_tag_lut[hi].key) ? g_asset_tag_lut[hi].tag : 5;
}

void asset_tag_load_table(void) {
    rom_archive_load_entry(0xFD6, g_asset_tag_lut, 0, 0);
}
