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

u32 func_80028b1c(void *arg0, s32 arg1, u32 arg2) {
    u32 temp_lo;
    u32 temp_v1;
    void *temp_v0;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCC) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    temp_v1 = (*(u32 *)((s8 *)(arg0) + (0x78)));
    if (temp_v1 >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
        return 0U;
    }
    temp_v0 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v0 != NULL) {
        (*(u32 *)((s8 *)(temp_v0) + (4))) = temp_v1;
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(void *))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    temp_lo = (*(s32 *)((s8 *)(arg0) + (0x108))) * (*(s32 *)((s8 *)(arg0) + (0x10C)));
    if (arg2 < temp_lo) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x10;
        (*(s32 (**)())((*(s32 **)(arg0))))(arg0);
    }
    if ((*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x16C)))) + (4)))(arg0, arg1) == 0) {
        return 0U;
    }
    (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + temp_lo);
    return temp_lo;
}
