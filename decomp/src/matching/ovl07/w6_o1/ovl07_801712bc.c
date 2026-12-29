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

void ovl07_801712bc(u16 **arg0, u8 **arg1) {
    u16 *dst = *arg0;
    u8 *src = *arg1;
    u32 i;
    u32 j;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = ((src[i] >> j) & 1) ? 0xFFFF : 1;
        }
    }
    src += 40;
    *arg1 = src;
    *arg0 = dst;
}
