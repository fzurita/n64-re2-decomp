/* @rodata_f32 0x3f800000=D_800b89a0,D_800b89a8 0xbfc90fdb=D_800b89a4 0x3fc90fdb=D_800b89ac */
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

f32 func_80048294(f32 arg0) {
    if (arg0 > 0.0f) {
        return 1.5707964f - (1.0f / arg0);
    }
    return -1.5707964f - (1.0f / arg0);
}
