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
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x142];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x6A];
    s16 f25E;
    u8 pad260[0x55];
    u8 f2B5;
} Work;

extern u32 func_80033604(void);
extern void func_80035b84(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c58(Work *, s32, s32);
extern void ovl13_80166100(Work *);
extern void ovl13_801661d8(Work *, s32);
extern void ovl13_80166294(Work *, s32);

void ovl13_80164bfc(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 y;

    switch (arg0->f06) {
    case 0:
        func_80035b84(arg0);
        func_80077d18(3, arg0);
        ovl13_80166294(arg0, 0x64);
        arg0->f1F2 = -1;
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 3) + 3);
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        arg0->f28 += arg0->f1E0;
        arg0->f2C += arg0->f1E2;
        arg0->f30 += arg0->f1E4;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            arg0->f2B5 = 8;
            arg0->f2C = y;
            arg0->f68 = 0;
            arg0->f06 = 3;
        }
        if (arg0->f1AC & 1) {
            if (arg0->f00 & 0x4000) {
                arg0->f64 = ((func_80033604() & 1) << 11) + 0x400;
                arg0->f66 = (func_80033604() & 0xFF) * 0x10;
                arg0->f68 = 0;
            } else {
                arg0->f68 = ((func_80033604() & 1) << 11) + 0x400;
                arg0->f64 = (func_80033604() & 0xFF) * 0x10;
                arg0->f66 = 0;
            }
            arg0->f1E8.w = 0x04000000;
            arg0->f1E8.b.b1 = 3;
            func_80089d54(arg0, arg1, arg2, 0x200);
            ovl13_80165c58(arg0, 7, 2);
        }
        break;
    case 3:
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        if (--arg0->f2B5 == 0xFF) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = 0xB;
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->f2B5 == 0xFF) {
            ovl13_80165c58(arg0, 7, 0);
        }
        break;
    case 5:
        break;
    }
}
