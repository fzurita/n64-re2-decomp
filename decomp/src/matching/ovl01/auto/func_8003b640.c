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

extern s32 D_800ebb94;
void func_8003b640(void) {
    (*(u16 *)((s8 *)(D_800ebb94) + (4))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (4))) + (*(u16 *)((s8 *)(D_800ebb94) + (0x12))));
    (*(u16 *)((s8 *)(D_800ebb94) + (6))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (6))) + (*(u16 *)((s8 *)(D_800ebb94) + (0x14))));
}
