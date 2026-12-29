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

s32 func_8006dc74(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg0) + (0x140))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x140))) - 4);
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_v1) + (*(u16 *)((s8 *)(temp_v1) + (2))));
    temp_a0 = (unsigned char *)(arg0) + (*(s8 *)((s8 *)(arg0) + (2)));
    (*(u8 *)((s8 *)(temp_a0) + (4))) = (u8) ((*(u8 *)((s8 *)(temp_a0) + (4))) - 1);
    return 1;
}
