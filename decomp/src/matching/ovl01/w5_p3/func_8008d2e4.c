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

extern s32 func_80004cfc(u16, s32, s32, void *);
extern s32 D_800b9ecc;
extern u16 D_8012bec0[];

s32 func_8008d2e4(s32 arg0) {
    s32 i;
    s32 cur = arg0;

    for (i = 0; i < 0x6A; i++) {
        cur = (cur + 7) & ~7;
        cur += func_80004cfc(D_8012bec0[i], cur, 0, &D_800b9ecc);
    }
    return cur;
}
