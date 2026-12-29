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

extern s32 func_8000cd40();
extern s32 func_8008af80();
s32 func_8008b048(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s0;

    var_s0 = arg0;
    temp_s1 = func_8000cd40(1);
    if (var_s0 == 0) {
        var_s0 = 1;
    }
    temp_s0 = func_8008af80(var_s0);
    func_8000cd40(temp_s1);
    return temp_s0;
}
