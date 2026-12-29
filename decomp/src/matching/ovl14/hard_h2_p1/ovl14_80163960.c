#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVec;

typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            union {
                s16 half;
                struct {
                    u8 f06;
                    u8 f07;
                } b;
            } s;
        } p;
    } f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x18];
    EnemyWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[0xD];
    EnemyWork *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
};

typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            union {
                s16 half;
                struct {
                    u8 f06;
                    u8 f07;
                } b;
            } s;
        } p;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
} PlayerWork;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern s16 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033144(void *, void *);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80036be4(void *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVec *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern u32 func_80059e00(s32, s32);
extern void func_80077d18(s32, void *);
extern s32 func_8008a994(void *, s32, s32, s32);
extern PlayerWork D_800e1130;
extern SVec ovl14_D_80168774;
extern u16 ovl14_D_80168bd0[];
extern s32 ovl14_D_80168d60[1];

void ovl14_80163960(EnemyWork *arg0, s32 arg1, s32 arg2) {
    SVec sp10 = ovl14_D_80168774;
    u8 *p234 = arg0->f234 + 0xD38;
    u8 cnt;
    u32 c8;
    u32 e8;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 7) = 0;
        if (arg0->f2C8 & 2) {
            func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x10);
            *((u8 *)arg0 + 6) += func_80036be4(arg0, 6, 0xF, 1);
            break;
        }
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (ovl14_D_80168d60[0] == 0) {
            e8 = 0x07000300;
            arg0->f1F4 = 0;
            ovl14_D_80168d60[0] = arg0->f0C;
            c8 = arg0->f2C8;
            arg0->f2B6 = 1;
            arg0->f2CE = 3;
            arg0->f1E8 = e8;
            arg0->f04.p.s.half = 0x200;
            c8 &= 0xFFFD;
            arg0->f2C8 = c8;
        } else {
            arg0->f04.word = 0x010F0000;
            break;
        }
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 8);
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            *((u8 *)arg0 + 6) += 1;
        }
        func_80032b5c(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 0x11) {
            func_80037780(0x141800, 0, p234 + 0x38, &sp10);
            func_80077d18(5, arg0);
        }
        break;
    case 3:
        if (arg0->f2B6 == 0) {
            arg0->f04.word = 0x010F0000;
        }
        break;
    }

    cnt = (*((u8 *)arg0 + 7))++;
    if ((u8)(cnt - 0x11) < 8 && arg0->f1F4 == 0 && arg0->f2C4->f26F == 0 &&
        func_80032e74(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x100) == 0 &&
        arg0->f28C < ovl14_D_80168bd0[*((u8 *)arg0 + 7) - 0x11]) {
        arg0->f2C4->f250 = arg0;
        arg0->f2C4->f04.word = 0x02000000;
        *((u8 *)arg0->f2C4 + 5) += func_80033144(arg0, &D_800e1130);
        func_80052bd0(3, 0);
        func_80052d10(4, 0xFF, 0x32, 2);
        func_80052d10(0xA, 0x8C, 0x32, 2);
        if (func_80059e00(0x19, 0) & 2) {
            D_800e1130.f04.word = 0x03000000;
        }
        arg0->f2CA = 0x28;
        arg0->f1F4 = 1;
    }
    if (((u32)arg0 << 1) & 1U) {
        c8 = arg0->f2C8;
        arg0->f2C8 = c8;
    }
    if (((u32)arg0 << 1) & 1U) {
        e8 = arg0->f1E8;
        arg0->f1E8 = e8;
    }

}
