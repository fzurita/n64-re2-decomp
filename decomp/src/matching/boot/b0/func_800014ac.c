#include "types.h"

typedef struct {
    s32 ptr;
    s32 size;
    s32 used;
} AllocEntry;

extern AllocEntry D_800138b0[];
extern u32 D_80013eb4;

void func_800014ac(s32 arg0) {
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
