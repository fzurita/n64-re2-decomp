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

extern s32 func_800844cc();
s32 func_8006fc5c(s32 arg0) {
    s8 temp_a1;
    u16 temp_a0_2;
    void *temp_a0;
    void *temp_s0;

    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a1 = (*(s8 *)((s8 *)(temp_a0) + (3)));
    temp_a0_2 = (*(u16 *)((s8 *)(temp_a0) + (4)));
    temp_s0 = (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(s8 *)((s8 *)(temp_a0) + (2))) * 0x178);
    switch (temp_a1) {
    case 2:
        (*(u16 *)((s8 *)(temp_s0) + (2))) = temp_a0_2;
        break;
    case 3:
        (*(u16 *)(temp_s0)) = temp_a0_2;
        break;
    case 0:
        (*(u16 *)((s8 *)(temp_s0) + (0x60))) = temp_a0_2;
        (*(s16 *)((s8 *)(temp_s0) + (0xCC))) = func_800844cc((s16) temp_a0_2);
        break;
    case 1:
        (*(s8 *)((s8 *)(temp_s0) + (0x62))) = (s8) temp_a0_2;
        (*(s8 *)((s8 *)(temp_s0) + (0xCE))) = (s8) temp_a0_2;
        break;
    case 4:
        (*(u16 *)((s8 *)(temp_s0) + (0x58))) = temp_a0_2;
        break;
    case 5:
        (*(u16 *)((s8 *)(temp_s0) + (0x5A))) = temp_a0_2;
        break;
    case 6:
        (*(u16 *)((s8 *)(temp_s0) + (0x5C))) = temp_a0_2;
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 6);
    return 1;
}
