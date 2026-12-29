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

void func_80037310(void *arg0, void *arg1, void *arg2) {
    void *var_a1;

    var_a1 = arg1;
    (*(u16 *)(arg2)) = (u16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    (*(u16 *)((s8 *)(arg2) + (2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(u16 *)((s8 *)(arg2) + (4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x68)));
    do {
        (*(u16 *)(arg2)) = (u16) ((*(u16 *)(arg2)) + (*(u16 *)((s8 *)(var_a1) + (0x58))));
        (*(u16 *)((s8 *)(arg2) + (2))) = (u16) ((*(u16 *)((s8 *)(arg2) + (2))) + (*(u16 *)((s8 *)(var_a1) + (0x5A))));
        (*(u16 *)((s8 *)(arg2) + (4))) = (u16) ((*(u16 *)((s8 *)(arg2) + (4))) + (*(u16 *)((s8 *)(var_a1) + (0x5C))));
        if (var_a1 == (*(s32 *)((s8 *)(arg0) + (0x234)))) {
            break;
        }
        var_a1 = (*(s32 **)((s8 *)(var_a1) + (0x12C)));
    } while (1);
}
