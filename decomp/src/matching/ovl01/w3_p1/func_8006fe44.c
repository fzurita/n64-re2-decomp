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
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S6fe44A;

typedef struct {
    u8 pad[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
} S6fe44B;

typedef struct {
    u8 pad0[0x1C];
    S6fe44A *f1c;
    u8 pad20[0x134];
    S6fe44B *f154;
} S6fe44Arg;

s32 func_8006fe44(S6fe44Arg *arg0) {
    S6fe44A *a = arg0->f1c;
    S6fe44B *b = arg0->f154;
    s32 x = a->f2;
    s32 y = a->f4;
    s32 z = a->f6;

    b->f28 = x;
    b->f2c = y;
    b->f30 = z;
    arg0->f1c = a + 1;
    return 1;
}
