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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Mat32;
void func_8004a23c(Mat32 *arg0, Mat32 *arg1, u8 arg2, s16 arg3) {
    *arg1 = *arg0;
    if (arg2 == 1) {
        arg1->f4 = arg0->f4 + (arg3 - arg0->f4) * 2;
        arg1->f10 = arg0->f10 + (arg3 - arg0->f10) * 2;
    } else if (arg2 == 0) {
        arg1->fC = arg0->fC + (arg3 - arg0->fC) * 2;
        arg1->f18 = arg0->f18 + (arg3 - arg0->f18) * 2;
    } else {
        arg1->f8 = arg0->f8 + (arg3 - arg0->f8) * 2;
        arg1->f14 = arg0->f14 + (arg3 - arg0->f14) * 2;
    }
}
