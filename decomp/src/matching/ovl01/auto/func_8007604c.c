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

extern s32 func_80004f98();
extern s32 func_800b2138();
void func_8007604c(u8 arg0) {
    s32 var_a0;

    if (arg0) {
        func_800b2138(1);
        var_a0 = 0;
    } else {
        func_800b2138(0);
        var_a0 = 1;
    }
    func_80004f98(var_a0);
}
