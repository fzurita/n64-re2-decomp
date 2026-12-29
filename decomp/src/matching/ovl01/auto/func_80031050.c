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

extern s32 func_80030fd0();
s32 func_80031050(s32 arg0) {
    s32 temp_s0;
    s32 var_s0;

    temp_s0 = func_80030fd0() << 8;
    do { var_s0 = (temp_s0 + func_80030fd0(arg0)) - 3; } while (0);
    if (var_s0 >= 0) {
        do {
            func_80030fd0(arg0);
            var_s0 -= 1;
        } while (var_s0 >= 0);
    }
    return 1;
}
