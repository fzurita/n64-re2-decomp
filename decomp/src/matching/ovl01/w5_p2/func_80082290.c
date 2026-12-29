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

extern s32 func_80082388(u8 *);
extern u8 *func_8008b0ec(s32);

u8 *func_80082290(u8 *arg0) {
    s32 len;
    u8 *dst;
    s32 i;

    if (arg0 == NULL) {
        return NULL;
    }
    len = func_80082388(arg0);
    dst = func_8008b0ec(len + 1);
    for (i = 0; i <= len; i++) {
        dst[i] = arg0[i];
    }
    return dst;
}
