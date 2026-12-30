/* boot/app/zlib_alloc.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u32 ptr; u32 size; s32 used; } AllocEntry;
typedef struct {
    s32 ptr;
    s32 size;
    s32 used;
} AllocEntrySigned;

extern s32 g_boot_bss_start;
extern s32 g_zlib_alloc_start;
extern u32 g_zlib_alloc_high_water;
extern u32 g_zlib_alloc_cursor;
extern u32 g_zlib_alloc_count;
extern AllocEntry g_zlib_alloc_entries[];

void zlib_alloc_init(s32 base_addr) {
    g_boot_bss_start = base_addr;
    g_zlib_alloc_start = base_addr;
    g_zlib_alloc_count = 0;
    g_zlib_alloc_cursor = base_addr;
}

void *zlib_alloc_block(u32 size) {
    u32 i;
    AllocEntry *e;
    AllocEntry *base;
    if (size & 3) {
        size = (size + 7) & ~7;
    }
    for (i = 0; i < g_zlib_alloc_count; i++) {
        if (g_zlib_alloc_entries[i].used == 0 && g_zlib_alloc_entries[i].size >= size) {
            g_zlib_alloc_entries[i].used = 1;
            if (i == g_zlib_alloc_count - 1) {
                g_zlib_alloc_entries[i].size = size;
            }
            return RE2_PTR(void, g_zlib_alloc_entries[i].ptr);
        }
    }
    base = g_zlib_alloc_entries;
    e = &base[g_zlib_alloc_count];
    e->ptr = g_zlib_alloc_cursor;
    e->size = size;
    e->used = 1;
    g_zlib_alloc_count++;
    g_zlib_alloc_cursor += size;
    g_zlib_alloc_high_water = g_zlib_alloc_cursor;
    return RE2_PTR(void, e->ptr);
}

void zlib_free_block(void *ptr) {
    u32 i;
    for (i = 0; i < g_zlib_alloc_count; i++) {
        if (RE2_PTR_ADDR(ptr) == g_zlib_alloc_entries[i].ptr) {
            g_zlib_alloc_entries[i].used = 0;
            if (i == g_zlib_alloc_count) {
                g_zlib_alloc_count = i - 1;
            }
            return;
        }
    }
}

void zlib_alloc_noop(void) {

}
