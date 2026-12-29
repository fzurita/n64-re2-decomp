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

extern u16 func_800844cc(s32);
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x10];
    u8 *f18;
} Dst_47bf8;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect_47bf8;
void func_80047bf8(Dst_47bf8 *arg0, Rect_47bf8 *arg1, s16 *arg2) {
    s16 *dst;
    s32 y;
    s32 x;
    dst = (s16 *)(arg0->f18 + arg0->f4 * arg1->y * 2 + arg1->x);
    for (y = 0; y < arg1->h; y++) {
        for (x = 0; x < arg1->w; x += 2) {
            *dst++ = func_800844cc(*arg2++);
        }
        dst = (s16 *)((u8 *)dst + (arg0->f4 - arg1->w));
    }
}
