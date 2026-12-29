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

extern s32 func_8004ac04();
s32 func_80073f28(void *arg0) {
    func_8004ac04(0, ((*(u16 *)((s8 *)(arg0) + (2))) + 0x300) & 0xFFFF, (*(u16 *)(arg0)), (*(u16 *)((s8 *)(arg0) + (4))) << 0x10);
    return 0;
}
