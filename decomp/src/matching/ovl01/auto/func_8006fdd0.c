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

s32 func_8006fdd0(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x158))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x158))) + (*(u16 *)((s8 *)(arg0) + (0x164))));
    (*(u16 *)((s8 *)(arg0) + (0x15A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15A))) + (*(u16 *)((s8 *)(arg0) + (0x166))));
    (*(u16 *)((s8 *)(arg0) + (0x15C))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15C))) + (*(u16 *)((s8 *)(arg0) + (0x168))));
    (*(u16 *)((s8 *)(arg0) + (0x15E))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x15E))) + (*(u16 *)((s8 *)(arg0) + (0x16A))));
    (*(u16 *)((s8 *)(arg0) + (0x160))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x160))) + (*(u16 *)((s8 *)(arg0) + (0x16C))));
    (*(u16 *)((s8 *)(arg0) + (0x162))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x162))) + (*(u16 *)((s8 *)(arg0) + (0x16E))));
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x1C))) + 1);
    return 1;
}
