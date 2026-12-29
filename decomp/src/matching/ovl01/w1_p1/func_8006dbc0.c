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

extern void func_8006d628(u32, u32);
s32 func_8006dbc0(void *arg0) {
    u8 *p = (*(u8 **)((s8 *)(arg0) + 0x1C));
    u32 a = p[1];
    u32 b = p[3];
    (*(u8 **)((s8 *)(arg0) + 0x1C)) = p + 4;
    func_8006d628(a, b);
    return 1;
}
