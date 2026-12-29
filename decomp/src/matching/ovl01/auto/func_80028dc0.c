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

extern s32 func_80004cfc();
extern s32 D_800b6b30;
s32 func_80028dc0(void *arg0) {
    s32 var_a0;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    var_a0 = func_80004cfc((*(s32 *)((s8 *)(temp_s0) + (0x1C))), (*(s32 **)((s8 *)(temp_s0) + (0x20))), 0, &D_800b6b30);
    if (var_a0 == 0) {
        if ((*(s32 *)((s8 *)(temp_s0) + (0x24))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x24;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6A;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
        var_a0 = 2;
        (*(u8 *)((*(s32 **)((s8 *)(temp_s0) + (0x20))))) = 0xFF;
        (*(u8 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x20)))) + (1))) = 0xD9;
    }
    (*(s32 *)((s8 *)(temp_s0) + (4))) = var_a0;
    (*(s32 *)((s8 *)(temp_s0) + (0x24))) = 0;
    (*(s32 **)(temp_s0)) = (void *) (*(s32 **)((s8 *)(temp_s0) + (0x20)));
    return 1;
}
