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
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[0xA];
    s8 f2C2;
    u8 pad2C3[0x10];
    u8 f2D3;
    u8 pad2D4[2];
    u8 f2D6;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern s16 ovl31_D_8016c31e;

void ovl31_8016403c(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[4];

    arg0->f2B6 |= 0x40;
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x05000F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f206 = (func_80033604() & 0xF) + 1;
        ovl31_D_8016c31e = 0;
        func_80077d18(0, arg0);
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (arg0->f1E0 >= 0x15) {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 4);
        }
        if (arg0->f1E0 >= 0x1F) {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 8);
        }
        if (arg0->f2B6 & 0x20) {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 8);
            if (arg0->f206 != 0) {
                func_80032dbc(arg0, arg0->f260, arg0->f262, arg0->f206);
            }
        }
        if (arg0->f28C < 0xDACU && !(arg0->f2B6 & 0x20)) {
            if (++arg0->f2D3 >= 0x97U && arg0->f2D6 >= 2) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 4;
                arg0->f2D3 = 0;
            }
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            func_80077d18(0xB, arg0);
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
