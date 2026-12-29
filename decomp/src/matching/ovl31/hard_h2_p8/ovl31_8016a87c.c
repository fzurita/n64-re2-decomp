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

s32 ovl31_8016a87c(void *arg0, s16 arg1) {
    s32 a = (~arg1 & 1) << 10;
    u32 h = *(u16 *)((u8 *)arg0 + 0x66);
    s32 b = a;

    if (((u32)arg0 << 1) & 1U) {
        a = 1;
        b = 2;
        *(u16 *)((u8 *)arg0 + 0x68) = h;
        *(u16 *)((u8 *)arg0 + 0x6a) = h;
        h = 3;
    }
    if (((u32)arg0 << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + 0x400;
    a = a & 0xFFF;
    a = (u32)a < 0x800U;
    if (a) {
        return b;
    }
    return b | 0x800;
}
