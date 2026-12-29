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

s32 ovl29_80166c64(void *arg0) {
    u8 *parts;
    u8 *p;

    if (!((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0x40)) {
        parts = (*(u8 **)((s8 *)(arg0) + (0x234)));
        p = parts + 0x8D0;
        (*(s32 *)(p)) |= 0x80;
        (*(s32 *)(p + 0x130)) = 0x40;
        (*(s32 *)(p + 0x134)) = 0x30;
        p = parts + 0xA48;
        (*(s32 *)(p)) |= 0x80;
        (*(s32 *)(p + 0x130)) = 0x40;
        (*(s32 *)(p + 0x134)) = 0x30;
        p = parts + 0xBC0;
        (*(s32 *)(p)) |= 0x80;
        (*(s32 *)(p + 0x130)) = 0x40;
        (*(s32 *)(p + 0x134)) = 0x30;
        return (*(u16 *)((s8 *)(arg0) + (0x2B8))) |= 0x40;
    } else {
        return 0;
    }
}
