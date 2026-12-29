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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 b[8];
} Entry8;

typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Work *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
};

extern void func_80032ef4(Work *, s16, s32);
extern void func_80077d18(s32, Work *);
extern void func_800837d0(s16, s16 *, SVECTOR *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl14_80162ba4(Work *, Entry8 *, s32);
extern void ovl14_80166c7c(Work *);
extern Entry8 ovl14_D_80168bf4[];

void ovl14_80166de8(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;

    if (arg0->f26C & 0x20) {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl14_80162ba4(arg0, &ovl14_D_80168bf4[arg0->f2CB], 1);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            func_80032ef4(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl14_80166c7c(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl14_80162ba4(arg0, &ovl14_D_80168bf4[arg0->f2CB], 0);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            func_80032ef4(arg0, (s16)(arg0->f2C4->f66 + 0x800), 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl14_80166c7c(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    }
}
