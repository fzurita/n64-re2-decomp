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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x23];
    u16 f2A;
    s32 f2C;
    u16 f30;
    u16 f32;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x51];
    u8 f2B5;
    u8 pad2B6[4];
    s8 f2BA;
    u8 pad2BB[5];
    s16 f2C0;
} Work;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033144(Work *, Work *);
extern u32 func_80033604(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c58(Work *, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern Work D_800e1130;

void ovl13_80163b60(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    s32 y;

    switch (arg0->f06) {
    case 0:
        if ((u8)func_80033144(arg0, &D_800e1130) != 0) {
            ovl13_80165c58(&D_800e1130, 2, 1);
        } else {
            ovl13_80165c58(&D_800e1130, 2, 0);
        }
        func_80052bd0(4, 0);
        func_80052c6c(0xA, 0x96, 0);
        func_80077d18(4, arg0);
        arg0->f1E8.w = 0x09000700;
        arg0->f1E2 = 0;
        arg0->f1E0 = 0;
        arg0->f2BA = 0;
        arg0->f2C0 = 0;
        arg0->f06 = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
    case 2:
        arg0->f2C0 += 0x14;
        arg0->f2C += arg0->f2C0;
        sv.vx = arg0->f2A;
        sv.vy = (u16)(arg0->f2C & 0xFFFF);
        sv.vz = arg0->f32;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            func_80077d18(5, arg0);
            arg0->f2C = y;
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = func_80033604() & 0xF;
            arg0->f06 = 3;
        }
        break;
    case 3:
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f1E8.b.b1--;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x400) == 0) {
                ovl13_80165c68(arg0, 9);
            } else {
                arg0->f1F4 = func_80033604() & 0xF;
                ovl13_80165c68(arg0, 0);
            }
        }
        break;
    }
}
