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

extern s32 func_80039020();
extern s32 func_800717a0();
s32 func_80071744(void *arg0) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    func_80039020((*(u8 *)((s8 *)(temp_s0) + (1))), (*(u8 *)((s8 *)(temp_s0) + (2))), (*(u8 *)((s8 *)(temp_s0) + (3))), func_800717a0((*(s8 *)((s8 *)(temp_s0) + (4))), (*(s8 *)((s8 *)(temp_s0) + (5)))));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_s0) + 6);
    return 1;
}
