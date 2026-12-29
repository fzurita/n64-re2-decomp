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
    u8 pad0[0x19CD0];
    s32 f19cd0;
} S80d64Glob;

extern S80d64Glob D_800c76b0;
extern s32 D_8011b54c[3];

s32 func_80080d64(s32 arg0, s32 arg1) {
    s32 found_cur = 0;
    s32 other = 0;
    s32 i = 0;
    s32 cnt;

    for (cnt = 2; cnt != -1; cnt--) {
        s32 v = D_8011b54c[i];
        if (v == 0) {
            i++;
            continue;
        }
        if (D_800c76b0.f19cd0 == v) {
            i++;
            found_cur = 1;
            continue;
        }
        if (arg1 != v) {
            other = v;
        }
        i++;
    }
    if (other != 0) {
        return other;
    }
    if (found_cur != 0) {
        return D_800c76b0.f19cd0;
    }
    return 0;
}
