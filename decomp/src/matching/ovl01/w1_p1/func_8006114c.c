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

extern s32 func_80040bb4();
s32 func_8006114c(s32 arg0, s32 arg1, u8 *arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s7;
    u32 temp_v1;
    u32 var_s4;
    u8 *var_s1;
    void *temp_a0;

    var_s4 = 0x7FFFFFFF;
    if ((u8) (*(u8 *)((s8 *)(arg0) + (8))) < 0x10U) {
        return 0;
    }
    var_s3 = 4;
    var_s1 = &arg2[((*(u8 *)((s8 *)(arg0) + (8))) * 8) - 0x80];
    var_s2 = 0;
    do {
        temp_a0 = (void *)(*(s32 *)((s8 *)(arg0) + (0x234)) + (*var_s1 * 0x178));
        var_s0 = (*(s32 *)((s8 *)(temp_a0) + (0x50))) - (*(s32 *)((s8 *)(arg1) + (0x18)));
        if (var_s0 < 0) {
            var_s0 = -var_s0;
        }
        temp_v0 = (*(s32 *)((s8 *)(temp_a0) + (0x4C))) - (*(s32 *)((s8 *)(arg1) + (0x14)));
        temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x54))) - (*(s32 *)((s8 *)(arg1) + (0x1C)));
        temp_v1 = var_s0 + func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
        if (temp_v1 < var_s4) {
            var_s4 = temp_v1;
            var_s7 = *var_s1 | (var_s2 << 0x10);
        }
        var_s1 += 2;
        var_s3 -= 1;
        var_s2 += 1;
    } while (var_s3 != 0);
    return var_s7;
}
