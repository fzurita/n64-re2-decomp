/* Merged Pure-C TU: ovl01/game/ovl01_mod_189 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x38];
} Elem38;

extern Elem38 D_80113488[][3];
extern s32 D_801137d0;

extern s32 func_8006b3dc(s32, s32, s32);

void *func_8006b330(s32 arg0, s32 arg1) {
    return &D_80113488[arg0][arg1];
}

u32 func_8006b364(u32 arg0, u32 arg1) {
    if (arg0 < arg1) {
        return arg1 - arg0;
    }
    return (0xFFFFFFFFU - arg0) + arg1 + 1;
}

void func_8006b374(s32 arg0) {
    D_801137d0 = arg0;
}

void func_8006b380(void) {
    s32 i = 0;
    s32 j;

    while (1) {
        if (i >= 5) {
            break;
        }
        j = 0;
        do {
            func_8006b3dc(i, j, 0);
            j++;
        } while (j < 3);
        i++;
    }
}
