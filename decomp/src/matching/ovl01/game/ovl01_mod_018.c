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

extern s32 func_8002904c();
void func_80028fd0(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x16C)));
    (*(s32 *)((s8 *)(temp_s0) + (8))) = 0;
    (*(s32 *)((s8 *)(temp_s0) + (0xC))) = 0;
    if (arg1 == 0) {
        if ((*(s32 *)((s8 *)(temp_s0) + (0x38))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
            (*(s32 (**)())((*(s32 **)(arg0))))();
        }
        (*(s32 **)((s8 *)(temp_s0) + (4))) = &func_8002904c;
        return;
    }
    (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
    (*(s32 (**)())((*(s32 **)(arg0))))();
}
