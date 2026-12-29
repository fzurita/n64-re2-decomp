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

s32 func_80071ce8(void *arg0) {
    s32 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    temp_v1 = (*(s32 *)((s8 *)(temp_a1) + (4)));
    if (temp_v1 == 0x04140000) {
        (*(s32 *)((s8 *)(temp_a1) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x170)));
    } else {
        (*(s32 *)((s8 *)(arg0) + (0x170))) = temp_v1;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (4))) = 0x04140000;
    }
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}
