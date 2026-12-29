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
    s32 f00;
    s32 f04;
    s32 f08;
} S691c0A;

typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
} S691c0B;

extern s32 func_80040bb4(s32);

s32 func_800691c0(S691c0A *arg0, s32 arg1, S691c0B *arg2) {
    s32 r = arg2->f04 >> 1;
    s32 dx = arg0->f00 - (arg2->f00 + r);
    s32 dy = arg0->f08 - (arg2->f02 + r);
    s32 lim = r + arg1;

    return (lim - func_80040bb4(dx * dx + dy * dy)) > 0;
}
