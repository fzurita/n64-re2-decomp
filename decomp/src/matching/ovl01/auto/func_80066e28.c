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

extern s32 func_80067028();
void func_80066e28(void *arg0, s32 arg1, void *arg2) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a2;
    s32 var_a3;
    u16 temp_a0;

    temp_v1 = (*(s16 *)(arg2));
    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x12C)));
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x120)));
    var_a2 = (((*(u16 *)((s8 *)(arg2) + (4))) + temp_v1 + temp_a0) - temp_a1) + 1;
    temp_v1_2 = ((temp_v1 - temp_a0) - temp_a1) - 1;
    if (-temp_v1_2 < var_a2) {
        var_a2 = temp_v1_2;
    }
    temp_v1_3 = (*(s16 *)((s8 *)(arg2) + (2)));
    temp_a0_2 = (*(s32 *)((s8 *)(arg0) + (0x128)));
    var_a3 = (((*(u16 *)((s8 *)(arg2) + (6))) + temp_v1_3 + arg1) - temp_a0_2) + 1;
    temp_v1_4 = ((temp_v1_3 - arg1) - temp_a0_2) - 1;
    if (-temp_v1_4 < var_a3) {
        var_a3 = temp_v1_4;
    }
    func_80067028(arg0, (unsigned char *)(arg0) + 0x1B4, var_a2, var_a3);
}
