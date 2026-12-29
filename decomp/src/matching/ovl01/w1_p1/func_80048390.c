/* @rodata_f32 0x41a00000=D_800b89bc 0x3f800000=D_800b89c0 0xbf800000=D_800b89c4 */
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

extern f32 func_80048294();
extern s32 D_800f57ec;
f32 func_80048390(f32 arg0) {
    f32 var_f0;
    f32 var_f2;
    s32 temp_f6;

    temp_f6 = (s32) (arg0 * 20.0f);
    var_f0 = (f32) temp_f6;
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    temp_f6 = (s32) var_f0;
    if (temp_f6 >= 0x191) {
        return func_80048294();
    }
    var_f2 = 1.0f;
    if (arg0 < 0.0f) {
        var_f2 = -1.0f;
    }
    return var_f2 * (*(f32 *) &((&D_800f57ec)[temp_f6]));
}
