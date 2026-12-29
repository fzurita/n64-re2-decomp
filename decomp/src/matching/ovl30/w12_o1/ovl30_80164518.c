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
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1B];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    s16 f2B6;
    u8 pad2B8[5];
    s8 f2BD;
    u8 pad2BE[0xF];
    s8 f2CD;
    s8 f2CE;
    s8 f2CF;
} Work;

extern void func_80032bd8(Work *, s32, s32);
extern s16 func_80032d14(s16, s16, s16, s16);
extern s32 func_80040bb4(s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl30_80165e14(Work *, s32);

void ovl30_80164518(Work *arg0, s32 arg1, s32 arg2) {
    s32 dx, dz;

    switch (arg0->f04.b.b3) {
    case 0:
        dx = 0x1388 - arg0->f28;
        dz = -0x40D8 - arg0->f30;
        {
            s32 dist2 = dx * dx + dz * dz;
            arg0->f04.b.b3 = 1;
            arg0->f1E8 = 0x0D000F00;
            arg0->f1E0 = func_80040bb4(dist2) / 17;
        }
        arg0->f1E2 = -0x54A;
        arg0->f1E4 = 0;
        arg0->f2B6 = func_80032d14(arg0->f28, arg0->f30, 0x1388, -0x40D8);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
    case 1:
        ovl30_80165e14(arg0, 0x80);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x10000) {
            arg0->f04.b.b3 = 2;
            arg0->f2BD = 1;
            arg0->f207 = 0;
            arg0->f00 |= 8;
            arg0->f26F |= 0x80;
            func_80077d18(6, arg0);
            func_80052c6c(8, 0x64, 0);
        }
        break;
    case 2:
        func_80032bd8(arg0, 0, 0);
        if (arg0->f207 == 0 && func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f207 = 1;
            arg0->f00 |= 0x400;
        }
        arg0->f1E2 += 0x50;
        if (arg0->f1E2 >= 0 && arg0->f2C >= -0x1770) {
            arg0->f04.h.h2 = 0x100;
            arg0->f28 = 0x1388;
            arg0->f2C = -0x1770;
            arg0->f30 = -0x40D8;
            func_80077d18(7, arg0);
            arg0->f2CF = 0x1C;
            arg0->f2CE = 7;
            func_80052c6c(8, 0x64, 0);
        }
        break;
    }
    arg0->f1A2 = arg0->f2C / 1800;
}
