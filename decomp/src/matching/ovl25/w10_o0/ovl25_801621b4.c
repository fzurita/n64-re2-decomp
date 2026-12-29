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
    u8 pad08[0x20];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x177];
    u8 f1AB;
    u8 pad1AC[0xC3];
    s8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x28];
    s32 f2B8;
    s32 f2BC;
    s16 f2C0;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;

extern s16 func_80032e74(Work *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void ovl25_80162d8c(Work *, s32, s32);
extern GState D_800c76b0;
extern u8 ovl25_D_80163130;

void ovl25_801621b4(Work *arg0) {
    u32 dist;
    s16 r1;
    s16 r2;

    dist = arg0->f28C;
    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x2F8);
    if (dist < 0x9C4U && r1 == 0 && arg0->f04.b.b2 >= 2) {
        arg0->f04.w = 0x01010000;
        ovl25_80162d8c(arg0, arg0->f1AB & 1, 1);
        arg0->f28 = arg0->f2B8;
        arg0->f30 = arg0->f2BC;
        arg0->f26F = 0;
        if (arg0->f2C0 == 1) {
            if (ovl25_D_80163130 == 0) {
                func_80077d18(4, arg0);
                ovl25_D_80163130 = 0x3C;
            }
        } else {
            arg0->f2C0 = 1;
        }
    } else if (dist < 0xBB8U && r2 == 0 && arg0->f04.b.b2 == 2) {
        arg0->f04.b.b2 = 3;
        ovl25_80162d8c(arg0, arg0->f1AB & 1, 1);
        arg0->f26F = 0;
        if (arg0->f2C0 == 1) {
            if (ovl25_D_80163130 == 0) {
                func_80077d18(4, arg0);
                ovl25_D_80163130 = 0x3C;
            }
        } else {
            arg0->f2C0 = 1;
        }
    }
}
