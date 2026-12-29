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

typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x16E];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBF];
    u8 f2B5;
    u8 pad2B6[6];
    s32 f2BC;
    u8 pad2C0[4];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
};

typedef struct {
    u8 pad00[0x18288];
    Work *f18288;
} GState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80036e70(Work *);
extern void func_8008383c(s16, s32, SVECTOR *, SVECTOR *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern s32 ovl14_80162768(Work *);
extern GState D_800c76b0;
extern SVECTOR ovl14_D_8016877c;

void ovl14_80165a14(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000000;
        arg0->f2BC = 0;
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f04.b.b2++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if (arg0->f2B5 == 2 || (arg0->f2C4 = ovl14_80162768(arg0)) != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x12000000;
            arg0->f1F4 = -1;
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f04.b.b2++;
        }
        break;
    case 3:
        {
            SVECTOR sv = ovl14_D_8016877c;
            arg0->f2C += 0xA8C;
            func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
            D_800c76b0.f18288->f66 = (func_80032d14(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            func_80036e70(arg0);
            arg0->f04.b.b2++;
        }
    case 4:
        arg0->f1E8 = 0x13000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f04.b.b2++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}
