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

extern s32 func_80066288();
s32 ovl30_8016710c(s32 arg0, s32 arg1) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x11)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg1) + (0x11))) = 1U;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg1) + (0x12))) + 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0;
        if ((u32) temp_v0 >= 9U) {
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 2U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 8U;
        }
        break;
    case 2:
        temp_v0_2 = (*(u8 *)((s8 *)(arg1) + (0x12))) - 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0_2;
        if (!temp_v0_2) {
            (*(s8 *)((s8 *)(arg1) + (0x10))) = 0;
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 0U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        }
        break;
    }
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1028;
    (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0xC))) = (s16) ((*(u8 *)((s8 *)(arg1) + (0x12))) << 9);
    return func_80066288(arg0, (s32) temp_a1);
}
