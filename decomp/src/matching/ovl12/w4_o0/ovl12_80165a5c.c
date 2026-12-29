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

void ovl12_80165a5c(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x1F4;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x1F4;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s32 *)(arg0)) |= 0x0C000000;
    }
}
