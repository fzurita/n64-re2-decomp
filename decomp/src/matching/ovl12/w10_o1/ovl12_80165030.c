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
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 pad2BD[2];
    u8 f2BF;
    u8 pad2C0[3];
    u8 f2C3;
    u8 pad2C4[5];
    u8 f2C9;
} Work;

typedef struct {
    u8 pad[0x19D3C];
    Work *f19D3C;
} S_800c76b0;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl12_80165a5c(void *, s32);
extern void ovl12_8016655c(void *, s32, s32);
extern S_800c76b0 D_800c76b0;
extern Work D_800e1130;

void ovl12_80165030(Work *arg0, s32 arg1, s32 arg2) {
    Work *pl;

    if (arg0->f2C3 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    if (arg0->f2BC == 0) {
        func_80032b5c(arg0, arg0->f1F4);
        ovl12_8016655c(arg0, 10, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, arg0->f1F6) != 0) {
        switch (arg0->f4.b.b3) {
        case 0:
            arg0->f4.b.b3 = 1;
            arg0->f2BF = (arg0->f2BF & 0xC0) | 2;
            arg0->f1E8.w = (arg0->f1E8.b.b2 << 8) + 0x12000000;
            break;
        case 1:
            arg0->f4.b.b3 = 2;
            arg0->f1E8.w = 0x07000F00;
            arg0->f1F6 = 0x100;
            break;
        case 2:
            ovl12_80165a5c(arg0, 1);
            arg0->f1AA &= 0xDFFF;
            arg0->f2BF = 0;
            arg0->f26F &= 0x7F;
            if (arg0->f2C9 != 0) {
                arg0->f4.w = 0x010D0100;
            } else if (func_80032e74(arg0, pl->f28, pl->f30, 0x200) != 0) {
                arg0->f4.w = 0x01060000;
            } else {
                arg0->f4.w = 0x01050000;
            }
            break;
        }
    }
}
