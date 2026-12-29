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
    u8 pad00[0x340];
    s32 f340;
} Parts;

typedef struct Work Work;
struct Work {
    u8 pad00[4];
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
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts *f234;
    u8 pad238[0x18];
    Work *f250;
    u8 pad254[0xA];
    s16 f25E;
    u8 pad260[0x54];
    u8 f2B4;
    u8 pad2B5[7];
    s16 f2BC;
    s8 f2BE;
    u8 f2BF;
    s16 f2C0;
    s16 f2C2;
    u8 pad2C4[2];
    u8 f2C6;
    u8 pad2C7[4];
    s8 f2CB;
};

extern u32 func_80033604(void);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl27_8016375c(Work *, s32);

void ovl27_80162af8(Work *arg0, s32 arg1, s32 arg2) {
    s32 v;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = (func_80033604() & 1) ? 0x18 : -0x18;
        arg0->f2BC = arg0->f2C0;
        arg0->f1E8 = (arg0->f2B4 << 19) + 0x01000F00;
    case 1:
        arg0->f2C2 += arg0->f1F4;
        v = arg0->f2C2;
        arg0->f2BC += 0x18;
        if (v < 0) {
            v = -v;
        }
        if (v >= 0x400) {
            arg0->f04.b.b2 = 2;
            arg0->f1F4 = (arg0->f1F4 > 0) ? 8 : -8;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->f2BC -= 8;
        arg0->f2C2 -= arg0->f1F4;
        if (arg0->f234->f340 >= arg0->f250->f25E) {
            arg0->f04.b.b2 = 3;
            arg0->f1F4 = (func_80033604() & 7) + 0xF;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 4;
            arg0->f1E8 = (arg0->f2B4 << 16) + 0x03000F00;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            if (arg0->f2BF == 1 && arg0->f2C6 == 0) {
                arg0->f04.b.b1 = 2;
                arg0->f04.h.h2 = 0;
                arg0->f2BE = 0;
                arg0->f2CB = 2;
            } else {
                arg0->f04.b.b2 = 5;
            }
        }
        break;
    case 5:
        break;
    }
    ovl27_8016375c(arg0, 0);
}
