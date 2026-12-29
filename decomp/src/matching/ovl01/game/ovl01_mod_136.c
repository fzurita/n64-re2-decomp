/* Merged Pure-C TU: ovl01/game/ovl01_mod_136 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern void func_80048a40(s32, void *);
extern void func_80048d90(void *);
extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);

void func_80049394(s32 arg0) {
    f32 sp10[12];
    f32 *p = sp10;
    func_80048d90(p);
    func_80048a40(arg0, p);
}

void func_800493d4(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(f32 *)(arg0)) = 1.0f;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = temp_f0;
    (*(f32 *)((s8 *)(temp_v0) + (8))) = temp_f20;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = 0;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(f32 *)((s8 *)(temp_s0) + (4))) = (f32) -temp_f20;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = temp_f0;
}

void func_8004944c(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) -temp_f20;
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(f32 *)(arg0)) = temp_f0;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = 0;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = 1.0f;
    (*(f32 *)((s8 *)(arg0) + (0x18))) = temp_f20;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(s32 *)((s8 *)(temp_s0) + (4))) = 0;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = temp_f0;
}

void func_800494c4(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(f32 *)((s8 *)(arg0) + (4))) = temp_f20;
    (*(f32 *)(arg0)) = temp_f0;
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) -temp_f20;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = temp_f0;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = 0;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(s32 *)((s8 *)(temp_s0) + (4))) = 0;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = 1.0f;
}
