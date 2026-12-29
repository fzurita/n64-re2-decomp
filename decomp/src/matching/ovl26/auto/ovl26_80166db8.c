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

extern s32 func_80040e58();
extern s32 func_800424ec();
void ovl26_80166db8(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    func_800424ec(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    temp_s1_3 = temp_s0 + 0xD70;
    func_800424ec(temp_s1_2, temp_s0 + 0xD40, temp_s1_3);
    temp_s2 = temp_s0 + 0xEE8;
    func_800424ec(temp_s1_3, temp_s0 + 0xEB8, temp_s2);
    temp_s1_4 = temp_s0 + 0x14C8;
    func_800424ec(temp_s2, temp_s0 + 0x1498, temp_s1_4);
    func_800424ec(temp_s1_4, temp_s0 + 0x1610, temp_s0 + 0x1640);
    temp_s1_5 = temp_s0 + 0x1D98;
    func_800424ec(temp_s2, temp_s0 + 0x1D68, temp_s1_5);
    func_800424ec(temp_s1_5, temp_s0 + 0x1EE0, temp_s0 + 0x1F10);
}
