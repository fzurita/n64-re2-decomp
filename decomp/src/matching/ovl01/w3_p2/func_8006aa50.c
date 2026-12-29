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

s32 func_8006aa50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    switch (var_a0) {
    case 0:
        *arg6 = arg2 + arg4;
        break;
    case 1:
        *arg7 = arg3;
        break;
    case 2:
        *arg6 = arg2;
        break;
    case 3:
        *arg7 = arg3 + arg5;
        break;
    }
}
