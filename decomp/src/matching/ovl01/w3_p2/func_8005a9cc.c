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

void func_8005a9cc(void *arg0) {
    u8 *temp_v1;
    u8 *var_a1;
    u8 *p1028;

    temp_v1 = *(u8 **)((s8 *)(arg0) + (0x234));
    var_a1 = temp_v1 + 0x1780;
    p1028 = temp_v1 + 0x1028;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        var_a1 = temp_v1 + 0x1D60;
    }
    (*(u8 **)(var_a1 + 0x64)) = temp_v1 + 0x1060;
    (*(s32 *)(var_a1)) = 0;
    (*(u8 **)(var_a1 + 0x12C)) = p1028;
    (*(s32 *)(var_a1 + 0x1C)) = 0;
    (*(s32 *)(var_a1 + 0x20)) = 0x96;
    (*(s32 *)(var_a1 + 0x24)) = 0;
    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x10) {
        (*(s32 *)(var_a1 + 0x20)) = 0x190;
        (*(s32 *)(var_a1 + 0x1C)) = -0xC8;
    }
}
