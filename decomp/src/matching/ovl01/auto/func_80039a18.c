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

extern s32 func_8003994c();
void func_80039a18(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    u16 *var_a0;
    u16 *var_a1;
    u32 var_a2;

    var_a2 = arg2 >> 1;
    temp_v0 = var_a2 * 2;
    var_a0 = arg0 + temp_v0;
    var_a1 = arg1 + temp_v0;
    if ((arg4 == 0) || (arg4 == 8) || (arg4 == 9) || (arg4 == 0x1F) || (arg4 == 0x26)) {
        func_8003994c(var_a0, var_a1, var_a2);
        return;
    }
    if (var_a2 != 0) {
        do {
            var_a1 -= 1;
            var_a0 -= 1;
            var_a2 -= 1;
            *var_a0 = *var_a1;
        } while (var_a2 != 0);
    }
}
