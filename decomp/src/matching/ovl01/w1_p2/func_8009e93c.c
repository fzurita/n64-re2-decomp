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

extern s16 D_800e9184;
void func_8009e93c(s32 arg0, s16 arg1, s32 arg2, void *arg3) {
    void *temp_v1;

    temp_v1 = (s16 *)((unsigned char *)&D_800e9184 + (arg0 * 0x2C));
    (*(s16 *)(temp_v1)) = arg1;
    (*(s32 *)((s8 *)(temp_v1) + (0x10))) = (s32) (arg2 | ((*(u8 *)((s8 *)(temp_v1) + (0x13))) << 0x18));
    if (arg3 != NULL) {
        (*(u16 *)((s8 *)(temp_v1) + (0x14))) = (u16) (*(u16 *)(arg3));
        (*(u16 *)((s8 *)(temp_v1) + (0x16))) = (u16) (*(u16 *)((s8 *)(arg3) + (2)));
        (*(u16 *)((s8 *)(temp_v1) + (0x18))) = (u16) (*(u16 *)((s8 *)(arg3) + (4)));
        (*(u16 *)((s8 *)(temp_v1) + (0x1A))) = (u16) (*(u16 *)((s8 *)(arg3) + (6)));
        return;
    }
    (*(u32 *)((s8 *)(temp_v1) + (0x14))) = 0;
    (*(u32 *)((s8 *)(temp_v1) + (0x18))) = 0x014000F0;
}
