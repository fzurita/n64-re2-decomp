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

extern s32 func_8004f54c();
void func_8004f4e4(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v0;
    s32 var_v1;
    void *temp_t0;

    temp_t0 = (unsigned char *)(arg0) + 0x120;
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x30)));
    temp_v0 = (*(s32 *)((s8 *)(arg1) + (8))) - (*(s16 *)((s8 *)(temp_t0) + (0x12)));
    if (arg2 >= 0) {
        var_v1 = temp_v0 - arg3;
    } else {
        var_v1 = temp_v0 + arg3;
    }
    (*(s32 *)((s8 *)(arg0) + (0x30))) = var_v1;
    (*(s32 *)((s8 *)(temp_t0) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_t0) + (8))) + (var_v1 - temp_a0));
    (*(s32 *)((s8 *)(arg0) + (0x280))) = func_8004f54c(arg0, temp_t0);
}
