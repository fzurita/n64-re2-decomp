/* Merged Pure-C TU: ovl01/game/ovl01_mod_192 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 d[20];
} S6bebc80;

extern volatile s32 D_801127e0;
extern volatile s32 D_801127f0;
extern s32 D_8013a100;
extern u8 D_801127f4;
extern u8 D_80112968[8];
extern s32 D_80112a1c;
extern s32 D_80139e60;
extern s32 D_801127b8;
extern S6bebc80 D_80112978;
extern S6bebc80 D_801129c8;
extern s32 D_80139f30;
extern s32 D_80112778;
extern u8 D_8011277c;
extern s32 D_80112784;
extern s32 D_80112788;
extern s32 D_80112a24;

extern void func_8000c9e0(void *, volatile void *, s32);
extern s32 func_8000e9d0();
extern void func_8000e980(void *);
extern void func_8000ec60(s32);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);

void func_8006bd38(s32 arg0) {
    while (1) {
        if (D_801127f0 == D_801127e0 + arg0) {
            return;
        }
        func_8000c9e0(&D_8013a100, &D_801127f0, 1);
    }
}

void func_8006bda4(void) {
    D_80112968[0] = 8;
    D_80112968[1] = 8;
    D_80112968[2] = 8;
    D_80112968[3] = 8;
    D_80112968[6] = 8;
    D_80112968[4] = 0;
    D_80112968[5] = 0;
    D_80112a1c = 0;
    D_80139e60 |= 1;
    D_80139e60 &= ~2;
    D_80139e60 &= ~0x10;
    D_80139e60 &= ~0x20;
    D_801127f4 &= 0xF7;
}

void func_8006be10(void) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;

    var_a0 = 2;
    if (D_801127f4 & 1) {
        var_a0 = 1;
    }
    func_8000e9d0(var_a0);
    var_a0_2 = 8;
    if (D_801127f4 & 2) {
        var_a0_2 = 4;
    }
    func_8000e9d0(var_a0_2);
    var_a0_3 = 0x20;
    if (D_801127f4 & 4) {
        var_a0_3 = 0x10;
    }
    func_8000e9d0(var_a0_3);
    var_a0_4 = 0x80;
    if (D_801127f4 & 8) {
        var_a0_4 = 0x40;
    }
    func_8000e9d0(var_a0_4);
}

s32 func_8006bea0(void) {
    return (D_80139e60 & 0x60) != 0;
}

void func_8006beb4(void) {
    for (;;) {
    }
}

void func_8006bebc(s32 arg0) {
    D_80112978 = D_801129c8;
    func_8000e980(&D_80112978);
    func_8006be10();
    if (D_801127b8 != 0) {
        func_8000ec60(arg0);
    }
}

void func_8006bf48(s32 arg0) {
    s32 temp_s0;

    temp_s0 = os_disable_interrupts();
    if (D_80112968[1] == 2) {
        if (~D_80139e60 & 0x80) {
            D_80112968[1] = 3;
        } else {
            D_80139e60 |= 0x100;
        }
        func_8006bebc(arg0);
    }
    os_enable_interrupts(temp_s0);
}

void func_8006bfc4(void) {
    extern s32 func_8000cb60(void *, s32, s32);

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    if (D_80112968[1] != 3) {
        if (D_80139e60 & 0x100) {
            D_80112968[1] = 3;
            D_80139e60 &= ~0x100;
        }
        os_enable_interrupts(temp_a0);
        return;
    }
    os_enable_interrupts(temp_a0);
    func_8000cb60(&D_80139f30, 0, 0);
}

void func_8006c044(s32 arg0, s32 arg1) {
    D_80112778 = arg0;
    if (arg1 != 0) {
        D_8011277c = 5;
        return;
    }
    D_8011277c = 4;
}

void func_8006c070(s32 arg0) {
    extern s32 func_8000cb60();

    s32 temp_v0;

    D_80112784 = arg0;
    if ((arg0 == 0) && (D_80112788 != 0)) {
        do {
            func_8000cb60(&D_80112a24, 0, 0);
            temp_v0 = D_80112788 - 1;
            D_80112788 = temp_v0;
        } while (temp_v0 != 0);
    }
}
