/* Merged Pure-C TU: ovl01/game/ovl01_mod_193 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x12C];
    u32 f_12C;
} OSThread;
typedef struct {
    u32 f_0;
    void *f_4;
} Pair8;
typedef struct {
    u8 pad[0x1C];
    u32 f1c;
} S6cc58;
typedef struct {
    u8 pad0[0x30];
    u32 f30;
    u8 pad34[0x10];
    u32 f44;
} S_arg0;
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;
typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

extern s32 osTvType;
extern s32 D_80012b90;
extern s32 D_80013450;
extern s32 D_800bfca0;
extern s32 D_800c04a0;
extern s32 D_800c24a0;
extern s32 D_800c34a0;
extern s32 D_800c3ea0;
extern u8 D_8011277c;
extern u8 D_8011277d;
extern u8 D_8011277e;
extern u8 D_8011277f;
extern s32 D_80112784;
extern s32 D_80112788;
extern u8 D_801127a8;
extern s32 D_801127ac;
extern s32 D_801127b0;
extern s32 D_801127b4;
extern s32 D_801127c8;
extern s32 D_801127d0;
extern s32 D_801127d4;
extern s32 D_801127e0;
extern s32 D_80112858;
extern u8 D_80112868[][0x40];
extern u8 D_80112968[];
extern u8 D_80112974[];
extern volatile s32 D_80112a18;
extern s32 D_80112a1c;
extern s32 D_80112a24;
extern s32 D_80112a40;
extern OSThread D_80112bf0;
extern s32 D_80112da0;
extern s32 D_80112f50;
extern s32 D_80113100;
extern s32 D_801132b0;
extern s32 D_80113460;
extern Pair8 D_80113478;
extern Pair8 D_80113480;
extern s32 D_801344c0;
extern s32 D_80139e60;
extern s32 D_80139e70;
extern s32 D_80139e90;
extern s32 D_80139ef0;
extern s32 D_80139f10;
extern s32 D_80139f30;
extern s32 D_80139f50;
extern s32 D_80139f70;
extern s32 D_80139f90;
extern s32 D_80139fb0;
extern s32 D_80139fd0;
extern s32 D_8013a040;
extern s32 D_8013a044;
extern s32 D_8013a048;
extern s32 D_8013a04c;
extern s32 D_8013a050;
extern s32 D_8013a060;
extern s32 D_8013a0b0;
extern s32 D_8013a100;
extern s32 D_8013a118;
extern s32 D_800bdca0;
extern s32 D_80139ff0;
extern s32 D_80000300;
extern OSViMode D_80012af0[];
extern u8 D_80112800[];
extern OSViMode D_801129c8;
extern s32 D_801137d8;
extern s32 D_801137dc;
extern s32 D_801137e0;
extern s32 D_801137e4;
extern s32 D_801137e8;
extern s32 D_801137ec;

extern void func_80006778(void *);
extern void func_80006f00(void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern s32 func_8000c9e0(void *, void *, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000cec0(void *, s64, s64, void *, s32);
extern s32 func_8000db20(void *);
extern void func_8000dcb0(void *);
extern void func_8000dd70(void *);
extern void func_8000e350(s32);
extern void func_8000e920(void *, s32, s32);
extern void func_8000e980(void *);
extern void func_8000eb40(f32);
extern void func_8000ec10(f32);
extern void func_800258d8(void *, void *, void *, void *);
extern void func_8002687c(void);
extern void func_800268bc(void);
extern void func_800282e8(void);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern void func_8006b8a0(void);
extern void func_8006baf4(void);
extern void func_8006bda4(void);
extern void func_8006beb4(void);
extern void func_8006bfc4(void);
extern void func_800879a0(void *);
extern void func_800880d0(void);
extern void func_80088254(s32, s32, s32, s32, s32);
extern void func_80088334(s32);
extern void func_8008857c(void);
extern void func_8009f60c(void);
extern void func_8009f834(void);
extern void func_800b2010(void);
extern s32 func_8000cc90();
extern s32 func_8000e4c0();

void func_8006c0d4(void) {
    extern void func_80006d30(void *, void *, s32);
    extern void func_80006d60(void *, s32, void (*)(void), s32, void *, s32);
    extern void func_8000db90(void *);

    u32 msg;
    s32 saved;

    func_8006bda4();
    func_8008857c();
    func_800258d8(D_80112868[0], D_80112868[1], D_80112868[2], D_80112868[3]);
    func_8000e920(&D_80139f10, 3, 1);
    func_8000c9e0(&D_80139f10, &msg, 1);
    func_8000cb60(&D_80139f10, 0, 0);
    func_80006d30(&D_80139f30, &D_8013a040, 1);
    func_80006d30(&D_80139f50, &D_8013a044, 1);
    func_80006d30(&D_80139f70, &D_8013a048, 1);
    func_80006d30(&D_80139f90, &D_8013a04c, 1);
    func_80006d30(&D_8013a100, &D_8013a118, 1);
    func_80006d30(&D_80139fb0, &D_8013a050, 1);
    D_80112bf0.f_12C |= 0x400;
    func_80006d60(&D_80112bf0, 2, func_800282e8, 0, &D_800bfca0, 0x1E);
    func_8000db90(&D_80112bf0);
    func_8000cec0(&D_80139ef0, (s64)D_801127b4, 0, &D_80139f10, 0xF);
    D_80139e60 &= ~0x80;
    func_80006d30(&D_80112a24, &D_8013a060, 0x14);
    func_80006d30(&D_80139fd0, &D_8013a0b0, 0x14);
    func_80006d60(&D_80112da0, 3, func_8006baf4, 0, &D_800c04a0, 0x14);
    if (D_801127c8 != 0) {
        func_8000db90(&D_80112da0);
    }
    func_80006d60(&D_80112f50, 4, func_8006beb4, 0, &D_800c24a0, 0x1F);
    func_80006d60(&D_80113100, 5, func_8006beb4, 0, &D_800c34a0, 0x1F);
    func_80006d60(&D_801132b0, 8, func_800880d0, 0, &D_800c3ea0, 0x32);
    func_8000db90(&D_801132b0);
    D_80113478.f_0 = 1;
    D_80113478.f_4 = &D_80113480;
    D_80113480.f_0 = 4;
    D_80113480.f_4 = &D_80139f10;

    while (1) {
        func_8000c9e0(&D_80139f10, &msg, 1);
        switch (msg) {
        case 0:
            saved = os_disable_interrupts();
            func_800879a0(&D_80113478);
            os_enable_interrupts(saved);
            break;
        case 15:
            D_80112a18 = 1;
            saved = os_disable_interrupts();
            D_80139e60 |= 0x80;
            os_enable_interrupts(saved);
            break;
        case 5:
            saved = os_disable_interrupts();
            D_80139e60 |= 1;
            func_8006b6b4();
            func_8006b8a0();
            os_enable_interrupts(saved);
            break;
        case 6:
            saved = os_disable_interrupts();
            D_80139e60 |= 8;
            func_8006b6b4();
            func_8006b8a0();
            os_enable_interrupts(saved);
            break;
        case 1:
            saved = os_disable_interrupts();
            if (D_8011277e == 5) {
                if (func_8000db20(D_80112868[D_8011277f]) == 0) {
                    u8 v = D_8011277f;
                    D_8011277e = v;
                    D_80112968[v] = 6;
                }
                D_8011277f = 0xA;
            }
            func_8006b3dc(D_8011277e, 1, 2);
            switch (D_8011277e) {
            case 0:
                D_80112968[0] = 7;
                break;
            case 1:
                D_80112968[1] = 7;
                break;
            case 2:
                D_80112968[2] = 7;
                break;
            case 3:
                D_80112968[3] = 7;
                D_80139e60 |= 4;
                break;
            case 11:
                D_8011277c = 8;
                func_8009f834();
                break;
            case 4:
                if (D_8011277c == 5) {
                    D_8011277c = 4;
                }
                func_8000cb60(&D_80139fd0, 1, 0);
                D_80139e60 &= ~4;
                if (~D_80139e60 & 2) {
                    D_80112968[4] = 8;
                } else {
                    D_80112968[4] = 0;
                    D_80139e60 &= ~2;
                }
                break;
            }
            D_8011277e = 0xA;
            func_8006b6b4();
            func_8006b8a0();
            os_enable_interrupts(saved);
            break;
        case 2:
            saved = os_disable_interrupts();
            func_8006b3dc(D_8011277d, 2, 2);
            switch (D_8011277d) {
            case 0:
                if (D_8011277f == 0) {
                    D_8011277f = 0xA;
                }
                D_80112968[0] = 8;
                while (func_8000c9e0(&D_80139f70, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f70, D_801127e0, 0);
                func_8002687c();
                break;
            case 1:
                if (D_8011277f == 1) {
                    D_8011277f = 0xA;
                }
                D_80112968[1] = 2;
                while (func_8000c9e0(&D_80139f90, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f90, D_801127e0, 0);
                func_8002687c();
                break;
            case 2:
                func_80006f00(&D_80112858);
                if (D_8011277f == 2) {
                    D_8011277f = 0xA;
                }
                D_80112968[2] = 8;
                while (func_8000c9e0(&D_80139fb0, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139fb0, D_801127e0, 0);
                break;
            case 3:
                if (D_8011277f == 3) {
                    D_8011277f = 0xA;
                }
                D_80112968[3] = 8;
                while (func_8000c9e0(&D_8013a100, 0, 0) != -1) {
                }
                func_8000cb60(&D_8013a100, D_801127e0, 0);
                break;
            }
            D_8011277d = 0xA;
            func_8006b6b4();
            func_8006b8a0();
            os_enable_interrupts(saved);
            break;
        case 3: {
            u32 val;
            saved = os_disable_interrupts();
            D_80112a1c++;
            val = (s32)(D_80112974[D_801127a8] * 0xBEBC2) / 127;
            if (val > 0xBEBC2U) {
                val = 0xBEBC2;
            }
            func_80088254(0, 0, val, 0xBEBC2 - val, 2);
            D_801127a8 ^= 1;
            func_8000dd70(&D_80139ef0);
            func_8000cec0(&D_80139ef0, (s64)D_801127b4, 0, &D_80139f10, 0xF);
            D_80139e60 &= ~0x80;
            if (D_80112a1c & 1) {
                if (D_801127d0 != 0) {
                    func_8000dd70(&D_80139e90);
                    func_8000cec0(&D_80139e90, (s64)D_801127b0, 0, &D_80139f10, 6);
                    D_80139e60 &= ~8;
                } else {
                    D_80139e60 |= 8;
                }
                if (D_801127d4 != 0) {
                    func_8000dd70(&D_80139e70);
                    func_8000cec0(&D_80139e70, (s64)D_801127ac, 0, &D_80139f10, 5);
                    D_80139e60 &= ~1;
                } else {
                    D_80139e60 |= 1;
                }
                if (D_80112968[4] == 8) {
                    D_80112968[4] = 0;
                } else {
                    D_80139e60 |= 2;
                }
                if (D_80112784 == 0) {
                    func_8000cb60(&D_80112a24, 0, 0);
                } else {
                    D_80112788++;
                }
            }
            func_8000cb60(&D_80139f10, 0, 0);
            if ((u32)D_801344c0 >= 2U) {
                if (D_801344c0 == 3) {
                    func_8009f60c();
                    func_8006b6b4();
                    func_8006b8a0();
                }
            } else {
                func_8006b6b4();
                func_8006b8a0();
                while (func_8000c9e0(&D_80139f50, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f50, D_80112a1c, 0);
                os_enable_interrupts(saved);
                func_8006bfc4();
                func_800268bc();
            }
            break;
        }
        case 4:
            func_80006778(&D_80113460);
            break;
        case 8:
            saved = os_disable_interrupts();
            func_8000ec10(1.0f);
            func_8000eb40(1.0f);
            func_8000e980((osTvType == 2) ? &D_80013450 : &D_80012b90);
            func_8000e350(1);
            func_8000dcb0(&D_80112bf0);
            func_8000dcb0(&D_80112f50);
            func_8000dcb0(&D_80113100);
            func_8000dcb0(&D_80112da0);
            func_800b2010();
            os_enable_interrupts(saved);
            func_80088334(0);
            func_8000dcb0(&D_80112a40);
            break;
        }
    }
}

void func_8006cb94(void) {
    extern s32 func_80006d30();
    extern s32 func_80006d60();
    extern s32 func_8000db90();

    func_8000e4c0(0xFE);
    func_80006d30(&D_80139f10, &D_80139ff0, 0x14);
    func_8000cc90(4, &D_80139f10, 1);
    func_8000cc90(9, &D_80139f10, 2);
    func_8000cc90(6, &D_80139f10, 0xA);
    func_8000cc90(0xE, &D_80139f10, 8);
    func_80006d60(&D_80112a40, 1, &func_8006c0d4, 0, &D_800bdca0, 0x28);
    func_8000db90(&D_80112a40);
}

void func_8006cc50(void) {

}

void func_8006cc58(S6cc58 *arg0, s32 arg1) {
    u32 v = arg0->f1c;

    arg0->f1c = ((((s32)(v >> 16) + arg1) % 65535) << 16) | (((s32)(v & 0xFFFF) + arg1) % 65535);
}

void func_8006cccc(S_arg0 *arg0, s32 arg1) {
    u32 tmp;

    tmp = arg0->f30;
    arg0->f30 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
    tmp = arg0->f44;
    arg0->f44 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
}

void func_8006cda8(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        func_8006cc58(arg0, arg1);
    }
    if (arg2 != 0) {
        func_8006cccc(arg0, arg2);
    }
}

void func_8006cdf0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    OSViMode mode;
    s32 off;
    u8 *tbl;
    u32 h0, h1, v0, v1;
    s32 yScale;

    D_801137e0 = arg2;
    D_801137e8 = arg3;
    D_801137d8 = (arg0 - arg2) - arg3;
    D_801137e4 = arg4;
    D_801137ec = arg5;
    D_801137dc = (arg1 - arg4) - arg5;

    tbl = D_80112800;
    off = arg11 * 4 + arg10 * 8;
    if (arg1 > 240) {
        off += 16;
    }
    {
        s32 off2 = (D_80000300 != 2) ? (off + 32) : off;
        s32 idx = *(s32 *)(tbl + off2);
        mode = D_80012af0[idx];
    }

    mode.comRegs.width = D_801137d8;
    mode.fldRegs[0].origin = D_801137d8 * 2 - 8;
    if (arg1 > 240) {
        mode.fldRegs[1].origin = D_801137d8 * 4 - 8;
    } else {
        mode.fldRegs[1].origin = D_801137d8 * 2 - 8;
    }

    h0 = (u32)(D_801137e0 * 640) / (u32)arg0;
    h1 = (u32)(D_801137e8 * 640) / (u32)arg0;
    v0 = (u32)(D_801137e4 * 480) / (u32)arg1;
    v1 = (u32)(D_801137ec * 480) / (u32)arg1;

    mode.comRegs.xScale = (arg0 << 10) / 640;
    yScale = (arg1 << 10) / 240;
    mode.fldRegs[0].yScale = yScale;
    mode.fldRegs[1].yScale = yScale;
    mode.comRegs.hStart = ((arg6 + h0) << 16) | (arg7 - h1);
    mode.fldRegs[0].vStart = ((arg8 + v0) << 16) | (arg9 - v1);
    v0 += 2;
    v1 -= 2;
    mode.fldRegs[1].vStart = ((arg8 + v0) << 16) | (arg9 - v1);

    D_801129c8 = mode;
}
