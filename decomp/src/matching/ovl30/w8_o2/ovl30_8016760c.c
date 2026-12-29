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
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x1C2];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *parts;
    u8 pad238[0x37];
    u8 f26F;
} Work;

extern s32 func_80033024(void *, void *, s32);
extern Work D_800e1130;
extern s16 ovl30_D_80167d6c[];

s32 ovl30_8016760c(Work *arg0, s32 arg1) {
    Work *pl;
    Part *p;
    s32 idx;
    s32 dy;

    pl = &D_800e1130;
    idx = arg1 * 2;
    p = &arg0->parts[ovl30_D_80167d6c[idx]];
    if (!(pl->f26F & 0x80) && pl->f1F2 >= 0) {
        if (func_80033024(&pl->f28, &p->f4C, ovl30_D_80167d6c[idx + 1])) {
            dy = arg0->f2C - p->f50;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < 3300) {
                return 1;
            }
        }
    }
    return 0;
}
