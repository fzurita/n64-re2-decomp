typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void func_8006ff48(s32, u8, s16);
extern s16 D_800e8c78[];
s32 func_8006feec(void *arg0) {
    u8 *temp_a1 = *(u8 **)((s8 *)arg0 + 0x1C);
    func_8006ff48(*(s32 *)((s8 *)arg0 + 0x154), temp_a1[1], D_800e8c78[temp_a1[2]]);
    *(u8 **)((s8 *)arg0 + 0x1C) += 3;
    return 1;
}
