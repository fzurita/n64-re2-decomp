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

void func_8002fc00(s32 arg0, s8 arg1, s32 arg2) {
    s32 var_v1;
    s8 *temp_v0;

    var_v1 = arg2 - 1;
    if (arg2 != 0) {
        do {
            temp_v0 = arg0 + var_v1;
            var_v1 -= 1;
            *temp_v0 = arg1;
        } while (var_v1 != -1);
    }
}
