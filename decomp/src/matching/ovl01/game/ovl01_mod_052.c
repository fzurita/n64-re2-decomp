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

extern s32 func_8002c9c0();
s32 func_8002cf20(void *arg0) {
    s32 var_v0;
    void *temp_a0;

    if (((*(s32 *)((s8 *)(arg0) + (0x160))) != 0) || (var_v0 = 0, (func_8002c9c0() != 0))) {
        if ((*(s32 *)((s8 *)(arg0) + (0x160))) != ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x58))) + 0xD0)) {
            if ((*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x14)))) + (0x14)))(arg0) == 0) {
                return 0;
            }
            goto block_6;
        }
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x5A;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x58)));
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, 2);
        (*(s32 *)((s8 *)(arg0) + (0x160))) = 0;
block_6:
        temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x174)));
        var_v0 = 1;
        (*(s32 *)((s8 *)(temp_a0) + (0x58))) = (s32) (((*(s32 *)((s8 *)(temp_a0) + (0x58))) + 1) & 7);
        return var_v0;
    }
    return var_v0;
}
