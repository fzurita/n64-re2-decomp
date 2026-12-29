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

extern s32 D_800e9028;
s32 func_8006faf4(void *arg0) {
    u8 *temp_a1;
    u8 *temp_v0;
    s32 a, b, c;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x154)));
    temp_a1 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 **)(temp_v0 + 0x70)) = &D_800e9028;
    (*(s32 *)(temp_v0 + 0x28)) = (*(s32 *)(temp_v0 + 0x58));
    (*(s32 *)(temp_v0 + 0x2C)) = (*(s32 *)(temp_v0 + 0x5C));
    (*(s32 *)(temp_v0 + 0x30)) = (*(s32 *)(temp_v0 + 0x60));
    a = (*(s16 *)(temp_a1 + 2));
    b = (*(s16 *)(temp_a1 + 4));
    c = (*(s16 *)(temp_a1 + 6));
    (*(s16 *)(temp_v0 + 0x64)) = a;
    (*(s16 *)(temp_v0 + 0x66)) = b;
    (*(s16 *)(temp_v0 + 0x68)) = c;
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_a1 + 8;
    return 1;
}
