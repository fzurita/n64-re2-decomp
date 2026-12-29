/* @rodata_f32 0x40490fdb=D_800b89d4,D_800b89d8,D_800b89dc */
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

extern f32 func_80048390(f32);
f32 func_800484dc(f32 arg0, f32 arg1) {
    f32 var_f2;

    if (arg0 == 0.0f) {
        if (arg1 > 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    var_f2 = func_80048390(arg0 / arg1);
    if (arg1 < 0.0f) {
        if (arg0 < 0.0f) {
            var_f2 -= 3.1415927f;
        } else {
            var_f2 += 3.1415927f;
        }
    }
    return var_f2;
}
