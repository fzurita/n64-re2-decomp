/* Merged Pure-C TU: ovl01/game/ovl01_mod_007 (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct Entry28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Entry28;
typedef struct {
    u8 pad00[0x215F8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    u8 pad00[0xC8];
    u8 fC8;
} GlobalE9174;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
    u8 pad1[0x19A5C - 0x18294];
    s32 f19a5c;
    u8 pad2[0x215FC - 0x19A60];
    s16 f215fc;
    u8 pad3[2];
    s16 f21600;
} S27148G;

extern volatile u8 D_80112780;
extern u8 D_800c56f4;
extern s32 D_8010b6e0;
extern s32 D_801127e0;
extern s32 D_801127e8;
extern f32 D_801127f8;
extern f32 D_801127fc;
extern Entry28 D_800c4f80[];
extern u32 D_801137f0;
extern u32 D_801137f4;
extern s32 D_800e910c;
extern s32 D_800e9110;
extern s32 D_800e9130;
extern u32 D_80000318;
extern u32 D_800c4f60;
extern s32 D_800e9114;
extern s32 D_800e9118;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_800e9124;
extern s32 D_800e9128;
extern s32 D_800e912c;
extern GlobalE9174 D_800e9174;
extern u8 D_800e9183;
extern s32 D_800e924c;
extern s32 D_800e9250;
extern u32 D_8010b6e8;
extern u32 D_8010b6ec;
extern u32 D_8010b6f8;
extern u32 D_8010b6fc;
extern u8 D_80112974[2];
extern u32 D_801137d8;
extern u32 D_801137dc;
extern u16 **D_8011c3b0[];

extern s32 os_disable_interrupts(void);
extern s32 func_8006bf48();
void func_8006bccc(u32);
void func_8006bd38(u32);
void func_80084420(void);
void func_80025ba8(s32);
void func_8002607c(u32);
void func_800310b0(u32, s32);
void func_80062cfc(u32);
extern void func_80024d60(void);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern s32 func_80083cec(s16);

void func_80026820(void) {
    D_80112780 = 0xA;
}

void func_80026834(s32 arg0, u8 arg1) {
    extern s32 os_enable_interrupts();
    extern u8 D_80112968;

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    (&D_80112968)[arg0] = arg1;
    os_enable_interrupts(temp_a0);
}

void func_8002687c(void) {
    extern s32 D_8010b6e4;

    s32 var_a0;

    if (D_800c56f4 == 0) {
        var_a0 = D_8010b6e4;
    } else {
        var_a0 = D_8010b6e0;
    }
    func_8006bf48(var_a0);
}

void func_800268bc(void) {
    extern s32 D_8010b6e4;

    s32 var_a0;

    if (D_801127e0 == D_801127e8) {
        if (D_800c56f4 == 0) {
            var_a0 = D_8010b6e4;
        } else {
            var_a0 = D_8010b6e0;
        }
        func_8006bf48(var_a0);
    }
}

void func_80026910(s32 arg0) {
    extern s32 D_800e9108;

    D_800e9108 = arg0;
}

void func_8002691c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    D_801127f8 = (f32) ((f64) (f32) ((arg0 - arg2) - arg3) / 320.0);
    D_801127fc = (f32) ((f64) (f32) ((arg1 - arg4) - arg5) / 240.0);
}

void func_80026980(s32 arg0) {
    u32 area;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800e910c = arg0;
    func_8002691c(D_800c4f80[arg0].f0, D_800c4f80[arg0].f4, D_800c4f80[arg0].f8,
                  D_800c4f80[arg0].fC, D_800c4f80[arg0].f10, D_800c4f80[arg0].f14);
}

void func_80026a88(void) {
    D_800e9110 = 1;
}

void func_80026a98(void) {
    D_800e9130 = 1;
}

void func_80026aa8(void) {
    extern GlobalC76B0 D_800c76b0;
    extern u32 D_800e9108;
    extern u32 D_8010b6e4;

    if (D_800e9174.fC8 == 0 || D_800e9174.fC8 == 3) {
        u16 val = D_8011c3b0[D_800c76b0.f215F8][D_800c76b0.f215FA][D_800c76b0.f215FC];
        if (val == 0x1112 || val == 0x14AA) {
            D_800e9174.fC8 = 3;
        } else {
            D_800e9174.fC8 = 0;
        }
        if (D_800e9183 != 0) {
            u8 saved[2];
            func_8006bccc(0);
            func_8006bd38(0);
            saved[0] = D_80112974[0];
            saved[1] = D_80112974[1];
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            func_80084420();
            D_80112974[0] = saved[0];
            D_80112974[1] = saved[1];
        }
    }

    if (D_800e910c != -1) {
        func_80025ba8(D_800e910c);
        D_800e9250 = D_800e910c;
        D_800e910c = -1;
    }

    if (D_800e9108 != 0) {
        if (D_800e9108 == D_800e911c && D_800e9250 == D_800e9124) {
            func_8002607c(D_8010b6e8);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
        if (D_800e9108 == D_800e9120 && D_800e9250 == D_800e9128) {
            func_8002607c(D_8010b6ec);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
    }

    if ((D_800e9108 != 0 && D_800e9114 != 0) || D_800e9130 != 0) {
        func_8006bd38(0);
        if (D_800e9130 != 0) {
            u32 sz = D_801137f0 * D_801137f4 * 2;
            D_800e9130 = 0;
            D_8010b6f8 = D_8010b6e8 - sz;
            D_8010b6fc = D_8010b6e4 + sz;
        }
    }

    if (D_800e9108 != 0 && D_800e9114 != 0) {
        switch (D_800e9108) {
        case 0xFDB:
            func_800310b0(D_8010b6e8, 0xFDB);
            D_800e911c = D_800e9108;
            D_800e9124 = D_800e9250;
            func_8002607c(D_8010b6e8);
            if (D_80000318 <= 0x7FFFFF) {
                u64 *p = (u64 *)(D_8010b6e8 + D_801137d8 * (D_801137dc - 50) * 2);
                u32 cnt = (D_801137d8 * 50 * 2) >> 3;
                while (cnt-- != 0) {
                    *p++ = 0x0000000000010001ULL;
                }
            }
            break;

        case 0x1112:
            func_800310b0(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x1113);
            func_800310b0(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            D_800e9120 = -1;
            D_800e911c = -1;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                func_8002607c(D_8010b6e8);
            }
            break;

        case 0x14AA:
            func_800310b0(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x14AB);
            func_800310b0(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                func_8002607c(D_8010b6e8);
            }
            break;

        default:
            D_8010b6f8 = D_8010b6e4 + D_801137f0 * D_801137f4 * 2;
            D_8010b6fc = D_8010b6e8 - D_801137f0 * D_801137f4 * 2;
            if (D_800e912c == 0) {
                func_800310b0(D_8010b6e8, D_800e9108);
                D_800e911c = D_800e9108;
                D_800e9124 = D_800e9250;
                func_8002607c(D_8010b6e8);
            } else {
                func_800310b0(D_8010b6ec, D_800e9108);
                D_800e9120 = D_800e9108;
                D_800e9128 = D_800e9250;
                func_8002607c(D_8010b6ec);
            }
            if (D_8010b6ec != 0) {
                D_800e912c ^= 1;
            }
            break;
        }
        D_800c4f60 = 1;
        D_800e924c = D_800e9108;
        D_800e9108 = 0;
    }

    if (D_800e9110 != 0 && D_800e9118 != 0) {
        u32 cnt;
        u64 *p;
        func_8006bccc(0);
        cnt = (D_801137f0 * D_801137f4 * 2) >> 3;
        p = (u64 *)D_8010b6f8;
        while (cnt-- != 0) {
            *p++ = 0xFFFDFFFDFFFDFFFDULL;
        }
        func_80062cfc(1);
        D_800e9110 = 0;
    }
}

void func_800270a8(void) {
    extern void os_enable_interrupts(s32);
    extern u8 D_80112968[];

    s32 temp_s3;

    func_80026aa8();
    func_80024d60();
    temp_s3 = os_disable_interrupts();
    D_80112968[0] = 4;
    func_8006b3dc(0, 0, 2);
    D_80112780 = 1;
    func_8006b3dc(1, 0, 1);
    D_80112968[D_80112780] = 1;
    os_enable_interrupts(temp_s3);
    func_8006b6b4();
}

void func_80027148(s32 arg0) {
    extern S27148G D_800c76b0;

    D_800c76b0.f21600 = D_800c76b0.f215fc;
    if (D_800c76b0.f215fc != arg0) {
        D_800c76b0.f215fc = arg0;
        D_800e9183 = 1;
        D_800c76b0.f19a5c |= 0x100000;
    }
    D_800c76b0.f18290 = func_80083cec(D_800c76b0.f215fc);
}
