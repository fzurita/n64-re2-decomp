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
extern s32 D_800e1158;
s32 ovl22_80161e10(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    s32 *p58 = &D_800e1158;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = (void *)((arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))));
    temp_v0 = p58[0] - (*(s32 *)((s8 *)(temp_s0) + (0x4C)));
    temp_v0_2 = p58[2] - (*(s32 *)((s8 *)(temp_s0) + (0x54)));
    temp_v0_3 = func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
    (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x4E)));
    (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x56)));
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
    if (temp_v1 >= (u32) (arg2 & 0xFFFF)) {
        if (((u32) (arg3 & 0xFFFF) >= temp_v1) && ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0)) {
            if (arg4 >= (u32) temp_v0_3) {
                (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 1;
                return 1;
            }
            goto block_5;
        }
        return 0;
    }
block_5:
    return 0;
}
