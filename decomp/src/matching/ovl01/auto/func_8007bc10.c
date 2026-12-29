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

extern s32 func_8007bc9c();
extern s32 func_8007efe8();
s32 func_8007bc10(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    if ((*(u16 *)((s8 *)(arg0) + (0xE))) & 0x8000) {
        temp_v1 = ((*(u8 *)((s8 *)(arg0) + (0x2BF))) + 1) & 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = temp_v1;
        if (temp_v1 >= 0x3DU) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = (u8) (temp_v1 | 0x80);
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    }
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2C6)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2C6))) = (u8) (temp_v0 - 1);
    }
    temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (8)));
    if ((temp_v1_2 == 0x45) || (temp_v1_2 == 0x4F)) {
        return func_8007efe8(arg0, arg1, arg2);
    }
    return func_8007bc9c(arg0, arg1, arg2);
}
