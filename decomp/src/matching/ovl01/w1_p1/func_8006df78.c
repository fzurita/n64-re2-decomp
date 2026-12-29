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

s32 func_8006df78(void *arg0) {
    s8 temp_a1;
    s8 temp_a3;
    u16 temp_v1;
    void *temp_a2;
    void *temp_v0;

    temp_a1 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a2 = (unsigned char *)(arg0) + temp_a1;
    temp_a3 = (*(s8 *)((s8 *)(temp_a2) + (8)));
    temp_v0 = (unsigned char *)(arg0) + ((temp_a3 * 2) + (temp_a1 * 8));
    temp_v1 = (*(u16 *)((s8 *)(temp_v0) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v0) + (0xA0))) = temp_v1;
    if ((temp_v1 << 0x10) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) (*(s32 *)((s8 *)(((unsigned char *)(arg0) + ((temp_a1 * 0x10) + (temp_a3 * 4)))) + (0x20)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 2);
        (*(s8 *)((s8 *)(temp_a2) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a2) + (8))) - 1);
    }
    return 1;
}
