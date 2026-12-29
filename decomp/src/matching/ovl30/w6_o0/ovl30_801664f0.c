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

void ovl30_801664f0(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2C4))) = 1;
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x10130F00;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)(arg0)) |= 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}
