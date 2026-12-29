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
    u8 pad0[0x1C];
    u8 *f1c;
} S6e4d4;

typedef union {
    u16 h;
    u8 b[2];
} U6e4d4;

extern U6e4d4 D_800e8c78[];

s32 func_8006e4d4(S6e4d4 *arg0) {
    u8 *p = arg0->f1c;
    u32 idx = p[1];
    u32 off = p[2];
    u32 is16 = p[3];

    p += 4;
    arg0->f1c = p;
    if (is16) {
        *(u16 *)(p + off) = D_800e8c78[idx].h;
    } else {
        *(p + off) = D_800e8c78[idx].b[1];
    }
    return 1;
}
