/* engine/asset_tag_lut.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ASSET_TAG_LUT_COUNT   0x1D9
#define ASSET_TAG_NOT_FOUND   5
#define ASSET_TAG_LUT_ROM_ID  0xFD6

typedef struct {
    RE2_BE_PAIR(u32 tag : 3, u32 key : 29);
} Entry;

extern Entry g_asset_tag_lut[];
extern s32 rom_archive_load_entry(s32, void *, s32, void *);

u32 asset_tag_lookup_key(u32 key) {
    s32 lo;
    s32 hi;
    s32 mid;

    lo = -1;
    hi = ASSET_TAG_LUT_COUNT;
    do {
        mid = (hi + lo) / 2;
        if (g_asset_tag_lut[mid].key >= key) {
            hi = mid;
        } else {
            lo = mid;
        }
    } while ((hi - lo) >= 2);
    return (key == g_asset_tag_lut[hi].key) ? g_asset_tag_lut[hi].tag : ASSET_TAG_NOT_FOUND;
}

void asset_tag_load_table(void) {
    rom_archive_load_entry(ASSET_TAG_LUT_ROM_ID, g_asset_tag_lut, 0, NULL);
}
