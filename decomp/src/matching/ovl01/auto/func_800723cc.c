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

extern void func_80077a80();
s32 func_800723cc(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    func_80077a80(((*(u16 *)((s8 *)(temp_v0) + (2))) << 0x10) | (*(u16 *)((s8 *)(temp_v0) + (4))) | (*(u16 *)((s8 *)(temp_v0) + (6))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 8);
    return 1;
}
