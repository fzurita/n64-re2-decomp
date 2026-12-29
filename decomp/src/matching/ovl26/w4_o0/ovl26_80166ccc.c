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

s32 ovl26_80166ccc(s32 arg0, s32 arg1) {
    void *temp_a2;

    temp_a2 = (void *)(arg0 + 0x2B4);
    if (((*(u8 *)((s8 *)(temp_a2) + (0xE))) >> arg1) & 1) {
        (*(u8 *)((s8 *)(temp_a2) + (0xD))) = 0xC2;
        (*(s8 *)((s8 *)(temp_a2) + (0xF))) = arg1;
        (*(u8 *)((s8 *)(temp_a2) + (0xE))) &= ~(1 << arg1);
        return 0;
    }
    return 1;
}
