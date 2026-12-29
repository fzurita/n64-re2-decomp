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

void ovl02_8018277c(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < arg3; i++) {
        arg1[0] = arg0[0];
        arg1[1] = arg0[1];
        arg1[2] = arg0[2];
        arg1[3] = arg0[3];
        arg1[4] = arg0[4];
        arg1[5] = arg0[5];
        arg1[6] = arg0[6];
        arg1[7] = arg0[7];
        arg0 += arg2;
        arg1 += arg2;
    }
}
