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

extern s32 func_80032d14();
void ovl22_80162ac8(void *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 var_s1;
    s32 temp_a0_2;
    u16 temp_a0;
    u16 temp_a1;
    u16 var_v1;
    s32 s;

    var_s1 = arg3;
    temp_a0 = (func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), arg1, arg2) + 0x800) & 0xFFF;
    s = arg3;
    var_v1 = temp_a0;
    if (s & 0x8000) {
        var_s1 = -s;
        var_v1 = (temp_a0 + 0x800) & 0xFFF;
    }
    temp_a1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a0_2 = (u16)(var_s1 + (var_v1 - temp_a1)) & 0xFFF;
    if (temp_a0_2 < (var_s1 * 2)) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) = var_v1;
    } else {
        u16 v = temp_a1 - var_s1;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = v;
        if ((u32) temp_a0_2 <= 0x800U) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = v + (var_s1 << 1);
        }
    }
}
