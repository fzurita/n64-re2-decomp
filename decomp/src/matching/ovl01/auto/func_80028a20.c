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

s32 func_80028a20(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    void *temp_v1;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCB) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x78))) >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(s32, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
    }
    temp_v1 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v1 != NULL) {
        (*(u32 *)((s8 *)(temp_v1) + (4))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x78)));
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(s32))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    sp10 = 0;
    (*(s32 (**)(s32, s32, s32 *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x168)))) + (4)))(arg0, arg1, &sp10, arg2);
    do { (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + sp10); } while (0);
    return sp10;
}
