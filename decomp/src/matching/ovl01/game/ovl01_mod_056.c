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

void func_8002d164(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x160))) = 0;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x50))) = 0;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x54))) = 0;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xB0))) = 0;
}
