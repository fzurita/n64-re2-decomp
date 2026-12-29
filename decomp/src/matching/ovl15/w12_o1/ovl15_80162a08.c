typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x88];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[3];
    s16 f2C4;
    s16 f2C6;
} Work;

typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x20];
    u32 f19A80;
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 f19C72;
    s16 f19C74;
    u8 pad19C76[0x2E];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
    u8 pad19CF0[0x1A5B0 - 0x19CF0];
    s32 f1A5B0;
} GState;

extern void func_800331fc(Work *, s32, s32, s32);
extern void func_8003331c(Work *, s32, s32, s32);
extern void func_80036b84(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern s32 func_800837ac(void *, s32);
extern void func_80083c14(s32);
extern GState D_800c76b0;
extern Work D_800e1130;
extern u16 D_800e1136;
extern s32 D_800e8eb8;
extern s8 D_800e9183;

void ovl15_80162a08(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        D_800c76b0.f19A5C |= 0x100;
        if ((D_800c76b0.f19A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10) != 0) {
            func_80083c14(0xE);
        } else {
            func_80083c14(7);
        }
        D_800e9183 = 1;
        D_800c76b0.f1A5B0 = 0;
        arg0->f2B4 |= 2;
        D_800e1136 = 0;
        D_800c76b0.f19A84 = 5;
        D_800c76b0.f19A85 = 0;
        D_800c76b0.f19C72 = -1;
        arg0->f28 = -0x5A26;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 &= ~4;
        D_800c76b0.f19CD0 = arg0;
        D_800c76b0.f19AA8 = arg0->f28 + 0x2993;
        D_800c76b0.f19AB0 = -0x393;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        arg0->f00 |= 0x100A;
        D_800c76b0.f19A80 |= 0x1008;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f04.b.b2++;
    case 1:
        func_80036c68(arg0, 4, 0, 0);
        if (arg0->f1E8.b.b1 == 0xD) {
            D_800c76b0.f19A3C |= 0x04000100;
            func_800331fc(&D_800e1130, arg1, arg2, 0);
            arg0->f04.b.b2++;
            D_800c76b0.f19C74 = 1;
            D_800c76b0.f19AE6 = arg0->f66;
        }
        break;
    case 2:
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80036c68(arg0, 5, 0, 0) != 0) {
            D_800c76b0.f19A80 |= 0x80000;
            arg0->f04.b.b2++;
        }
        break;
    case 3:
        func_8003331c(arg0, arg1, arg2, 0);
        func_80036b84(arg0, 0xB, 0, 0);
        break;
    }
}
