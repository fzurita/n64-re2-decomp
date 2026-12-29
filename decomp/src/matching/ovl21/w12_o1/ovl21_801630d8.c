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
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x468 - 0x2F4];
    s32 f468;
} Parts;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s16 f38;
    u8 pad3A[0x36];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    s16 f1DE;
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts *f234;
} Work;

extern s32 func_80036b84(Work *, s32, s32, s32);
extern void func_80040e58(s16 *, void *);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern void ovl21_801634c8(Work *);
typedef union {
    s32 w;
    struct {
        s16 hi;
        s16 lo;
    } h;
} U32_16;

extern U32_16 D_80112710;

void ovl21_801630d8(Work *arg0) {
    Parts *parts = arg0->f234;
    s32 diff;
    s16 y;

    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E2 = 0x32;
        arg0->f06++;
    case 1:
        arg0->f1F4 += 2;
        arg0->f1E2 += arg0->f1F4;
        arg0->f2C += arg0->f1E2;
        diff = arg0->f1DC - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= 0x11) {
            if (arg0->f1DC < 0xC00) {
                arg0->f1DC -= 0x10;
            } else {
                arg0->f1DC += 0x10;
            }
            func_80040e58(&arg0->f1D8, arg0->f70);
        }
        y = func_80069f1c(&arg0->f28, 1, 0x400, 0);
        if (D_80112710.w < y) {
            y = D_80112710.w;
        }
        if (y >= -0x1C1F && arg0->f2C >= y) {
            arg0->f2C = y;
            parts->f2F0 = 1;
            parts->f468 = 1;
            arg0->f1E2 = 0x14;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f06 += func_80036b84(arg0, 4, 0, 0);
    case 3:
        arg0->f2C += arg0->f1E2;
        ovl21_801634c8(arg0);
        if (arg0->f30 == arg0->f38) {
            arg0->f06++;
        }
        break;
    case 4:
        break;
    }
}
