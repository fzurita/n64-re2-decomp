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
    u8 pad00[0x2CC];
    u8 f2CC;
    u8 f2CD;
} Work;

extern void ovl15_801654d0(Work *, s32, s32, s32, s32, s32);
extern void ovl15_801655f4(Work *);
extern void ovl15_80165a44(Work *, s32, s32);
extern void ovl15_80165b98(Work *, s32);
extern void ovl15_80165cb8(Work *);
extern void ovl15_80165dc4(Work *, s32, s32, s32, s32);

void ovl15_80165364(Work *arg0) {
    arg0->f2CD = 0;
    switch (arg0->f2CC) {
    case 1:
        break;
    case 2:
    case 3:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 4:
        ovl15_801655f4(arg0);
        break;
    case 5:
    case 6:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 7:
        ovl15_80165b98(arg0, 4);
        break;
    case 8:
        ovl15_80165b98(arg0, 6);
        break;
    case 11:
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        ovl15_80165a44(arg0, 4, 9);
        break;
    case 12:
        break;
    case 13:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 14:
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        ovl15_80165cb8(arg0);
        break;
    case 15:
        ovl15_801654d0(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 18:
        ovl15_801654d0(arg0, 4, 0, 6, 0x2800, 0);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        ovl15_80165a44(arg0, 5, 4);
        ovl15_80165dc4(arg0, 0x17, 0x60, 0x60, 0x60);
        break;
    }
}
