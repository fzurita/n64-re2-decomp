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

s32 func_8006dc34(void *arg0) {
    void **temp_v0;
    u8 *temp_a1;
    u8 *temp_v1;
    u8 c;
    u32 off;

    temp_v1 = *(u8 **)((s8 *)arg0 + 0x1C) + 4;
    temp_a1 = (u8 *)arg0 + *(s8 *)((s8 *)arg0 + 2);
    *(u8 **)((s8 *)arg0 + 0x1C) = temp_v1;
    c = temp_a1[4];
    off = *(u16 *)(temp_v1 - 2);
    temp_a1[4] = c + 1;
    temp_v0 = *(void ***)((s8 *)arg0 + 0x140);
    *temp_v0 = temp_v1 + off;
    *(void ***)((s8 *)arg0 + 0x140) = temp_v0 + 1;
    return 1;
}
