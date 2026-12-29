#include "types.h"

extern void func_800004f0(s32);
extern void func_80000598(void);
extern void func_800070c0(void);
extern s32 D_800138a0[];
extern s32 D_80018a80[];
void func_80000520(void) {
    s32 *p = D_800138a0;
    s32 n = ((s32)D_80018a80 - (s32)D_800138a0) >> 2;
    while (--n != -1) {
        *p++ = 0;
    }
    func_800004f0(0);
    func_800070c0();
    while (*(s32 *)0x80000300 == 0) {}
    func_80000598();
}
