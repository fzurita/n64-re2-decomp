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

void ovl16_80162f08(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    u8 *base = *(u8 **)((s8 *)(arg0) + (0x234));

    for (i = 0; i < arg1; i++) {
        u8 *p = base + i * 0x178;
        *(s32 *)(p + 0x60) = (*(s32 *)(p + 0x60) & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}
