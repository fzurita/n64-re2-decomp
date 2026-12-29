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
    s16 a[4];
} Elem8;

typedef struct {
    u32 f0;
    u8 pad4[2];
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[1];
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
    u8 pad2CF[0x11];
    s16 f2E0;
} Work;

extern void func_80077d18(s32, void *);
extern s32 func_8008a994(void *, s32, s32, s32);
extern void ovl16_801629c0(void *);
extern void ovl16_80162ba4(void *, void *, s32);
extern void ovl16_80165a84(void *);
extern Elem8 ovl16_D_801673e8[];

void ovl16_801667a8(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    switch (arg0->f7) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E8 = 0x13000000;
        arg0->f2C8 |= 2;
        arg0->f2C += 1350;
        arg0->f7++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        *((u8 *)arg0 + 0x1E9) = 0;
        if (arg0->f2C < 0) {
            break;
        }
        arg0->f2BC = 0;
        ovl16_801629c0(arg0);
        arg0->f1E8 = 0x13000000;
        arg0->f0 &= ~8;
        arg0->f7++;
    case 2:
        arg0->f7 += func_8008a994(arg0, arg1, arg2, 0x400);
        break;
    case 3:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f0 &= ~0xC;
            arg0->f6++;
            break;
        }
        arg0->f1E8 = 0x10000000;
        arg0->f7++;
    case 4:
        arg0->f7 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 5:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f0 &= ~0xC;
        ovl16_80165a84(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < arg0->f2E0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f2E0;
    }
}
