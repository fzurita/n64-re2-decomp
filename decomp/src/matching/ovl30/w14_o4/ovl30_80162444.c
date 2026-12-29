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
    u8 pad00[0x126];
    s16 f126;
    u8 pad128[0x50];
} Part;

typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x1E0];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u32 *f214;
    u8 pad218[0x1C];
    Part *f234;
    u8 pad238[0x38];
    s16 f270;
    s16 f272;
    u8 pad274[0x50];
    s8 f2C4;
    s8 f2C5;
    u8 pad2C6[3];
    s8 f2C9;
} Work;

extern void func_80033648(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern s32 ovl30_80162390(Work *, s32, s32, s32);
extern void ovl30_801623e4(Work *, s32, s32);
extern void ovl30_80167bd8(Work *, s32, s32, s32);

void ovl30_80162444(Work *arg0, s32 arg1, s32 arg2) {
    u32 i;
    s32 val;

    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f270 == 3) {
            arg0->f06.b.b1 = 1;
        }
        break;
    case 1:
        arg0->f06.b.b1 = 2;
        arg0->f2C4 = 1;
        arg0->f2C5 = 1;
        arg0->f1E8.w = 0x05000F00;
        arg0->f1F4 = 0x1F;
        arg0->f206 = 0;
    case 2:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x11, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xF00);
            ovl30_80167bd8(arg0, 0x11, 0, 0xF00);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f1E8.b.b1 = 0;
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b1 = 3;
        }
        break;
    case 3:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x11, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xF00);
            ovl30_80167bd8(arg0, 0x11, 0, 0xF00);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*arg0->f214 & 0x10000) {
            arg0->f06.b.b1 = 4;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 4:
        val = ovl30_80162390(arg0, arg1, arg2, 0x180);
        ovl30_80167bd8(arg0, 0x11, 0, arg0->f1F4);
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 0xA, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 0xA, 0, 0xE00);
        }
        if (val == 2) {
            arg0->f06.b.b1 = 5;
            arg0->f1F4 = 0xFFF;
        }
        break;
    case 5:
        val = ovl30_80162390(arg0, arg1, arg2, 0x100);
        ovl30_80167bd8(arg0, 0xA, 0, arg0->f1F4);
        if (val == 3) {
            arg0->f06.b.b1 = 6;
            arg0->f1F4 = 0xFFF;
            arg0->f1F6 = 0xFFF;
        }
        break;
    case 6:
        if (++arg0->f206 & 1) {
            ovl30_80167bd8(arg0, 9, 0, 0xFFF);
            ovl30_80167bd8(arg0, 6, 0, 0xFFF);
            ovl30_80167bd8(arg0, 2, 0, 0xFFF);
            ovl30_80167bd8(arg0, 3, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x12, 0, 0xFFF);
            ovl30_80167bd8(arg0, 0x13, 0, 0xFFF);
        } else {
            ovl30_80167bd8(arg0, 9, 0, 0xD00);
            ovl30_80167bd8(arg0, 6, 0, 0xD00);
            ovl30_80167bd8(arg0, 2, 0, 0xD00);
            ovl30_80167bd8(arg0, 3, 0, 0xD00);
            ovl30_80167bd8(arg0, 0x12, 0, 0xD00);
            ovl30_80167bd8(arg0, 0x13, 0, 0xD00);
        }
        arg0->f1F6 -= 0x100;
        if (arg0->f1F6 < 0) {
            arg0->f06.b.b1 = 7;
            arg0->f1F6 = 0xFFF;
            arg0->f1F4 = 0xFFF;
            arg0->f207 = 4;
            ovl30_80167bd8(arg0, 0xB, 0, 0);
        } else {
            ovl30_80167bd8(arg0, 0xB, 0, arg0->f1F6);
        }
        break;
    case 7:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        arg0->f1F6 -= 0x400;
        if (arg0->f1F6 < 0) {
            arg0->f1F6 = 0;
        }
        ovl30_80167bd8(arg0, 2, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 3, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 0x12, 0, arg0->f1F6);
        ovl30_80167bd8(arg0, 0x13, 0, arg0->f1F6);
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--arg0->f207 == 0) {
            arg0->f06.b.b1 = 8;
        }
        break;
    case 8:
        arg0->f212 += (++arg0->f206 & 1) ? 0x1E : -0x1E;
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x40000) {
            arg0->f06.b.b1 = 9;
        }
        break;
    case 9:
        arg0->f212 += 0x1F4;
        if (arg0->f212 >= 0x1180) {
            arg0->f212 = 0x11FF;
            arg0->f06.b.b1 = 0xA;
        }
        ovl30_801623e4(arg0, arg1, arg2);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 10:
        arg0->f212 -= 5;
        if (arg0->f212 < 0xFFF) {
            arg0->f212 = 0xFFF;
        }
        ovl30_801623e4(arg0, arg1, arg2);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xB;
            arg0->f2C9 = 0;
            arg0->f1E8.w = 0x06000F00;
            func_80077d18(0xB, arg0);
        }
        break;
    case 11:
        for (i = 0x14; i < 0x17; i++) {
            Part *p = &arg0->f234[i];
            if ((p->f126 += 0x100) >= 0x1000) {
                p->f126 = 0xFFF;
            }
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f06.b.b1 = 0xC;
            arg0->f1F4 = 0x1E;
        }
        break;
    case 12:
        if (--arg0->f1F4 == 0) {
            arg0->f272 = 1;
            arg0->f06.h = 0x300;
        }
        break;
    }
    func_80033648(arg0);
}
