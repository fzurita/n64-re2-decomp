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
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x2A];
    u8 f2BA;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl31_801657ac(Work *arg0) {
    s32 pad[14];
    u32 d;
    s16 r;

    d = arg0->f28C;
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x5F4);
    r = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200);
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    if (r == 0 && d >= 2501 && d < 4000 && arg0->f2BA == 0) {
        arg0->f04 = 0x01020000;
    }
    if (arg0->f1F2 < 700) {
        arg0->f04 = 0x01000000;
        arg0->f26F |= 0x80;
    }
}
