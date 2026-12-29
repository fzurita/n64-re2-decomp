#include "types.h"

typedef struct { u32 ptr; u32 size; s32 used; } AllocEntry;
extern u32 D_800138a4;
extern AllocEntry D_800138b0[];
extern u32 D_80013eb0;
extern u32 D_80013eb4;

u32 func_800013d4(u32 size) {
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
