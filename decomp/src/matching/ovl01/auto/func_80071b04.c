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

s32 func_80071b04(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (((*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + (1))) << 0x10) | 0x04000000);
    (*(s16 *)((s8 *)(temp_a1) + (0x270))) = 0;
    (*(s16 *)((s8 *)(temp_a1) + (0x272))) = 0;
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 2);
    return 1;
}
