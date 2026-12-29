#include "types.h"

typedef struct { u8 pad[0x19a5c]; u32 flags; } GameState4954;
extern s32 *func_80001180(s32);
extern void func_800888ec(s32, void *, s32);
extern u8 *func_8008af80(s32);
extern u8 *D_80012860;
extern s32 D_80012864;
extern s32 D_80012868;
extern u8 *D_8001286c;
extern s32 D_80012870;
extern u8 *D_80012874;
extern s32 D_800128a8;
extern GameState4954 D_800c76b0;

void func_80004954(void) {
    s32 buf[64];
    s32 *p = (s32 *)((u32)buf | (((u32)buf << 1) & 1U));
    s32 rom = *func_80001180(0x43);
    s32 count;
    s32 sz;

    D_800128a8 = rom;
    func_800888ec(rom, p, 0x28);
    count = *p;
    sz = count * 8 + 0x28;
    D_80012868 = count;
    D_80012864 = sz;
    D_80012860 = func_8008af80(sz);
    func_800888ec(D_800128a8, D_80012860, sz);
    D_80012870 = 0;
    D_80012874 = D_80012860 + 0x28;
    D_8001286c = D_80012860 + 8;
    D_800c76b0.flags &= ~0x20;
}
