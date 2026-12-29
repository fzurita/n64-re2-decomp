/* boot/app/z104_alloc.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u32 ptr; u32 size; s32 used; } AllocEntry;
typedef struct {
    s32 ptr;
    s32 size;
    s32 used;
} AllocEntrySigned;

extern s32 g_boot_bss_start;
extern s32 g_z104_alloc_start;
extern u32 g_z104_alloc_high_water;
extern u32 g_z104_alloc_cursor;
extern u32 g_z104_alloc_count;
extern AllocEntry g_z104_alloc_entries[];

void z104_alloc_init(s32 base_addr) {
    g_boot_bss_start = base_addr;
    g_z104_alloc_start = base_addr;
    g_z104_alloc_count = 0;
    g_z104_alloc_cursor = base_addr;
}

u32 z104_alloc_block(u32 size) {
    u32 i;
    AllocEntry *e;
    AllocEntry *base;
    if (size & 3) {
        size = (size + 7) & ~7;
    }
    for (i = 0; i < g_z104_alloc_count; i++) {
        if (g_z104_alloc_entries[i].used == 0 && g_z104_alloc_entries[i].size >= size) {
            g_z104_alloc_entries[i].used = 1;
            if (i == g_z104_alloc_count - 1) {
                g_z104_alloc_entries[i].size = size;
            }
            return g_z104_alloc_entries[i].ptr;
        }
    }
    base = g_z104_alloc_entries;
    e = &base[g_z104_alloc_count];
    e->ptr = g_z104_alloc_cursor;
    e->size = size;
    e->used = 1;
    g_z104_alloc_count++;
    g_z104_alloc_cursor += size;
    g_z104_alloc_high_water = g_z104_alloc_cursor;
    return e->ptr;
}

void z104_free_block(s32 ptr) {
    u32 i;
    for (i = 0; i < g_z104_alloc_count; i++) {
        if ((u32)ptr == g_z104_alloc_entries[i].ptr) {
            g_z104_alloc_entries[i].used = 0;
            if (i == g_z104_alloc_count) {
                g_z104_alloc_count = i - 1;
            }
            return;
        }
    }
}

void z104_alloc_noop(void) {

}
