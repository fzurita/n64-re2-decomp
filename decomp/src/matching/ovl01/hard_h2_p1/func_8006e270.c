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
    u8 pad0[2];
    s8 f02;
    u8 pad3;
    u8 f04[4];
    u8 f08[4];
    u8 f0c[4][4];
    u8 *f1c;
    u8 pad20[0x40];
    u8 *f60[4][4];
} Arg6e270;

extern s16 D_800e8c78[];

s32 func_8006e270(Arg6e270 *arg0) {
    s32 idx;
    u8 *p;
    u32 off;
    u32 var;
    s8 depth;
    s32 val;
    s32 target;

    idx = arg0->f02;
    p = arg0->f1c;
    off = *(u16 *)(p + 2);
    var = p[1];
    p += 4;
    depth = ++arg0->f08[idx];
    arg0->f60[idx][depth] = p + off;
    arg0->f0c[idx][depth] = arg0->f04[idx];
    val = D_800e8c78[var];
    while (1) {
        if (*p == 21) {
            p += 2;
            break;
        }
        if (*p == 22) {
            arg0->f08[idx]--;
            p += 2;
            break;
        }
        off = *(u16 *)(p + 2);
        target = *(s16 *)(p + 4);
        p += 6;
        if (val == target) {
            break;
        }
        p += off;
    }
    arg0->f1c = p;
    return 1;
}
