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

s32 func_8006dd28(void *arg0) {
    s8 temp_v0;
    u16 temp_v0_2;
    void *temp_a1;
    void *temp_v1;

    temp_v0 = (*(s8 *)((s8 *)(arg0) + (2)));
    temp_a1 = (unsigned char *)(arg0) + temp_v0;
    temp_v1 = (unsigned char *)(arg0) + (((*(s8 *)((s8 *)(temp_a1) + (8))) * 2) + (temp_v0 * 8));
    temp_v0_2 = (*(u16 *)((s8 *)(temp_v1) + (0xA0))) - 1;
    (*(u16 *)((s8 *)(temp_v1) + (0xA0))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 3);
        (*(s8 *)((s8 *)(temp_a1) + (8))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a1) + (8))) - 1);
    }
    return 2;
}
