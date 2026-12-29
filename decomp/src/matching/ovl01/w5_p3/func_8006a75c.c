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
} S6a75c;

extern void func_8008383c(s32, s32, S6a75c *, S6a75c *);
extern S6a75c D_800b9328;

s32 func_8006a75c(s32 arg0) {
    S6a75c sp10 = D_800b9328;
    s32 res = 0;
    s32 v;

    func_8008383c(0, arg0, &sp10, &sp10);
    v = sp10.f0;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 1;
    }
    v = sp10.f4;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 2;
    }
    return res;
}
