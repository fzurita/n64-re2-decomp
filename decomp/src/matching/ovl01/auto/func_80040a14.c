/* @rodata_f32 0x39800000=D_800b87e0 0x4422f983=D_800b87e4 */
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

extern f32 func_800482e0(f32);
s32 func_80040a14(s32 arg0) {
    return (s32) (func_800482e0((f32) arg0 * 0.00024414062f) * 651.8986f);
}
