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

extern s32 func_800844cc();
void func_80039aa0(void *arg0, void *arg1) {
    (*(s32 *)(arg0)) = (s32) (*(s32 *)(arg1));
    (*(s16 *)((s8 *)(arg0) + (4))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (4))));
    (*(s16 *)((s8 *)(arg0) + (6))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (6))));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(s32 *)((s8 *)(arg1) + (8)));
    (*(s16 *)((s8 *)(arg0) + (0xC))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0xC))));
    (*(s16 *)((s8 *)(arg0) + (0xE))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0xE))));
    (*(s16 *)((s8 *)(arg0) + (0x10))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0x10))));
    (*(s16 *)((s8 *)(arg0) + (0x12))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0x12))));
    (*(s16 *)((s8 *)(arg0) + (0x14))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0x14))));
    (*(s16 *)((s8 *)(arg0) + (0x16))) = func_800844cc((*(s16 *)((s8 *)(arg1) + (0x16))));
}
