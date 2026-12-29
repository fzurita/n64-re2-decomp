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

void ovl26_80166604(s32 arg0, void *arg1) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (0x13))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (4))) = 1;
        temp_v0 = (*(u16 *)((s8 *)(arg1) + (6))) - (*(u8 *)((s8 *)(arg1) + (0x14)));
        (*(u16 *)((s8 *)(arg1) + (6))) = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            (*(u8 *)((s8 *)(arg1) + (0x13))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (6))) = 0U;
            (*(s8 *)((s8 *)(arg1) + (4))) = 0;
        }
    }
}
