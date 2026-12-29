/* Merged Pure-C TU: ovl01/game/ovl01_mod_074 (16 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 D_800b7e58;

extern s32 func_800283b0();

void func_8002e7c0(void) {

}

void func_8002e7c8(void) {

}

void func_8002e7d0(void) {

}

void func_8002e7d8(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    *arg3 = 0;
}

void func_8002e7e0(void) {

}

void func_8002e7e8(void) {

}

void func_8002e7f0(void) {

}

void func_8002e7f8(void) {

}

void func_8002e800(void) {

}

void func_8002e808(void) {

}

void func_8002e810(void **arg0) {
    (*(s32 (**)())((s8 *)(*arg0) + (8)))();
    func_800283b0(arg0);
}

void func_8002e848(void **arg0) {
    char buf[200];

    (*(void (**)(void **, char *))((s8 *)(*arg0) + (0xC)))(arg0, buf);
}

void func_8002e86c(void) {

}

void func_8002e874(void) {

}

void func_8002e87c(void **arg0) {
    (*(s32 *)((s8 *)(*arg0) + (0x6C))) = 0;
    (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0;
}

s32 func_8002e890(s32 arg0) {
    (*(s32 (**)(s32))(arg0)) = func_8002e810;
    (*(void (**)())((s8 *)(arg0) + (4))) = func_8002e86c;
    (*(s32 (**)(s32))((s8 *)(arg0) + (8))) = func_8002e848;
    (*(void (**)())((s8 *)(arg0) + (0xC))) = func_8002e874;
    (*(s32 (**)(s32))((s8 *)(arg0) + (0x10))) = func_8002e87c;
    (*(s32 **)((s8 *)(arg0) + (0x70))) = &D_800b7e58;
    (*(s32 *)((s8 *)(arg0) + (0x68))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x6C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x74))) = 0x6D;
    (*(s32 *)((s8 *)(arg0) + (0x78))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x7C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x80))) = 0;
    return arg0;
}
