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
    s16 x;
    s16 y;
} Pair;

typedef struct {
    u8 pad00[0x120];
    Pair *f120;
} Sub;

typedef struct {
    u8 pad00[0x2C4];
    s8 f2C4;
    u8 f2C5;
    u16 f2C6;
    u8 pad2C8[8];
    u8 f2D0;
    u8 f2D1;
} Work;

void ovl31_8016b53c(Work *arg0, Sub *arg1) {
    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120[arg0->f2D0].x -= arg0->f2C6;
        arg1->f120[arg0->f2D1].x -= arg0->f2C6;
        if (arg1->f120[arg0->f2D1].x < 0) {
            arg1->f120[arg0->f2D1].x = 0;
        }
        if (arg1->f120[arg0->f2D0].x < 0) {
            arg1->f120[arg0->f2D0].x = 0;
        }
        arg0->f2C6 += 2;
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x == 0 && arg1->f120[arg0->f2D1].x == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}
