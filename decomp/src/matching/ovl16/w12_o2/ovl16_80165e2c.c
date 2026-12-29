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
    s16 a, b, c, d;
} Vec8;

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 f07;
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
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[1];
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
} Work;

extern void func_80036e70(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl16_801629c0(Work *);
extern void ovl16_80162ba4(Work *, Vec8 *, s32);
extern void ovl16_80165a84(Work *);
extern Vec8 ovl16_D_801673e8[];

void ovl16_80165e2c(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 tmp;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        switch (arg0->f207) {
        case 0:
            arg0->f1E0 = 150;
            break;
        case 1:
            arg0->f1E4 = -150;
            break;
        case 2:
            arg0->f1E0 = -150;
            break;
        case 3:
            arg0->f1E4 = 150;
            break;
        }
        if (arg0->f206 == 0) {
            tmp = 4;
        } else {
            tmp = arg0->f206;
        }
        if (arg0->f207 - tmp < 0) {
            arg0->f1E8 = 0x11000000;
        } else {
            arg0->f1E8 = 0x12000000;
        }
        arg0->f07 = 1;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
        goto lbl_anim;
    case 2:
        arg0->f2C += 0x4F5;
        arg0->f66 = (arg0->f206 << 10) - 0x800;
        func_80036e70(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x13000000;
        func_8008a994(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            ovl16_801629c0(arg0);
            arg0->f1E8 = 0x13000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto lbl_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        }
        arg0->f1E8 = 0x10000000;
        arg0->f07++;
    case 1:
    case 4:
    case 6:
    lbl_anim:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f00 &= ~0xC;
        ovl16_80165a84(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < 0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f25E;
    }
}
