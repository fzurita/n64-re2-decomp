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
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x36];
    s32 f22C;
    s32 f230;
    u8 pad234[0x3C];
    s16 f270;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern s32 func_80089d54(Work *, s32, s32, s32);

void ovl22_80164ad0(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f06) {
    case 0:
        arg0->f2C = -0x61A8;
        arg0->f270 = 0;
        arg0->f1F4 = 0;
        arg0->f00 |= 0xA;
        arg0->f06++;
    case 1:
        if (arg0->f270 != 1) {
            break;
        }
        arg0->f2C = -0x5DC0;
        arg0->f1E8.w = 0x0E330000;
        arg0->f06++;
    case 2:
        arg0->f1E8.b.b0 = 0xE;
        arg0->f1E8.b.b1 = 0x33;
        func_80089d54(arg0, arg1, arg2, 0x1000);
        arg0->f2C += 0x3E8;
        if (arg0->f2C == -0x4650) {
            arg0->f06++;
        }
        break;
    case 3:
        arg0->f1E8.b.b0 = 0xE;
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x1000);
        break;
    case 4:
        if (arg0->f270 != 2) {
            break;
        }
        arg0->f06++;
    case 5:
        func_80036c68(arg0, 1, 0xF, 0);
        if (arg0->f270 == 3) {
            arg0->f06++;
        }
        break;
    case 6:
        arg0->f06 += func_80036c68(arg0, 9, 0xF, 0);
        break;
    case 7:
        if (arg0->f270 != 4) {
            break;
        }
        arg0->f1E8.w = 0x01000F00;
        arg0->f06++;
    case 8:
        arg0->f1E8.b.b0 = 1;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f06 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x100);
        func_80032b5c(arg0, 0);
        break;
    case 9:
        if (arg0->f270 != 5) {
            break;
        }
        arg0->f1E8.w = 0x01000000;
        arg0->f66 += 0x800;
        arg0->f06++;
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000);
        break;
    case 10:
        func_80036c68(arg0, 8, 3, 0);
        if (arg0->f270 != 6) {
            break;
        }
        arg0->f1E8.w = 0x02000300;
        arg0->f06++;
    case 11:
        arg0->f1E8.b.b0 = 2;
        if (arg0->f270 == 7) {
            arg0->f1E8.w = 0x03000300;
            arg0->f06++;
        }
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f1E8.b.b1 = 0x19;
        }
        break;
    case 12:
        arg0->f1E8.b.b0 = 3;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f06++;
        }
        func_80032b5c(arg0, 0);
        break;
    case 13:
        if (arg0->f270 != 8) {
            break;
        }
        arg0->f1E8.w = 0x04000000;
        arg0->f66 += 0x800;
        arg0->f06++;
    case 14:
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000);
        if (arg0->f270 == 8) {
            arg0->f1E8.w = 0x04000000;
            arg0->f06++;
        }
        break;
    case 15:
        arg0->f06++;
        break;
    case 16:
        arg0->f1E8.b.b0 = 4;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000) != 0) {
            arg0->f1E8.w = 0x300;
            arg0->f06++;
        }
        func_80032b5c(arg0, 0);
        break;
    case 17:
        arg0->f1E8.b.b0 = 0;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f06 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        func_80032b5c(arg0, 0);
        break;
    }
}
