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

s32 ovl17_801645e8(void *arg0) {
    s16 var_v1;

    var_v1 = (*(s16 *)((s8 *)(arg0) + (0x2C2)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        var_v1 = -var_v1;
    }
    return (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) + (var_v1 - (var_v1 >> 2))) & 0xFFF;
}
