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
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } f04;
    u8 pad08[0x1E0];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 pad207[0xAF];
    u16 f2B6;
    u8 pad2B8[8];
    s16 f2C0;
    u8 f2C2;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl31_801660cc(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b[2]) {
    case 0:
        arg0->f1E8 = 0x15000F00;
        arg0->f04.b[2] = 1;
        arg0->f2B6 &= ~2;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b[2] = 2;
            arg0->f1E8 = 0x16000F00;
            arg0->f1F4 = 30;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b[2] = 3;
            if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) != 0) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 4;
            }
        }
        break;
    case 3:
        arg0->f1E8 = 0x06080700;
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f2C0 = 0;
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f04.w = 0x01050100;
        arg0->f206 = 0;
        arg0->f2B6 |= 0x80;
        func_80077d18(2, arg0);
        func_80052c6c(8, 80, 0);
        break;
    }
}
