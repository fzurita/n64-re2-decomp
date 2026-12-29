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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1EA];
    s16 f1F2;
    u8 pad1F4[0xD5];
    u8 f2C9;
    u8 f2CA;
} Ovl27Arg;

extern s32 func_80083758();
extern s32 ovl27_8016289c();
extern s32 D_800e8d00;
extern s32 ovl27_D_80163d50;

void ovl27_801634d8(Ovl27Arg *arg0, s32 arg1, s32 arg2) {
    s32 a;
    s32 b;

    if ((u32)ovl27_D_80163d50 < 4U) {
        ovl27_D_80163d50 += 1;
    } else {
        func_80083758(&D_800e8d00, 0x14);
    }
    arg0->f1F2 = 1;
    a = arg0->f2C9 << 8;
    b = arg0->f2CA + 0x90000;
    arg0->f4 = (a + b) + 0x01000000;
    ovl27_8016289c(arg0, arg1, arg2);
}
