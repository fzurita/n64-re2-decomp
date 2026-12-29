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

void func_8007a360(void *arg0) {
    void *temp_a0;
    void *temp_a1;
    void *temp_v1;

    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1608))) = 0;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x800) {
        temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        temp_a0 = (unsigned char *)(temp_a1) + 0x1608;
        temp_v1 = (unsigned char *)(temp_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(temp_a1) + (0x1608))) = 0;
        (*(s32 *)((s8 *)(temp_a1) + (0x1028))) = 1;
    }
}
