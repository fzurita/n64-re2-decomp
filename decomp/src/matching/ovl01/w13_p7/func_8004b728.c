typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0xD00C];
    u8 f_D00C;
    u8 pad1[4];
    u8 f_D011;
    u8 pad2[0xE];
    u16 f_D020;
    u16 f_D022;
    u8 pad3[2];
    u16 f_D026;
    u16 f_D028;
    s8 f_D02A;
    u8 pad4;
    s32 f_D02C;
} MenuCtx;

typedef struct {
    u8 count;
    u8 x;
    u8 step;
    u8 pad3;
    u16 base_idx;
} MenuDesc;

typedef struct {
    u8 pad0[0x18264];
    s32 f_18264;
    s32 f_18268;
    u8 pad1[0x19A60 - 0x1826C];
    s32 f_19A60;
} S_800c76b0;

extern void func_8004a7c8(s32, s32, s32, s32, ...);
extern void func_8004c21c(s32, s32, u8 *, s32);
extern void func_80077adc(s32, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_800e9182;
extern u8 D_800b8a64[];
extern u8 D_800fe124[];
extern u16 D_800fe200[];
extern s32 D_800fe284;

void func_8004b728(MenuCtx *arg0, MenuDesc *arg1, s32 arg2, s32 arg3) {
    u32 x0;
    u32 x1;
    u32 y1;
    u32 count;
    u32 step;
    s32 sel;

    D_800fe284 = 1;
    count = arg1->count;
    step = arg1->step;
    x0 = arg1->x;
    x1 = arg0->f_D020;
    sel = arg0->f_D00C & 0xF;
    y1 = arg0->f_D022;
    if (arg0->f_D02A != 0) {
        arg0->f_D02A--;
    }
    if (D_800c76b0.f_18268 & 0x1000) {
        if (arg0->f_D02A == 0) {
            D_800c76b0.f_18264 = 0xFFFF;
            arg0->f_D00C &= 0x7F;
            D_800c76b0.f_19A60 = arg0->f_D02C;
            if ((arg0->f_D028 & 0x2000) || (arg2 & 0x60)) {
                switch (arg0->f_D00C & 0xF) {
                case 0:
                    if (arg2 & 0x20) {
                        return;
                    }
                    func_80077adc(0x04060000, 0);
                    break;
                case 1:
                    func_80077adc(0x04050000, 0);
                    break;
                default:
                    func_80077adc(0x04060000, 0);
                    break;
                }
            }
            return;
        }
    } else {
        if (D_800c76b0.f_18268 & 0x800) {
            func_80077adc(0x04040000, 0);
            if ((s32)count - 1 == sel) {
                sel = 0;
            } else {
                sel++;
            }
            arg0->f_D011 = 0;
        }
        if (D_800c76b0.f_18268 & 0x400) {
            func_80077adc(0x04040000, 0);
            if (sel == 0) {
                sel = count - 1;
            } else {
                sel--;
            }
            arg0->f_D011 = 0;
        }
    }
    {
        s32 blink = (s8)(--arg0->f_D011);
        s32 show;
        if (D_800e9182 == 0) {
            show = ((blink & 0x30) != 0);
        } else {
            show = ((blink & 0x18) != 0);
        }
        if (show) {
            if (arg2 & 0x80) {
                s32 a = (s32)step * sel - 0xE;
                func_8004a7c8(x1 + a, y1, 0, 0, D_800b8a64, 0);
            } else {
                s32 a = (s32)step * sel - 0xE;
                func_8004a7c8(x0 + a, arg0->f_D026 + 0x10, 0, 0, D_800b8a64, 0);
            }
        }
    }
    {
        s32 base = arg1->base_idx * 2;
        u32 i;
        if (arg2 & 0x80) {
            for (i = 0; i < count; i++) {
                func_8004c21c(x1 + i * step, y1, D_800fe124 + D_800fe200[base + i * 2 + arg3], (arg3 << 14) | 3);
            }
        } else {
            for (i = 0; i < count; i++) {
                func_8004c21c(x0 + i * step, arg0->f_D026 + 0x10, D_800fe124 + D_800fe200[base + i * 2 + arg3], (arg3 << 14) | 3);
            }
        }
    }
    arg0->f_D00C = (arg0->f_D00C & 0xF0) | sel;
}
