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

extern s32 D_800eec30[];

s32 func_80040968(s32 arg0) {
    arg0 &= 0xFFF;
    if (arg0 < 0x400) {
        return D_800eec30[0x400 - (arg0 & 0x3FF)];
    } else if (arg0 < 0x800) {
        return D_800eec30[arg0 & 0x3FF];
    } else if (arg0 < 0xC00) {
        return -D_800eec30[0x400 - (arg0 & 0x3FF)];
    } else {
        return -D_800eec30[arg0 & 0x3FF];
    }
}
