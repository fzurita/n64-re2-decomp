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

void func_80028350(void *arg0) {
    s32 var_a1;
    s32 var_s0;
    s32 var_v1;

    var_s0 = 1;
    do { var_a1 = 1; } while (0);
    do {
        var_s0 -= 1;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x24)))(arg0, var_a1);
        var_a1 = var_s0;
    } while (var_s0 > 0);
    var_v1 = 0x64;
    if ((*(s32 *)((s8 *)(arg0) + (0xC))) != 0) {
        var_v1 = 0xC8;
    }
    (*(s32 *)((s8 *)(arg0) + (0x10))) = var_v1;
}
