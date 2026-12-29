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

typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[5];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s16 f2B4;
    s16 f2B6;
    u8 pad2B8[0x1B];
    u8 f2D3;
};

typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern s32 ovl17_8016741c(Work *, s32, s32);
extern void ovl17_80167938(Work *);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl17_8016285c(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x04000300;
        arg0->f04.b.b2 = 1;
        arg0->f1E4 = 0;
    case 1:
        {
            s32 r = func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f1E0 = 0x64;
            arg0->f04.b.b2 += r;
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x14;
        arg0->f04.b.b2 = 3;
    case 3:
        {
            s16 d = func_80032e74(arg0, target->f28, target->f30, 0x40);
            arg0->f66 += d;
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (d == 0) {
                arg0->f04.b.b2 = 4;
            }
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 4:
        arg0->f1E8 = 0x05000300;
        arg0->f04.b.b2 = 5;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0xA;
        arg0->f1E0 = 0x12C;
    case 5:
        {
            s32 flag = 0;
            func_80032dbc(arg0, target->f28, target->f30, 0x10);
            func_80032b5c(arg0, arg0->f2B6);
            func_80089d54(arg0, arg1, arg2, 0x400);
            if (--arg0->f1F4 == -1 || arg0->f0D != 0xFF || (arg0->f1AC & 1) ||
                func_80032e74(arg0, target->f28, target->f30, 0x200) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                arg0->f04.b.b2 = 6;
            }
            if (ovl17_8016741c(arg0, 0x5DC, 0x10CC) != 0) {
                arg0->f04.b.b2 = 6;
            }
        }
        break;
    case 6:
        arg0->f1E8 = 0x07000300;
        arg0->f1E0 = 0x64;
        arg0->f04.b.b2 = 7;
    case 7:
        func_80032b5c(arg0, arg0->f2B6);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 8:
        arg0->f04.w = 0x01000000;
        arg0->f2B4 = 0xF;
        break;
    }
    ovl17_80167938(arg0);
}
