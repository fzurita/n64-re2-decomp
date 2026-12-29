/* Merged Pure-C TU: boot/app/boot_app_03 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u32 ptr; u32 size; s32 used; } AllocEntry;
typedef struct {
    s32 ptr;
    s32 size;
    s32 used;
} AllocEntry_u2;

extern s32 D_800138a0;
extern s32 D_800138a8;
extern u32 D_80013eb0;

void z104_alloc_init(s32 arg0) {
    extern s32 D_800138a4;
    extern s32 D_80013eb4;

    D_800138a0 = arg0;
    D_800138a8 = arg0;
    D_80013eb4 = 0;
    D_800138a4 = arg0;
}

u32 z104_alloc_block(u32 size) {
    extern u32 D_800138a4;
    extern AllocEntry D_800138b0[];
    extern u32 D_80013eb4;

    u32 i;
    AllocEntry *e;
    AllocEntry *base;
    if (size & 3) {
        size = (size + 7) & ~7;
    }
    for (i = 0; i < D_80013eb4; i++) {
        if (D_800138b0[i].used == 0 && D_800138b0[i].size >= size) {
            D_800138b0[i].used = 1;
            if (i == D_80013eb4 - 1) {
                D_800138b0[i].size = size;
            }
            return D_800138b0[i].ptr;
        }
    }
    base = D_800138b0;
    e = &base[D_80013eb4];
    e->ptr = D_800138a4;
    e->size = size;
    e->used = 1;
    D_80013eb4++;
    D_800138a4 += size;
    D_80013eb0 = D_800138a4;
    return e->ptr;
}

void z104_free_block(s32 arg0) {
    extern AllocEntry_u2 D_800138b0[];
    extern u32 D_80013eb4;

    u32 i;
    for (i = 0; i < D_80013eb4; i++) {
        if (arg0 == D_800138b0[i].ptr) {
            D_800138b0[i].used = 0;
            if (i == D_80013eb4) {
                D_80013eb4 = i - 1;
            }
            return;
        }
    }
}

void z104_alloc_noop(void) {

}
