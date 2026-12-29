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

extern s32 func_80039aa0();
extern s32 D_800ebb94;
void func_80039d0c(void) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_800ebb94) + (3)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(D_800ebb94) + (3))) = (u8) (temp_v0 - 1);
        return;
    }
    (*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) = (u8) ((*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) + (*(u8 *)((s8 *)(D_800ebb94) + (0xB))));
    func_80039aa0(D_800ebb94, (*(s32 *)((s8 *)(D_800ebb94) + (0x78))) + ((*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) * 0x18));
}
