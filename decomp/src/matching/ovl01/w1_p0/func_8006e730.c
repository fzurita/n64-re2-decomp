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

extern s16 D_800e8c78[];
s32 func_8006e730(void *arg0) {
    u8 *temp_v0;
    u32 idx;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    val = *(s16 *)(temp_v0 + 2);
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 4;
    D_800e8c78[idx] = val;
    return 1;
}
