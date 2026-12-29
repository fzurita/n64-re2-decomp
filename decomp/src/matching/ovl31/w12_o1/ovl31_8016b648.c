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
    s16 f00;
    s16 f02;
} Item4;

typedef struct {
    u8 pad00[0x120];
    Item4 *f120;
} Work2;

typedef struct {
    u8 pad00[0x2C3];
    u8 f2C3;
    u8 pad2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
    s8 f2CB;
    u8 pad2CC[4];
    u8 f2D0;
    u8 f2D1;
} Work;

extern u32 func_80033604(void);

void ovl31_8016b648(Work *arg0, Work2 *arg1) {
    switch (arg0->f2C5) {
    case 0:
        arg0->f2C3 = 0;
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        arg0->f2CA = 0x78;
        arg0->f2C8 = ((func_80033604() & 0xFF) >> 1) + 0x80;
        arg0->f2CB = 0;
    case 1:
        arg1->f120[4].f00 >>= 1;
        arg1->f120[arg0->f2D0].f00 -= arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 += arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 8;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 2;
                arg0->f2C6 = 0;
                {
                    s32 r = ((func_80033604() & 0xFF) >> 1) + 0x138;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val - r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 4;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 > arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    case 2:
        arg1->f120[arg0->f2D0].f00 += arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 -= arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 4;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 1;
                arg0->f2C6 = 0;
                {
                    s32 r = ((func_80033604() & 0xFF) >> 1) + 0x178;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val + r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 2;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 < arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    }
    arg0->f2C3 = (arg0->f2C3 + 1) & 0x3F;
}
