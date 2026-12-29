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
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    s8 f1EA;
    u8 pad1EB[9];
    s16 f1F4;
    u8 pad1F6[0xC2];
    u16 f2B8;
    u8 pad2BA[0xE];
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[4];
    s16 f2D0;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
} GState;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 ovl23_801622f4(Work *, s32, s32, s32, s32, s32);
extern void ovl23_80162694(s32);
extern void ovl23_801628f0(Work *, s32, s32, s32, s32, s32, SVECTOR *);
extern void ovl23_80162d3c(Work *, s16, s16, s32);
extern GState D_800c76b0;

void ovl23_80163f40(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->f2B8 |= 1;
        arg0->f04.b.b2++;
    case 1:
        if (arg0->f1E9 < 0x1B && func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x2BC) != 0) {
            arg0->f1E9 = 0x1B;
            arg0->f1EA = 0;
            arg0->f2B8 &= ~1;
            func_800334c8(arg0, arg1, arg2, 0);
        }
        if (arg0->f1E9 >= 0x16 && arg0->f1E9 <= 0x19) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 9, &sv);
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 0xA, &sv);
            ovl23_801628f0(arg0, 1, 6, 0x800, arg0->f66, 0xB, &sv);
        }
        if (func_80036c68(arg0, 8, 0xF, 0) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B8 &= ~1;
        }
        if (ovl23_801622f4(arg0, 0xA, 0x1B, 0x21, 0x190, D_800c76b0.f19BB6 * 2) != 0) {
            ovl23_80162d3c(arg0, arg0->f2C8, arg0->f2CA, 0xA);
            func_80077d18(5, arg0);
            arg0->f2D0 = 0;
            func_80052bd0(4, 0);
            func_80052d10(0x12, 0xDC, 0x28, 1);
            ovl23_80162694(0x1E);
        }
        if (arg0->f1E9 < 0x14) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x40);
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        }
        break;
    }
}
