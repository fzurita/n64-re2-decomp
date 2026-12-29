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
    s16 f2C6;
    s16 f2C8;
    u8 pad2CA[6];
    u8 f2D0;
    u8 f2D1;
} Work;

extern s32 func_80033604(void);
extern u16 ovl31_D_8016c53c[];

void ovl31_8016b3a8(Work *arg0, Sub *arg1) {
    s32 pad[2];
    u8 r;
    u8 idx;

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        r = func_80033604();
        idx = ((r >> (func_80033604() & 3)) & 1) + 5;
        arg0->f2D0 = idx;
        arg0->f2D1 = 11 - idx;
        arg0->f2C8 = ovl31_D_8016c53c[func_80033604() & 0x1F] + 0x800;
    case 1:
        arg1->f120[arg0->f2D0].x += arg0->f2C6;
        arg0->f2C6 += 8;
        arg1->f120[arg0->f2D1].x += arg0->f2C6 / 3;
        if (arg1->f120[arg0->f2D1].x > 0x1000 - arg0->f2C8) {
            arg1->f120[arg0->f2D1].x = 0x1000 - arg0->f2C8;
        }
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x > arg0->f2C8) {
            arg1->f120[arg0->f2D0].x = arg0->f2C8;
            arg0->f2C4 = 6;
            arg0->f2C5 = 0;
        }
        break;
    }
}
