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
    s32 w[20];
} Copy80;

extern s32 D_80000300;
extern Copy80 D_80012c30;
extern Copy80 D_800134f0;
extern Copy80 D_801129c8;

void ovl02_80180a20(void) {
    Copy80 mode;
    Copy80 *src;

    if (D_80000300 == 2) {
        src = &D_800134f0;
    } else {
        src = &D_80012c30;
    }
    mode = *src;
    mode.w[2] = 0x108;
    mode.w[10] = 0x838;
    mode.w[15] = 0x418;
    mode.w[8] = 0x1A6;
    mode.w[11] = 0x300;
    mode.w[16] = 0x300;
    mode.w[7] = 0x6802F0;
    mode.w[12] = 0x7301AD;
    mode.w[17] = 0x7501AF;
    D_801129c8 = mode;
}
