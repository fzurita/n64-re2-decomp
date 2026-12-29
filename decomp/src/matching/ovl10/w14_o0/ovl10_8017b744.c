#include "common.h"

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u8 pad08[0x2C];
    u8 f34;
} Ovl10State;

typedef struct {
    u32 f00;
    u8 pad04[0x6C];
    void *f70;
    u8 pad74[0x2F4];
} Work368;

typedef struct {
    u8 pad0[2];
    u8 f02;
} RoomData;

typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
    u8 pad19A84[0x24C];
    u8 *f19CD0;
    u8 pad19CD4[0x574];
    Work368 f1A248[2];
    u8 pad1A918[0x704A];
    u8 f21962;
} GState;

extern void func_80026a98(void);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s16, s32, s32);
extern void func_80038f7c(void);
extern void func_80038ff0(void);
extern void func_8004cd88(s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800777d8(u32);
extern void ovl10_8017bb20(void);
extern void ovl10_8017bdb0(void);
extern void ovl10_8017e150(void);
extern GState D_800c76b0;
extern s32 D_800e9028;
extern Ovl10State ovl10_D_8017e700;

void ovl10_8017b744(void) {
    u32 i;

    if (ovl10_D_8017e700.f06 < 0x7FFFU) {
        ovl10_D_8017e700.f04 += ovl10_D_8017e700.f00;
        if (D_800c76b0.f19A3C & 0x100) {
            ovl10_D_8017e700.f00 += 0x18;
        } else {
            ovl10_D_8017e700.f00 += 2;
        }
        if (++ovl10_D_8017e700.f34 < 3U) {
            D_800c76b0.f19A60 |= 0xFF000000U;
        } else {
            ovl10_D_8017e700.f34 = 0;
            D_800c76b0.f19A60 ^= 0xFC000000U;
            func_800777d8(0x02000000U);
            func_800777d8(0x12000000U);
            func_800777d8(0x22000000U);
        }
        ovl10_D_8017e700.f06 += ovl10_D_8017e700.f04;
        if (ovl10_D_8017e700.f06 >= 0x7FFFU) {
            ovl10_D_8017e700.f06 = 0x7FFF;
            if (D_800c76b0.f19A3C & 4) {
                if (D_800c76b0.f19A5C & 0x20) {
                    func_80052c6c(1, 0xFA, 0);
                    ovl10_D_8017e700.f04 = 1;
                    ovl10_D_8017e700.f00 = 0;
                    ovl10_D_8017e700.f06 = 0x7FFE;
                } else {
                    func_80052d10(0x3C, 0xFA, 0x78, 0);
                }
            }
        }
        func_800274f8(0x100, 0, 7, 3);
        func_800275c0(0, ovl10_D_8017e700.f06, 0xFFFF, 0);
        return;
    }

    ovl10_D_8017e700.f34 = 0;
    ovl10_8017e150();
    D_800c76b0.f19A3C |= 0x100000;
    func_800274e4(4, 0);
    func_80026a98();
    func_8004cd88(1);
    if ((D_800c76b0.f19A3C & 4) || (((D_800c76b0.f21962 & 0xC) >> 3) == 0)) {
        func_80038ff0();
    } else {
        func_80038f7c();
    }
    D_800c76b0.f19A80 |= 8;
    {
        u8 cnt = D_800c76b0.f1827C->f02;
        for (i = 0; i < cnt; i++) {
            D_800c76b0.f1A248[i].f00 |= 0x80000;
        }
    }
    if (D_800c76b0.f19CD0[8] == 0x23) {
        if (D_800c76b0.f1A248[1].f70 != &D_800e9028) {
            D_800c76b0.f1A248[1].f00 &= ~0x80000;
        }
    }
    if (D_800c76b0.f19A3C & 0x100) {
        ovl10_8017bb20();
    } else {
        ovl10_8017bdb0();
    }
    func_8004cd88(1);
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f02 += (D_800c76b0.f19A3C & 0x100) ? 1 : 2;
    D_800c76b0.f19A60 &= 0x03FFFFFF;
    if (!(ovl10_D_8017e700.f34 & 1)) {
        D_800c76b0.f19A60 |= 0x40000000U;
    } else {
        D_800c76b0.f19A60 |= 0x80000000U;
    }
    func_800274f8(0x100, -0xBBC, 7, 3);
}
