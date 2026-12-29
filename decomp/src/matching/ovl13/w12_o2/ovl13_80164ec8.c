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
    u8 pad00[0x19AE6];
    u16 f19AE6;
} GState;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x6A];
    s16 f25E;
    u8 pad260[0x55];
    u8 f2B5;
} Work;

extern void func_80032b5c(Work *, s32);
extern u32 func_80033604(void);
extern void func_80035b84(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c58(Work *, s32, s32);
extern void ovl13_80166100(Work *);
extern void ovl13_801661d8(Work *, s32);
extern void ovl13_80166294(Work *, s32);
extern GState D_800c76b0;

void ovl13_80164ec8(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 y;

    switch (arg0->f06) {
    case 0:
        func_80035b84(arg0);
        func_80077d18(3, arg0);
        ovl13_80166294(arg0, 0xA);
        arg0->f1F2 = -1;
        ovl13_80166100(arg0);
        ovl13_801661d8(arg0, (func_80033604() & 3) + 5);
        {
            u16 ang = D_800c76b0.f19AE6;
            arg0->f1E0 = 0x258;
            arg0->f1E8 = 0x09000700;
            arg0->f06 = 1;
            arg0->f66 = ang;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        func_80032b5c(arg0, 0);
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2B5 = 0x10;
            arg0->f2C = y;
            arg0->f1E2 = 0;
            arg0->f06 = 3;
        }
        if (arg0->f1AC & 1) {
            func_80077d18(3, arg0);
            ovl13_80166100(arg0);
            arg0->f1E0 = 0x14;
            arg0->f1E2 = 0;
            arg0->f06 = 4;
            arg0->f66 += 0x800;
        }
        break;
    case 3:
        func_80032b5c(arg0, 0);
        arg0->f1E0 >>= 1;
        if (--arg0->f2B5 == 0xFF) {
            ovl13_80165c58(arg0, 7, 3);
        }
        break;
    case 4:
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        func_80032b5c(arg0, 0);
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            ovl13_80166294(arg0, 0x15E);
            func_80077d18(5, arg0);
            arg0->f2C = y;
            arg0->f1E2 = 0;
            ovl13_80165c58(arg0, 7, 3);
        }
        break;
    }
}
