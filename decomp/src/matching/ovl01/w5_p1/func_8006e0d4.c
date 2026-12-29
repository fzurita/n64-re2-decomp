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
    s8 f08[4];
    u8 f0c[4][4];
    u8 *f1c;
    u8 *f20[4][4];
    u8 *f60[4][4];
} S6e0d4;

s32 func_8006e0d4(S6e0d4 *arg0) {
    u8 *p = arg0->f1c;
    s8 idx = arg0->f02;
    s8 cnt = ++arg0->f08[idx];
    s32 off = *(s16 *)(p + 2);
    p += 4;
    arg0->f1c = p;
    arg0->f20[idx][cnt] = p;
    arg0->f60[idx][cnt] = p + off;
    arg0->f0c[idx][cnt] = arg0->f04[idx];
    return 1;
}
