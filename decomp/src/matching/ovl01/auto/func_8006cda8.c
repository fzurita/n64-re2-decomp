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

extern s32 func_8006cc58();
extern s32 func_8006cccc();
void func_8006cda8(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        func_8006cc58(arg0, arg1);
    }
    if (arg2 != 0) {
        func_8006cccc(arg0, arg2);
    }
}
