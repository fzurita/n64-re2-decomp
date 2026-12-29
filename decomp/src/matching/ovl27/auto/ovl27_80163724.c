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

s32 ovl27_80163724(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg2 * 0x178);
    (*(u16 *)(arg1)) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x4E)));
    (*(u16 *)((s8 *)(arg1) + (2))) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x52)));
    (*(u16 *)((s8 *)(arg1) + (4))) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x56)));
    return (s32) temp_v0;
}
