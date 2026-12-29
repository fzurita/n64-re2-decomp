#include "types.h"

typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a20;

extern s32 D_80012884;
extern GameState4a20 D_800c76b0;

void func_80004a20(void) {
    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}
