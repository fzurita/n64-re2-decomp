/* @rodata_f32 0x39800000=D_800b8800 0x45800000=D_800b8804 */
/* @rodata_f64 0x41f0000000000000=D_800b87f8 */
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

extern f32 func_80048060(f32);
s32 func_80040c04(s32 arg0) {
    f32 temp_f20;
    f64 var_f2;

    var_f2 = (f64) arg0;
    if (arg0 < 0) {
        var_f2 += 4294967296.0;
    }
    temp_f20 = (f32) var_f2 * 0.00024414062f;
    return (s32) (temp_f20 * func_80048060(temp_f20) * 4096.0f);
}
