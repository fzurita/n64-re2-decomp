/* Merged Pure-C TU: ovl01/game/ovl01_mod_235 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 func_8000cd40();
extern void func_8008b040();
extern s32 func_8008b048();

void func_8008b0a4(s32 arg0) {
    s32 temp_s0;

    temp_s0 = func_8000cd40(1);
    if (arg0 != 0) {
        func_8008b040(arg0);
    }
    func_8000cd40(temp_s0);
}

void func_8008b0ec(void) {
    func_8008b048();
}
