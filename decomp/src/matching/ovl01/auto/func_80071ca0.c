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

s32 func_80071ca0(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x154)));
    (*(s32 *)((s8 *)(temp_a1) + (4))) = 0x01000000;
    if ((u8) (*(u8 *)((s8 *)(temp_a1) + (8))) < 0x10U) {
        (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xFFF);
    }
    (*(s8 *)((s8 *)(temp_a1) + (0x25C))) = 0;
    (*(u16 *)((s8 *)(temp_a1) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(temp_a1) + (0x1AA))) & 0xAFFF);
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}
