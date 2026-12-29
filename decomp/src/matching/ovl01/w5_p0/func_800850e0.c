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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Elem850e0;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    s32 f14[4];
    Elem850e0 f24[128];
} S_80124858;

extern S_80124858 D_80124858;

s32 func_800850e0(void) {
    s32 i;

    for (i = 0; i < 128; i++) {
        D_80124858.f24[i].f0 = 0;
        D_80124858.f24[i].f4 = i + 1;
        D_80124858.f24[i].f8 = 0;
    }
    D_80124858.f24[0].f4 = 0;
    D_80124858.f14[0] = 1;
    for (i = 1; i < 4; i++) {
        D_80124858.f14[i] = 0;
    }
    D_80124858.f10 = 0;
    D_80124858.f24[127].f4 = 0;
    D_80124858.f0 = 0;
    D_80124858.f4 = 1;
    return 1;
}
