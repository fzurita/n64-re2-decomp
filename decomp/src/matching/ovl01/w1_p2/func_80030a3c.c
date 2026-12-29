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

extern s32 func_800307c8();
s32 func_80030a3c(void **arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 var_v0;
    u32 temp_a0;

    if ((arg2 >= (u32) (*(u32 *)((s8 *)(arg1) + (4)))) || ((*(s32 *)(arg1)) == 0)) {
        (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0xF;
        (*(s32 (**)(void **))(*arg0))(arg0);
    }
    temp_a0 = (*(u32 *)((s8 *)(arg1) + (0x18)));
    if ((arg2 < temp_a0) || ((u32) (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) > (u32) (temp_a0 + (*(s32 *)((s8 *)(arg1) + (0x10)))))) {
        if ((*(s32 *)((s8 *)(arg1) + (0x20))) == 0) {
            (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x3D;
            (*(s32 (**)(void **))(*arg0))(arg0);
        }
        if ((*(s32 *)((s8 *)(arg1) + (0x1C))) != 0) {
            func_800307c8(arg0, arg1, 1);
            (*(s32 *)((s8 *)(arg1) + (0x1C))) = 0;
        }
        if ((u32) (*(u32 *)((s8 *)(arg1) + (0x18))) < arg2) {
            (*(u32 *)((s8 *)(arg1) + (0x18))) = arg2;
        } else {
            var_v0 = (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) - (*(s32 *)((s8 *)(arg1) + (0x10)));
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            (*(u32 *)((s8 *)(arg1) + (0x18))) = (u32) var_v0;
        }
        if (arg3 == 0) {
            func_800307c8(arg0, arg1, 0);
            goto block_16;
        }
        goto block_17;
    }
block_16:
    if (arg3 != 0) {
block_17:
        (*(s32 *)((s8 *)(arg1) + (0x1C))) = 1;
    }
    return (*(s32 *)(arg1)) + ((arg2 - (*(u32 *)((s8 *)(arg1) + (0x18)))) * 4);
}
