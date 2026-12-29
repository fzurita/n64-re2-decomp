/* Merged Pure-C TU: ovl01/text2/ovl01_text2_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 D_80143fd4;
extern u8 D_8015afc0;
extern s32 D_8015b010;
extern s32 D_8015b028;

extern s32 func_80006d30();
extern s32 func_800b4540();

void func_800b47b8(void) {
    if (D_80143fd4 == 0) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = (s32) &func_800b4540;
    }
}

void func_800b480c(void) {
    D_80143fd4 = 0;
}
