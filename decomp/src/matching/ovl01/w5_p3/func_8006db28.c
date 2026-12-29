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
    u8 pad0[1];
    s8 f1;
    s8 f2;
    u8 pad1[1];
    s8 f4[0x1C - 4];
    s32 f1c;
    u8 pad2[0xC0 - 0x20];
    u8 fc0[0x140 - 0xC0];
    void *f140;
    s32 f144[8];
} S6db28;

s32 func_8006db28(S6db28 *arg0) {
    s32 idx = arg0->f2;

    if (idx != 0) {
        s32 x;
        u8 *p;
        idx -= 1;
        x = arg0->f144[idx];
        p = &arg0->fc0[idx * 0x20] + (arg0->f4[idx] * 4 + 4);
        arg0->f2 = idx;
        arg0->f1c = x;
        arg0->f140 = p;
        return 1;
    }
    arg0->f1 = 0;
    return 2;
}
