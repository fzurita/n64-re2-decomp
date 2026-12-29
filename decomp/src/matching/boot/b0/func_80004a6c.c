#include "types.h"

typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a6c;

extern s32 func_800b3704(u32, s32, s32, u8, s32, s32, s32);
extern s32 D_80012878;
extern s32 D_80012884;
extern u8 D_80012888;
extern GameState4a6c D_800c76b0;
extern u8 D_8012a28f;
extern u16 *D_8012a718;

void func_80004a6c(s32 arg0, s32 arg1) {
    u16 val;
    if (D_8012a718 == NULL) {
        return;
    }
    D_800c76b0.flags |= 0x20;
    D_80012884 = 1;
    val = D_8012a718[arg1];
    if (val & 0x8000) {
        D_80012878 = func_800b3704(val & 0x7fff, 8000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    } else {
        D_80012878 = func_800b3704(val, 16000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    }
}
