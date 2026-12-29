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
extern u8 D_800f0000[];
extern u8 D_800f0100[];
f32 func_80047fe4(f32 arg0) {
    s32 tmp;
    s32 bits;
    s32 exp;
    if (arg0 <= 0.0f) {
        return 0.0f;
    }
    bits = *(s32 *)&arg0;
    tmp = bits;
    exp = ((bits + 0x3F800000) >> 1) & 0x7F800000;
    if (bits & 0x800000) {
        tmp = exp | (D_800f0000[(bits >> 15) & 0xFF] << 15);
    } else {
        tmp = exp | (D_800f0100[(bits >> 15) & 0xFF] << 15);
    }
    return *(f32 *)&tmp;
}