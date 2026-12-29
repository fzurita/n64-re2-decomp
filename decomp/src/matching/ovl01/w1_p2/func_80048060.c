/* @rodata_f32 0x3f000000=D_800b8964 0x3fc00000=D_800b8968 */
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

extern u8 D_800f0200[];
f32 func_80048060(f32 arg0) {
    s32 sp0;
    f32 temp_f0;
    f32 temp_f12;

    temp_f12 = arg0 * 0.5f;
    sp0 = (((u32) (0x17C - (((*(u32 *) &(arg0)) >> 0x17) & 0xFF)) >> 1) << 0x17) | (D_800f0200[((*(u32 *) &(arg0)) >> 0x10) & 0xFF] << 0xF);
    if (temp_f12 == 0.0f) {
        sp0 = 0;
    }
    temp_f0 = (*(f32 *) &(sp0)) * (1.5f - ((*(f32 *) &(sp0)) * (*(f32 *) &(sp0)) * temp_f12));
    return (1.5f - (temp_f0 * temp_f0 * temp_f12)) * temp_f0;
}
