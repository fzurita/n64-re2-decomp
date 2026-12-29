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

void ovl33_80166e98(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (0x2BF)))) {
    case 0:
        break;
    case 1:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) & ~0x4000) | 0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 2U;
        (*(u16 *)((s8 *)(arg0) + (0x2C0))) = 0x96U;
    case 2:
        if (--(*(u16 *)((s8 *)(arg0) + (0x2C0))) == 0xFFFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 3U;
        }
        break;
    case 3:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) | 0x4000) & ~0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
        break;
    }
}
