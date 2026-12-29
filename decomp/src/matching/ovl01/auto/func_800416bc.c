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

void func_800416bc(void *arg0, void *arg1) {
    (*(u16 *)(arg1)) = (u16) (*(u16 *)(arg0));
    (*(u16 *)((s8 *)(arg1) + (2))) = (u16) (*(u16 *)((s8 *)(arg0) + (6)));
    (*(u16 *)((s8 *)(arg1) + (4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xC)));
    (*(u16 *)((s8 *)(arg1) + (6))) = (u16) (*(u16 *)((s8 *)(arg0) + (2)));
    (*(u16 *)((s8 *)(arg1) + (8))) = (u16) (*(u16 *)((s8 *)(arg0) + (8)));
    (*(u16 *)((s8 *)(arg1) + (0xA))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xE)));
    (*(u16 *)((s8 *)(arg1) + (0xC))) = (u16) (*(u16 *)((s8 *)(arg0) + (4)));
    (*(u16 *)((s8 *)(arg1) + (0xE))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xA)));
    (*(u16 *)((s8 *)(arg1) + (0x10))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x10)));
}
