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

void func_8007a5ec(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    temp_v1 = (unsigned char *)(temp_a0) + 0x1608;
    (*(s32 *)((s8 *)(temp_v1) + (0x1C))) = -0x28;
    (*(s32 *)((s8 *)(temp_v1) + (0x20))) = -0x170;
    (*(s32 *)((s8 *)(temp_v1) + (0x24))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x5A))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (0x1608))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x1608))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x194))) = -0x30;
    (*(s32 *)((s8 *)(temp_v1) + (0x198))) = -0x20;
    (*(s32 *)((s8 *)(temp_v1) + (0x30C))) = -0x5B;
    (*(s32 *)((s8 *)(temp_v1) + (0x310))) = 0x61;
    (*(s32 *)((s8 *)(temp_v1) + (0x484))) = -1;
    (*(s32 *)((s8 *)(temp_v1) + (0x488))) = 0x7F;
    (*(s32 *)((s8 *)(temp_v1) + (0x19C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2A8))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x2AA))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x1D2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x314))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x420))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x422))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x34A))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x48C))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x598))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x59A))) = 0;
    (*(s16 *)((s8 *)(temp_v1) + (0x4C2))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x178))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x178))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x2F0))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x2F0))) | 0x41);
    (*(s32 *)((s8 *)(temp_v1) + (0x468))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x468))) | 0x41);
}
